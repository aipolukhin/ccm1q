"""Paths for the active host compiler and its C inverses."""

import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
PROJECT = ROOT / 'src/ccm1q'
MANIFEST = PROJECT / 'recovery/sources.json'


def layout():
    return json.loads(MANIFEST.read_text())


def forward_sources(index):
    return {entry['address']: PROJECT / entry['file'] for entry in index['rows']}


def inverse_sources(index):
    paths = [PROJECT / path for path in index['shared_inverses']]
    paths.extend(PROJECT / entry['inverse'] for entry in index['rows'] if entry.get('inverse'))
    return sorted(paths, key=lambda path: path.name)


def validate(index):
    """Check every managed source and every declared forward/inverse pair."""
    problems = []
    forwards = forward_sources(index)
    inverses = inverse_sources(index)
    sources = list(forwards.values()) + inverses
    if len(forwards) != len(index['rows']):
        problems.append('duplicate forward address')
    if len({path.name for path in sources}) != len(sources):
        problems.append('duplicate source filename')
    analysis = PROJECT / index['ida_inventory']
    ida = json.loads(analysis.read_text())['entries']
    other = {row['address']: {k: v for k, v in row.items() if k != 'address'} for row in index['other_entries']}
    if forwards.keys() & other.keys() or len(other) != len(index['other_entries']) or forwards.keys() | other.keys() != ida.keys():
        problems.append('source and runtime addresses must partition the IDA inventory')
    if any(ida.get(address) != evidence for address, evidence in other.items()):
        problems.append('runtime or helper evidence disagrees with IDA')
    for row in index['rows']:
        address = row['address']
        path = forwards[address]
        if path.name != f"{address}_{row['name']}.c" or path.parent != PROJECT / row['subsystem']:
            problems.append(f'forward filename or subsystem disagrees with {address}: {path}')
        if row['ida'] != ida.get(address, {}).get('ida') or ida[address]['kind'] != 'source':
            problems.append(f'forward evidence disagrees with IDA at {address}')
        if row.get('inverse') and PROJECT / row['inverse'] != path.with_suffix('.inv.c'):
            problems.append(f'inverse must be next to {path}')
        for test in row.get('tests', []):
            candidate = PROJECT / test
            if not candidate.is_relative_to(PROJECT / index['inverse_tests']) or not candidate.is_file():
                problems.append(f'invalid test for {address}: {test}')
    expected = set(sources)
    actual = set()
    for directory in index['source_directories']:
        actual.update(path for path in (PROJECT / directory).rglob('*.c')
                      if not path.is_relative_to(PROJECT / index['inverse_tests']))
    problems.extend(f'missing source: {p.relative_to(ROOT)}' for p in sorted(expected - actual))
    problems.extend(f'unregistered source: {p.relative_to(ROOT)}' for p in sorted(actual - expected))
    return problems
