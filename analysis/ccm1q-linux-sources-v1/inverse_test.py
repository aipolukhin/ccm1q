"""Run a round-trip test of the C inverses next to the named compiler sources.

A test (src/ccm1q/tests/inverse/*.c) and the registered inverses are written in the dialect of the forward sources:
ccm1q_raw.h types, `__asm__("FUN_/DAT_...")` labels for compiler functions and data,
lib_* imports (`__asm__("_fputs")`), and `inverse.h` for the inverses. The test defines
`int test_main(int, const char **, const char **) __asm__("FUN_00418282")`: it replaces
the compiler's entry (sds_main, renamed in a copy of its object), so the runtime's main
sets up the Win32 FILE emulation and calls the test with the real compiler linked in.

usage: inverse_test.py TEST.c [ARGS...]     (exit status = the test's)
"""
import concurrent.futures
import os,subprocess,sys
from collections import defaultdict
from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
sys.path[:0]=[str(HERE),str(ROOT/'tools')]
from host_bindings import bindings,symbol
from compile_check import ABI_HEADER,compile_command,write_bound_headers
import named_build
import toolchain
from named_build import sources
INDEX=sources.layout()
HEADERS=sources.PROJECT / INDEX['headers']
OUT=Path(os.environ.get('CCM1Q_BUILD_DIR', ROOT/'.work/ccm1q-named-build')).resolve()

def headers_for(source):
    return list(HEADERS.glob('*.h'))+list(Path(source).resolve().parent.glob('*.h'))

def write_includes(folder,source):
    # Local headers (inverse.h, the test folder's) get the label transform once per run;
    # their transformed copies come first on the include path.
    return write_bound_headers(folder/'include',headers_for(source))

def compile_unit(source,obj,include,stamp):
    # The build command of an ordinary function, with the inverse folder on the
    # include path; no trace instrumentation.  An object newer than its source, the
    # headers, the ABI header and this script is kept.
    deps=[Path(source),ABI_HEADER,Path(__file__),HERE/'compile_check.py',HERE/'toolchain.py',stamp,
          toolchain.CONFIG/'profiles.json',toolchain.CONFIG/'toolchain.lock.json',
          toolchain.PROJECT/'include/compat/ida-syntax/defs.h']+headers_for(source)
    if obj.exists() and obj.stat().st_mtime>=max(d.stat().st_mtime for d in deps):return obj
    native=obj.with_suffix('.c');native.write_text(bindings(Path(source).read_text()))
    command=compile_command('00418282',native,obj)
    command[1:1]=['-I',str(include)]
    result=subprocess.run(command,capture_output=True,text=True,env=toolchain.compile_environment())
    if result.returncode:
        if obj.exists():obj.unlink()
        raise SystemExit('%s:\n%s'%(source,result.stderr[-3000:]))
    return obj

def defined_symbols(nm, objects):
    """Read each object's symbol definitions in a single binutils invocation."""
    definitions = defaultdict(dict)
    lines = subprocess.check_output([nm, '-A', '--defined-only', *objects], text=True)
    for line in lines.splitlines():
        filename, _, definition = line.rpartition(':')
        fields = definition.split()
        if len(fields) == 3:
            definitions[Path(filename)][fields[2]] = fields[1]
    return definitions

def main():
    toolchain.verify_host()
    test=Path(sys.argv[1]).resolve();args=sys.argv[2:]
    objects=OUT/'objects'
    forwards = sources.forward_sources(INDEX)
    built = {address: objects / (address + '.o') for address in forwards}
    stamp = OUT / 'forward-toolchain.txt'
    inputs = [ABI_HEADER, sources.MANIFEST, HERE/'compile_check.py', HERE/'toolchain.py',
              toolchain.CONFIG/'profiles.json', toolchain.CONFIG/'toolchain.lock.json',
              *HEADERS.glob('*.h'), *(sources.PROJECT/'include/compat').rglob('*.h')]
    newest_input = max(path.stat().st_mtime for path in inputs)
    if not stamp.is_file() or stamp.read_text() != toolchain.build_key() or any(
        not obj.is_file() or obj.stat().st_mtime < max(newest_input, forwards[address].stat().st_mtime)
        for address, obj in built.items()
    ):
        built = named_build.compile_objects(OUT, 6)
    work=OUT/'tests'/test.stem;work.mkdir(parents=True,exist_ok=True)
    nm=toolchain.binary('nm')
    objcopy=toolchain.binary('objcopy')
    entry=symbol('FUN_00418282')
    renamed=work/'00418282-entry-renamed.o'
    subprocess.run([objcopy,'--redefine-sym',entry+'='+symbol('named_sds_main'),str(built['00418282']),str(renamed)],check=True)
    built=dict(built);built['00418282']=renamed
    include=write_includes(work,test)
    # INV_COVERAGE=addr,...: those functions rebuilt with -g -fsanitize-coverage=trace-pc (a block-entry callback the
    # test defines: the branch coverage of the links, Phase 12.2 task 12); measure only, the gate's build unchanged
    for address in [a for a in os.environ.get('INV_COVERAGE','').split(',') if a]:
        folder=work/('cov-'+address);folder.mkdir(exist_ok=True)
        native=folder/(address+'.c');native.write_text(bindings(forwards[address].read_text()))
        obj=folder/(address+'.o')
        command=compile_command(address,native,obj)
        command[1:1]=['-iquote', str(forwards[address].parent), '-iquote', str(include),
                      '-g','-fsanitize-coverage=trace-pc','-mllvm','-sanitizer-coverage-prune-blocks=0'];command.insert(command.index('-c'),'-O0')   # (-O0: a block per source block, the lines exact)
        result=subprocess.run(command,capture_output=True,text=True,env=toolchain.compile_environment())
        if result.returncode:raise SystemExit('%s:\n%s'%(address,result.stderr[-3000:]))
        built[address]=obj
    # Repository tests share the same headers and compiler flags.
    inverse_objects = work
    if test.parent == sources.PROJECT / INDEX['inverse_tests']:
        inverse_objects = OUT / 'tests' / 'inverse-objects'
        inverse_objects.mkdir(exist_ok=True)
    units=[(test,work/(test.stem+'.o'))]+[(inverse,inverse_objects/(inverse.name[:-6]+'.inv.o')) for inverse in sources.inverse_sources(INDEX)]
    with concurrent.futures.ThreadPoolExecutor(6) as pool:
        extra=list(pool.map(lambda unit:compile_unit(unit[0],unit[1],include,stamp),units))
    # A test or an inverse may define a function the Linux link resolves to a trap
    # (e.g. an error reporter it must catch): that trap symbol is renamed <sym>_trap in
    # a copy of traps-asm.o, so the definition wins and can still call the trap.
    runtime=named_build.runtime_object(work)
    runtime_labels=[symbol(label) for label,_ in named_build.RUNTIME_BINDINGS]
    traps=named_build.default_traps(work,built,runtime_labels)
    trap_symbols=set(l.split()[-1] for l in subprocess.run([nm,'--defined-only',str(traps)],capture_output=True,
                     text=True,check=True).stdout.splitlines() if l.split())
    definitions = defined_symbols(nm, [*built.values(), *extra])
    defined = {name for obj in extra for name in definitions[obj]}
    # A test may also wrap a compiler function (e.g. record codexp's calls): the
    # compiler object's definition is renamed to the symbol of <label>_real.  The label
    # is the function's own, also when it is not FUN_<address> (a FLIRT name such as
    # _iswcntrl, or a plain C name such as FUN_0044104c without a label).
    def real(sym):
        return symbol(bytes.fromhex(sym[4:]).decode()+'_real') if sym.startswith('ccm_') else sym+'_real'
    def global_text(obj):
        return {name for name, kind in definitions[obj].items() if kind == 'T'}
    test_text=set().union(*(global_text(obj) for obj in extra)) if extra else set()
    wrapped=[]
    for address,obj in list(built.items()):
        clash=sorted(global_text(obj)&test_text) if address!='00418282' else []
        if clash:
            copy=work/(address+'-wrapped.o')
            subprocess.run([objcopy]+['--redefine-sym=%s=%s'%(s,real(s)) for s in clash]+[str(obj),str(copy)],check=True)
            built[address]=copy
            wrapped.append(address)
    if wrapped:print('wrapped compiler functions:',' '.join(wrapped))
    overridden=sorted(defined&trap_symbols)
    if overridden:
        copy=work/'traps-asm-overridden.o'
        subprocess.run([objcopy]+['--redefine-sym=%s=%s_trap'%(s,s) for s in overridden]+[str(traps),str(copy)],check=True)
        traps=copy
    # ccm_trap itself (every trap's report) may be overridden the same way.
    if 'ccm_trap' in defined:
        copy=work/'runtime-overridden.o'
        subprocess.run([objcopy,'--redefine-sym=ccm_trap=ccm_trap_original',str(runtime),str(copy)],check=True)
        runtime=copy
    # Phase 8's traps (functions the restored C paths call only on their C++ branches) are
    # linked as named_build and the gate link them.
    phase8=[named_build.extra_trap_object(work)]
    binary=named_build.link(work,built,work/test.stem,extra+phase8,traps,runtime)
    if os.environ.get('INV_BUILD_ONLY') == '1':
        return
    env={k:v for k,v in os.environ.items() if not k.startswith('CCM1Q_')}
    timeout = int(os.environ.get('CCM1Q_INVERSE_TIMEOUT', '0')) or None
    try:
        result = subprocess.run([str(binary), *args], cwd=work, env=env, timeout=timeout)
    except subprocess.TimeoutExpired:
        raise SystemExit(f'{test.name} timed out after {timeout} seconds')
    sys.exit(result.returncode)

if __name__=='__main__':main()
