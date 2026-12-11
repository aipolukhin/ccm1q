#!/usr/bin/env python3
"""Generate a call recorder for compiler functions (user decision 2026-10-24: tests of
the inverses run on binary records of real calls).

  make_recorder.py OUT.c ADDRESS...

OUT.c is a test file for inverse_test.py: it wraps each function FUN_<ADDRESS> (the
compiler's own definition is renamed FUN_<ADDRESS>_real by the harness) and runs the
compiler (argv: Z:options Z:input RECORDS).  Every call appends one record to RECORDS:

  record  u32 length (of the rest), u32 function, u32 sequence, u32 depth,
          u32 arguments, u32 argument[arguments],
          u32 blocks, block[blocks]          (the state before the call)
          u32 value,
          u32 blocks, block[blocks]          (the state after: blocks that changed)
          u32 text length, text (padded to 4) (what the call printed to asm_output)
  block   u32 kind, u32 index, u32 address, u32 length, u32 stored, bytes[stored]
          (padded to 4); the bytes after `stored` are zero.  Kinds: 0 a global
          region, 1 the string an argument points to, 2 the string the value points
          to, 3 the text of a FILE argument (its stream, read whole).

The globals are those the function's call tree declares (`extern ... __asm__("DAT_..")`
in its named source and its callees', transitively), each from its address to the next
data symbol of the verified link map. Set CCM1Q_LINK_MAP to record another build.
The output streams are left out. Strings
are typed char/_BYTE pointers; a FILE argument is replaced by a copy of its stream."""
import os,re,sys
from functools import cache
from pathlib import Path

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
import ccm1q_inventory as sources

INDEX=sources.layout()
FORWARDS=sources.forward_sources(INDEX)
BUILD=Path(os.environ.get('CCM1Q_BUILD_DIR', ROOT/'.work/ccm1q-named-build'))
MAP=Path(os.environ.get('CCM1Q_LINK_MAP', BUILD/'ccm1q-named.map'))
HEADERS=sources.PROJECT/INDEX['headers']
# asm_output, final_output, the active stream, the runtime's stdin/stdout/stderr
EXCLUDED={0x4a26c0,0x4a26bc,0x4a26b8,0x4b6080,0x4b60a0,0x4b60c0}
REGION_LIMIT=1<<16

def data_symbols():
    found={}
    for line in MAP.read_text(errors='replace').splitlines():
        m=re.match(r'\s+0x([0-9a-f]{8})\s+(?:\S+\s+=\s+)?ccm_([0-9a-f]+)\s*$',line)
        if not m:continue
        try:name=bytes.fromhex(m.group(2)).decode()
        except ValueError:continue
        address=int(m.group(1),16)
        if re.match(r'(DAT|PTR|s|u|PTR_s|DWORD|BYTE|WORD)_',name) or name.startswith(('DAT_','PTR_')):found.setdefault(address,name)
    return sorted(found.items())

def sizes():
    symbols=data_symbols();size={}
    for (a,_),(b,_) in zip(symbols,symbols[1:]+[(symbols[-1][0]+4096,'')]):size[a]=b-a
    return size

@cache
def source(address):
    path = FORWARDS.get(address)
    if path is None:
        raise SystemExit('no source for %s' % address)
    return path.read_text()

PROTOTYPE=re.compile(r'^(?:extern\s+)?(?P<ret>[^\n;(/]*?)(?:\b__cdecl\s+)?\b(?P<name>\w+)\s*\((?P<params>[^;\n]*?)\)\s*__asm__\("FUN_%s"\);',re.M)

@cache
def shared_header(name):
    path = HEADERS/name
    return path.read_text() if path.is_file() else ''

def included_headers(text):
    return [shared_header(name) for name in re.findall(r'^\s*#\s*include\s+"([^"/]+)"',text,re.M)]

def split_params(text):
    # commas at depth 0 (a function pointer's own parameters stay with it)
    out,depth,cur=[],0,''
    for c in text:
        if c==',' and depth==0:out.append(cur);cur='';continue
        depth+=c=='(';depth-=c==')';cur+=c
    return out+[cur]

def prototype(text,address):
    pattern=re.compile(PROTOTYPE.pattern%address,re.M)
    m=next((m for unit in (text,*included_headers(text)) if (m:=pattern.search(unit))),None)
    if not m:raise SystemExit('no prototype for %s'%address)
    ret=m.group('ret').replace('__cdecl','').strip()
    params=[p.strip() for p in split_params(m.group('params')) if p.strip() and p.strip()!='void']
    return ret,m.group('name'),params

def callees(text):
    direct=set(re.findall(r'__asm__\("FUN_([0-9a-f]{8})"\)',text))
    pattern=re.compile(PROTOTYPE.pattern%'(?P<address>[0-9a-f]{8})',re.M)
    shared={d['address'] for header in included_headers(text) for d in pattern.finditer(header)
            if re.search(r'\b'+d['name']+r'\s*\(',text)}
    return direct | shared

def globals_of(text):
    return {int(a,16) for a in re.findall(r'__asm__\("(?:PTR_)*(?:DAT|PTR)_([0-9a-f]{8})"\)',text)}

def transitive(address,seen=None):
    seen=set() if seen is None else seen
    if address in seen:return seen
    seen.add(address)
    try:text=source(address)
    except SystemExit:return seen
    for c in callees(text):transitive(c,seen)
    return seen

def param_name(p,k):
    f=re.search(r'\(\s*(?:__cdecl\s*)?\*\s*(\w+)\s*\)',p)
    if f:return f.group(1)                                   # (a function pointer)
    if len(p.replace('*',' * ').split())==1:return 'a%d'%k   # (a type only)
    m=re.search(r'(\w+)\s*(?:\[\s*\d*\s*\])?$',p)
    return m.group(1) if m and not re.fullmatch(r'(unsigned|int|char|short|long|signed|const|void|\*)+',m.group(1)) else 'a%d'%k

def kind_of(p):
    q=p.replace('const','').replace(' ','')
    if q.startswith('FILE*'):return 'file'
    if re.match(r'(char|_BYTE|unsigned__int8|__int8)\*',q):return 'string'
    return 'value'

def generate(addresses):
    import json
    size=sizes();out=[]
    names=json.loads((sources.PROJECT/INDEX['names']).read_text())
    buffers=names.get('record_params',{})
    for a,n in names.get('record_sizes',{}).items():size[int(a,16)]=n
    out.append('/* Generated by make_recorder.py: records every call of %s. */'%' '.join(addresses))
    out.append('#include "ccm1q_raw.h"\n#include "inverse.h"\n#include "recorder_runtime.h"')
    if any(re.search(r'\bU32\b',prototype(source(a),a)[0]+' '.join(prototype(source(a),a)[2])) for a in addresses):
        out.append('typedef unsigned int U32;   /* (the soft-float sources\' own word type) */')
    for address in addresses:
        text=source(address)
        ret,name,params=prototype(text,address)
        regions=set()
        for f in transitive(address):
            try:regions|=globals_of(source(f))
            except SystemExit:pass
        regions=sorted(r for r in regions if r not in EXCLUDED and r in size and size[r]<=REGION_LIMIT)
        names=[param_name(p,k) for k,p in enumerate(params)]
        decl=', '.join(p if re.search(r'\b%s\s*(\[\s*\d*\s*\])?$'%re.escape(n),p) or re.search(r'\(\s*(?:__cdecl\s*)?\*\s*%s\s*\)'%re.escape(n),p) else '%s %s'%(p,n) for p,n in zip(params,names))
        params_decl=', '.join(params) if params else 'void'
        kinds=[kind_of(p) for p in params]
        void=ret=='void'
        out.append('')
        out.append('extern %s __cdecl %s_real(%s) __asm__("FUN_%s_real");'%(ret,name,params_decl,address))
        out.append('static const unsigned int regions_%s[][2] = {%s};'%(address,', '.join('{0x%x, %d}'%(r,size[r]) for r in regions) or '{0, 0}'))
        out.append('%s __cdecl %s_recorded(%s) __asm__("FUN_%s");'%(ret,name,decl or 'void',address))
        out.append('%s __cdecl %s_recorded(%s)'%(ret,name,decl or 'void'))
        out.append('{')
        out.append('  RecordCall call;')
        if not void:out.append('  %s value;'%ret)
        out.append('  unsigned int arguments[%d];'%max(1,len(params)))
        for k,n in enumerate(names):out.append('  arguments[%d] = (unsigned int)%s;'%(k,n))
        out.append('  record_begin(&call, 0x%s, arguments, %d, regions_%s, %d);'%(address,len(params),address,len(regions)))
        sized=buffers.get(address,{})
        def argument_block(k,n,kind):
            if n in sized:return '  record_buffer(&call, 1, %d, (const void *)%s, %d);'%(k,n,sized[n])
            if kind=='string':return '  record_string(&call, 1, %d, (const char *)%s);'%(k,n)
            return None
        for k,(n,kind) in enumerate(zip(names,kinds)):
            line=argument_block(k,n,kind)
            if line:out.append(line)
            if kind=='file':out.append('  %s = record_file(&call, %d, %s);'%(n,k,n))
        call='%s_real(%s)'%(name,', '.join(names))
        out.append('  record_call_begin(&call);')
        out.append('  %s%s;'%('' if void else 'value = ',call))
        out.append('  record_call_end(&call);')
        out.append('  record_value(&call, %s);'%('0' if void else '(unsigned int)value'))
        for k,(n,kind) in enumerate(zip(names,kinds)):
            line=argument_block(k,n,kind)
            if line:out.append(line)
        if kind_of(ret+' *x').startswith('string') and '*' in ret and not void:
            out.append('  record_string(&call, 2, 0, (const char *)value);')
        out.append('  record_end(&call);')
        if not void:out.append('  return value;')
        out.append('}')
    out.append('''
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  (void)argc;
  record_open(argv[3]);
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}''')
    return '\n'.join(out)+'\n'

if __name__=='__main__':
    target=Path(sys.argv[1]);target.parent.mkdir(parents=True,exist_ok=True)
    target.write_text(generate(sys.argv[2:]))
    print(target)
