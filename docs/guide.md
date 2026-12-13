# ccm1q compiler guide

`ccm1q` reads preprocessed C or C++ and emits Motorola 68k assembly. Run
preprocessing before invoking `ccm1q` and send its output to a compatible
assembler and linker. The build in this repository produces the compiler
executable for Linux. [Toolchain setup](toolchain.md).

## Compile a file

Run the following from the project root after `make build`. It generates
the CPU32 profile and writes the input and assembly in a temporary
directory.

```sh
(
set -eu
compiler="$PWD/build/ccm1q"
options="$PWD/build/ccm1q-options"
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cd "$work"
"$options" -o options.bin

cat > input.i <<'EOF'
int increment(int value)
{
    return value + 1;
}
EOF

"$compiler" options.bin input.i
sed -n '1,16p' compiler.s
)
```

The bundled profile selects CPU32, four-byte `int`, and eight-byte
`double`. The assembly starts with `.OPTION` records that report the
selected target and type sizes. The source in the example defines the
external symbol `_increment` in `SECTION code`.

With the installed commands on your `PATH`, set `compiler=ccm1q` and
`options=ccm1q-options` in the same example. [Install the commands](toolchain.md#install-the-command).

Set `CCM1Q_TRACE_PATH` to an output path to record the assembly lines as
JSON. An unset or empty value disables the trace. Each assembly byte maps
to the Unicode code point with the same value. After decoding a line's
`text` field, encode it as Latin-1 to recover the recorded bytes.

For preprocessed C++ input, generate the profile with `--set dialect=c++`.
The options file selects the dialect regardless of the input filename
extension. [Language coverage and examples](languages.md).

## Options file

Generate a profile with `ccm1q-options` or use an existing compatible
binary options file. The compiler takes this file before the source
filenames. For separate assembly files, compile each translation unit
with its own output filename.

```sh
ccm1q-options --list
ccm1q-options -o options.bin --target 32 --assembly result.s --set int_width=2
ccm1q options.bin input.i
```

[Generator usage, binary layout and additional records](options.md) · [All header fields](options-reference.md).

## Target data and calls

The table describes the CPU32 profile bundled with the compiler. These
sizes are for generated code. The executable itself runs on an i386 host.

| Target type | Size in bytes |
| --- | ---: |
| `char` | 1 |
| `short` | 2 |
| `int` | 4 by default, 2 with the alternate setting |
| `long`, data pointer, function pointer | 4 |
| `float` | 4 |
| `double`, `long double` | 8 |

The compiled call examples push arguments from right to left. At a
variadic call, a `float` argument is passed as `double`. The return
buffer for a structure result is passed in `A1`. In the bundled profile,
the callback and variadic call examples remove their arguments in the
caller. Match the integer width, floating-point widths, and calling
convention when linking separate translation units or writing assembly
interfaces. [Call and return examples](../tests/fixtures/dialects).

## Assembly and section extensions

C mode accepts the `asm` statement for inline target assembly. This
example emits a `NOP` instruction.

```c
void pause_once(void)
{
    asm(" NOP");
}
```

In the section example, `#pragma region("code=synthcode")` between
file-scope definitions changes the section for subsequent functions.
The assembly contains `SECTION synthcode`.

## Diagnostics and reproducibility

- An invalid header signature or an unknown option letter produces an
  options-file diagnostic. Compare the header and NUL separators in your
  file against the bundled template.
- An unknown target string produces a target-selection diagnostic. Check
  the target string and the preceding NUL separators.
- A successful compile exits with status zero and creates assembly. Use a
  fresh output directory so a failed run cannot be mistaken for an earlier
  successful one.
- Generated source records can include the input path and working directory.
  Use the same input paths and options when comparing assembly byte for byte.
- `make test` checks the compiler source list and exercises the compiler
  on bundled C and C++ inputs. [Verification overview](../README.md#verify).
