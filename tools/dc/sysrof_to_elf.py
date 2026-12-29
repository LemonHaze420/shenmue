#!/usr/bin/env python3

import argparse
import struct
import subprocess
import sys
from pathlib import Path

RELOCATION_FORMAT = bytes.fromhex("1808100808080008")
SECTION_NAMES = {"P": "PSG", "C": "CSG", "D": "DSG", "B": "BSG"}


def library_modules(data):
    if data[:2] not in (b"\xe0\x2e", b"\xe0\x2f"):
        raise ValueError("Expected a SYSROF library")
    starts = [offset for offset in range(0, len(data), 256) if data[offset:offset + 4] == b"\x80\x21\x00\x80"]
    if not starts:
        raise ValueError("SYSROF library has no modules")
    return [data[start:starts[index + 1] if index + 1 < len(starts) else len(data)] for index, start in enumerate(starts)]


def records(module):
    offset = 0x21
    while offset + 2 <= len(module):
        kind, length = module[offset], module[offset + 1]
        if kind == 0xff:
            return
        if length < 3 or offset + length > len(module):
            raise ValueError("Invalid SYSROF record at 0x%x" % offset)
        yield kind & 0x7f, module[offset + 2:offset + length - 1]
        offset += length
    raise ValueError("SYSROF module has no end record")


def relocation(payload, offset, section=None):
    if payload[offset] not in (0x34, 0x35) or payload[offset + 5:offset + 13] != RELOCATION_FORMAT:
        raise ValueError("Unsupported SYSROF relocation: " + payload[offset:offset + 16].hex())
    address, = struct.unpack_from(">I", payload, offset + 1)
    end = offset + 13 + payload[offset + 13]
    if payload[end] != 0xff:
        raise ValueError("Invalid SYSROF relocation expression")
    offset += 14
    stack = []
    while offset < end:
        op = payload[offset]
        if op in (0x00, 0x02):
            stack.append(("import" if op == 2 else "section", struct.unpack_from(">H", payload, offset + 1)[0], 0))
            offset += 3
        elif op == 0x03:
            length = payload[offset + 1]
            stack.append((None, None, int.from_bytes(payload[offset + 2:offset + 2 + length], "big")))
            offset += 2 + length
        elif op == 0x21 and section is not None and len(stack) >= 2:
            right, left = stack.pop(), stack.pop()
            if right[0] is None:
                stack.append((left[0], left[1], left[2] - right[2]))
            elif right[:2] == ("section", section) and left[0] == "import":
                stack.append(("relative", left[1], (left[2] - right[2]) + address))
            else:
                raise ValueError("Unsupported SYSROF symbol difference")
            offset += 1
        elif op == 0x20 and len(stack) >= 2:
            right, left = stack.pop(), stack.pop()
            if left[0] and right[0]:
                raise ValueError("SYSROF relocation adds two symbols")
            symbol = left if left[0] else right
            stack.append((symbol[0], symbol[1], left[2] + right[2]))
            offset += 1
        else:
            raise ValueError("Unsupported SYSROF expression: " + payload[offset:end].hex())
    if len(stack) != 1 or stack[0][0] is None:
        raise ValueError("Unsupported SYSROF relocation value")
    kind, index, constant = stack[0]
    return end + 1, (address, (kind, index), constant & 0xffffffff)


def parse(module, resident=False):
    name, sections, imports, exports = None, [], [], []
    import_table, export_table, current = bytearray(), bytearray(), 0
    for kind, payload in records(module):
        if kind == 0x04:
            name = payload[0x1d:0x1d + payload[0x1c]].decode("latin1")
        elif kind in (0x06, 0x07):
            continue
        elif kind == 0x08:
            size, align = struct.unpack_from(">II", payload, 5)
            section = payload[17:17 + payload[16]].decode("latin1")
            if not resident:
                section = SECTION_NAMES.get(section, section)
            elif section == "P" and align in (8, 16):
                section += str(align)
            sections.append(dict(name=section, size=size, align=max(1, align), data=bytearray(size), relocations=[]))
        elif kind == 0x0c:
            import_table.extend(payload)
        elif kind == 0x14:
            export_table.extend(payload)
        elif kind == 0x1a:
            current, = struct.unpack(">I", payload)
        elif kind == 0x1c and payload[0] == 0x80:
            offset, count = struct.unpack_from(">IB", payload, 1)
            if len(payload) != 6 + count or offset + count > sections[current]["size"]:
                raise ValueError("Unexpected SYSROF data record")
            sections[current]["data"][offset:offset + count] = payload[6:]
        elif kind == 0x1c and payload[0] == 0xc0:
            offset, count, length = struct.unpack_from(">IIB", payload, 1)
            if len(payload) != 10 + length or offset + count * length > sections[current]["size"]:
                raise ValueError("Unexpected SYSROF fill record")
            sections[current]["data"][offset:offset + count * length] = payload[10:] * count
        elif kind == 0x20:
            offset = 0
            while offset < len(payload):
                offset, entry = relocation(payload, offset, current if resident else None)
                sections[current]["relocations"].append(entry)
        else:
            raise ValueError("Unsupported SYSROF record 0x%02x" % kind)
    if name is None:
        raise ValueError("SYSROF module has no header")
    offset = 0
    while offset < len(import_table):
        if import_table[offset] != 0xc0:
            raise ValueError("Unexpected SYSROF import entry")
        length = import_table[offset + 1]
        imports.append(import_table[offset + 2:offset + 2 + length].decode("latin1"))
        offset += 2 + length
    offset = 0
    while offset < len(export_table):
        section, attribute, value, length = struct.unpack_from(">BBIB", export_table, offset + 1)
        exports.append((export_table[offset + 8:offset + 8 + length].decode("latin1"), section, value, attribute))
        offset += 8 + length
    return name, sections, imports, exports


def section_header(name, kind, flags, offset, size, link=0, info=0, align=1, entsize=0):
    return struct.pack("<10I", name, kind, flags, 0, offset, size, link, info, align, entsize)


def string(table, text):
    offset = len(table)
    table.extend(text.encode("latin1") + b"\0")
    return offset


def pad(body, align):
    while len(body) % align:
        body.append(0)


def elf_object(module, resident=False):
    name, sections, imports, exports = parse(module, resident)
    body, headers = bytearray(52), [bytes(40)]
    shstr, strtab = bytearray(b"\0"), bytearray(b"\0")
    symbols = [bytes(16), struct.pack("<3IBBH", string(strtab, name + ".c"), 0, 0, 4, 0, 0xfff1)]
    for number in range(len(sections)):
        symbols.append(struct.pack("<3IBBH", 0, 0, 0, 3, 0, number + 1))
    first_global = len(symbols)
    for symbol, section, value, attribute in exports:
        kind = 2 if sections[section]["name"].startswith("P") and attribute == 0 else 0
        symbols.append(struct.pack("<3IBBH", string(strtab, symbol), value, 0, 0x10 | kind, 0, section + 1))
    first_import = len(symbols)
    for symbol in imports:
        symbols.append(struct.pack("<3IBBH", string(strtab, symbol), 0, 0, 0x10, 0, 0))
    relocations = []
    for number, section in enumerate(sections):
        bss = section["name"].startswith("B")
        rela = bytearray()
        for address, (kind, index), constant in section["relocations"]:
            struct.pack_into("<I", section["data"], address, (struct.unpack_from("<I", section["data"], address)[0] + constant) & 0xffffffff)
            symbol = (2 if kind == "section" else first_import) + index
            relocation_type = 2 if kind == "relative" else 1  # R_SH_REL32 or R_SH_DIR32
            rela.extend(struct.pack("<IIi", address, symbol << 8 | relocation_type, 0))
        pad(body, section["align"])
        offset = len(body)
        if not bss:
            body.extend(section["data"])
        flags = 6 if section["name"].startswith("P") else 3
        headers.append(section_header(string(shstr, section["name"]), 8 if bss else 1, flags, offset, section["size"], align=section["align"]))
        if rela:
            relocations.append((number, rela))
    symtab = len(headers) + len(relocations)
    for number, rela in relocations:
        pad(body, 4)
        headers.append(section_header(string(shstr, ".rela" + sections[number]["name"]), 4, 0, len(body), len(rela), symtab, number + 1, 4, 12))
        body.extend(rela)
    symbol_table = b"".join(symbols)
    pad(body, 4)
    headers.append(section_header(string(shstr, ".symtab"), 2, 0, len(body), len(symbol_table), symtab + 1, first_global, 4, 16))
    body.extend(symbol_table)
    headers.append(section_header(string(shstr, ".strtab"), 3, 0, len(body), len(strtab)))
    body.extend(strtab)
    shstrndx = len(headers)
    shstr_name = string(shstr, ".shstrtab")
    headers.append(section_header(shstr_name, 3, 0, len(body), len(shstr)))
    body.extend(shstr)
    pad(body, 4)
    shoff = len(body)
    body.extend(b"".join(headers))
    struct.pack_into("<16sHHIIIIIHHHHHH", body, 0, b"\x7fELF\x01\x01\x01", 1, 42, 1, 0, 0, shoff, 0, 52, 0, 0, 40, len(headers), shstrndx)
    return name, bytes(body)


def archive(objects):
    names, entries = bytearray(), []
    for name, data in objects:
        member = name + ".obj/"
        if len(member) > 16:
            entries.append(("/%d" % len(names), data))
            names.extend(member.encode("latin1") + b"\n")
        else:
            entries.append((member, data))
    out = bytearray(b"!<arch>\n")
    for name, data in ([("//", bytes(names))] if names else []) + entries:
        out.extend(b"%-16s%-12d%-6d%-6d%-8s%-10d`\n" % (name.encode("latin1"), 0, 0, 0, b"644", len(data)))
        out.extend(data)
        if len(data) & 1:
            out.extend(b"\n")
    return bytes(out)


def resident_objects(objects_file, libraries, ranlib, output):
    output.parent.mkdir(parents=True, exist_ok=True)
    inputs = []
    seen = set()
    for path in objects_file.read_text().splitlines():
        source = Path(path)
        name, contents = elf_object(source.read_bytes(), resident=True)
        prefix = "sdk" if source.parent.parent.name == "layout" else "game"
        filename = f"{prefix}.{name}.o"
        if filename in seen or Path(filename).name != filename:
            raise ValueError(f"Invalid or duplicate module name: {name}")
        seen.add(filename)
        (output.parent / filename).write_bytes(contents)
        inputs.append(filename)
    inputs.append("--start-group")
    for index, path in enumerate(libraries):
        filename = f"{index}-{path.stem}.a"
        obj = output.parent / filename
        obj.write_bytes(archive(elf_object(m, resident=True) for m in library_modules(path.read_bytes())))
        subprocess.run([ranlib, obj], check=True)
        inputs.append(filename)
    inputs.append("--end-group")
    output.write_text("\n".join(inputs) + "\n")


def main():
    parser = argparse.ArgumentParser(description="Convert a Hitachi SYSROF library into a GNU archive of SuperH ELF objects.")
    parser.add_argument("library", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--resident", action="store_true", help="Convert an SHC object list and its link libraries")
    parser.add_argument("--library", dest="libraries", action="append", type=Path, default=[])
    parser.add_argument("--ranlib", default="sh4-elf-ranlib")
    args = parser.parse_args()
    try:
        if args.resident:
            resident_objects(args.library, args.libraries, args.ranlib, args.output)
            return 0
        objects = []
        for module in library_modules(args.library.read_bytes()):
            try:
                objects.append(elf_object(module))
            except ValueError as error:
                print("[sysrof] %s: skipped a module: %s" % (args.library.name, error), file=sys.stderr)
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_bytes(archive(objects))
        return 0
    except (OSError, ValueError, KeyError, IndexError, struct.error) as error:
        parser.exit(2, "[sysrof] %s\n" % error)


if __name__ == "__main__":
    sys.exit(main())
