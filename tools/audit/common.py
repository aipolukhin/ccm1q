"""Shared loaders for the ccm1q audit scripts (read-only: nothing here writes the code tree).

Inputs (all on the repository SSD):
  src/ccm1q/recovery/sources.json   the active source layout and its name index
  analysis/ccm1q-linux-sources-v1/inversion-ledger.json
  tools/audit/data/link-dependencies-m3-v6.json  the Linux link's trap list (m3-nominal-trace-link-v6)
  .tools/original/ccm1q.exe the original Windows binary
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'analysis/ccm1q-linux-sources-v1')]
import ccm1q_inventory as sources
from host_bindings import RUNTIME_BINDINGS

INDEX = sources.layout()
NAMED = sources.PROJECT / INDEX['headers']
DATA = ROOT / 'tools/audit/data'
OUT = ROOT / 'tools/audit/out'
EXE = ROOT / '.tools/original/ccm1q.exe'
LEDGER = ROOT / INDEX['inverse_ledger']

LABEL = re.compile(r'__asm__\("((?:FUN|DAT|LAB|PTR|s)_[^"]*|_[A-Za-z_][^"]*|FID_conflict:[^"]*)"\)')


def load(path):
    return json.loads(Path(path).read_text())


def files():
    """Map PE addresses to the active forward sources."""
    return sources.forward_sources(INDEX)


def names():
    return load(sources.PROJECT / INDEX['names'])


def decode(symbol):
    """ccm_<hex> link symbols back to their label."""
    if symbol.startswith('ccm_'):
        try:
            return bytes.fromhex(symbol[4:]).decode()
        except ValueError:
            return symbol
    return symbol.strip('"')


def traps():
    """the Linux link's fail-closed stubs: label, address, IDA library flag.  A function the named
    tree now has a source for (restored in Phase 3) is linked from it, not trapped
    (analysis/ccm1q-linux-sources-v1/named_build.py leaves its trap out)."""
    restored = set(files())
    runtime = {label for label, _ in RUNTIME_BINDINGS}
    rows = []
    for t in load(DATA / 'link-dependencies-m3-v6.json')['traps']:
        if t['name'] in runtime or (t['name'].startswith('FUN_') and t['address'] in restored):
            continue
        rows.append(dict(label=t['name'], address=t['address'], library=t['library'], trap=t['trap']))
    return rows


def strip_comments(text, *, keep_literals=False):
    """Blank C comments and, unless requested, literals while retaining positions."""
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r'[^\n]', ' ', text[i:j]))
            i = j
        elif text.startswith('//', i):
            j = text.find('\n', i)
            j = n if j < 0 else j
            out.append(' ' * (j - i))
            i = j
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            literal = text[i:j + 1]
            if keep_literals:
                out.append(literal)
            else:
                out.append(c + re.sub(r'[^\n]', ' ', text[i + 1:j]) + (c if j < n else ''))
            i = j + 1
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def function_body(text, start_label=None):
    """(header, (start, end)) of the file's function definition: the first ')' line followed by '{'
    outside comments (the definitions of the named tree start at column 0 after their externs)."""
    clean = strip_comments(text)
    m = re.search(r'\)[ \t]*\n\{', clean)
    if not m:
        return None, None
    i = clean.index('{', m.start())
    depth = 0
    for j in range(i, len(clean)):
        if clean[j] == '{':
            depth += 1
        elif clean[j] == '}':
            depth -= 1
            if depth == 0:
                line_start = clean.rfind('\n', 0, clean.rfind('\n', 0, m.start()) + 1) + 1
                return text[line_start:m.end() - 1].strip(), (i, j + 1)
    return None, (i, len(text))


def write(name, data):
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / name).write_text(json.dumps(data, indent=1, ensure_ascii=False) + '\n')
