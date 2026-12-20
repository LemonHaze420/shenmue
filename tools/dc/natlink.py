#!/usr/bin/env python3
"""Measure how far the unplaced S2 link lines up with the original image, without changing the build."""

import argparse
import bisect
import json
from pathlib import Path
import re
import struct

import yaml

from match_image import Elf, reference_bytes


SYMBOL = re.compile(r"(\S+) = (0x[0-9a-fA-F]+); // type:(func|data) size:(0x[0-9a-fA-F]+)")
PLACEHOLDER = re.compile(r"^(FUN|DAT|LAB|PTR|UNK|switchD|caseD)_")
RELA = struct.Struct("<IIi")
RELOCATION_SIZE = {1: 4, 2: 4, 3: 2, 4: 2, 5: 2, 6: 2, 7: 2, 8: 2, 9: 2, 25: 2, 26: 4, 33: 1}


def norm(name):
    name = re.sub(r"\d+_GLOBAL_\.N\.(?:[A-Za-z0-9_.]*?_)?src_", "_GLOBAL_.N.src_", name)
    return re.sub(r"(_GLOBAL_\.N\.src_[A-Za-z0-9_]*?\.cpp)[A-Za-z0-9]{6}", r"\1XXXXXX", name)


def map_sections(path):
    rows, pending = [], None
    for line in path.read_text().splitlines():
        match = re.match(r"^ (\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$", line)
        if match:
            rows.append((int(match[2], 16), int(match[3], 16), match[1], match[4]))
            continue
        match = re.match(r"^ (\S+)$", line)
        if match:
            pending = match[1]
            continue
        match = re.match(r"^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$", line)
        if match and pending:
            rows.append((int(match[1], 16), int(match[2], 16), pending, match[3]))
        pending = None
    rows = sorted(row for row in rows if row[1])
    return rows, [row[0] for row in rows]


def relocation_mask(elf, base, size):
    mask = bytearray(size)
    for section in elf.sections:
        if section[1] != 4 or not elf.sections[section[7]][2] & 2:
            continue
        data = elf.contents(section)
        for offset in range(0, len(data), RELA.size):
            address, info, _ = RELA.unpack_from(data, offset)
            for index in range(address - base, address - base + RELOCATION_SIZE.get(info & 0xff, 0)):
                if 0 <= index < size:
                    mask[index] = 1
    return mask


def first_difference(original, image, low, end):
    for offset in range(low, end, 4096):
        stop = min(offset + 4096, end)
        if original[offset:stop] != image[offset:stop]:
            return next(index for index in range(offset, stop) if original[index] != image[index])
    return None


def owner(rows, starts, address):
    index = bisect.bisect_right(starts, address) - 1
    if index >= 0 and address < rows[index][0] + rows[index][1]:
        return "%s %s" % (rows[index][2], rows[index][3].split("/")[-1])
    return "-"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--config", type=Path, required=True)
    parser.add_argument("--build-dir", type=Path, required=True)
    parser.add_argument("--reference", type=Path, required=True)
    parser.add_argument("--top", type=int, default=20)
    parser.add_argument("--json", type=Path)
    args = parser.parse_args()
    config = yaml.safe_load(args.config.read_text())
    reference = config["reference"]
    base = reference["base"]
    original = reference_bytes(args.reference, reference)
    image = (args.build_dir / "1ST_READ.BIN").read_bytes()
    elf = Elf((args.build_dir / "shenmue2_dc.elf").read_bytes())
    mask = relocation_mask(elf, base, len(image))
    original_masked, image_masked = bytearray(original), bytearray(image)
    for index in range(min(len(original), len(image))):
        if mask[index]:
            original_masked[index] = image_masked[index] = 0
    ours = {}
    for _, name, symbol in elf.symbols():
        if name and symbol[1]:
            ours.setdefault(norm(name), symbol[1])
    rows, starts = map_sections(args.build_dir / "shenmue2_dc.map")
    native = []
    for line in (args.config.parent / config["symbols"]).read_text().splitlines():
        match = SYMBOL.fullmatch(line.strip())
        if match and not PLACEHOLDER.match(match[1]):
            native.append((int(match[2], 16), int(match[4], 16), match[3], match[1]))
    native.sort()
    game = reference["game"]
    trim = lambda data: re.sub(b"(?:\x09\x00|\x00\x00)+$", b"", data)
    sections = {section["name"]: (section["start"], section["end"]) for section in reference["sections"]}
    result = {"functions": {}, "sections": {}}
    for scope, (low, high) in (("game", (game["start"], game["end"])), ("all", (base, reference["end"]))):
        counts = dict(named=0, linked=0, landed=0, exact=0, masked=0)
        for address, size, kind, name in native:
            if kind != "func" or not low <= address < high:
                continue
            counts["named"] += 1
            linked = ours.get(norm(name))
            if linked is None:
                continue
            counts["linked"] += 1
            if linked != address:
                continue
            counts["landed"] += 1
            offset = address - base
            if trim(original[offset:offset + size]) == trim(image[offset:offset + size]):
                counts["exact"] += 1
            if trim(original_masked[offset:offset + size]) == trim(image_masked[offset:offset + size]):
                counts["masked"] += 1
        result["functions"][scope] = counts
    print("named functions (%s): game window %d named, %d linked, %d at native address, %d byte-identical, %d with relocations masked" % (
        args.config.parent.name, *result["functions"]["game"].values()))
    print("named functions (whole image): %d named, %d linked, %d at native address, %d byte-identical, %d with relocations masked" % tuple(
        result["functions"]["all"].values()))
    for section, (low, high) in sections.items():
        first_byte = first_masked = None
        if section != ".bss":
            end = min(high, base + len(image)) - base
            first_byte = first_difference(original, image, low - base, end)
            first_masked = first_difference(original_masked, image_masked, low - base, end)
            first_byte = None if first_byte is None else base + first_byte
            first_masked = None if first_masked is None else base + first_masked
        landed = dict(symbols=0, exact=0, masked=0)
        divergences, changes, delta, objects = [], [], 0, {}
        in_step, run, best, previous = 0, 0, (0, None), None
        for address, size, kind, name in native:
            if not low <= address < high:
                continue
            linked = ours.get(norm(name))
            if linked is None:
                continue
            if previous is not None and linked - address == previous:
                in_step += 1
                run += 1
                if run > best[0]:
                    best = (run, start)
            else:
                run, start = 0, address
            previous = linked - address
            if linked == address:
                offset = address - base
                landed["symbols"] += 1
                if section != ".bss" and size:
                    landed["exact"] += trim(original[offset:offset + size]) == trim(image[offset:offset + size])
                    landed["masked"] += trim(original_masked[offset:offset + size]) == trim(image_masked[offset:offset + size])
                continue
            entry = dict(name=name, kind=kind, native=address, linked=linked, delta=linked - address, owner=owner(rows, starts, linked))
            item = objects.setdefault(entry["owner"].split(" ")[-1], dict(object=entry["owner"].split(" ")[-1], first_native=address,
                                                                           first_linked=linked, symbols=0))
            item["symbols"] += 1
            if len(divergences) < args.top:
                divergences.append(entry)
            if entry["delta"] != delta and len(changes) < args.top:
                changes.append(entry)
            delta = entry["delta"]
        result["sections"][section] = dict(first_byte=first_byte, first_masked=first_masked, landed=landed,
                                           first_symbol=divergences[0] if divergences else None, in_step=in_step,
                                           longest_run=best[0] + 1 if best[1] is not None else 0, longest_run_start=best[1],
                                           divergences=divergences, delta_changes=changes, objects=list(objects.values())[:args.top])
        print("\n%s %08x-%08x: first differing byte %s (%s with relocations masked); %d named symbols keep their predecessor's offset; "
              "longest such run %d from %s" % (section, low, high, "%08x" % first_byte if first_byte is not None else "none",
                                               "%08x" % first_masked if first_masked is not None else "none", in_step,
                                               best[0] + 1 if best[1] is not None else 0, "%08x" % best[1] if best[1] is not None else "-"))
        print("  named symbols at native address: %d, byte-identical %d, with relocations masked %d" % tuple(landed.values()))
        print("  objects by first misplaced symbol:")
        for item in list(objects.values())[:args.top]:
            print("    %08x -> %08x %5d %s" % (item["first_native"], item["first_linked"], item["symbols"], item["object"]))
        for title, entries in (("first divergences", divergences), ("delta changes", changes)):
            print("  %s:" % title)
            for entry in entries:
                print("    %08x -> %08x %+7d %-4s %-60.60s %s" % (entry["native"], entry["linked"], entry["delta"], entry["kind"], entry["name"],
                                                               entry["owner"]))
    if args.json:
        args.json.write_text(json.dumps(result, indent=2) + "\n")


if __name__ == "__main__":
    main()
