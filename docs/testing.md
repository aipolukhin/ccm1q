# Compiler tests

Build and run all checks from the repository root.

```sh
make -j4 build test
```

| Target | Checks |
| --- | --- |
| `make check` | Finds missing, unregistered, or duplicate entries in the source list. Requires Python 3.11 or newer. |
| `make smoke` | Runs the compiler in an existing build on the bundled fixtures. |
| `make test` | Runs both checks. Include `build` in the same Make invocation when you need a fresh executable. |

The runner checks exit status, diagnostics, and output files for 45 C and
C++ configurations, 10 driver fixtures, and one options fixture. It also
checks malformed options, assembly tracing, and source listing failures.
[Fixtures](../tests/fixtures).

