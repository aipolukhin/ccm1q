"""Shared compiler fixture setup and driver checks."""

import hashlib
import json
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

TOOLS = Path(__file__).resolve().parent
FIXTURES = TOOLS.parent / 'tests/fixtures/compiler'
OPTIONS = (FIXTURES / 'standard.bin').read_bytes()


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


def dialect_cases():
    for fixture in sorted((FIXTURES / 'dialects').glob('*.i')):
        dialect = int(fixture.name.startswith('cxx'))
        source = fixture.read_bytes()
        for int_size in ((4,) if dialect else (2, 4)):
            yield f'{fixture.stem}-{int_size * 8}', options_for(dialect, int_size), source


def dialect_results(compiler, work):
    env = dict(compiler_env(), CCM1Q_TRACE_PATH=os.devnull)
    return {case: {'input_sha256': sha(source), **compile_case(compiler, work / case, options, source, env)}
            for case, options, source in dialect_cases()}


def stage_dialect_corpus(root):
    root.mkdir(parents=True)
    cases = []
    for name, options, source in dialect_cases():
        cases.append({'case': name})
        fixture = root / 'inputs' / name
        fixture.mkdir(parents=True)
        (fixture / 'input.i').write_bytes(source)
        (fixture / 'options.bin').write_bytes(options)
    (root / 'cases.json').write_text(json.dumps({'cases': cases}, indent=2) + '\n')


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
        'empty-a': options[:-1] + b'a\0\0',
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
            (options[:-1] + b'M1\0\0', env), (options[:-1] + b'aheader\0\0', env),
        ):
            (work / 'options.bin').write_bytes(option_data)
            call = subprocess.run([compiler, 'options.bin', 'input.i'], cwd=work, env=trace_env,
                                  capture_output=True, timeout=30)
            if call.returncode or trace.read_bytes() != sentinel:
                raise SystemExit('Compilation failed or overwrote the default trace file')
        if b'\theader' not in (work / 'compiler.s').read_bytes().splitlines():
            raise SystemExit('The nonempty header record was not emitted')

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
            if name in ('empty-L', 'empty-M', 'empty-r', 'empty-a'):
                # The PE passes a null option value to its callee and exits 5
                # under Wine. Wine's page-fault line has an unstable thread ID.
                if call.returncode != 5 or call.stdout or call.stderr:
                    raise SystemExit(f'Invalid options case {name}: {call.returncode} {call.stderr!r}')
            else:
                message = (b'invalid region' if name == 'missing-region' else
                           b'not enough space' if name == 'missing-output' else b'bad options file')
                if call.returncode != 1 or message not in (call.stdout + call.stderr).lower():
                    raise SystemExit(f'Invalid options case {name}: {call.returncode} {call.stderr!r}')
            assembly = case / 'compiler.s'
            if name == 'empty-a':
                if not assembly.is_file() or assembly.read_bytes():
                    raise SystemExit('Empty -a did not leave an empty assembly file')
            elif assembly.exists():
                raise SystemExit(f'Invalid options case {name} emitted assembly')

def source_listing_crash_regressions(compiler):
    """Check exit status and file effects for two relative listings."""
    root = FIXTURES / 'source-listings'
    with TemporaryDirectory(prefix='ccm1q-source-listing-') as name:
        for case_name in ('missing-outer-source-relative', 'successive-includes-relative'):
            case = Path(name) / case_name
            case.mkdir()
            for source in (root / case_name).iterdir():
                (case / source.name).write_bytes(source.read_bytes())
            call = subprocess.run([compiler, 'options.bin', 'input.i'], cwd=case,
                                  env=compiler_env(), capture_output=True, timeout=30)
            assembly = case / 'compiler.s'
            if call.returncode != 5 or call.stdout or not assembly.is_file() or assembly.read_bytes():
                raise SystemExit(f'Source listing case {case_name} changed exit or file effects')
            if case_name == 'missing-outer-source-relative':
                if b"unable to read 'missing-outer.c'" not in call.stderr:
                    raise SystemExit('Missing outer source warning was not emitted')
            elif call.stderr:
                raise SystemExit('Successive includes emitted an unexpected warning')


def staged_options(options, work, legacy_listing, preserve_output_mode):
    """Keep both compiler outputs in the case directory."""
    fields = options[128:].split(b'\0', 2)
    # read_options_file rejects these before it can open assembly or listing output.
    if len(options) < 128 + 4 or len(fields) != 3:
        return options
    assembly, listing, rest = fields
    if not preserve_output_mode or assembly not in (b'', b'-'):
        assembly = win_path(work / 'compiler.s').encode()
    if listing:
        if not legacy_listing:
            listing = b'compiler.lst'
        elif (any(delimiter in listing for delimiter in (b'/', b'\\', b':'))
              or listing.lower() in (b'.', b'..', b'compiler.s', b'input.i', b'options.bin')):
            raise ValueError('legacy listing path cannot be replayed safely; record a new manifest')
    return options[:128] + assembly + b'\0' + listing + b'\0' + rest
