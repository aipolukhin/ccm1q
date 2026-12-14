# ![ccm1q — C and C++ for Motorola 68k](docs/images/ccm1q-cover.webp)

`ccm1q` turns preprocessed C and C++ into Motorola 68k assembly. It runs
on Linux as a 32-bit x86 executable and comes with a ready-to-use CPU32
profile.

[Build and try it](#build-and-try-it) · [Compiler guide](docs/guide.md) · [Targets and options](docs/options.md) · [C and C++ support](docs/languages.md)

## Build and try it

On Ubuntu 24.04 x86-64 with i386 execution enabled, install the host
dependencies and build from the repository root.

```sh
sudo apt install \
    --no-install-recommends \
    clang-14 gcc-multilib binutils \
    python3 make
make -j4 build
```

Try a one-line function with the default CPU32 profile. The options
generator writes `options.bin` when run without arguments.

```sh
mkdir -p build/example
(
    set -e
    cd build/example
    cat > increment.i <<'EOF'
int increment(int n) { return n + 1; }
EOF
    ../ccm1q-options
    ../ccm1q options.bin increment.i
    cat compiler.s
)
```

The function appears in `build/example/compiler.s` as follows.

```asm
_increment
                ; %+4(A7) <- n
_81     MOVE.L  %+4(A7),D0
        ADDQ.L  #1,D0
_2      RTS
```

For a complete build, preprocess your source before invoking `ccm1q`,
then feed its assembly to a compatible assembler and linker. The options
file selects the target, dialect, and output filenames. Run
`build/ccm1q-options --list` to see the selectable fields.

## Install

```sh
make install PREFIX="$HOME/.local"
```

Add `$HOME/.local/bin` to your `PATH` to run `ccm1q` and
`ccm1q-options` by name. [Build settings and packaging](docs/toolchain.md).

## Verify

`make test` exercises a build on the bundled C and C++ inputs and checks
driver options and listings. `make check` validates the source list with
Python 3.11 or newer. [Test commands](docs/testing.md).

## Source layout

| Directory | Contents |
| --- | --- |
| [`src/driver`](src/driver) | Options and compilation entry points |
| [`src/frontend`](src/frontend) | C and C++ lexing, parsing, and type checking |
| [`src/ir`](src/ir) and [`src/optimizer`](src/optimizer) | Intermediate representation and optimization passes |
| [`src/backend/m68k`](src/backend/m68k) and [`src/output`](src/output) | Instruction selection, assembly, listings, and diagnostics |
| [`src/data`](src/data) | Compiler state and [tables grouped by purpose](src/data/tables) |
| [`src/include`](src/include) | Compiler interfaces and shared types |
| [`src/runtime/linux`](src/runtime/linux) | Linux host runtime |
| [`src/shared`](src/shared) and [`src/support`](src/support) | Routines used by multiple passes, allocation, and diagnostics helpers |
| [`tools/build`](tools/build) | Build scripts and their configuration |
| [`tools/options`](tools/options) | Options file generator and field definitions |
| [`tests`](tests) | Test runner and fixtures |

[Source provenance](NOTICE.md).
