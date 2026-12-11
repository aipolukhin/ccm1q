# ccm1q compiler guide

`ccm1q` reads preprocessed C or C++ and emits Motorola 68k assembly. Run
preprocessing before invoking `ccm1q` and send its output to a compatible
assembler and linker. The build in this repository produces the compiler
executable for Linux. [Toolchain setup](toolchain.md).

## Compile a file

Run the following from the project root after `make build`. The example
places the input, options, and assembly in a temporary directory.

```sh
compiler="$PWD/.work/ccm1q-named-build/ccm1q-named"
template="$PWD/tools/audit/data/options/standard.bin"
work=$(mktemp -d)
cd "$work"

cat > input.i <<'EOF'
int increment(int value)
{
    return value + 1;
}
EOF

python3 - "$template" <<'PY'
from pathlib import Path
import sys

raw = Path(sys.argv[1]).read_bytes()
header = bytearray(raw[:128])
header[0x50] = 0
_, options_after_output = raw[128:].split(b'\0', 1)
Path('options.bin').write_bytes(header + b'input.s\0' + options_after_output)
PY

"$compiler" options.bin input.i
sed -n '1,16p' input.s
```

The bundled profile selects CPU32, four-byte `int`, and eight-byte
`double`. The assembly starts with `.OPTION` records that report the
selected target and type sizes. The source in the example defines the
external symbol `_increment` in `SECTION code`.

Set `CCM1Q_TRACE_PATH` to an output path to record JSON Lines tracing.
An unset or empty value disables the trace. In assembly and template
strings, each input byte maps to the Unicode code point with the same
value. After decoding the JSON, encode those strings as Latin-1 to
recover the recorded bytes.

For a preprocessed C++ input, set `header[0x50] = 1` when generating the
options file. The option byte selects the dialect regardless of the input
filename extension. [Language coverage and examples](languages.md).

## Options file

The compiler takes the options filename first and at least one source
filename after it. Use one translation unit per invocation when you want
separate assembly files. The first 128 bytes of the options file form a
binary header. Start with the bundled profile and edit the fields you need.
[Default options file](../tools/audit/data/options/standard.bin).

| Header offset | Field | Values |
| --- | --- | --- |
| `0x08` | Maximum symbol length | Little-endian 16-bit value. Zero keeps the default. Values of 255 or greater are clamped to 254. |
| `0x44` | Target `int` size | `2` or `4` bytes. |
| `0x50` | Source dialect | `0` for C and `1` for C++. |
| `0x7c` | Format signature | Four bytes `12 15 37 13` in file order. |

Three NUL-terminated strings follow the header, in this order.

1. Assembly output filename. For a single input, an empty name derives the
   output from that input with the `.s` extension.
2. Listing filename. Use an empty string for assembly-only compilation.
3. Target specification. The bundled profile uses `32` for CPU32.

The remaining bytes are optional records. Each consists of a one-byte
letter followed by a NUL-terminated argument. A final NUL byte ends the
record list. `l` has an empty argument and requests home-frame information.
`a` inserts assembly header text, such as an assembler comment. `L` maps a
section name, for example `code=extra_code`.

This example shows the complete suffix for CPU32 assembly output. Use it
after the binary header.

```python
options_after_header = b'input.s\0\0' + b'32\0' + b'l\0\0'
```

| Target string | Target reported in emitted assembly |
| --- | --- |
| `00` | 68000 |
| `10` | 68010 |
| `20` | 68020 |
| `20/81` | 68020 with 68881 |
| `30` | 68030 |
| `32` | CPU32 |
| `40` | 68040 |
| `60` | 68060 |
| `MCF5102` | MCF5102 |

The table records targets on which the guide's sample function compiled
and emitted the indicated target header.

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
interfaces. [Call and return examples](../tools/audit/dialects).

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
The assembly contains `SECTION synthcode`. [Assembly example](../src/ccm1q/tests/inverse/synthetic-asm.i) ·
[Section example](../src/ccm1q/tests/inverse/synthetic-region.i).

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
- `make smoke` exercises the native compiler entry point. `make check`
  checks the recovered symbols and prototypes, and `make test` executes an
  inverse test linked against the compiler. [Verification overview](../README.md#verify).
