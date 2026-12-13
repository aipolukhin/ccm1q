# ccm1q

`ccm1q` compiles preprocessed C and C++ to Motorola 68k assembly,
including for CPU32. The compiler
runs on Linux as an i386 executable. Preprocessing, assembly, and linking
are separate steps.

[Compiler guide](docs/guide.md) · [C and C++ language support](docs/languages.md)

## Start here

- **Check the source list** with `make check`. This requires Python 3.11
  or newer and GNU Make.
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

To build and install the command for your account, run
`make install PREFIX="$HOME/.local"` and put `$HOME/.local/bin` on your
`PATH`. The installed command is `ccm1q`.
[Install and stage the executable](docs/toolchain.md#install-the-command).

The build compiles the source files and compiler tables in `src/ccm1q`.

## Verify

```sh
make -j4 build test
```

`make test` validates the source list and runs compiler smoke tests. These
cover 45 C and C++ configurations, driver behavior, and option parsing.
[Test commands](docs/testing.md).

## Source layout

Start in `src/ccm1q`. `driver` reads the options and runs compilation.
`frontend` parses C and C++, `ir` and `optimizer` build and transform the
intermediate representation, and `backend` and `output` produce assembly
and diagnostics. `runtime/linux` adapts host I/O and memory operations.
Compiler source files use their function names. The smoke fixtures live in
`tests/fixtures/compiler`.

[Source provenance](NOTICE.md).
