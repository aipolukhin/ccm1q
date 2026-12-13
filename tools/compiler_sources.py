"""Translation units and include profiles used by the Linux build."""

import json
from functools import cache
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
PROJECT = ROOT / 'src/ccm1q'
MANIFEST = PROJECT / 'build/units.json'


def layout():
    return json.loads(MANIFEST.read_text())


def units(index):
    return {row['link_key']: row for row in index['units']}


@cache
def source_bindings():
    return json.loads((MANIFEST.parent / 'source-bindings.json').read_text())


def validate(index):
    records = index['units']
    sources = {PROJECT / row['file'] for row in records}
    problems = []
    if len(units(index)) != len(records):
        problems.append('duplicate translation unit link key')
    if len(sources) != len(records):
        problems.append('duplicate translation unit path')
    for key in sorted(source_bindings().keys() - units(index).keys()):
        problems.append(f'symbol bindings for an unregistered translation unit: {key}')
    actual = {path for directory in index['source_directories']
              for path in (PROJECT / directory).rglob('*.c')
              if not path.name.endswith('.inv.c')}
    problems.extend(f'missing source: {p.relative_to(ROOT)}' for p in sorted(sources - actual))
    problems.extend(f'unregistered source: {p.relative_to(ROOT)}' for p in sorted(actual - sources))
    return problems


if __name__ == '__main__':
    index = layout()
    errors = validate(index)
    if errors:
        raise SystemExit('\n'.join(errors))
    print(f"Compiler source list verified: {len(index['units'])} translation units")
