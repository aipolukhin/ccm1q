#!/usr/bin/env python3
"""Inventory a PE32 image's imports and base-relocation targets without mutation."""
import argparse
import hashlib
import json
import struct
from pathlib import Path


def inventory(path, *, data=None):
    if data is None:
        data = Path(path).read_bytes()
    u16 = lambda off: struct.unpack_from('<H', data, off)[0]
    u32 = lambda off: struct.unpack_from('<I', data, off)[0]
    assert data[:2] == b'MZ'
    pe = u32(0x3c)
    assert data[pe:pe + 4] == b'PE\0\0'
    machine, count = u16(pe + 4), u16(pe + 6)
    opt = pe + 24
    assert machine == 0x14c and u16(opt) == 0x10b, 'PE32 i386 required'
    base = u32(opt + 28)
    sections = []
    table = opt + u16(pe + 20)
    for index in range(count):
        off = table + 40 * index
        name = data[off:off + 8].split(b'\0', 1)[0].decode('ascii')
        virtual_size, rva, raw_size, raw_offset = struct.unpack_from('<IIII', data, off + 8)
        sections.append(dict(name=name, virtual_size=virtual_size, rva=rva,
                             address=base + rva, raw_size=raw_size,
                             raw_offset=raw_offset, characteristics=u32(off + 36)))

    def section_at(rva):
        return next((s for s in sections if s['rva'] <= rva < s['rva'] +
                     max(s['virtual_size'], s['raw_size'])), None)

    def offset(rva, length=1):
        if rva < u32(opt + 60):
            assert rva + length <= u32(opt + 60)
            return rva
        s = section_at(rva)
        assert s is not None, hex(rva)
        assert rva + length <= s['rva'] + s['raw_size'], ('virtual-only data', hex(rva))
        return s['raw_offset'] + rva - s['rva']

    def cstring(rva):
        off = offset(rva)
        end = data.index(b'\0', off)
        return data[off:end].decode('ascii')

    directories = [dict(index=i, rva=u32(opt + 96 + i * 8),
                        size=u32(opt + 100 + i * 8))
                   for i in range(min(u32(opt + 92), 16))]
    relocations, padding = [], 0
    reloc = directories[5]
    if reloc['size']:
        pos = offset(reloc['rva'], reloc['size'])
        end = pos + reloc['size']
        while pos < end:
            page, block_size = struct.unpack_from('<II', data, pos)
            assert block_size >= 8 and block_size % 2 == 0 and pos + block_size <= end
            for slot in range(pos + 8, pos + block_size, 2):
                entry = u16(slot)
                kind, displacement = entry >> 12, entry & 0xfff
                if kind == 0:
                    padding += 1
                    continue
                site = page + displacement
                row = dict(type=kind, site_rva=site, site_address=base + site,
                           site_section=section_at(site)['name'])
                if kind == 3:
                    target = u32(offset(site, 4))
                    target_section = section_at(target - base)
                    row.update(target_address=target, target_rva=target - base,
                               target_section=target_section['name'] if target_section else None)
                relocations.append(row)
            pos += block_size
    imports = []
    imp = directories[1]
    if imp['size']:
        pos = offset(imp['rva'])
        while any(data[pos:pos + 20]):
            ilt, timestamp, forward, name_rva, iat = struct.unpack_from('<IIIII', data, pos)
            dll = cstring(name_rva)
            thunk = ilt or iat
            index = 0
            while True:
                item = u32(offset(thunk + 4 * index, 4))
                if not item:
                    break
                row = dict(dll=dll, iat_rva=iat + 4 * index,
                           iat_address=base + iat + 4 * index)
                if item & 0x80000000:
                    row['ordinal'] = item & 0xffff
                else:
                    row.update(name=cstring(item + 2), hint=u16(offset(item, 2)))
                imports.append(row)
                index += 1
            pos += 20
    return dict(path=str(Path(path).resolve()), sha256=hashlib.sha256(data).hexdigest(),
                file_bytes=len(data), machine=machine, image_base=base,
                entry_rva=u32(opt + 16), entry_address=base + u32(opt + 16),
                subsystem=u16(opt + 68), image_size=u32(opt + 56), section_alignment=u32(opt + 32),
                file_alignment=u32(opt + 36), stack_reserve=u32(opt + 72),
                stack_commit=u32(opt + 76), heap_reserve=u32(opt + 80),
                heap_commit=u32(opt + 84), sections=sections, directories=directories,
                imports=imports, relocations=relocations,
                relocation_count=len(relocations), relocation_padding_entries=padding)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('pe')
    parser.add_argument('--output', required=True)
    parser.add_argument('--def-directory')
    args = parser.parse_args()
    result = inventory(args.pe)
    Path(args.output).write_text(json.dumps(result, indent=2) + '\n')
    if args.def_directory:
        directory = Path(args.def_directory)
        directory.mkdir(parents=True, exist_ok=True)
        for dll in sorted({r['dll'] for r in result['imports']}):
            rows = [r for r in result['imports'] if r['dll'] == dll]
            assert all('name' in r for r in rows), 'Ordinal-only import requires explicit alias'
            definition = 'LIBRARY ' + dll + '\nEXPORTS\n' + ''.join(
                '  ' + r['name'] + '\n' for r in rows)
            (directory / (Path(dll).stem + '.def')).write_text(definition)
    print(json.dumps({k: result[k] for k in ('file_bytes', 'sha256', 'entry_address',
                                            'relocation_count')}))
    print('imports=' + str(len(result['imports'])))


if __name__ == '__main__':
    main()
