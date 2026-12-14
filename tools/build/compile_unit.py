"""Compile the registered host translation units with the pinned ABI profile."""

import subprocess
from functools import cache
from pathlib import Path

import compiler_sources as sources
import toolchain

ABI_HEADER = Path(__file__).with_name('linux_abi.h')

@cache
def compile_rows():
    return sources.units(sources.layout())

def compile_command(unit,native,obj):
    row=compile_rows()[unit]
    return [str(toolchain.binary('clang')), *toolchain.profiles()['compiler_flags'], '-include', str(ABI_HEADER),
            *toolchain.project_includes(row['include_profile']),
            *toolchain.system_includes(libc_headers=row.get('direct', False)),
            '-c', str(native), '-o', str(obj)]

def compile_source(unit, source, work, *, shared_headers):
    source = Path(source).resolve()
    obj = Path(work) / (unit + '.o')
    command = compile_command(unit, source, obj)
    if not compile_rows()[unit].get('direct'):
        command[1:1] = ['-iquote', str(shared_headers)]
    result = subprocess.run(command, capture_output=True, text=True,
                            env=toolchain.compile_environment())
    if result.returncode:
        diagnostic = result.stderr.rstrip()
        raise RuntimeError(f"Clang exited with status {result.returncode} compiling {source}\n{diagnostic}")
    return obj, result.stderr
