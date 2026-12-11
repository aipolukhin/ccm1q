"""Replay a reference corpus or compare two Linux ccm1q builds on it."""

import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
from tempfile import TemporaryDirectory

from compiler_smoke import compiler_env, sha, win_path


# The preprocessed input can refer to source files used for listing and debug output.
SOURCE_PATH = re.compile(rb'(?m)^(#(?:line\b|pragma srcfile\b)[^"\n]*")[A-Za-z]:[^"\n]*(")')


def run_case(compiler, case_directory, work, remap):
    work.mkdir()
    try:
        input_file = work / 'input.i'
        option_file = work / 'options.bin'
        source = (case_directory / 'input.i').read_bytes()
        if remap:
            quoted = win_path(input_file).replace('\\', '\\\\').encode()
            source = SOURCE_PATH.sub(lambda match: match[1] + quoted + match[2], source)
        input_file.write_bytes(source)

        options = (case_directory / 'options.bin').read_bytes()
        _, rest = options[128:].split(b'\0', 1)
        option_file.write_bytes(options[:128] + win_path(work / 'compiler.s').encode() + b'\0' + rest)
        env = dict(compiler_env(), CCM1Q_TRACE_PATH=os.devnull)
        run = subprocess.run([compiler, win_path(option_file), win_path(input_file)], cwd=work, env=env,
                             capture_output=True, timeout=300)
        files = {path.name: sha(path.read_bytes()) for path in work.iterdir()
                 if path.is_file() and path not in (input_file, option_file)}
        return {'exit': run.returncode, 'stdout': sha(run.stdout), 'stderr': sha(run.stderr), 'files': files}
    finally:
        shutil.rmtree(work)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('compiler', type=Path)
    parser.add_argument('corpus', type=Path, help='directory containing cases.json and inputs/')
    parser.add_argument('--reference', type=Path, help='compare to this binary instead of original.json')
    parser.add_argument('--remap-source-paths', action='store_true',
                        help='map source directives to the staged input in both runs')
    parser.add_argument('--report', type=Path)
    args = parser.parse_args()
    if args.remap_source_paths and args.reference is None:
        parser.error('remapping paths requires --reference')
    compiler = args.compiler.resolve(strict=True)
    reference = args.reference.resolve(strict=True) if args.reference else None
    cases = [row['case'] for row in json.loads((args.corpus / 'cases.json').read_text())['cases']]
    if not cases or len(set(cases)) != len(cases) or any(
        not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9._-]*', case) for case in cases
    ):
        parser.error('invalid or duplicate case name')
    recorded = {} if reference else json.loads((args.corpus / 'original.json').read_text())['runs']
    results = {}
    with TemporaryDirectory(prefix='ccm1q-corpus-') as name:
        work = Path(name) / 'case'
        for case in cases:
            fixture = args.corpus / 'inputs' / case
            candidate = run_case(compiler, fixture, work, args.remap_source_paths)
            baseline = run_case(reference, fixture, work, args.remap_source_paths) if reference else recorded[case]
            differences = [key for key, value in candidate.items() if value != baseline[key]]
            results[case] = {'differences': differences, 'compiler': candidate}
            if differences:
                print(f'{case} differs in {", ".join(differences)}')
    matched = sum(not result['differences'] for result in results.values())
    if args.report:
        args.report.write_text(json.dumps({'cases': len(cases), 'identical': matched, 'results': results},
                                          indent=2) + '\n')
    print(f'{matched}/{len(cases)} corpus cases identical')
    return int(matched != len(cases))


if __name__ == '__main__':
    raise SystemExit(main())
