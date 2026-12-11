"""Exercise C and C++ at the native compiler entry point."""

import json
import os
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory


AUDIT = Path(__file__).resolve().parent / 'audit'
CASES = (
    ('c01_prototype_and_old_style', 0, 0, None),
    ('cxx01_lifetime_and_copy', 1, 0, None),
    ('cxx02_overload_defaults_and_reference', 1, 0, None),
    ('cxx09_class_template', 1, 1, b'template declarations not processed yet'),
    ('cxx20_member_pointer_widths', 1, 0, None),
)


def win_path(path):
    return 'Z:' + str(path.resolve()).replace('/', '\\')


def main():
    compiler = Path(sys.argv[1]).resolve(strict=True)
    raw = (AUDIT/'data/options/standard.bin').read_bytes()
    _, suffix = raw[128:].split(b'\0', 1)
    results = []
    with TemporaryDirectory(prefix='ccm1q-smoke-') as tmp:
        work = Path(tmp)
        for name, dialect, expected, diagnostic in CASES:
            source = work / (name + '.i')
            source.write_bytes((AUDIT/'dialects'/source.name).read_bytes())
            assembly = work / (name + '.s')
            options = bytearray(raw[:128])
            options[0x50] = dialect  # Dialect option read by 00418bbb.
            option_file = work/'options.bin'
            option_file.write_bytes(options + win_path(assembly).encode() + b'\0' + suffix)
            env = dict(os.environ, LC_ALL='C', TZ='UTC', CCM1Q_TRACE_PATH=os.devnull)
            result = subprocess.run([compiler, win_path(option_file), win_path(source)],
                                    cwd=work, env=env, capture_output=True, timeout=30)
            size = assembly.stat().st_size if assembly.is_file() else 0
            output = result.stdout + result.stderr
            diagnostic_matches = diagnostic is None or diagnostic in output
            if result.returncode != expected or bool(size) != (expected == 0) or not diagnostic_matches:
                sys.stderr.buffer.write(output)
                raise SystemExit(f'{name} exited with {result.returncode} and emitted {size} bytes')
            results.append({'case':name, 'exit':result.returncode, 'assembly_emitted':bool(size)})
    print(json.dumps(results, indent=2))


if __name__ == '__main__':
    main()
