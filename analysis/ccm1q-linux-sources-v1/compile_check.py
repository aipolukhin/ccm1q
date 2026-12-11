"""Compile the registered host translation units with the pinned ABI profile."""

import subprocess
from functools import cache
from pathlib import Path

import ccm1q_inventory as sources
from host_bindings import bindings
import toolchain

ABI_HEADER = Path(__file__).with_name('linux_abi.h')

@cache
def compile_rows():
    return {row['address']: row for row in sources.layout()['rows']}

def compile_command(address,native,obj):
    row=compile_rows()[address]
    return [str(toolchain.binary('clang')), *toolchain.profiles()['forward_flags'], '-include', str(ABI_HEADER),
            *toolchain.project_includes(row['include_profile']), *toolchain.system_includes(),
            '-c', str(native), '-o', str(obj)]

def write_bound_headers(directory, headers):
    directory.mkdir(parents=True, exist_ok=True)
    for header in headers:
        text = bindings(header.read_text())
        target = directory / header.name
        if not target.is_file() or target.read_text() != text:
            target.write_text(text)
    return directory

def compile_source(address,source,work,*,named_headers=None):
    code=bindings(Path(source).read_text())
    native=Path(work)/(address+'.c');native.write_text(code)
    obj=Path(work)/(address+'.o')
    command=compile_command(address,native,obj)
    # The translated source lives in a temporary directory, so preserve its
    # original quoted-header search path.
    source_directory = Path(source).resolve().parent
    command[1:1]=['-iquote',str(source_directory)]
    if named_headers is not None and Path(named_headers) != source_directory:
        command[3:3]=['-iquote',str(named_headers)]
    result=subprocess.run(command,capture_output=True,text=True,env=toolchain.compile_environment())
    if result.returncode:raise RuntimeError(result.stderr[-2000:])
    return obj
