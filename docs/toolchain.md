# Host toolchain

## System packages

On Ubuntu 24.04 x86-64, install the packages below and use `make build`.
The Linux kernel must support i386 execution.

| Package | Purpose |
| --- | --- |
| `clang-14` | Compiles the compiler and its runtime |
| `gcc-multilib` | Supplies the i386 GCC and glibc development files and runtime |
| `binutils` | Links the ELF and inspects and adjusts its symbols |
| `python3` | Runs the build and verification scripts, version 3.11 or newer |
| `make` | Runs the build and verification targets |

```sh
sudo apt install --no-install-recommends clang-14 gcc-multilib binutils python3 make
make -j4 build test
```

The compiler is `build/ccm1q` and requires the system's i386 loader and
glibc. The native options generator is `build/ccm1q-options`. You can
build the generator on its own with `make options` and set `CC` to select
its C compiler. Set `JOBS` to control compiler build concurrency. Set
`BUILD_DIR` to the same value for `build`, `options`, `test`, `smoke`,
and `install`.

## Install the command

`make install` builds both programs and installs `ccm1q` and
`ccm1q-options` in `$(PREFIX)/bin`. The default prefix is `/usr/local`.
For a per-user installation, use `make install PREFIX="$HOME/.local"` and place that
directory's `bin` on your `PATH`. Packaging can set `DESTDIR` to stage the
installation under a temporary root. The build directory contains both
executables and the compiler's `report.json`. [Options generator guide](options.md).

## Pinned builds

The optional host kit pins Clang 14.0.6 on x86-64 Linux, GNU binutils 2.42, GCC 13
startup objects and runtime archive for i386, and Ubuntu i386 glibc
2.39-0ubuntu8.9. The checked kit mixes those i386 libraries with a
qualified set of build headers. Use the individual file digests to
identify the required files.
[Version lock](../tools/build/config/toolchain.lock.json) ·
[File manifest](../tools/build/config/host-kit.sha256).

Clang and the binutils programs in `bin/` are 64-bit executables. They
use the host's dynamic loader and libraries. In particular, the pinned
binutils build needs its matching shared libraries, including
`libbfd-2.42-system.so` and `libsframe.so.1`. Run `ldd` on `bin/clang`,
`bin/ld`, `bin/nm`, and `bin/objcopy` in the kit to verify the host can
load them. The generated `ccm1q` uses the i386 loader in `lib32/`.

| Kit path | Contents |
| --- | --- |
| `bin/` | Clang and GNU ELF utilities |
| `gcc32/` | i386 GCC startup objects and `libgcc.a` |
| `lib32/` | i386 loader, `libc`, `libm`, and glibc startup objects |
| `include/gcc/` | GCC resource headers |
| `include/host/` | glibc and system headers for the compiler and Linux runtime |
| `include/glibc-multiarch/` | i386 companion glibc headers |

### Assemble the kit

Use the recorded versions and file hashes to identify the inputs from your
toolchain packages. The setup command copies only
the entries listed in the manifest and verifies their hashes before
installing the kit. `--map` accepts directories and individual files.
The more specific mapping takes precedence if two prefixes overlap.

```sh
python3 tools/build/prepare_host_kit.py .tools/ccm1q-host-v3 \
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
