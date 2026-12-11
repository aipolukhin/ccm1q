# Compiler data

The Linux build compiles [writable data](compiler_data.c) and
[read-only data](readonly_data.c) as C. The declarations include strings,
state, pointer arrays, and named tables. Use them when reviewing or changing
compiler data.

The processor table and profiles use the same structure types as target
selection. The switch strategy table names the score and emit callbacks.
The memory and console tables use the same record layouts as their consumers.
The decimal scaling table expresses its constants in C and stores the target
binary64 words in the order expected by the compiler.

The `*_aliases.inc` files associate the recovered functions' link symbols
with the C declarations. The build maintains the section addresses and
alignment because the existing code also refers to fields inside records.
IDA item sizes and references ground the declarations. Where a record's
field meanings remain unresolved, its initializer preserves the known bytes.

The source image is identified in the [entry inventory](../recovery/ida-addresses.json).
The [verification record](../recovery/compiler-data.json) compares the C-built
sections, symbolic references, and linked output with the original build inputs.
