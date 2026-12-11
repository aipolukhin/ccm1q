"""Audit section 5: forward/inverse pairs (a mechanical pair check; measure only, exit 1 on findings
only when --strict is given).

python3 tools/audit/check_pairs.py [--strict]   -> tools/audit/out/pairs.json

Conventions measured across the registered source directories:
- file pairing: <addr>_<name>.c  <->  <addr>_<name>.inv.c (same address and the same current name);
- function pairing: an exported C inverse is `inv_<forward name>` or `inv_<forward name>_<role>`
  (role: member, holds, emit, ...), declared in inverse.h;
- the ledger (analysis/ccm1q-linux-sources-v1/inversion-ledger.json): status inverted (an .inv.c and
  its test) or classified (a reason there is nothing to invert);
Findings:
- file name drift: an .inv.c whose name part differs from its forward file's current name;
- function name drift: an inv_ function whose stem names no current forward function (an old name);
- orphans: inv_ functions defined in no forward's file and naming no forward function; .inv.c files
  without a forward source;
- inverses that use stubs: .inv.c files referencing a label the Linux link resolves to a trap;
- test reach: inv_ functions called from inverse-tests/*.c, directly or through other inv_ functions;
- --strict fails on: file name drift, a function name that is not inv_<forward>[_<role>] (or, in a
  shared helper file inverse_<topic>.inv.c, inv_<topic>_*), an .inv.c without its forward source,
  an export not declared in inverse.h, a declaration (not a macro) without a definition, and a test
  calling an inv_ name that is defined nowhere.
"""
import collections
import re
import sys

from common import INDEX, LEDGER, NAMED, ROOT, files, load, names, sources, traps, write

DEF = re.compile(r'^[A-Za-z_][\w \*]*?\b(inv_\w+)\s*\([^;]*?\)\s*(?:/\*[^\n]*?\*/\s*)?\n?\{', re.M)
SHARED = re.compile(r'^inverse_([a-z]+)\.inv\.c$')   # (shared helpers: inverse_<topic>.inv.c, functions inv_<topic>_*)
CALL = re.compile(r'\b(inv_\w+)\s*\(')


def main():
    problems = sources.validate(INDEX)
    if problems:
        print('STRICT FAIL: compiler source inventory')
        print('\n'.join(problems))
        return 1
    src = files()
    nm = names()['functions']
    fwd_name = {a: (nm.get(a) or {}).get('name') or p.stem.split('_', 1)[-1] for a, p in src.items()}
    by_name = {}
    for a, n in fwd_name.items():
        by_name.setdefault(n, a)
    ledger = load(LEDGER)['functions']
    inv_files = sources.inverse_sources(INDEX)
    header = (NAMED / 'inverse.h').read_text()
    macros = set(re.findall(r'^\s*#\s*define\s+(inv_\w+)', header, re.M))
    kept, continued = [], False
    for line in header.split('\n'):   # (the prototypes: #define lines and their continuations dropped)
        is_macro = continued or re.match(r'^\s*#', line)
        continued = bool(is_macro) and line.rstrip().endswith('\\')
        if not is_macro:
            kept.append(line)
    prototypes = re.sub(r'/\*.*?\*/', '', '\n'.join(kept), flags=re.S)
    declared = set(re.findall(r'\b(inv_\w+)\s*\([^;{}]*\)\s*;', prototypes)) - macros
    trap_labels = {t['label'] for t in traps()}
    defined = {}
    file_rows = []
    uses_stubs = []
    for f in inv_files:
        text = f.read_text()
        addr = f.name.split('_', 1)[0]
        has_forward = addr in src
        name_part = f.name[len(addr) + 1:-len('.inv.c')] if has_forward else None
        drift = has_forward and name_part != src[addr].stem.split('_', 1)[-1]
        names_here = [m.group(1) for m in DEF.finditer(text) if not re.search(r'\bstatic\b[^\n]*\b' + m.group(1) + r'\s*\(', text[max(0, m.start() - 200):m.end()])]
        for n in names_here:
            defined.setdefault(n, f.name)
        stubs = sorted({l for l in re.findall(r'__asm__\("([^"]+)"\)', text) if l in trap_labels})
        if stubs:
            uses_stubs.append(dict(file=f.name, stub_labels=stubs))
        file_rows.append(dict(file=f.name, address=addr if has_forward else None, forward=src[addr].name if has_forward else None, name_drift=drift,
                              exported_inverses=names_here))
    # function name drift / orphans
    roles = collections.Counter()
    drift_fn, orphan_fn = [], []
    for n, fname in defined.items():
        stem = n[4:]
        exact = stem in by_name
        prefixed = next((fn for fn in sorted(by_name, key=len, reverse=True) if stem.startswith(fn + '_')), None)
        if exact:
            roles['inv_<forward>'] += 1
        elif prefixed:
            roles['inv_<forward>_<role>'] += 1
        elif SHARED.match(fname) and stem.startswith(SHARED.match(fname).group(1) + '_'):
            roles['shared helper inv_<topic>_*'] += 1
        else:
            roles['other name'] += 1
            addr = fname.split('_', 1)[0]
            if addr in src:
                fw = fwd_name[addr]
                bare = re.sub(r'^(?:ccm1q_|ccm_|backend_|cxx_)', '', fw)
                similar = stem in fw or bare.startswith(stem.split('_')[0]) or stem.startswith(bare)
                drift_fn.append(dict(inverse=n, file=fname, file_forward=fw, kind='name drift (an older or shortened forward name)' if similar else 'helper inverse named for its concept'))
            else:
                orphan_fn.append(dict(inverse=n, file=fname))
    # test reach: inv_ functions called from the tests, then through inv_ bodies
    calls_in = collections.defaultdict(set)
    for f in inv_files:
        text = f.read_text()
        for m in DEF.finditer(text):
            body_end = text.find('\n}\n', m.end())
            for c in CALL.findall(text[m.end():body_end if body_end > 0 else len(text)]):
                calls_in[m.group(1)].add(c)
    tests = sorted((sources.PROJECT / INDEX['inverse_tests']).glob('*.c'))
    direct = set()
    undefined_in_tests = collections.defaultdict(set)
    statics = set()
    for f in inv_files + tests:
        statics |= set(re.findall(r'\bstatic\b[^;{(]*?\b(inv_\w+)\s*\(', f.read_text()))
    for t in tests:
        text = re.sub(r'/\*.*?\*/', '', t.read_text(), flags=re.S)
        used = set(CALL.findall(text))
        direct |= used & set(defined)
        local = set(re.findall(r'^[A-Za-z_][\w \*]*?\b(inv_\w+)\s*\([^;]*?\)\s*\n?\{', text, re.M))
        for n in used - set(defined) - macros - local - statics:
            undefined_in_tests[n].add(t.name)
    reach, todo = set(direct), list(direct)
    while todo:
        n = todo.pop()
        for c in calls_in.get(n, ()):
            if c in defined and c not in reach:
                reach.add(c)
                todo.append(c)
    # forward coverage by the ledger and by test reach
    status = collections.Counter(ledger.get(a, {}).get('status', 'NONE') for a in src)
    inv_of_forward = {a: [n for n in defined if n[4:] == fwd_name[a] or n[4:].startswith(fwd_name[a] + '_')] for a in src}
    tested_forward = sum(1 for a in src if any(n in reach for n in inv_of_forward[a]) or any(n in reach for r in file_rows if r['address'] == a for n in r['exported_inverses']))
    result_live = sum(1 for a in src if 'found' in (ledger.get(a, {}).get('result') or '') and ledger.get(a, {}).get('status') == 'inverted')
    lossy = collections.Counter()
    for a in src:
        text = (ledger.get(a, {}).get('result') or '').lower()
        for word in ('refused', 'lost', 'famil', 'up to', 'not inverted', 'preimage', 'candidates', 'unmet'):
            if word in text:
                lossy[word] += 1
    out = dict(
        rule=__doc__.strip(),
        forward_functions=len(src), ledger_status=dict(status),
        inv_files=len(inv_files), inv_files_with_forward=sum(1 for r in file_rows if r['address']), inv_files_without_forward=[r['file'] for r in file_rows if not r['address'] and not SHARED.match(r['file'])],
        shared_helper_files=[r['file'] for r in file_rows if SHARED.match(r['file'])],
        forwards_with_inv_file=len({r['address'] for r in file_rows if r['address']}),
        forwards_without_inv_file=len(set(src) - {r['address'] for r in file_rows if r['address']}),
        forwards_without_inv_file_by_ledger=dict(collections.Counter(ledger.get(a, {}).get('status', 'NONE') for a in set(src) - {r['address'] for r in file_rows if r['address']})),
        exported_inverse_functions=len(defined), declared_in_inverse_h=len(declared), macros_in_inverse_h=sorted(macros),
        exported_not_declared=sorted(set(defined) - declared), exported_not_declared_count=len(set(defined) - declared),
        declared_not_defined=sorted(declared - set(defined)), declared_not_defined_count=len(declared - set(defined)),
        tests_calling_undefined={k: sorted(v) for k, v in sorted(undefined_in_tests.items())},
        naming_patterns=dict(roles), file_name_drift=[r['file'] for r in file_rows if r['name_drift']],
        function_name_drift=drift_fn, function_name_drift_count=len(drift_fn),
        function_name_drift_kinds=dict(collections.Counter(d['kind'] for d in drift_fn)), orphan_functions=orphan_fn, orphan_function_count=len(orphan_fn),
        inv_files_using_stubs=uses_stubs, inv_files_using_stubs_count=len(uses_stubs),
        tests=len(tests), inverses_called_by_tests_directly=len(direct), inverses_reached_from_tests=len(reach),
        forwards_with_test_reached_inverse=tested_forward, forwards_inverted_with_live_result=result_live,
        ledger_result_mentions=dict(lossy))
    write('pairs.json', out)
    print({k: v for k, v in out.items() if not isinstance(v, (list, dict)) or k in ('ledger_status', 'naming_patterns', 'forwards_without_inv_file_by_ledger', 'ledger_result_mentions')})
    findings = dict(file_name_drift=out['file_name_drift'], function_name_drift=[d['inverse'] for d in drift_fn], orphan_functions=[d['inverse'] for d in orphan_fn],
                    inv_files_without_forward=out['inv_files_without_forward'], exported_not_declared=out['exported_not_declared'],
                    declared_not_defined=out['declared_not_defined'], tests_calling_undefined=sorted(out['tests_calling_undefined']))
    findings = {k: v for k, v in findings.items() if v}
    if '--strict' in sys.argv and findings:
        for k, v in findings.items():
            print('STRICT %s: %d %s' % (k, len(v), v[:12]))
        sys.exit(1)


if __name__ == '__main__':
    raise SystemExit(main())
