"""Check the generated binary options and compile inputs with them."""

import argparse
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from support import FIXTURES, compiler_env

ROOT = FIXTURES.parents[1]
HEADER_SIZE = 128
DEFAULT_OPTIONS = (FIXTURES / 'cpu32-options.bin').read_bytes()


def run(work, *arguments, check=True):
    return subprocess.run(arguments, cwd=work, env=compiler_env(),
                          stdin=subprocess.DEVNULL, capture_output=True,
                          timeout=30, check=check)


def require(condition, message):
    if not condition:
        raise SystemExit(message)


def check_reference(work, generator):
    reference = run(work, generator, '--reference').stdout
    require(reference == (ROOT / 'docs/options-reference.md').read_bytes(),
            'Regenerate the options field reference with ccm1q-options --reference')
    header = (ROOT / 'src/include/host/options_file.h').read_text()
    fields = dict(re.findall(r'^CHECK_OPTIONS_FIELD_OFFSET\((\w+), (0x[0-9a-f]+)\);$',
                             header, flags=re.MULTILINE))
    del fields['signature']
    listed = dict(re.findall(rb'^\| `(\w+)` \| `(0x[0-9a-f]+)`', reference,
                              flags=re.MULTILINE))
    require(fields == {name.decode(): offset.decode() for name, offset in listed.items()},
            'The generator does not cover every selectable field at its file offset')


def check_profiles(work, generator, compiler):
    run(work, generator)
    require((work / 'options.bin').read_bytes() == DEFAULT_OPTIONS,
            'The default options differ from the CPU32 profile')
    require(run(work, generator, '-o', '-').stdout == DEFAULT_OPTIONS,
            'Writing the default profile to standard output changed its bytes')

    generated = work / 'custom options.bin'
    run(work, generator, '--output', generated, '--target', '32',
        '--assembly', 'custom.s', '--listing', 'custom.lst',
        '--set', 'int_width=2', '--set', 'symbol_length=42',
        '--set', 'suppressed_info_classes=0x80000000',
        '--set', 'allocation_padding_percent=-1',
        '--set', 'suppress_warnings=on', '--no-home-frames',
        '--memory', '1', '--section', 'code=chosen_code', '--reserve', 'D4',
        '--header-line', '; generated options test')
    expected = bytearray(DEFAULT_OPTIONS[:HEADER_SIZE])
    expected[0:4] = b'\0\0\0\x80'
    expected[8:10] = b'\x2a\0'
    expected[0x14] = 1
    expected[0x44] = 2
    expected[0x71] = 0xff
    expected.extend(b'custom.s\0custom.lst\x0032\0M1\0Lcode=chosen_code\0'
                    b'rD4\0a; generated options test\0\0')
    require(generated.read_bytes() == expected, 'Incorrect bytes in the custom options file')

    (work / 'input.i').write_text('int increment(int value) { return value + 1; }\n')
    run(work, compiler, generated.name, 'input.i')
    assembly = (work / 'custom.s').read_bytes()
    require(all(text in assembly for text in
                (b'int=2', b'symlength=43', b'chosen_code', b'; generated options test')),
            'The compiler did not apply the generated CPU32 settings')
    require((work / 'custom.lst').is_file(), 'The generated profile did not request a listing')

    run(work, generator, '-o', 'cpp.bin', '--assembly', 'cpp.s', '--set', 'dialect=c++')
    (work / 'cpp.i').write_bytes(
        (FIXTURES / 'dialects/cxx02_overload_defaults_and_reference.i').read_bytes())
    run(work, compiler, 'cpp.bin', 'cpp.i')
    require((work / 'cpp.s').stat().st_size > 0, 'The generated C++ profile produced no assembly')


def check_errors(work, generator):
    output = work / 'options.bin'
    original = output.read_bytes()
    for arguments in (
        ('--set', 'unknown=1'), ('--set', 'int_width=256'), ('--set', 'dialect=rust'),
        ('--set', 'member_pointer_model=0'), ('--set', 'allocation_padding_percent=-129'),
        ('--section', 'code'), ('--memory', ''), ('--header-line', ''),
        ('--header-line', 'test') * 11, ('--reserve', 'D4') * 17, ('--target',),
    ):
        result = run(work, generator, '-o', output.name, *arguments, check=False)
        require(result.returncode == 1 and result.stderr and not result.stdout,
                f'Invalid generator arguments were not rejected: {arguments}')
        require(output.read_bytes() == original,
                f'An invalid invocation replaced {output.name}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('generator', type=Path)
    parser.add_argument('compiler', type=Path)
    args = parser.parse_args()
    generator = args.generator.resolve(strict=True)
    compiler = args.compiler.resolve(strict=True)
    with TemporaryDirectory(prefix='ccm1q-options-tests-') as name:
        work = Path(name)
        check_reference(work, generator)
        check_profiles(work, generator, compiler)
        check_errors(work, generator)
    print('Options generator and reference checks passed')


if __name__ == '__main__':
    main()
