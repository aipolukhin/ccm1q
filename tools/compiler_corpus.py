"""Replay a reference corpus or compare two Linux ccm1q builds on it."""

import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
from bisect import bisect_left, bisect_right
from contextlib import nullcontext
from functools import partial
from tempfile import TemporaryDirectory

from compiler_smoke import compiler_env, normalized, sha, win_path


# The preprocessed input can refer to source files used for listing and debug output.
LEGACY_SOURCE_PATH = re.compile(rb'(?m)^(#(?:line\b|pragma srcfile\b)[^"\n]*")[A-Za-z]:[^"\n]*(")')
V3_SOURCE_PATH = re.compile(rb'''
    ^([ \t\v\f]* \# [ \t\v\f]* (?:line|pragma [ \t\v\f]+ srcfile) [ \t\v\f]+ [^"\r\n]*")
    (?: [^"\\\r\n] | \\[^\r\n] )+
    (")
''', re.MULTILINE | re.VERBOSE)

# In directive mode the scanner treats block comments as whitespace, including
# between a keyword and a number. Match those tokens before the filename.
BLOCK_COMMENT = rb'/\*[^*]*\*+(?:[^/*][^*]*\*+)*/'
DIRECTIVE_GAP = rb'(?:[ \t\v\f\r]|' + BLOCK_COMMENT + rb')*'
DECIMAL = rb'[0-9]+(?![\w$])'
QUOTED_PATH = rb'(?:[^"\\\r\n]|\\[^\r\n])+'
DIRECTIVE = (
    rb'(^' + DIRECTIVE_GAP + rb'\#' + DIRECTIVE_GAP
    + rb'(?:line\b' + DIRECTIVE_GAP + DECIMAL
    + rb'|pragma\b' + DIRECTIVE_GAP + rb'srcfile\b' + DIRECTIVE_GAP
    + DECIMAL + DIRECTIVE_GAP + rb'(?:[+-]' + DIRECTIVE_GAP + rb')?' + DECIMAL
    + rb')' + DIRECTIVE_GAP + rb'")' + QUOTED_PATH + rb'(")'
)
# Consume comments and quoted tokens outside directives as indivisible text.
SOURCE_PATH = re.compile(
    DIRECTIVE + rb'|' + BLOCK_COMMENT + rb'|//[^\r\n]*|"(?:[^"\\\r\n]|\\(?:\r?\n|[^\r\n]))*"'
    rb"|'(?:[^'\\\r\n]|\\(?:\r?\n|[^\r\n]))*'", re.MULTILINE
)
LEGACY_NORMALIZATION = 'case-directory-v1'
LISTING_NORMALIZATION = 'case-directory-v2'
V3_NORMALIZATION = 'case-directory-v3'
V4_NORMALIZATION = 'case-directory-v4'
NORMALIZATION = 'case-directory-v5'
SOURCE_SPLICE = re.compile(rb'\\\r?\n')


def remap_physical_paths(pattern, source, quoted):
    return pattern.sub(lambda match: match[1] + quoted + match[2] if match[1] else match[0], source)


def remap_logical_paths(source, quoted):
    """Scan as source_getc (004197dc) sees the text, retaining physical line counts."""
    splices = list(SOURCE_SPLICE.finditer(source))
    if not splices:
        return remap_physical_paths(SOURCE_PATH, source, quoted)
    segments, splice_offsets, removed = [], [], [0]
    cursor = 0
    for splice in splices:
        segments.append(source[cursor:splice.start()])
        splice_offsets.append(splice.start() - removed[-1])
        removed.append(removed[-1] + splice.end() - splice.start())
        cursor = splice.end()
    segments.append(source[cursor:])

    fragments = []
    cursor = 0
    for match in SOURCE_PATH.finditer(b''.join(segments)):
        if not match[1]:
            continue
        start, end = match.end(1), match.start(2)
        first = bisect_left(splice_offsets, start)
        last = bisect_right(splice_offsets, end)
        fragments.append(source[cursor:start + removed[first]])
        fragments.append(quoted)
        # Splices inside the filename still advance the compiler's physical line.
        fragments.extend(splice[0] for splice in splices[first:last])
        cursor = end + removed[last]
    fragments.append(source[cursor:])
    return b''.join(fragments)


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


def run_case(compiler, case_directory, work, remap_source, normalize_paths=False,
             legacy_listing=False, preserve_output_mode=True):
    work.mkdir()
    try:
        input_file = work / 'input.i'
        option_file = work / 'options.bin'
        source = (case_directory / 'input.i').read_bytes()
        if remap_source is not None:
            quoted = win_path(input_file).replace('\\', '\\\\').replace('"', '\\"').encode()
            source = remap_source(source, quoted)
        input_file.write_bytes(source)

        options = (case_directory / 'options.bin').read_bytes()
        option_file.write_bytes(staged_options(options, work, legacy_listing, preserve_output_mode))
        env = dict(compiler_env(), CCM1Q_TRACE_PATH=os.devnull)
        run = subprocess.run([compiler, win_path(option_file), win_path(input_file)], cwd=work, env=env,
                             capture_output=True, timeout=300)

        def digest(data):
            return sha(normalized(data, work) if normalize_paths else data)

        files = {path.name: digest(path.read_bytes()) for path in work.iterdir()
                 if path.is_file() and path not in (input_file, option_file)}
        return {'exit': run.returncode, 'stdout': digest(run.stdout), 'stderr': digest(run.stderr), 'files': files}
    finally:
        shutil.rmtree(work)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('compiler', type=Path)
    parser.add_argument('corpus', type=Path, help='directory containing cases.json and inputs/')
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--reference', type=Path, help='compare to this binary instead of original.json')
    mode.add_argument('--expected', type=Path, help='replay this digest manifest instead of original.json')
    mode.add_argument('--record', type=Path, help='write a new path-normalized reference manifest')
    parser.add_argument('--remap-source-paths', action='store_true',
                        help='map source directives to the staged input when recording or comparing binaries')
    parser.add_argument('--work-root', type=Path, help='original parent of the case directories for raw replay')
    parser.add_argument('--report', type=Path)
    args = parser.parse_args()
    compiler = args.compiler.resolve(strict=True)
    reference = args.reference.resolve(strict=True) if args.reference else None
    if args.record and args.record.exists():
        parser.error(f'reference manifest already exists: {args.record}')
    cases = [row['case'] for row in json.loads((args.corpus / 'cases.json').read_text())['cases']]
    if not cases or len(set(cases)) != len(cases) or any(
        not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9._-]*', case) for case in cases
    ):
        parser.error('invalid or duplicate case name')
    manifest = {}
    remap = args.remap_source_paths
    normalization = NORMALIZATION if args.record else None
    if not reference and not args.record:
        manifest = json.loads((args.expected or args.corpus / 'original.json').read_text())
        normalization = manifest.get('normalization')
        if normalization is None and not args.work_root:
            parser.error('raw reference digests require --work-root with the original staging path')
        if normalization not in (None, LEGACY_NORMALIZATION, LISTING_NORMALIZATION,
                                  V3_NORMALIZATION, V4_NORMALIZATION, NORMALIZATION):
            parser.error(f'unsupported reference normalization: {normalization!r}')
        remap = manifest.get('remap_source_paths', False)
        if args.remap_source_paths and not remap:
            parser.error('source remapping must match the reference manifest')
        if missing := set(cases) - manifest['runs'].keys():
            parser.error(f'reference manifest lacks cases: {", ".join(sorted(missing))}')
        if omitted := manifest['runs'].keys() - set(cases):
            parser.error(f'corpus lacks reference cases: {", ".join(sorted(omitted))}')

    remap_source = None
    preserve_output_mode = not manifest or normalization in (V4_NORMALIZATION, NORMALIZATION)
    if remap:
        if not manifest or normalization == NORMALIZATION:
            remap_source = remap_logical_paths
        else:
            pattern = {V4_NORMALIZATION: SOURCE_PATH, V3_NORMALIZATION: V3_SOURCE_PATH}.get(
                normalization, LEGACY_SOURCE_PATH
            )
            remap_source = partial(remap_physical_paths, pattern)
    legacy_listing = bool(manifest) and normalization in (None, LEGACY_NORMALIZATION)
    results = {}
    if args.work_root:
        args.work_root.mkdir(parents=True, exist_ok=True)
    work_context = nullcontext(args.work_root) if args.work_root else TemporaryDirectory(prefix='ccm1q-corpus-')
    with work_context as root:
        for case in cases:
            fixture = args.corpus / 'inputs' / case
            work = Path(root) / case
            if work.exists() or work.is_symlink():
                parser.error(f'case staging directory already exists: {work}')
            try:
                candidate = run_case(compiler, fixture, work, remap_source, normalization is not None,
                                     legacy_listing, preserve_output_mode)
            except ValueError as error:
                parser.error(f'{case}: {error}')
            if args.record:
                results[case] = candidate
                continue
            baseline = run_case(reference, fixture, work, remap_source) if reference else manifest['runs'][case]
            differences = [key for key, value in candidate.items() if value != baseline[key]]
            results[case] = {'differences': differences, 'compiler': candidate}
            if differences:
                print(f'{case} differs in {", ".join(differences)}')
    if args.record:
        with args.record.open('x') as record:
            json.dump({'normalization': normalization, 'remap_source_paths': remap,
                       'compiler_sha256': sha(compiler.read_bytes()), 'runs': results}, record, indent=2)
            record.write('\n')
        print(f'{len(results)} corpus cases recorded')
        return 0
    matched = sum(not result['differences'] for result in results.values())
    if args.report:
        args.report.write_text(json.dumps({'cases': len(cases), 'identical': matched, 'results': results},
                                          indent=2) + '\n')
    print(f'{matched}/{len(cases)} corpus cases identical')
    return int(matched != len(cases))


if __name__ == '__main__':
    raise SystemExit(main())
