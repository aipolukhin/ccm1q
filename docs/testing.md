# Compiler tests

Run the source audits, dialect checks, and inverse suite on a fresh build.

```sh
make -j4 build check smoke test
```

`make smoke` uses the 33 [dialect fixtures](../tools/audit/dialects).
It exercises both C integer widths and uses the default width for C++.
The [reference digests](../tools/audit/data/dialect-results.json) come from
the qualified `v0.1.0-rc.6` compiler. The checks compare exit status,
diagnostics, and generated files after canonicalizing the temporary
directory prefix. They also exercise the bounded options reader and
trace behavior.

`make test` runs the [inverse gate](../tools/test_inverse_suite.py),
including literal comparisons, compiler round trips, and targeted
backend tests. Use `--all` for the diagnostic and exploratory programs,
which can expose gaps in the recovered inverses. To run individual
programs, pass source stems. Set `CCM1Q_BUILD_DIR` when using a nondefault
build directory.

```sh
python3 tools/test_inverse_suite.py test_inverse_literals test_subexpression_cost
```

## Corpus replay

Use the [corpus runner](../tools/compiler_corpus.py) with an external
copy of a corpus archive. The historical 531-case archive is separate
from the published source tree. Its `cases.json` has a `cases` array
with a `case` name per row. Each `inputs/<case>/` contains `input.i` and
`options.bin`. The archive's `original.json` contains a `runs` map with
`exit`, `stdout`, `stderr`, and `files` per case. The latter three
fields use SHA-256 digests.

For raw archived digests, supply the original staging root with
`--work-root` and make any source paths in the inputs available. Use a
scratch directory mounted at that root if it contains existing case
directories. The runner creates and removes its own case directories.

```sh
python3 tools/compiler_corpus.py .work/ccm1q-named-build/ccm1q-named /path/to/corpus \
  --work-root /original/staging/root
```

For new reference manifests, record normalized digests from the chosen
reference compiler and replay them from any temporary directory.
The manifest records the compiler SHA-256 and the path normalization
used. Add `--remap-source-paths` when recording if both runs should use
the staged input for filenames in `#line` and `#pragma srcfile` directives.
The current format recognizes directives split by backslash-newline and
preserves their physical line counts. Manifest replay uses the source
remapping rules from the recorded version.

The runner stages enabled listings as `compiler.lst`. It compares assembly
on standard output when the options select `-` and in `input.s` when they
select the derived filename. Legacy digests use their recorded output
conventions and retain case-local listing names. To replay a corpus with legacy
listing paths outside the case directory, record a new manifest first.
The case names in a reference manifest must match the corpus exactly.

```sh
python3 tools/compiler_corpus.py /path/to/reference/ccm1q-named /path/to/corpus --record portable.json
python3 tools/compiler_corpus.py .work/ccm1q-named-build/ccm1q-named /path/to/corpus --expected portable.json
```

To compare two Linux builds in an isolated environment, map the same
source directives in both runs. This works from the staged inputs and
does not require the historical source paths.

```sh
python3 tools/compiler_corpus.py .work/ccm1q-named-build/ccm1q-named /path/to/corpus \
  --reference /path/to/reference/ccm1q-named --remap-source-paths --report comparison.json
```
