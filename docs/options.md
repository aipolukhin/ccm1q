# Options files

`ccm1q` takes the options file as its first argument. It takes one or more
preprocessed inputs after it. Use one invocation per input when each file
needs its own assembly output.

## Generate a profile

`make build` creates `build/ccm1q` and `build/ccm1q-options`.
Use `make options` to build just the generator. It runs as a native host
executable. The compiler runs as an i386 executable. `make install`
installs both commands. [Build and install](toolchain.md).

With no arguments, the generator writes `options.bin` with the same bytes
as the bundled CPU32 profile. The default profile selects C, uses a
four-byte `int`, writes `compiler.s`, and includes home-frame
information. [Bundled CPU32 profile](../tests/fixtures/cpu32-options.bin).

```sh
build/ccm1q-options --output options.bin \
  --target 32 \
  --assembly program.s \
  --listing program.lst \
  --set int_width=2 \
  --set suppress_warnings=on
build/ccm1q options.bin input.i
```

Use `--set dialect=c++` for preprocessed C++. The input filename extension
does not choose the dialect. `--set` is repeatable and the last assignment
to a field wins. Numbers may be decimal or use a `0x` prefix for hexadecimal.
A leading zero selects octal. Flag fields accept `on` and `off`, or a
numeric byte when you need to reproduce a legacy file exactly. Nonzero
values enable true/false flags. The default column in the field reference
describes the bundled profile. `--help` shows the command line, and `--list`
shows every selectable header field with its offset, default, and effect.
[All 101 header fields](options-reference.md) · [C and C++ support](languages.md).

Use `--assembly ''` to let the compiler derive an output name. For a single
input it uses that input's name with a `.s` extension. Use `--listing ''`
for assembly without a listing. `--output -` writes the options bytes to
standard output. All other output paths are written as files. The
generator checks field names, value widths, and the shape of the records.
The compiler interprets the target and the extended records. Choose type
widths that match the target data model and use the same settings across
files you plan to link.

## Targets

The target string is the processor name, optionally followed by
slash-separated options for that processor family. For example, `20/81`
selects a 68020 with a 68881. An empty target string uses the compiler's
default target. The following strings have been exercised with the example
from the compiler guide. [Compile a file](guide.md#compile-a-file).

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

## Additional records

These switches add records after the three file and target strings.

| Generator switch | Record | Argument and effect |
| --- | --- | --- |
| `--section OLD=NEW` | `L` | Maps an assembler section. The built-in names are `code`, `string`, `data`, `ram`, `const`, `init`, `exit` and `tags`. The new name must be nonempty and distinct from other active section names. |
| `--memory SPEC` | `M` | Sets virtual pool limits and backing preferences. The syntax is listed below. |
| `--reserve REG[=PURPOSE]` | `r` | Reserves a target register. The recognized spellings are `D0`–`D7`, `A0`–`A7` and `FP0`–`FP7`, case-insensitively. The target and calling convention can rule out individual registers. Up to 16 reservations are allowed. |
| `--header-line TEXT` | `a` | Inserts a nonempty line in the assembly header. Repeat up to ten times. |
| `--home-frames` | `l` | Requests home-frame information. The generator includes this empty-argument record by default. Use `--no-home-frames` to omit it. |

For a register reservation, the optional purpose `_data` sets the data base,
`_const` sets the constant base, and either `_data_const` or `_const_data`
sets both. Omit the purpose to just reserve the register.

A memory record accepts the following argument forms.

- `0` selects the fixed minimum pool configuration. A bare nonzero number is
  accepted by the legacy reader and leaves pool settings as they are.
- `M` selects the fixed pool configuration.
- `=BYTES` sets the virtual memory limit. Use `=BYTES:SCALE` to also set the
  minimum scale. A scale must be a power of two.
- A comma-separated list may contain `disk=yes` or `disk=no`,
  `max_memory=BYTES`, and `scale_minimum=SCALE`. For example,
  `--memory disk=no,max_memory=8M,scale_minimum=2`.
- Counts marked `BYTES` accept `K` and `M` suffixes for multiples of
  1024 and 1048576. The header's `disable_virtual_pool_disk` flag is
  applied after all records. Its default disables pool files even if a
  memory record requested them.

## Binary layout

The fixed header occupies the first 128 bytes. Multibyte fields are stored
little-endian. Signed fields use two's complement. The signature is
`12 15 37 13` at offset `0x7c`. Reserved offsets are `0x31`, `0x3c`,
`0x4e`–`0x4f`, `0x60`, `0x63`, `0x69`–`0x6a`, and
`0x79`–`0x7b`. The generator writes zeros in the reserved bytes except for
`0x4e` and `0x4f`, where it preserves the bundled values `02 08`.
[Header field offsets](options-reference.md).

Three NUL-terminated strings follow the header in this order.

1. Assembly output filename
2. Listing filename
3. Target specification

Each optional record consists of its letter byte followed by a
NUL-terminated argument. After the last argument, a separate NUL byte
ends the list. If there are no optional records, the list still ends with
that NUL. For example, the default CPU32 profile contains the following
bytes after the header. Each `\0` denotes a zero byte.

```text
"compiler.s\0" + "\0" + "32\0" + "l\0" + "\0"
```

A missing string terminator, unknown record letter, missing list
terminator, or extra bytes after the terminator makes the file invalid.
The generator emits the same format as the compiler reads on its normal
entry point. [Options reader](../src/driver/options/read_options_file.c).

To regenerate the Markdown field reference after editing the field definitions,
run `build/ccm1q-options --reference > docs/options-reference.md`. The test
suite checks that this file matches the generator.
