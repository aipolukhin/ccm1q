"""Export x86 field-access evidence from a copy of the named ccm1q IDB.

idat -A -S"record_operands.py ADDRESSES OUTPUT" WORKING_COPY.i64
ADDRESSES lists original PE function starts in hexadecimal, one per line.
"""

import json
from pathlib import Path

import ida_auto
import ida_funcs
import ida_kernwin
import ida_lines
import ida_nalt
import ida_pro
import ida_ua
import idautils
import idc


PE_SHA256 = '24ab0df69c02fef1705add56bc3f5a3e7a9c0dbab4f193e4d80d3de81d96f13b'
FIELD_OFFSETS = {0x04, 0x07, 0x08, 0x09, 0x0b, 0x0c, 0x10, 0x12, 0x14, 0x15, 0x16, 0x18,
                 0x1c, 0x20, 0x23, 0x24, 0x26, 0x28, 0x2c, 0x38, 0x40, 0x48, 0x4c, 0x60}


def access_rows(start):
    rows = []
    for ea in idautils.FuncItems(start):
        instruction = ida_ua.insn_t()
        if ida_ua.decode_insn(instruction, ea) <= 0:
            continue
        offsets = [f'{operand.addr:x}' for operand in instruction.ops
                   if operand.type == ida_ua.o_displ and operand.addr in FIELD_OFFSETS]
        if offsets:
            rendered = ida_lines.tag_remove(idc.generate_disasm_line(ea, 0) or '')
            rows.append([f'{ea:08x}', offsets, rendered])
    return rows


def main():
    ida_auto.auto_wait()
    image = ida_nalt.retrieve_input_file_sha256().hex()
    if image != PE_SHA256:
        raise ValueError(f'Unexpected IDB input SHA-256 {image}')
    addresses = [int(x, 16) for x in Path(idc.ARGV[1]).read_text().split()]
    functions = {}
    for address in addresses:
        function = ida_funcs.get_func(address)
        if function is None or function.start_ea != address:
            raise ValueError(f'Missing function start {address:08x}')
        functions[f'{address:08x}'] = {'name': idc.get_func_name(address), 'accesses': access_rows(address)}
    receipt = {'input_sha256': image, 'ida': ida_kernwin.get_kernel_version(), 'functions': functions}
    Path(idc.ARGV[2]).write_text(json.dumps(receipt, indent=2) + '\n')
    ida_pro.qexit(0)


if __name__ == '__main__':
    main()
