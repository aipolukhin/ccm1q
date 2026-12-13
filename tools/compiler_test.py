"""Run the compiler fixtures and driver checks."""

import argparse
import json
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory

from compiler_test_support import (
    FIXTURES, compiler_env, driver_regressions, normalized, sha,
    source_listing_crash_regressions, stage_dialect_corpus, staged_options, win_path,
)


def run_case(compiler, case, source, work, expected_input):
    work.mkdir()
    for name in ['input.i', *case.get('files', ())]:
        shutil.copyfile(source / name, work / name)
    options = staged_options((source / 'options.bin').read_bytes(), work,
                             legacy_listing=False, preserve_output_mode=True)
    (work / 'options.bin').write_bytes(options)
    before = {path.name: sha(path.read_bytes()) for path in work.iterdir()}
    arguments = case.get('arguments', ['input.i'])
    if expected_input:
        comparison = {name: sha(normalized((work / name).read_bytes(), work)) for name in before}
        if (comparison != expected_input['comparison_files']
                or arguments != expected_input['arguments']):
            raise ValueError(f"{case['case']}: fixture inputs differ from the expected inputs")
    argv = [win_path(work / name) for name in ['options.bin', *arguments]]
    result = subprocess.run([compiler, *argv], cwd=work, env=compiler_env(),
                            stdin=subprocess.DEVNULL, capture_output=True, timeout=30)
    files = {}
    for path in work.iterdir():
        if path.is_file():
            data = path.read_bytes()
            if sha(data) != before.get(path.name):
                files[path.name] = sha(normalized(data, work))
    actual = {
        'exit': result.returncode,
        'stdout': sha(normalized(result.stdout, work)),
        'stderr': sha(normalized(result.stderr, work)),
        'files': files,
    }
    if removed := sorted(name for name in before if not (work / name).is_file()):
        actual['removed'] = removed
    return actual


def check_suite(compiler, corpus, manifest, work):
    cases = json.loads((corpus / 'cases.json').read_text())['cases']
    expected = json.loads(manifest.read_text())
    if expected.get('normalization') != 'case-directory-v5' or expected.get('remap_source_paths'):
        raise ValueError(f'Unsupported fixture configuration for {manifest}')
    runs = expected['runs']
    inputs = expected['staged_inputs']
    if len(cases) != len(runs) or {row['case'] for row in cases} != runs.keys():
        raise ValueError(f'Fixture names and expected results differ for {manifest}')
    work.mkdir()
    failures = []
    for case in cases:
        name = case['case']
        actual = run_case(compiler, case, corpus / 'inputs' / name, work / name, inputs.get(name))
        if actual != runs[name]:
            fields = actual.keys() | runs[name].keys()
            failures.append(f'{name}: ' + ', '.join(
                field for field in sorted(fields) if actual.get(field) != runs[name].get(field)))
    if failures:
        raise SystemExit('\n'.join(failures))
    print(f'{manifest.parent.name}: {len(cases)} fixtures passed')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('compiler', type=Path)
    compiler = parser.parse_args().compiler.resolve(strict=True)
    with TemporaryDirectory(prefix='ccm1q-tests-') as name:
        work = Path(name)
        dialects = work / 'dialects'
        stage_dialect_corpus(dialects)
        check_suite(compiler, dialects, FIXTURES / 'dialects/expected.json', work / 'dialect-runs')
        for suite in ('driver', 'options'):
            corpus = FIXTURES / suite
            check_suite(compiler, corpus, corpus / 'expected.json', work / suite)
    driver_regressions(compiler)
    source_listing_crash_regressions(compiler)
    print('Driver and source listing checks passed')


if __name__ == '__main__':
    main()
