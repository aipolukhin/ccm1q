# ccm1q

`ccm1q` compiles preprocessed C and C++ to Motorola 68k assembly, including
CPU32. It runs on Linux as a 32-bit x86 executable. To produce a target
binary, use a separate preprocessor, assembler, and linker.

## Build and try it

On Ubuntu 24.04 x86-64 with i386 execution enabled, install the host
dependencies and run Make from the repository root.

```sh
sudo apt install --no-install-recommends clang-14 gcc-multilib binutils python3 make
make -j4 build test
```

The compiler is `build/ccm1q`. Try it with the default CPU32 profile
using the [first compilation example](docs/guide.md#compile-a-file).
Run the options generator without arguments to write the default
`options.bin` in the current directory. Then pass it before your
preprocessed source.

```sh
build/ccm1q-options
build/ccm1q options.bin input.i
```

The options file selects the target, dialect, and output filenames.
[Options file guide and field reference](docs/options.md) · [C and C++ support](docs/languages.md).

## Install

```sh
make install PREFIX="$HOME/.local"
```

Add `$HOME/.local/bin` to your `PATH` to run `ccm1q` and
`ccm1q-options` by name.
[Build settings and packaging](docs/toolchain.md).

## Verify

`make check` validates the source list with Python 3.11 or newer.
`make test` also exercises an existing build on the bundled C and C++
inputs, driver options, and source listings. [Test commands](docs/testing.md).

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
