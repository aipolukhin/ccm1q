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

To check against the archived digests, keep any source paths referenced by
the inputs available in the test environment.

```sh
python3 tools/compiler_corpus.py .work/ccm1q-named-build/ccm1q-named /path/to/corpus
```

To compare two Linux builds in an isolated environment, map the same
source directives in both runs. This works from the staged inputs and
does not require the historical source paths.

```sh
python3 tools/compiler_corpus.py .work/ccm1q-named-build/ccm1q-named /path/to/corpus \
  --reference /path/to/reference/ccm1q-named --remap-source-paths --report comparison.json
```
