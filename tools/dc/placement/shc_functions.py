#!/usr/bin/env python3
"""Read an SHC build and place its functions at their original addresses over an original 1ST_READ.BIN."""

import bisect
import collections
import hashlib
from pathlib import Path
import re
import struct

from check_image import generated, trim

BASE = 0x8C010000


def parse_map(text):
    sections, symbols, section = [], {}, None
    pattern = r"^(\S+)?[ \t]+H'([0-9A-F]{8})[ \t]+-[ \t]+H'([0-9A-F]{8})[ \t]+H'[0-9A-F]{8}[ \t]*\r?\n[ \t]+(\S+)"
    for match in re.finditer(pattern, text, re.M):
        if match[1]:
            section = match[1]
        sections.append((int(match[2], 16), int(match[3], 16) + 1, section, match[4]))
    for match in re.finditer(r"^(_\S+)[ \t]*\r?\n?[ \t]+H'([0-9A-F]{8})[ \t]+(ENT|DAT)", text, re.M):
        symbols[match[1]] = int(match[2], 16)
    return sections, symbols


def unwrap(text):
    return re.sub(r"(?m)^((?:\S+)?\s+[0-9A-F]{8}\s+\S+:)[ \t]*\r?\n(?:(?:[ \t\f]*|\f?SH SERIES.*|SCT OFFSET.*)\r?\n)*?[ \t]+(; function: \S+)",
                  r"\1  \2", text)


def parse_listing(text):
    functions, relocations, instructions, labels, literals, section = [], set(), set(), [], set(), None
    for line in unwrap(text).splitlines():
        match = re.match(r"^(\S+)?\s+([0-9A-F]{8})\s", line)
        if match and match[1]:
            section = match[1]
        match = re.match(r"^(?:\S+)?\s+([0-9A-F]{8})\s+(_\S+):", line)
        if match:
            labels.append((section, int(match[1], 16), match[2]))
        if section != "P":
            continue
        match = re.match(r"^(?:\S+)?\s+([0-9A-F]{8})\s+\S*:\s+; function: (\S+)", line)
        if match:
            functions.append([int(match[1], 16), match[2], int(match[1], 16)])
            continue
        match = re.match(r"^\s+([0-9A-F]{8})\s+(<[0-9A-F]+>|[0-9A-F]+)\s+(?:\S+:\s+)?(\S+)", line)
        if not match or not functions:
            continue
        offset, code, mnemonic = int(match[1], 16), match[2], match[3]
        if mnemonic.startswith("."):
            length = 4 if code.startswith("<") else len(code) // 2
            literals.update(range(offset & ~1, offset + length, 2))
            if code.startswith("<"):
                relocations.add(offset)
        else:
            length = 2
            instructions.add(offset)
        functions[-1][2] = max(functions[-1][2], offset + length)
    return functions, relocations, instructions, labels, literals


def units(build):
    result = {}
    for line in (build / "sources.tsv").read_text().splitlines():
        source, output = line.split("\t")
        result["u" + hashlib.sha256(source.encode()).hexdigest()[:16]] = (source, Path(output))
    return result


def tables(rows):
    pairs, sizes = {}, {}
    for name, address, size, kind in rows:
        if kind == "func":
            if not generated(name, address):
                pairs.setdefault(name, address)
            if size:
                sizes[address] = size
    starts = sorted(set(sizes) | set(pairs.values()))
    for index, address in enumerate(starts[:-1]):
        if sizes.get(address, 3) <= 2:
            sizes[address] = min(starts[index + 1] - address, 4096)
    return pairs, sizes


def branch(word, pc):
    top = word >> 12
    if top in (0xA, 0xB):
        disp = word & 0xFFF
        disp -= 0x1000 if disp & 0x800 else 0
        return "far", pc + 4 + disp * 2
    if word & 0xF900 == 0x8900:
        disp = word & 0xFF
        disp -= 0x100 if disp & 0x80 else 0
        return "near", pc + 4 + disp * 2
    if top == 0xD or word >> 8 == 0xC7:
        return "long", (pc & ~3) + 4 + (word & 0xFF) * 4
    if top == 0x9:
        return "word", pc + 4 + (word & 0xFF) * 2
    return None, None


class Placer:
    def __init__(self, build, reference, pairs, sizes):
        self.build, self.reference, self.pairs, self.sizes = build, reference, pairs, sizes
        self.ours = (build / "1ST_READ.BIN").read_bytes()
        self.sections, self.symbols = parse_map((build / "shenmue1_dc.map").read_text(errors="replace"))
        self.functions, self.relocated, self.instructions, self.labels, self.literals = [], set(), set(), [], set()
        known = units(build)
        starts = {(module, section): start for start, _, section, module in self.sections}
        for start, end, _, module in [s for s in self.sections if s[2] == "P"]:
            entry = known.get(module)
            listing = entry[1].with_suffix(".lst") if entry else None
            if listing and listing.is_file():
                offsets, relocations, instructions, labels, literals = parse_listing(listing.read_text(errors="replace"))
                self.relocated.update(start + offset for offset in relocations)
                self.literals.update(start + offset for offset in literals)
                self.instructions.update(start + offset for offset in instructions)
                for offset, name, content in offsets:
                    self.functions.append((start + offset, start + content, name if name.startswith("_") else "_" + name, module))
                self.labels.extend((starts[module, section] + offset, name) for section, offset, name in labels if (module, section) in starts)
            else:
                found = sorted((address, name) for name, address in self.symbols.items() if start <= address < end)
                for index, (address, name) in enumerate(found):
                    limit = found[index + 1][0] if index + 1 < len(found) else end
                    self.functions.append((address, limit, name, None))
        self.functions.sort()
        self.starts = [f[0] for f in self.functions]
        self.byname = {}
        for function in self.functions:
            self.byname.setdefault(function[2], function)
        self.point, self.delta, self.prefix, self.safe = {}, {}, 0x8C, False
        self.span, self.grouped, self.atoms = {}, set(), {}
        self.data_spans, self.data_starts = [], []

    def named(self):
        """Every address this build can name: functions with their extents, then labels and section starts."""
        symbols = [(start, end - start, name) for start, end, name, _ in self.functions]
        symbols.extend((address, 0, name) for name, address in self.symbols.items())
        symbols.extend((address, 0, name) for address, name in self.labels)
        symbols.extend((start, 0, None) for start, _, _, _ in self.sections)
        return symbols

    def extents(self):
        """Address and size of every function, counting the linker's code symbols that no listing describes."""
        table = {}
        code = sorted(section[:2] for section in self.sections if section[2] == "P")
        edges = sorted(set(self.starts) | set(self.symbols.values()) | {end & ~1 for _, end in code})
        for start, end, name, _ in self.functions:
            table.setdefault(name, (start, min(end, edges[bisect.bisect_right(edges, start)]) - start))
        for name, address in self.symbols.items():
            index = bisect.bisect_right(code, (address, 1 << 32)) - 1
            if name not in table and index >= 0 and address < code[index][1]:
                table[name] = (address, edges[bisect.bisect_right(edges, address)] - address)
        return table

    def load_data(self, rows):
        ordered = sorted(set(self.symbols.values()) | {s[1] for s in self.sections})
        spans = []
        for name, address, _, kind in rows:
            if kind != "data" or name not in self.symbols:
                continue
            start = self.symbols[name]
            index = bisect.bisect_right(ordered, start)
            end = ordered[index] if index < len(ordered) else start + 4
            spans.append((start, end, address))
        spans.sort()
        self.data_spans, self.data_starts = spans, [s[0] for s in spans]

    def word(self, address):
        return struct.unpack_from("<I", self.ours, address - BASE)[0]

    def owner(self, address):
        index = bisect.bisect_right(self.starts, address) - 1
        if index >= 0 and address < self.functions[index][1]:
            return self.functions[index]
        return None

    def region(self, address):
        for section in self.sections:
            if section[0] <= address < section[1]:
                return section
        return None

    def translate(self, value):
        if value in self.point:
            return self.point[value]
        function = self.owner(value)
        if function and function[2] in self.pairs:
            return ((self.pairs[function[2]] + value - function[0]) & 0x00FFFFFF) | (self.prefix << 24)
        index = bisect.bisect_right(self.data_starts, value) - 1
        if index >= 0 and value < self.data_spans[index][1]:
            start, _, retail = self.data_spans[index]
            return ((retail + value - start) & 0x00FFFFFF) | (value & 0xFF000000)
        section = self.region(value)
        if section and section in self.delta:
            return value + self.delta[section]
        return None

    def slot(self, name):
        function = self.byname[name]
        address = self.pairs[name]
        size = self.span.get(name, self.sizes.get(address))
        ours = self.ours[function[0] - BASE:function[1] - BASE]
        if function[3] is None:
            ours = trim(ours)
        return function, address, size, ours

    def padding(self, address, start, end):
        tail = self.reference[address - BASE + start:address - BASE + end]
        return all(tail[i:i + 2] in (b"\x09\x00", b"\x00\x00") for i in range(0, len(tail) - 1, 2))

    def loads(self, data, base, instructions=None):
        order, seen, offset, limit = [], set(), 0, len(data)
        while offset + 2 <= limit:
            if instructions is None or base + offset in instructions:
                word = struct.unpack_from("<H", data, offset)[0]
                if word >> 12 == 0xD:
                    target = ((base + offset) & ~3) + 4 + (word & 0xFF) * 4 - base
                    if instructions is None and offset < target < limit:
                        limit = target
                    if target not in seen:
                        seen.add(target)
                        order.append(target)
            offset += 2
        return order

    def vote(self):
        points, regions, prefix = collections.defaultdict(collections.Counter), collections.defaultdict(collections.Counter), collections.Counter()
        reference = lambda at: struct.unpack_from("<I", self.reference, at - BASE)[0] if 0 <= at - BASE <= len(self.reference) - 4 else None
        address_like = lambda v: v is not None and (0x0C000000 <= v < 0x0D000000 or 0x8C000000 <= v < 0x8D000000)
        entry = set(self.sizes)
        for name in self.pairs:
            if name not in self.byname:
                continue
            function, address, size, ours = self.slot(name)
            if not size or function[3] is None:
                continue
            mine = [t for t in self.loads(ours, function[0], self.instructions) if function[0] + t in self.relocated]
            if len(ours) <= size and self.padding(address, len(ours), size):
                rows = [(self.word(function[0] + t), reference(address + t), 3) for t in mine]
            else:
                theirs = [v for v in (reference(address + t) for t in self.loads(self.reference[address - BASE:address - BASE + size], address)) if address_like(v)]
                if len(theirs) != len(mine) or not mine:
                    continue
                rows = [(self.word(function[0] + t), v, 1) for t, v in zip(mine, theirs)]
            for ours_value, original_value, weight in rows:
                if not address_like(original_value):
                    continue
                section = self.region(ours_value)
                if section is not None and section[2] not in ("P", "PSG") and (original_value | 0x80000000) in entry:
                    continue
                points[ours_value][original_value] += weight
                owner = self.owner(ours_value)
                if owner and owner[2] in self.pairs and owner[0] == ours_value:
                    prefix[original_value >> 24] += weight
                if section and section[2] != "P":
                    regions[section][original_value - ours_value] += weight
        for value, counter in points.items():
            best, count = counter.most_common(1)[0]
            if count * 2 > sum(counter.values()):
                self.point[value] = best
        for section, counter in regions.items():
            delta, count = counter.most_common(1)[0]
            if count * 4 >= sum(counter.values()) * 3:
                self.delta[section] = delta
        self.prefix = prefix.most_common(1)[0][0] if prefix else 0x8C

    def build_function(self, name, image):
        function, address, size, ours = self.slot(name)
        if not size:
            return None, "no_size", []
        if function[3] is None:
            return None, "no_listing", []
        if len(ours) > size:
            return None, "overflow", []
        data, deps, moved_pool = bytearray(ours), [], {}
        start, end = function[0], function[0] + len(ours)
        offset = 0
        while offset < len(ours):
            at = start + offset
            if at in self.relocated and offset + 4 <= len(ours):
                value = self.translate(self.word(at))
                if value is None:
                    return None, "unresolved", []
                struct.pack_into("<I", data, offset, value)
                offset += 4
                continue
            word = struct.unpack_from("<H", ours, offset)[0]
            kind, target = branch(word, at) if at in self.instructions else (None, None)
            if kind and not start <= target < end:
                if kind in ("long", "word"):
                    width = 4 if kind == "long" else 2
                    needed = self.ours[target - BASE:target - BASE + width]
                    if target in self.relocated:
                        value = self.translate(self.word(target))
                        if value is None:
                            return None, "unresolved", []
                        needed = struct.pack("<I", value)
                    there = address + target - start
                    if image[there - BASE:there - BASE + width] == needed:
                        deps.append((there, needed))
                    else:
                        if target not in moved_pool:
                            slot = (len(data) + width - 1) & ~(width - 1) if width == 2 else ((address + len(data) + 3) & ~3) - address
                            if slot + width > size:
                                return None, "outside_pool", []
                            data.extend(bytes((9, 0)) * ((slot - len(data)) // 2))
                            data.extend(needed)
                            moved_pool[target] = slot
                        new_target = address + moved_pool[target]
                        disp = (new_target - ((address + offset) & ~3) - 4) // 4 if width == 4 else (new_target - (address + offset) - 4) // 2
                        if not 0 <= disp <= 255:
                            return None, "outside_pool", []
                        struct.pack_into("<H", data, offset, (word & 0xFF00) | disp)
                    offset += 2
                    continue
                moved = self.translate(target)
                if moved is None:
                    return None, "unresolved_branch", []
                disp = ((moved & 0x00FFFFFF) - ((address + offset + 4) & 0x00FFFFFF)) // 2
                bits = 12 if kind == "far" else 8
                if not -(1 << (bits - 1)) <= disp < (1 << (bits - 1)):
                    return None, "branch_range", []
                word = (word & ~((1 << bits) - 1)) | (disp & ((1 << bits) - 1))
                struct.pack_into("<H", data, offset, word)
            offset += 2
        return bytes(data), "placed", deps

    def place(self):
        image = bytearray(self.reference)
        status, placed, protected, states = collections.Counter(), {}, {}, {}
        self.placed_synth = {}
        for name in sorted(self.pairs, key=lambda n: self.pairs[n]):
            if name not in self.byname:
                status["not_in_build"] += 1
                states[name] = "not_in_build"
                continue
            if name in self.grouped:
                continue
            data, state, deps = self.build_function(name, image)
            if data is not None and self.safe and not self.layout_only(name, self.pairs[name], data, image):
                data, state = None, "unsafe"
            if data is not None:
                address = self.pairs[name]
                if any(protected.get(address + i, data[i]) != data[i] for i in range(len(data))):
                    data, state = None, "conflict"
            status[state] += 1
            states[name] = state
            if data is not None:
                image[address - BASE:address - BASE + len(data)] = data
                placed[address] = (name, len(data))
                if name.startswith("@"):
                    self.placed_synth[name] = True
                for member, member_address in self.atoms.get(name, []):
                    placed[member_address] = (member, self.sizes.get(member_address, 0))
                for there, needed in deps:
                    for i, byte in enumerate(needed):
                        protected[there + i] = byte
        return bytes(image), status, placed, states

    def layout_only(self, name, address, data, image=None):
        function = self.byname[name]
        image = self.reference if image is None else image

        def fetch(source, at, width):
            offset = at - address
            if source is data and 0 <= offset <= len(data) - width:
                return bytes(data[offset:offset + width])
            source = image if source is data else source
            return bytes(source[at - BASE:at - BASE + width])

        for offset in range(0, len(data) - 1, 2):
            mine, theirs = data[offset:offset + 2], self.reference[address - BASE + offset:address - BASE + offset + 2]
            if function[0] + offset not in self.instructions:
                if mine != theirs:
                    return False
                continue
            word = mine[0] | mine[1] << 8
            kind, target = branch(word, address + offset)
            if kind in ("long", "word"):
                if mine[1] != theirs[1]:
                    return False
                original = theirs[0] | theirs[1] << 8
                _, source = branch(original, address + offset)
                width = 4 if kind == "long" else 2
                if fetch(data, target, width) != fetch(self.reference, source, width):
                    return False
            elif mine != theirs:
                return False
        return self.padding(address, len(data), self.sizes[address])


def place(build, reference, rows, safe=False, extend_pool=False, atoms=None):
    """Returns the placed image, the placer, the status counts, the placed rows and the state of every named row."""
    pairs, sizes = tables(rows)
    placer = Placer(build, reference, pairs, sizes)
    placer.safe = safe
    placer.load_data(rows)
    placer.vote()
    if extend_pool:
        starts = sorted(set(sizes) | set(pairs.values()))
        for name, address in pairs.items():
            index = bisect.bisect_right(starts, address)
            if index < len(starts):
                placer.span[name] = starts[index] - address
    for atom in atoms or ():
        if atom["state"] != "clean" or len(atom["members"]) < 2:
            continue
        names = ["_" + m["name"] for m in atom["members"]]
        if any(n not in placer.byname for n in names):
            continue
        first, last = placer.byname[names[0]], placer.byname[names[-1]]
        synthetic = "@" + atom["start"]
        placer.byname[synthetic] = (first[0], last[1], synthetic, first[3])
        address = int(atom["start"], 16) | 0x80000000
        pairs[synthetic] = address
        placer.span[synthetic] = (int(atom["end"], 16) | 0x80000000) - address
        placer.grouped.update(names)
        placer.atoms[synthetic] = [(n, int(m["address"], 16) | 0x80000000) for n, m in zip(names, atom["members"])]
    image, status, placed, states = placer.place()
    failed = [name for name in placer.atoms if placer.atoms[name][0][1] not in placed or placed[placer.atoms[name][0][1]][0] != placer.atoms[name][0][0] or placer.placed_synth.get(name) is None]
    if failed:
        for name in failed:
            placer.grouped.difference_update(member for member, _ in placer.atoms.pop(name))
            del pairs[name]
        image, status, placed, states = placer.place()
    status["atoms_placed"] = len(placer.atoms)
    return image, placer, status, placed, states
