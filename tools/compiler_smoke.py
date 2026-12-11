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


def options_for(dialect, int_size, *, output=b'compiler.s', listing=None):
    header = bytearray(OPTIONS[:128])
    header[0x50] = dialect
    header[0x44] = int_size
    _, default_listing, rest = OPTIONS[128:].split(b'\0', 2)
    if listing is None:
        listing = default_listing
    return bytes(header) + output + b'\0' + listing + b'\0' + rest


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
    env = compiler_env()
    invalid = {
        'missing-output': options[:128],
        'unterminated-output': options[:128] + b'compiler.s',
        'missing-record-end': options[:-1],
        'missing-options-end': options[:-2],
        **{f'empty-{letter}': options[:-1] + letter.encode() + b'\0\0' for letter in 'LMr'},
        'missing-region': options[:-1] + b'L=example\0\0',
    }
    with TemporaryDirectory(prefix='ccm1q-driver-') as name:
        work = Path(name)
        (work / 'input.i').write_bytes(source)
        trace = work / 'ccm1q-trace.jsonl'
        sentinel = b'existing trace file\n'
        trace.write_bytes(sentinel)
        for option_data, trace_env in (
            (options, env), (options, dict(env, CCM1Q_TRACE_PATH='')),
            (options[:-1] + b'M1\0\0', env), (options[:-1] + b'a\0\0', env),
        ):
            (work / 'options.bin').write_bytes(option_data)
            call = subprocess.run([compiler, 'options.bin', 'input.i'], cwd=work, env=trace_env,
                                  capture_output=True, timeout=30)
            if call.returncode or trace.read_bytes() != sentinel:
                raise SystemExit('Compilation failed or overwrote the default trace file')
        if b'\t' not in (work / 'compiler.s').read_bytes().splitlines():
            raise SystemExit('The empty header record did not emit a blank assembly line')

        for suffix in ('s', 'S', 'asm'):
            output = f'output.{suffix}'
            # A listing named *.s still belongs to the separate listing stream.
            listing = b'listing.s' if suffix == 'asm' else b''
            traced_options = options_for(0, 4, output=output.encode(), listing=listing)
            (work / 'options.bin').write_bytes(traced_options[:-1] + b'a' + header_line + b'\0\0')
            trace_path = f'trace-{suffix}.jsonl'
            subprocess.run([compiler, 'options.bin', 'input.i'], cwd=work,
                           env=dict(env, CCM1Q_TRACE_PATH=trace_path), capture_output=True,
                           timeout=30, check=True)
            with (work / trace_path).open(encoding='utf-8') as trace_file:
                lines = [event['text'].encode('latin-1') for event in map(json.loads, trace_file)
                         if event['event'] == 'asm_line']
            if not any(header_line in line for line in lines):
                raise SystemExit(f'The trace for {output} did not preserve the assembly header bytes')
        if trace.read_bytes() != sentinel:
            raise SystemExit('Tracing overwrote the default trace file')

        for name, option_data in invalid.items():
            case = work / name
            case.mkdir()
            (case / 'input.i').write_bytes(source)
            (case / 'options.bin').write_bytes(option_data)
            call = subprocess.run([compiler, 'options.bin', 'input.i'], cwd=case, env=env,
                                  capture_output=True, timeout=30)
            message = b'invalid region' if name == 'missing-region' else b'bad options file'
            if call.returncode != 1 or message not in (call.stdout + call.stderr).lower():
                raise SystemExit(f'Invalid options case {name}: {call.returncode} {call.stderr!r}')
            if (case / 'compiler.s').exists():
                raise SystemExit(f'Invalid options case {name} emitted assembly')

        include = work / 'header.c'
        parent = work / 'main.c'
        include.write_bytes(b'int drive_probe(int input) { return input + 7; }\n')
        parent.write_bytes(b'/* parent source for the listing */\n')
        probe = (AUDIT / 'probes/srcfile_drive_relative.i').read_bytes()
        include_path, parent_path, missing_path = (
            win_path(path).replace('\\', '\\\\').encode()
            for path in (include, parent, work / 'missing-outer.c')
        )
        entered = probe.replace(b'Z:drive_relative.c', include_path)
        paired = entered.replace(b'Z:translation_unit.c', parent_path)
        nested = (b'#pragma srcfile 1 1 "' + missing_path + b'"\n'
                  + entered.replace(b'Z:translation_unit.c', missing_path)
                  + b'#pragma srcfile 0 3 "' + parent_path + b'"\n')
        repeated = paired + paired.replace(b'drive_probe', b'second_probe')
        cases = (
            ('readable-sources', paired, b'compiler.s', (b'_drive_probe',)),
            ('missing-outer-source', nested, b'compiler.s', (b'_drive_probe',)),
            ('successive-includes', repeated, b'compiler.s', (b'_drive_probe', b'_second_probe')),
            ('derived-output', paired, b'', (b'_drive_probe',)),
        )
        for case, source, output, exports in cases:
            path = work / case
            path.mkdir()
            (path / 'input.i').write_bytes(source)
            (path / 'options.bin').write_bytes(options_for(0, 4, output=output))
            assembly = path / (output.decode() or 'input.s')
            call = subprocess.run([compiler, 'options.bin', 'input.i'], cwd=path, env=env,
                                  capture_output=True, timeout=30)
            lines = assembly.read_bytes().splitlines() if assembly.is_file() else []
            header = b'\t.OPTION\ttarget=CPU32,'
            if (call.returncode or not lines or not lines[0].startswith(header)
                or sum(line.startswith(header) for line in lines) != 1
                or b'\tSECTION\tcode' not in lines
                or any(lines.count(b'\tXDEF\t' + name) != 1 or lines.count(name) != 1 for name in exports)):
                raise SystemExit(f'Paired srcfile directives failed ({case}): {call.returncode} {call.stderr!r}')


def corpus_regressions(compiler):
    with TemporaryDirectory(prefix='ccm1q-replay-') as name:
        root = Path(name)
        syntax_error = (AUDIT / 'errors/x01_syntax_errors.i').read_bytes()
        directives = {
            'line-windows': rb'#line 12 "C:\\source\\input.c"',
            'line-whitespace': rb'  # line 12 "C:\\source\\input.c"',
            'line-posix': b'#line 12 "/source/input.c"',
            'line-relative': b'#line 12 "source/input.c"',
            'line-comment-gap': b'#line/**/12 "source/input.c"',
            'line-quoted-comment': b'#line 12 /* "ignored" */ "source/input.c"',
            'line-commented-directive': b'/*\n#line 500 "ignored.c"\n*/\n#line 12 "source/input.c"',
            'line-spliced-keyword': b'#li\\\nne 12 "source/input.c"',
            'line-spliced-filename': b'#line 12 "source/in\\\r\nput.c"',
        }
        source = b'int increment(int value) { return value + 1; }\n'
        srcfile = (AUDIT / 'probes/srcfile_drive_relative.i').read_bytes()
        external_source = root / 'external.c'
        external_source.write_bytes(b'/* external source listing */\n')
        spliced_srcfile = srcfile.replace(b'#pragma srcfile 1', b'#pragma srcfi\\\nle 1', 1).replace(
            b'Z:drive_relative.c', win_path(external_source).replace('\\', '\\\\').encode()
        )
        output_modes = {'stdout': b'-', 'derived': b''}
        sources = {
            'valid': source,
            'syntax': syntax_error,
            'header-only': b'int value;\n',
            'srcfile': srcfile,
            'srcfile-spliced': spliced_srcfile,
            **dict.fromkeys(output_modes, source),
            **{case: directive + b'\n' + syntax_error for case, directive in directives.items()},
        }
        cases = root / 'cases.json'
        all_cases = json.dumps({'cases': [{'case': case} for case in sources]})
        cases.write_text(all_cases)
        external_listing = root / 'external.lst'
        external_listing.write_bytes(b'preserve this listing\n')
        for case, source in sources.items():
            fixture = root / 'inputs' / case
            fixture.mkdir(parents=True)
            (fixture / 'input.i').write_bytes(source)
            listing = win_path(external_listing).encode() if case == 'valid' else b''
            options = options_for(0, 4, output=output_modes.get(case, b'compiler.s'), listing=listing)
            (fixture / 'options.bin').write_bytes(options[:128] if case == 'header-only' else options)

        command = [sys.executable, AUDIT.parent / 'compiler_corpus.py', compiler, root]
        digest_file = root / 'portable.json'
        subprocess.run([*command, '--record', digest_file, '--remap-source-paths'], check=True)
        recorded = json.loads(digest_file.read_text())['runs']
        if recorded['valid']['exit'] or recorded['syntax']['exit'] != 1:
            raise SystemExit('Corpus fixtures did not exercise assembly and diagnostics')
        if recorded['valid']['files'].keys() != {'compiler.s', 'compiler.lst'}:
            raise SystemExit('The recorded result must include assembly and listing digests')
        if recorded['header-only']['exit'] != 1 or recorded['header-only']['files']:
            raise SystemExit('The header-only options case must record a diagnostic without output files')
        if recorded['srcfile']['exit'] or recorded['srcfile']['files'].get('compiler.s') in (None, sha(b'')):
            raise SystemExit('A remapped srcfile include must compile and emit assembly')
        if recorded['stdout']['exit'] or recorded['stdout']['stdout'] == sha(b'') or recorded['stdout']['files']:
            raise SystemExit('An assembly output of "-" must be captured on stdout')
        if recorded['derived']['exit'] or recorded['derived']['stdout'] != sha(b'') or (
            recorded['derived']['files'].keys() != {'input.s'}
        ):
            raise SystemExit('An empty assembly output name must produce input.s')
        if recorded['line-windows']['exit'] != 1 or any(
            recorded[case] != recorded['line-windows'] for case in directives
        ):
            raise SystemExit('Equivalent source directives produced different diagnostics after remapping')
        moved_source = external_source.rename(root / 'moved.c')
        subprocess.run([*command, '--expected', digest_file], check=True)
        moved_source.rename(external_source)
        if external_listing.read_bytes() != b'preserve this listing\n':
            raise SystemExit('Corpus replay or recording overwrote the external listing')

        cases.write_text(json.dumps({'cases': [{'case': case} for case in sources if case != 'syntax']}))
        omitted = subprocess.run([*command, '--expected', digest_file], capture_output=True)
        if omitted.returncode != 2 or b'corpus lacks reference cases: syntax' not in omitted.stderr:
            raise SystemExit('Corpus replay accepted an omitted case')
        # A raw archived manifest predates preservation of the special output modes.
        cases.write_text(json.dumps({'cases': [{'case': case} for case in sources if case not in output_modes]}))

        (root / 'inputs/valid/options.bin').write_bytes(options_for(0, 4, listing=b'compiler.lst'))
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
