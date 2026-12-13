"""Select and verify the host-compiler dependencies recorded in the source tree."""

import hashlib
import json
import os
import shutil
import subprocess
from functools import cache
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
PROJECT = ROOT / 'src/ccm1q'
CONFIG = PROJECT / 'build'
LOCAL_KIT = ROOT / '.tools/ccm1q-host-v3'
KIT = Path(os.environ['CCM1Q_HOST_KIT']).resolve() if os.environ.get('CCM1Q_HOST_KIT') else None
if KIT is None and LOCAL_KIT.is_dir():
    KIT = LOCAL_KIT.resolve()
LIBC_FILES = ('ld-linux.so.2', 'crt1.o', 'crti.o', 'crtn.o', 'libc.so.6', 'libm.so.6')
GCC_FILES = ('crtbegin.o', 'crtend.o', 'libgcc.a')


@cache
def lock():
    return json.loads((CONFIG / 'toolchain.lock.json').read_text())


def binary(name):
    if KIT is not None:
        return KIT / 'bin' / name
    return 'clang-14' if name == 'clang' else name


@cache
def kit_entries():
    listing = (CONFIG / 'host-kit.sha256').read_bytes()
    spec = lock()
    if hashlib.sha256(listing).hexdigest() != spec['sha256sums_sha256']:
        raise SystemExit('The tracked host-kit.sha256 differs from the toolchain lock')
    expected = {}
    for line in listing.decode().splitlines():
        digest, relative = line.split('  ', 1)
        expected[relative] = digest
    if len(expected) != spec['files']:
        raise SystemExit('The number of files in host-kit.sha256 differs from the toolchain lock')
    return expected


@cache
def verify_kit(kit):
    if not kit.is_dir():
        raise SystemExit(f'Set CCM1Q_HOST_KIT to the pinned kit directory. Missing {kit}')
    expected = kit_entries()
    actual = {f.relative_to(kit).as_posix() for f in kit.rglob('*') if f.is_file()}
    actual.discard('SHA256SUMS')
    if actual != expected.keys():
        raise SystemExit(f'Files in {kit} differ from the pin: {sorted(actual ^ expected.keys())}')
    for relative, digest in expected.items():
        with (kit / relative).open('rb') as f:
            if hashlib.file_digest(f, 'sha256').hexdigest() != digest:
                raise SystemExit(f'Unexpected contents of {kit / relative}')


@cache
def runtime_files():
    if KIT is not None:
        return {name: KIT / directory / name
                for directory, names in (('lib32', LIBC_FILES), ('gcc32', GCC_FILES))
                for name in names}
    files = {}
    for name in LIBC_FILES + GCC_FILES:
        path = Path(subprocess.check_output(
            ['gcc', '-m32', f'-print-file-name={name}'], text=True, env=compile_environment()
        ).strip())
        if not path.is_absolute() or not path.is_file():
            raise SystemExit(f'Missing i386 development file {name}. Install gcc-multilib.')
        files[name] = path.resolve()
    return files


def verify_host():
    if KIT is not None:
        verify_kit(KIT)
        return
    for name in ('clang-14', 'gcc', 'ld', 'nm', 'objcopy'):
        if shutil.which(name) is None:
            raise SystemExit(f'Missing {name}. Install the packages in docs/toolchain.md.')
    runtime_files()


def build_key():
    return str(KIT) if KIT is not None else 'system'


@cache
def profiles():
    return json.loads((CONFIG / 'profiles.json').read_text())


def project_includes(names):
    for name in names:
        yield '-I' + str(PROJECT / profiles()['include_profiles'][name])


def system_includes(*, libc_headers=False):
    if KIT is None:
        # Ubuntu's amd64 multilib package adds the i386 stubs under this prefix.
        return ['-isystem', '/usr/include/x86_64-linux-gnu']
    args = ['-nostdinc']
    if libc_headers:
        args += ['-I' + str(KIT / 'include/glibc-multiarch'), '-I' + str(KIT / 'include/host/x86_64-linux-gnu'),
                 '-isystem', str(KIT / 'include/gcc')]
    return args + ['-isystem', str(KIT / 'include/host')]


def compile_environment():
    env = {k: v for k, v in os.environ.items() if k not in ('CPATH', 'C_INCLUDE_PATH', 'CPLUS_INCLUDE_PATH',
                                                        'OBJC_INCLUDE_PATH', 'LIBRARY_PATH', 'GCC_EXEC_PREFIX')}
    return dict(env, LC_ALL='C', TZ='UTC')


@cache
def link_list(name):
    return tuple(line for line in (CONFIG / name).read_text().splitlines()
                 if line and not line.startswith('#'))


def defined_symbols(objects):
    listing = subprocess.check_output(
        [binary('nm'), '-g', '--defined-only', *objects], text=True)
    return {fields[-1] for line in listing.splitlines() if len(fields := line.split()) == 3}
