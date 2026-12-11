"""Assemble the pinned host kit from local tool and header files."""

import argparse
from pathlib import Path, PurePosixPath
import shutil
import sys
from tempfile import TemporaryDirectory


ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'analysis/ccm1q-linux-sources-v1'))
import toolchain


def mapping(value):
    target, separator, source = value.partition('=')
    prefix = PurePosixPath(target)
    if not separator or not target or not source or prefix.is_absolute() or '..' in prefix.parts:
        raise argparse.ArgumentTypeError('use KIT_PREFIX=LOCAL_PATH')
    return prefix, Path(source).expanduser().resolve()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('destination', type=Path, help='new directory for the verified kit')
    parser.add_argument('--from', dest='source', type=Path, help='source directory with the kit layout')
    parser.add_argument('--map', action='append', default=[], type=mapping, metavar='KIT_PREFIX=LOCAL_PATH',
                        help='map a kit directory or individual file to local input')
    args = parser.parse_args()
    destination = args.destination.expanduser().absolute()
    if destination.exists() or destination.is_symlink():
        parser.error(f'destination already exists: {destination}')
    if args.source is None and not args.map:
        parser.error('provide --from or --map')

    entries = [PurePosixPath(relative) for relative in toolchain.kit_entries()]
    mappings = dict(args.map)
    if len(mappings) != len(args.map):
        parser.error('map each kit prefix once')
    for prefix in mappings:
        if not any(relative.is_relative_to(prefix) for relative in entries):
            parser.error(f'unknown kit prefix: {prefix}')
    ordered = sorted(mappings, key=lambda prefix: len(prefix.parts), reverse=True)
    source_root = args.source.expanduser() if args.source is not None else None

    destination.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(prefix='.ccm1q-kit-', dir=destination.parent) as temporary:
        stage = Path(temporary) / 'kit'
        for relative in entries:
            source = source_root / relative if source_root is not None else None
            for prefix in ordered:
                if relative.is_relative_to(prefix):
                    source = mappings[prefix] / relative.relative_to(prefix)
                    break
            if source is None or not source.is_file():
                parser.exit(1, f'Missing input for {relative}: {source}\n')
            target = stage / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(source, target)
            if relative.parts[0] == 'bin' or relative.as_posix() == 'lib32/ld-linux.so.2':
                target.chmod(0o755)
        toolchain.verify_kit(stage)
        if destination.exists() or destination.is_symlink():
            parser.error(f'destination already exists: {destination}')
        stage.rename(destination)
    print(f'Verified {len(entries)} pinned files in {destination}')


if __name__ == '__main__':
    main()
