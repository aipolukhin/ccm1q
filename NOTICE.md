# Source provenance

The project independently reconstructs the compiler bodies from the i386
`ccm1q.exe`. The recovery records identify the original PE by SHA-256
and record the entry addresses used to qualify the source. The C data
definitions preserve the initial contents and references of its data
sections. [Data recovery notes](src/ccm1q/data/README.md).

Hex-Rays/IDA type and disassembly evidence is identified in the recovery
records. The annotated IDA database contains disassembly, annotations,
and mapped sections from the original PE. The host build uses the recovered
C and its type compatibility headers from the source tree.
[IDA database and provenance](src/ccm1q/recovery/README.md).

## Licensing

Project-wide licensing terms are pending.
