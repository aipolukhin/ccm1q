# ccm1q

`ccm1q` is an independent compiler reconstruction. It reads preprocessed
C or C++ and emits Motorola 68k assembly, including for CPU32. The compiler
runs on Linux as an i386 executable. Preprocessing, assembly, and linking
are separate steps.

[Compiler guide](docs/guide.md) · [C and C++ language support](docs/languages.md)

## Start here

- **Inspect the source** with `make check`. Python 3.11 or newer and GNU
  Make are sufficient for this audit.
- **Build and run** on Ubuntu 24.04 x86-64 with i386 execution enabled.
  Install the host packages below. [Toolchain inputs](docs/toolchain.md) ·
  [First compilation](docs/guide.md#compile-a-file).

## Build

```sh
sudo apt install --no-install-recommends clang-14 gcc-multilib binutils python3 make
make build
```

The executable is `.work/ccm1q-named-build/ccm1q-named`. It uses the
system's 32-bit loader and glibc. Set `JOBS` to choose build concurrency.
Use the same `BUILD_DIR` for `build`, `smoke`, and `test` when overriding
the default. For builds against an exact toolchain snapshot, set
`CCM1Q_HOST_KIT` to the [pinned kit directory](docs/toolchain.md#pinned-builds).

The build compiles the reconstructed functions and the C initializers
tracked in `src/ccm1q/data`. These supply the original tables, strings,
and initial global state. The repository also contains the type compatibility
headers used during compilation. [Data recovery notes](src/ccm1q/data/README.md).

## Verify

```sh
make check
make smoke
make test
```

`check` audits source pairs and prototypes against the IDA evidence.
`smoke` exercises C prototypes and old-style definitions, C++ object
lifetime and copying, overloads, default arguments, references, and
pointers to members. The class template example exercises an expected
failure. `test` links the inverse functions and runs a round trip through
the compiler. [Smoke inputs](tools/audit/dialects) ·
[Recovery notes](src/ccm1q/recovery/README.md).

## Source layout

Start in `src/ccm1q`. `driver` reads the options and runs compilation.
`frontend` parses C and C++, `ir` and `optimizer` build and transform the
intermediate representation, and `backend` and `output` produce assembly
and diagnostics. `runtime/linux` adapts host I/O and memory operations.

The source inventory covers 1,898 original PE entries, with 1,715 forward
C bodies and the remaining entries covered by runtime and linkage helpers.
The 1,097 paired inverse files describe inputs that could produce an
observed compiler result. They sit next to their forward sources, with
four shared inverse units in `inverse`.
[Source and test inventory](src/ccm1q/recovery/sources.json) ·
[Annotated IDA database](src/ccm1q/recovery/README.md).
