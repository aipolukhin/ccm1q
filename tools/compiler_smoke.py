"""Check the compiler entry point against the published C and C++ fixtures."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory


AUDIT = Path(__file__).resolve().parent / 'audit'
GOLDEN = AUDIT / 'data/dialect-results.json'
OPTIONS = (AUDIT / 'data/options/standard.bin').read_bytes()


def sha(data):
    return hashlib.sha256(data).hexdigest()


def win_path(path):
    return 'Z:' + str(path.resolve()).replace('/', '\\')


def compiler_env():
    env = {key: value for key, value in os.environ.items() if not key.startswith('CCM1Q_')}
    return dict(env, LC_ALL='C', TZ='UTC')


def normalized(data, work):
    """Canonicalize only the temporary working-directory prefix in emitted paths."""
    windows = win_path(work)
    for path in (windows.replace('\\', '\\\\'), windows, str(work.resolve())):
        data = data.replace(path.encode(), b'CCM1Q_CASE_DIRECTORY')
    return data


def options_for(dialect, int_size):
    header = bytearray(OPTIONS[:128])
    header[0x50] = dialect
    header[0x44] = int_size
    _, rest = OPTIONS[128:].split(b'\0', 1)
    return bytes(header) + b'compiler.s\0' + rest


def compile_case(compiler, work, options, source, env):
    work.mkdir()
    (work / 'options.bin').write_bytes(options)
    (work / 'input.i').write_bytes(source)
    result = subprocess.run(
        [compiler, 'options.bin', 'input.i'], cwd=work, env=env, capture_output=True, timeout=30
    )
    files = {path.name: sha(normalized(path.read_bytes(), work)) for path in work.iterdir()
             if path.is_file() and path.name not in ('options.bin', 'input.i')}
    return {'exit': result.returncode, 'stdout': sha(normalized(result.stdout, work)),
            'stderr': sha(normalized(result.stderr, work)), 'files': files}


def dialect_results(compiler, work):
    env = dict(compiler_env(), CCM1Q_TRACE_PATH=os.devnull)
    rows = {}
    for fixture in sorted((AUDIT / 'dialects').glob('*.i')):
        dialect = int(fixture.name.startswith('cxx'))
        for int_size in ((4,) if dialect else (2, 4)):
            case = f'{fixture.stem}-{int_size * 8}'
            source = fixture.read_bytes()
            rows[case] = {
                'input_sha256': sha(source),
                **compile_case(compiler, work / case, options_for(dialect, int_size), source, env),
            }
    return rows


def driver_regressions(compiler):
    source = b'int increment(int value) { return value + 1; }\n'
    options = options_for(0, 4)
    header_line = b'; trace caf\xe9'
    traced_options = options[:-1] + b'a' + header_line + b'\0\0'
    env = compiler_env()
    truncated = (
        options[:128],
        options[:128] + b'compiler.s',
        options[:-1],
        options[:-2],
        options[:-1] + b'M\0\0',
    )
    with TemporaryDirectory(prefix='ccm1q-driver-') as name:
        work = Path(name)
        (work / 'input.i').write_bytes(source)
        trace = work / 'ccm1q-trace.jsonl'
        sentinel = b'existing trace file\n'
        trace.write_bytes(sentinel)
        for option_data, trace_env in [
            (options, env),
            (options, dict(env, CCM1Q_TRACE_PATH='')),
            (options[:-1] + b'M1\0\0', env),
            (traced_options, dict(env, CCM1Q_TRACE_PATH='requested.jsonl')),
        ]:
            (work / 'options.bin').write_bytes(option_data)
            call = subprocess.run([compiler, 'options.bin', 'input.i'], cwd=work, env=trace_env,
                                  capture_output=True, timeout=30)
            if call.returncode or trace.read_bytes() != sentinel:
                raise SystemExit('Compilation failed or overwrote the default trace file')
        with (work / 'requested.jsonl').open(encoding='utf-8') as trace_file:
            events = [json.loads(line) for line in trace_file]
        if not any(event['event'] == 'asm_line' and header_line in event['text'].encode('latin-1')
                   for event in events):
            raise SystemExit('The trace did not preserve the assembly header bytes')
        for index, option_data in enumerate(truncated):
            case = work / f'truncated-{index}'
            case.mkdir()
            (case / 'input.i').write_bytes(source)
            (case / 'options.bin').write_bytes(option_data)
            call = subprocess.run([compiler, 'options.bin', 'input.i'], cwd=case, env=env,
                                  capture_output=True, timeout=30)
            if call.returncode != 1 or b'bad options file' not in (call.stdout + call.stderr).lower():
                raise SystemExit(f'Truncated options case {index}: {call.returncode} {call.stderr!r}')
            if (case / 'compiler.s').exists():
                raise SystemExit(f'Truncated options case {index} emitted assembly')


def corpus_regressions(compiler):
    with TemporaryDirectory(prefix='ccm1q-replay-') as name:
        root = Path(name)
        sources = {
            'valid': b'int increment(int value) { return value + 1; }\n',
            'syntax': (AUDIT / 'errors/x01_syntax_errors.i').read_bytes(),
        }
        (root / 'cases.json').write_text(json.dumps({'cases': [{'case': case} for case in sources]}))
        for case, source in sources.items():
            fixture = root / 'inputs' / case
            fixture.mkdir(parents=True)
            (fixture / 'input.i').write_bytes(source)
            (fixture / 'options.bin').write_bytes(options_for(0, 4))

        command = [sys.executable, AUDIT.parent / 'compiler_corpus.py', compiler, root]
        digest_file = root / 'portable.json'
        subprocess.run([*command, '--record', digest_file], check=True)
        recorded = json.loads(digest_file.read_text())['runs']
        if recorded['valid']['exit'] or recorded['syntax']['exit'] != 1:
            raise SystemExit('Corpus fixtures did not exercise assembly and diagnostics')
        subprocess.run([*command, '--expected', digest_file], check=True)

        raw_root = root / 'raw-staging'
        raw_report = root / 'raw.json'
        subprocess.run([*command, '--reference', compiler, '--work-root', raw_root, '--report', raw_report], check=True)
        results = json.loads(raw_report.read_text())['results']
        (root / 'original.json').write_text(json.dumps({'runs': {
            case: result['compiler'] for case, result in results.items()
        }}))
        subprocess.run([*command, '--work-root', raw_root], check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('compiler', type=Path)
    parser.add_argument('--record', action='store_true', help='record a trusted reference compiler')
    args = parser.parse_args()
    compiler = args.compiler.resolve(strict=True)
    with TemporaryDirectory(prefix='ccm1q-smoke-') as name:
        actual = dialect_results(compiler, Path(name))
    if args.record:
        GOLDEN.write_text(json.dumps(actual, indent=2, sort_keys=True) + '\n')
        return
    expected = json.loads(GOLDEN.read_text())
    bad = [name for name in sorted(expected.keys() | actual.keys()) if expected.get(name) != actual.get(name)]
    if bad:
        raise SystemExit('Dialect result differs: ' + ', '.join(bad))
    driver_regressions(compiler)
    corpus_regressions(compiler)
    print(f'{len(actual)} dialect results reproduced and driver and corpus regressions passed')


if __name__ == '__main__':
    main()
