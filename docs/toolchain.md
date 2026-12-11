# Host toolchain

## System packages

On Ubuntu 24.04 x86-64, install the packages below and use `make build`.
The Linux kernel must support i386 execution.

| Package | Purpose |
| --- | --- |
| `clang-14` | Compiles the reconstructed compiler and its runtime |
| `gcc-multilib` | Supplies the i386 GCC and glibc development files and runtime |
| `binutils` | Links the ELF and inspects and adjusts its symbols |
| `python3` | Runs the build and verification scripts, version 3.11 or newer |
| `make` | Runs the build and verification targets |

```sh
sudo apt install --no-install-recommends clang-14 gcc-multilib binutils python3 make
make -j4 build check smoke test
```

Compiler data, type compatibility headers, link rules, and the smoke and
inverse test inputs are in the repository. The built executable requires
the system's i386 loader and glibc. The annotated IDA database serves as
recovery evidence. [Source provenance](../NOTICE.md).

## Pinned builds

The optional host kit pins Clang 14.0.6 on x86-64 Linux, GNU binutils 2.42, GCC 13
startup objects and runtime archive for i386, and Ubuntu i386 glibc
2.39-0ubuntu8.9. The checked kit mixes those i386 libraries with a
qualified set of build headers. Use the individual file digests to
identify the required files.
[Version lock](../src/ccm1q/build/toolchain.lock.json) ·
[File manifest](../src/ccm1q/build/host-kit.sha256).

Clang and the binutils programs in `bin/` are 64-bit executables. They
use the host's dynamic loader and libraries. In particular, the pinned
binutils build needs its matching shared libraries, including
`libbfd-2.42-system.so` and `libsframe.so.1`. Run `ldd` on `bin/clang`,
`bin/ld`, `bin/nm`, and `bin/objcopy` in the kit to verify the host can
load them. The generated `ccm1q-named` uses the i386 loader in `lib32/`.

| Kit path | Contents |
| --- | --- |
| `bin/` | Clang and GNU ELF utilities |
| `gcc32/` | i386 GCC startup objects and `libgcc.a` |
| `lib32/` | i386 loader, `libc`, `libm`, and glibc startup objects |
| `include/gcc/` | GCC resource headers |
| `include/host/` | glibc and system headers used by the Linux runtime and PE compatibility sources |
| `include/glibc-multiarch/` | i386 companion glibc headers |

### Assemble the kit

Use the recorded versions and file hashes to identify the inputs from your
toolchain packages. The setup command copies only
the entries listed in the manifest and verifies their hashes before
installing the kit. `--map` accepts directories and individual files.
The more specific mapping takes precedence if two prefixes overlap.

```sh
python3 tools/prepare_host_kit.py .tools/ccm1q-host-v3 \
  --map bin=/path/to/matching/tool-executables \
  --map gcc32=/path/to/i386/gcc-runtime \
  --map lib32=/path/to/i386/glibc \
  --map include/gcc=/path/to/gcc/include \
  --map include/host=/path/to/qualified/system/include \
  --map include/glibc-multiarch=/path/to/i386/companion-headers
```

Use `--from /path/to/unpacked-kit` if the inputs already have the layout in
the manifest. This also works with a v2 kit. For packages with the loader and start files in different
directories, add a mapping for each affected file, for example
`--map lib32/ld-linux.so.2=/path/to/ld-linux.so.2`.

The build automatically uses a kit installed at `.tools/ccm1q-host-v3`.
Set `CCM1Q_HOST_KIT` to select a kit at another path.

The build checks the kit against the repository pins. The ELF records the
absolute kit path in its interpreter and library search path. Use the
same absolute kit path when comparing complete ELF hashes.

`report.json` in the build directory records the ELF SHA-256. A pinned
build report also records the resolved kit path, the exact
`objcopy --strip-debug` command, and the stripped ELF SHA-256. For an
independent replay, place the verified kit at the recorded absolute path,
build from the same commit, and compare the two digests.

The `v0.1.0-rc.6` receipt used the v3 kit mounted at
`/home/vpnops/.local/share/ccm1q/host-v2` and removed debug sections with
`objcopy --strip-debug ccm1q-named ccm1q-stripped`. The mount path is
part of that historical ELF digest.
