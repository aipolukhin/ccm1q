"""Phase 7: the C prototypes of the decompiled functions against the binary (measure only).

python3 tools/audit/prototype_check.py [--facts tools/audit/data/prototype-facts.json.gz] [--strict]
  -> tools/audit/out/prototype_check.json; --strict: exit 1 for an unresolved source definition
     or an unaccepted "proven" or "possible" finding

The binary facts (tools/audit/ida_prototype_facts.py on the owned IDB copy, saved once: the
binary does not change) give per function the definitions of eax reaching each ret by lane
(bits 0-7, 8-15, 16-31), per call the bytes popped after it and how the caller first reads eax,
and every read of a parameter slot [ebp+8+4k].  The C side is each function's own prototype in
the registered compiler sources and every caller's extern declaration of it.

Checks (each finding: the function, what, the instruction addresses, and the verdict: "proven" when
a path from a constant gives a value that differs from the C one (or the stack layout differs),
"possible" when a full 32-bit value (a load, arithmetic, a call) reaches where C keeps fewer bits, so
the values differ when that value does not fit; "form" when it cannot change a value):
- return: a C return narrower than what a binary caller reads, while a ret path writes the
  upper bits with something other than the C type's extension of the low bits (an immediate
  that is not, a 32-bit load, copy, address or arithmetic, a call returning 32 bits): value;
  a caller extending the result with the other signedness (movsx for an unsigned C type,
  movzx for a signed one): value; a 32-bit C return while every ret path leaves the upper
  bits undefined (the function entry): form;
- call sites: a caller's extern declaration narrower than the caller reads the result: value;
  a declaration whose return type differs from the callee's own: form;
- parameters: a C parameter narrower than the binary reads its slot: value; a binary read
  extending the slot with the other signedness: value; a narrower binary read than the C type
  (the C value used whole where the binary uses part): form;
- arguments and cleanup: ret n (callee cleanup) against a cdecl prototype; a caller popping
  more or fewer bytes than the prototype's parameters: value.
Types: char signed (-fsigned-char), _BYTE / unsigned char / BOOL-like bytes 8 bits, __int16 /
short / _WORD / wctype_t 16, int / long / pointers / _DWORD / BOOL 32; float, double, __int64
and structures by value are not checked (not in eax / not one slot).
"""
import argparse
import gzip
import collections
import json
import re
from pathlib import Path

from common import NAMED, ROOT, files, strip_comments, write

FACTS = ROOT / 'tools/audit/data/prototype-facts.json.gz'
ACCEPTED = ROOT / 'tools/audit/data/prototype-accepted.json'
CONVENTIONS = ('__cdecl', '__stdcall', '__fastcall', '__thiscall', '__usercall', '__noreturn')
UNSIGNED8 = {'_BYTE', 'unsigned char', 'unsigned __int8', 'BYTE', 'bool', '_BOOL1', 'uchar'}
SIGNED8 = {'char', 'signed char', '__int8', 'signed __int8'}
SIGNED16 = {'__int16', 'short', 'signed __int16', 'short int', 'signed short'}
UNSIGNED16 = {'unsigned __int16', 'unsigned short', '_WORD', 'WORD', 'wctype_t', 'wchar_t', 'ushort'}
SIGNED32 = {'int', 'long', 'signed int', '__int32', 'BOOL', 'LONG', 'signed', 'long int'}
UNSIGNED32 = {'unsigned int', 'unsigned', 'unsigned long', '_DWORD', 'DWORD', 'size_t', 'unsigned __int32', 'uint'}
SKIP = {'float', 'double', 'long double', '__int64', 'unsigned __int64', '_QWORD'}
SCALAR_TYPEDEFS = {
    name: ' '.join(base.split())
    for base, name in re.findall(
        r'^typedef[ \t]+([\w \t]+?)[ \t]+(ccm1q_[iu]\d+)[ \t]*;',
        (ROOT / 'src/ccm1q/include/ccm1q_types.h').read_text(), re.M
    )
}


def kind_of(text):
    """(width, signed) of a C type, None for one not in eax or not one slot, 0 for void"""
    t = re.sub(r'\b(const|volatile|struct|union|enum)\b', ' ', text)
    t = ' '.join(x for x in t.split() if x not in CONVENTIONS)
    t = SCALAR_TYPEDEFS.get(t, t)
    if '*' in t or '[' in t:
        return (32, False)
    if t in ('void', ''):
        return 0
    for names, kind in ((UNSIGNED8, (8, False)), (SIGNED8, (8, True)), (SIGNED16, (16, True)), (UNSIGNED16, (16, False)),
                        (SIGNED32, (32, True)), (UNSIGNED32, (32, False))):
        if t in names:
            return kind
    return None


def split_params(text):
    depth, part, parts = 0, '', []
    for ch in text:
        if ch == ',' and depth == 0:
            parts.append(part.strip())
            part = ''
            continue
        depth += ch in '(['
        depth -= ch in ')]'
        part += ch
    if part.strip():
        parts.append(part.strip())
    return [] if parts in ([], ['void']) else parts


def param_type(p):
    """the type of one parameter (its name removed)"""
    if p == '...':
        return p
    m = re.match(r'^(.*?)(\b[A-Za-z_]\w*)\s*$', p)
    if m and kind_of(m.group(1).strip()) is not None and m.group(1).strip():
        return m.group(1).strip()
    return p


RETURN_TYPE = r'(?P<ret>[A-Za-z_][\w \t*]*?)'
FUNCTION = r'\b(?P<name>[A-Za-z_]\w*)\s*\((?P<params>[^;{}]*?)\)'
DECLARATORS = (
    RETURN_TYPE + FUNCTION,
    # install_poll_hook (0048e360) returns a function pointer.
    RETURN_TYPE + r'\s*\((?P<result_pointer>[\w \t]*\*[\w \t]*?)'
    + FUNCTION + r'\)\s*\((?P<result_params>[^;{}]*?)\)',
)
DEFINITIONS = [re.compile(r'^' + form + r'\s*\{', re.M) for form in DECLARATORS]
PROTOTYPES = [re.compile(r'^[ \t]*(?P<extern>extern[ \t]+)?' + form
                         + r'\s*__asm__\("(?P<label>[^"\\]+)"\);', re.M) for form in DECLARATORS]


def signature(match, line):
    ret = match['ret'].strip()
    convention_text = ret
    pointer = match.groupdict().get('result_pointer')
    if pointer is not None:
        result_convention, _, convention_text = pointer.partition('*')
        ret = f"{ret} ({result_convention}*)({match['result_params']})"
    conv = next((c for c in CONVENTIONS if re.search(r'\b%s\b' % c, convention_text)), '__cdecl')
    params = split_params(match['params'])
    return dict(name=match['name'], ret=ret, kind=kind_of(ret), convention=conv, params=params,
                param_kinds=[kind_of(param_type(p)) if p != '...' else '...' for p in params], line=line.strip())


def registered_sources(named):
    if named is None:
        return files()
    return {row['address']: named / row['file'] for row in json.loads((named / 'files.json').read_text())['rows']}


def prototypes(named=None, override=None):
    """own definitions: address -> prototype; declarations: caller address -> {callee: prototype}"""
    own, decls = {}, collections.defaultdict(dict)
    headers = NAMED if named is None else named
    shared = {}
    for header in headers.glob('*.h'):
        clean = strip_comments(header.read_text(), keep_literals=True)
        shared[header.name] = [m for pattern in PROTOTYPES for m in pattern.finditer(clean)]
    for address, registered_path in registered_sources(named).items():
        text = (override or {}).get(address)
        if text is None:
            text = registered_path.read_text(errors='replace')
        clean = strip_comments(text, keep_literals=True)
        header_names = re.findall(r'^\s*#\s*include\s+"([^"/]+)"', clean, re.M)
        declarations = [m for pattern in PROTOTYPES for m in pattern.finditer(clean)]
        declarations.extend(m for name in header_names for m in shared.get(name, []))
        bound_names = set()
        for m in declarations:
            label = m['label']
            if label == f'FUN_{address}' or label.endswith(f'__at_{address}'):
                bound_names.add(m['name'])
            if m['extern'] and re.fullmatch(r'FUN_[0-9a-f]{8}', label):
                decls[address][label[4:]] = signature(m, m[0])
        # A registered source without an address-bearing alias still has a registered C name.
        targets = bound_names or {registered_path.stem.split('_', 1)[-1]}
        clean = strip_comments(text)
        definitions = [m for pattern in DEFINITIONS for m in pattern.finditer(clean) if m['name'] in targets]
        if len(definitions) == 1:
            definition = definitions[0]
            own[address] = signature(definition, definition[0])
    return own, decls


def read_width(lanes):
    return 32 if 'l2' in lanes else 16 if 'l1' in lanes else 8 if 'l0' in lanes else 0


def immediate(text):
    m = re.search(r',\s*(-?)([0-9A-F]+)(h?)\s*(;.*)?$', text)
    if not m:
        return None
    value = int(m.group(2), 16 if m.group(3) else 10)
    return -value & 0xffffffff if m.group(1) else value


def fits(value, width, signed):
    """an immediate (32-bit) is the C type's extension of its low bits"""
    low = value & ((1 << width) - 1)
    ext = low - (1 << width) if signed and low >> (width - 1) else low
    return (ext & 0xffffffff) == (value & 0xffffffff)


def extension_ok(kind, detail, text, width, signed, ret_kind, prior=None, defs=None, depth=0):
    """True when a value's upper bits are the C type's extension of its low bits, False when they
    are not (proof: an immediate) or a full 32-bit value is there (a load, copy, address, other
    arithmetic, a call returning 32 bits), None when it depends on values"""
    if kind == 'imm':
        return fits(detail, width, signed)
    if kind == 'movzx':
        return True if (not signed and detail <= width) or (signed and detail < width) else None
    if kind in ('movsx', 'cwde'):
        src = 16 if kind == 'cwde' else detail
        return True if signed and src <= width else None
    if kind == 'zero':
        return True if not signed else None
    if kind == 'arith' and detail in ('or', 'xor') and prior is not None and defs is not None and depth < 8:
        imm = immediate(text or '')
        if imm is not None and imm < (1 << width) and (not signed or imm < (1 << (width - 1))):
            results = [extension_ok(defs[k]['kind'], defs[k]['detail'], defs[k].get('text'), width, signed, ret_kind,
                                    defs[k].get('prior'), defs, depth + 1) if k != 'entry' else None for k in prior]
            if all(r is True for r in results):
                return True
            return False if any(r is False for r in results) else 'full' if any(r == 'full' for r in results) else None
    if kind in ('mask', 'arith') and (kind == 'mask' or detail == 'and'):
        mask = detail if kind == 'mask' else immediate(text or '')
        if mask is not None and mask < (1 << width):
            return True if not signed or mask < (1 << (width - 1)) else None
        return False
    if kind == 'call':
        k = ret_kind(detail)
        if k and k != 0:
            return True if k[0] <= width and (k[1] == signed or k[0] < width) else 'full'
        return None
    if kind == 'load' and detail and detail < 32:
        return None
    if kind in ('entry', 'entry_of_block', 'partial'):
        return None
    return 'full'                        # a 32-bit value (load, copy, address, arithmetic): depends on run-time values


def audit(facts, named, override=None):
    own, decls = prototypes(named, override)
    missing_definitions = sorted(registered_sources(named).keys() - own.keys())
    callers = collections.defaultdict(list)          # callee -> [(caller, call fact)]
    for caller, f in facts.items():
        for call in f.get('calls', []):
            if call['target'] != 'indirect':
                callers[call['target']].append((caller, call))

    def ret_kind(addr):
        return (own.get(addr) or {}).get('kind')

    push_site = {}                                    # push address -> (callee, slot index)
    for caller, f in facts.items():
        for call in f.get('calls', []):
            for i, push in enumerate(call.get('pushes', [])):
                push_site[push['ea']] = (call['target'], i)
    param_memo = {}

    def use_width(u, depth):
        """the bits of a value one instruction depends on: a mask or a test with an immediate counts
        its significant bits; a push passes it on to the callee's parameter"""
        imm = immediate(u.get('text') or '')
        if u['mnem'] in ('and', 'test') and imm is not None:
            return min(u['width'], max(imm.bit_length(), 1))
        if u['mnem'] == 'push':
            site = push_site.get(u['ea'])
            if site and site[0] in facts and depth < 8:
                return slot_width(site[0], site[1], depth + 1)
            return 32
        return u['width']

    def slot_width(addr, index, depth=0):
        """the bits of parameter slot `index` the binary function depends on"""
        key = (addr, index)
        if key in param_memo:
            return param_memo[key]
        param_memo[key] = 32                         # (a cycle: the whole slot)
        width = 0
        for r in facts[addr].get('params', []):
            if r['disp'] != 8 + 4 * index or not r['use'] or r['mnem'] == 'lea' or not r['width']:
                continue
            width = max(width, read_effect(r, depth))
        param_memo[key] = width
        return width

    def read_effect(r, depth):
        eff = r['width']
        imm = r.get('imm')
        if r['mnem'] in ('test', 'and') and imm is not None and r['width'] == 32:
            eff = max(imm.bit_length(), 1)
        if r.get('register_uses'):
            eff = max(use_width(u, depth) for u in r['register_uses'])
        elif r['mnem'] == 'push':
            eff = use_width(dict(r, text=r.get('text')), depth)
        return eff

    memo = {}

    def effective_reads(addr, depth=0):
        """the first reads of a function's result by its callers; a caller that returns it at once
        (retn) passes on its own callers' reads"""
        if addr in memo:
            return memo[addr]
        memo[addr] = []
        out = []
        for caller, call in callers.get(addr, []):
            for u in call.get('consumers', []):
                if u['mnem'] in ('retn', 'ret'):
                    if depth < 8:
                        out += [dict(r, via=caller) for r in effective_reads(caller, depth + 1)]
                    continue
                width = use_width(u, depth)
                out.append(dict(caller=caller, call=call['ea'], ea=u['ea'], width=width, mnem=u['mnem'], text=u.get('text'), chain=u.get('chain')))
        memo[addr] = out
        return out

    findings = []

    def found(addr, check, verdict, what, at, **extra):
        findings.append(dict(address=addr, name=(facts.get(addr) or {}).get('name'), check=check, verdict=verdict, what=what, at=at, **extra))

    for addr, f in sorted(facts.items()):
        if f.get('status') != 'OK':
            continue
        proto = own.get(addr)
        if not proto:
            found(addr, 'prototype', 'form', 'no own prototype line in the named source', [])
            continue
        defs = f['defs']
        kind = proto['kind']
        reads = effective_reads(addr)
        if kind == 0:
            used = [r for r in reads]
            if used:
                found(addr, 'void result read', 'form', 'C returns void; %d caller reads of eax (garbage in both)' % len(used), sorted({r['ea'] for r in used})[:6])
        elif kind:
            width, signed = kind
            wide = [r for r in reads if r['width'] > width]
            if width < 32 and wide:
                bad, full, unknown = [], [], 0
                for r in f['returns']:
                    for lane in (['l1', 'l2'] if width == 8 else ['l2']):
                        for key in r['lanes'][lane]:
                            if key == 'entry':
                                continue
                            d = defs[key]
                            ok = extension_ok(d['kind'], d['detail'], d.get('text'), width, signed, ret_kind, d.get('prior'), defs)
                            item = dict(ret=r['ea'], definition=key, kind=d['kind'], detail=d['detail'], text=d.get('text'))
                            if ok is False:
                                bad.append(item)
                            elif ok == 'full':
                                full.append(item)
                            elif ok is None:
                                unknown += 1
                verdict = 'proven' if bad else 'possible' if full else 'form'
                bad = bad + full
                found(addr, 'return narrower than read', verdict,
                      'C returns %s; callers read %d bits (%s); ret paths: %d definitions proving another value, %d full 32-bit values, %d value-dependent' % (
                          proto['ret'], max(r['width'] for r in wide), ', '.join(sorted({'%s %s' % (r['caller'], r['mnem']) for r in wide})[:4]), len(bad) - len(full), len(full), unknown),
                      sorted({b['definition'] for b in bad}) + sorted({r['ea'] for r in wide}), definitions=bad[:8])
            for r in reads:
                if r['mnem'] in ('movsx', 'movzx') and width < 32 and r['width'] == width and (r['mnem'] == 'movsx') != signed:
                    found(addr, 'return signedness', 'possible', 'C returns %s; caller %s extends with %s' % (proto['ret'], r['caller'], r['mnem']), [r['ea']])
            if width == 32 and f['returns'] and all(x['lanes']['l2'] == ['entry'] for x in f['returns']):
                found(addr, 'return wider than written', 'form', 'C returns %s; no ret path writes bits 16-31' % proto['ret'], [x['ea'] for x in f['returns']])
        for caller, call in callers.get(addr, []):
            decl = decls.get(caller, {}).get(addr)
            if decl is None or decl['kind'] is None:
                continue
            for u in call.get('consumers', []):
                if not decl['kind'] or u['mnem'] in ('retn', 'ret'):
                    continue
                width = use_width(u, 0)
                if width > decl['kind'][0]:
                    found(addr, 'declaration narrower than read', 'possible', 'caller %s declares %s and uses %d bits (%s)' % (caller, decl['ret'], width, u.get('text') or u['mnem']),
                          [call['ea'], u['ea']], caller=caller)
            if decl['kind'] == 0 and proto['kind']:
                for u in call.get('consumers', []):
                    if u['mnem'] not in ('retn', 'ret'):
                        found(addr, 'void declaration, result read', 'possible', 'caller %s declares void; the binary reads the result (%s)' % (caller, u.get('text') or u['mnem']),
                              [call['ea'], u['ea']], caller=caller)
            if proto['kind'] is not None and ((decl['kind'] == 0) != (proto['kind'] == 0) or (decl['kind'] and proto['kind'] and decl['kind'][0] != proto['kind'][0])):
                found(addr, 'declaration differs', 'form', 'caller %s declares %s, own prototype %s' % (caller, decl['ret'], proto['ret']), [call['ea']], caller=caller)
        slots, disp, unknown_size = [], 8, False
        for p, k in zip(proto['params'], proto['param_kinds']):
            if k == '...':
                slots.append((disp, '...', p))
                break
            if k is None:
                t = param_type(p)
                if re.search(r'\b(double|__int64|_QWORD)\b', t) and '*' not in t:
                    disp += 8
                    continue
                unknown_size = True
                break
            slots.append((disp, k, p))
            disp += 4
        param_reads = collections.defaultdict(list)
        for x in f['params']:
            if x['mnem'] != 'lea':
                param_reads[x['disp']].append(x)
        for index, (d, k, p) in enumerate(slots):
            if k in ('...', 0):
                continue
            width, signed = k
            wider = []
            for r in param_reads.get(d, []):
                if not r['use'] or not r['width']:
                    continue
                eff = read_effect(r, 0)
                if eff > width:
                    wider.append((r, eff))
                if r['mnem'] in ('movsx', 'movzx') and r['width'] == width and width < 32 and (r['mnem'] == 'movsx') != signed:
                    found(addr, 'parameter signedness', 'possible', 'parameter %r read with %s' % (p, r['mnem']), [r['ea']])
            if wider:
                proof = []
                for caller, call in callers.get(addr, []):
                    if index < len(call.get('pushes', [])):
                        push = call['pushes'][index]
                        ok = extension_ok(push.get('kind'), push.get('detail'), push.get('def_text'), width, signed, ret_kind)
                        if ok is False or ok == 'full':
                            proof.append(dict(caller=caller, call=call['ea'], push=push['ea'], kind=push.get('kind'), detail=push.get('detail'),
                                              text=push.get('def_text') or push.get('text'), proven=ok is False))
                found(addr, 'parameter narrower than read', 'proven' if any(x['proven'] for x in proof) else 'possible' if proof else 'form',
                      'parameter %r (%s bits) used as %s bits; %d caller pushes not the C extension' % (p, width, max(e for _, e in wider), len(proof)),
                      sorted({r['ea'] for r, _ in wider}) + sorted({x['push'] for x in proof})[:6], proof=proof[:6])
            stores = [r for r in param_reads.get(d, []) if r['chg'] and r['width'] and r['width'] > width]
            if stores:
                found(addr, 'parameter slot written wider', 'possible', 'parameter %r (%s bits) slot stored as %s bits' % (p, width, sorted({r['width'] for r in stores})), [r['ea'] for r in stores])
            narrow = [r for r in param_reads.get(d, []) if r['use']]
            if width == 32 and narrow and all(r['width'] and r['width'] < 32 for r in narrow):
                found(addr, 'parameter wider than read', 'form', 'parameter %r (32 bits) read only as %s bits' % (p, sorted({r['width'] for r in narrow})), [r['ea'] for r in narrow])
        fixed = disp - 8
        variadic = any(k == '...' for d, k, p in slots)
        pops = {r['pops'] for r in f['returns']}
        if any(pops) and proto['convention'] != '__stdcall':
            found(addr, 'callee cleanup', 'proven', 'ret %s with a %s prototype' % (sorted(pops), proto['convention']), [r['ea'] for r in f['returns']])
        if not unknown_size and not variadic:
            beyond = sorted(d for d in param_reads if d >= 8 + fixed and any(r['use'] and r['width'] and read_effect(r, 0) > 0 for r in param_reads[d]))
            if beyond:
                found(addr, 'reads beyond the parameters', 'proven', 'slots %s read, prototype has %d bytes' % (beyond, fixed), [param_reads[d][0]['ea'] for d in beyond])
            for caller, call in callers.get(addr, []):
                if call['cleanup'] and proto['convention'] == '__cdecl' and call['cleanup'] < fixed:
                    found(addr, 'caller cleanup', 'form', 'caller %s pops %d bytes, prototype has %d (MSVC may merge cleanups)' % (caller, call['cleanup'], fixed), [call['ea']], caller=caller)
    accepted = json.loads(ACCEPTED.read_text())['accepted'] if ACCEPTED.exists() else {}
    for x in findings:
        x['key'] = '%s %s %s' % (x['address'], x['check'], ','.join(x['at']))
        x['accepted'] = accepted.get(x['key'])
    flirt = {a for a, f in facts.items() if f.get('library') or f.get('til_entry')}
    for x in findings:
        x['type_from_library'] = x['address'] in flirt
    summary = dict(functions=len(facts), source_definitions=len(own), missing_definitions=missing_definitions,
                   findings=len(findings), by_check=dict(collections.Counter('%s/%s' % (x['check'], x['verdict']) for x in findings)),
                   proven=sum(x['verdict'] == 'proven' for x in findings), possible=sum(x['verdict'] == 'possible' for x in findings),
                   open=sum(x['verdict'] in ('proven', 'possible') and not x['accepted'] for x in findings),
                   library_typed_functions=sorted(flirt), library_typed_with_findings=sorted({x['address'] for x in findings if x['type_from_library']}))
    return dict(rule=__doc__.strip(), summary=summary, findings=findings), own


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--facts', default=str(FACTS))
    ap.add_argument('--strict', action='store_true')
    ap.add_argument('--named', help='another copy of the named tree (a check of the check)')
    ap.add_argument('--write', default='prototype_check.json')
    ap.add_argument('--selftest', action='store_true',
                    help='verify the known narrow return defect under both spellings of its type')
    args = ap.parse_args()
    facts = json.loads((gzip.open if args.facts.endswith('.gz') else open)(args.facts, 'rt').read())['functions']
    named = Path(args.named) if args.named else None
    if args.selftest:
        fixture_dir = ROOT / 'tools/audit/data/prototype-selftest'
        fixtures = {addr: (fixture_dir / f'{addr}.c').read_text() for addr in ('00417f3f', '0043594d')}
        for spelling in ('wctype_t', 'ccm1q_u16'):
            sources = {addr: re.sub(r'\bwctype_t\b', spelling, text) for addr, text in fixtures.items()}
            report, own = audit(facts, named, sources)
            suffix = '' if spelling == 'wctype_t' else '-typedef'
            write(str(ROOT / f'.work/prototype-selftest{suffix}.json'), report)
            proof = any(x['address'] == '00417f3f' and x['verdict'] == 'proven' and '00417fac' in x['at']
                        for x in report['findings'])
            identities = all(own.get(addr, {}).get('name') == name and len(own[addr]['params']) == count
                             for addr, name, count in (('00418b60', 'next_option_string', 0), ('004784a2', 'emit_switch', 2),
                                                       ('0042977c', 'ccm1q_node_allocate', 1), ('0048e360', 'install_poll_hook', 1)))
            if not (proof and identities and not report['summary']['missing_definitions']):
                print(f'selftest: FAIL ({spelling})')
                return 1
        print('selftest: PASS (bound definitions and 00417f3f proof with both type spellings)')
        return 0
    report, _ = audit(facts, named)
    write(args.write, report)
    summary = report['summary']
    print(json.dumps({k: v for k, v in summary.items() if k != 'library_typed_functions'}, indent=1))
    return 1 if args.strict and (summary['open'] or summary['missing_definitions']) else 0


if __name__ == '__main__':
    raise SystemExit(main())
