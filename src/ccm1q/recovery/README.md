# Recovery records

- The [source inventory](sources.json) joins PE entry addresses, source and inverse
  paths, subsystem assignments, and applicable tests.
- The [IDA entry cross-check](ida-addresses.json) records original entry
  identities and the binding used by the Linux build.
- The [annotated database](ida/ccm1q.i64) opens in IDA Pro 9.3. It uses
  `ccm1q.exe` as the input filename and includes all 1,898 inventory entries.
  [Database checksum and verification](ida/verification.json).
- The [field review](ida/record-field-review-v1.json) records established meanings
  and residual offsets. Its [operand evidence](ida/record-operands-v1.json) can
  be reproduced with [the IDA export script](ida/record_operands.py) on a copy
  of the annotated database.
- `src/ccm1q/build` contains compile and link profiles and the dependency pins.
- The [C data definitions](../data/README.md) supply the initial tables,
  strings, state, and link bindings used by the build.

[Data-recovery ELF comparison from the v0.1.0-rc.6 source snapshot](compiler-data.json) ·
[Baseline before the data reconstruction](verification.json).

For the ELF built from your checkout, see the SHA-256 in the build
directory's [report.json](../../../docs/toolchain.md#pinned-builds).
