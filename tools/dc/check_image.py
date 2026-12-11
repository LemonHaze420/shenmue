#!/usr/bin/env python3
"""Compare the function rows of a Dreamcast executable and classify the bytes around them."""

import bisect
import collections
import re

ROW = re.compile(r"(\S+) = (0x[0-9a-fA-F]+); // type:(func|data) size:(0x[0-9a-fA-F]+)")
PAD = (b"\x09\x00", b"\x00\x00")
SEGMENT = 0x1FFFFFFF
CLASSES = ("raw_exact", "trimmed_exact", "relocated_only", "unverified_addresses", "different")


def read_symbols(path):
    rows = []
    for line in path.read_text().splitlines():
        match = ROW.fullmatch(line.strip())
        if match:
            rows.append((match[1], int(match[2], 16), int(match[4], 16), match[3]))
    return rows


def generated(name, address):
    return name == "FUN_%08x" % address


def trim(blob):
    while len(blob) >= 2 and blob[-2:] in PAD:
        blob = blob[:-2]
    return blob


def ram(value):
    return 0x0C000000 <= value & SEGMENT < 0x0D000000


class Side:
    """One image and the symbols that name its addresses."""

    def __init__(self, image, base, symbols, key=str, data=frozenset()):
        self.image, self.base, self.spans, self.data = image, base, {}, data
        for address, size, name in symbols:
            span = self.spans.setdefault(address & SEGMENT, [0, set()])
            span[0] = max(span[0], size)
            if name:
                span[1].add(key(name))
        self.starts = sorted(self.spans)

    def read(self, address, size):
        offset = address - self.base
        return self.image[offset:offset + size] if 0 <= offset else b""

    def value(self, address, size):
        blob = self.read(address, size)
        return int.from_bytes(blob, "little") if len(blob) == size else None

    def find(self, value):
        value &= SEGMENT
        index = bisect.bisect_right(self.starts, value) - 1
        if index >= 0:
            start = self.starts[index]
            size, names = self.spans[start]
            limit = start + size if size else self.starts[index + 1] if index + 1 < len(self.starts) else start + 1
            if value < limit:
                return start, value - start, names
        return value, 0, frozenset()


def walk(start, blob, data=frozenset()):
    code, slots = [], set()
    for offset in range(0, len(blob) - 1, 2):
        if offset in slots or start + offset in data:
            continue
        word = blob[offset] | blob[offset + 1] << 8
        target = None
        if word >> 12 == 0xD or word >> 8 == 0xC7:
            target = ((start + offset) & ~3) + 4 + (word & 0xFF) * 4 - start
            slots.update((target, target + 2))
        elif word >> 12 == 0x9:
            target = offset + 4 + (word & 0xFF) * 2
            slots.add(target)
        elif word >> 12 in (0xA, 0xB):
            displacement = word & 0xFFF
            target = offset + 4 + (displacement - 0x1000 if displacement & 0x800 else displacement) * 2
        code.append((offset, word, target))
    return code


class Checker:
    def __init__(self, reference, candidate):
        self.reference, self.candidate = reference, candidate
        self.votes = collections.defaultdict(collections.Counter)

    def relate(self, expected, actual, moved):
        if expected is None or actual is None or not ram(expected) or not ram(actual):
            return False
        native, ours = self.reference.find(expected), self.candidate.find(actual)
        origin = (expected & SEGMENT) - ours[1]
        if native[2] and ours[2]:
            if native[0] != origin or not native[2] & ours[2]:
                return False
            if moved is not None:
                moved.append(None)
        elif moved is not None:
            self.votes[ours[0]][origin] += 1
            moved.append((ours[0], origin))
        return True

    def row(self, address, size, at, length):
        expected, actual = self.reference.read(address, size), self.candidate.read(at, length)
        if trim(expected) == trim(actual):
            return "raw_exact" if self.candidate.read(at, size) == expected else "trimmed_exact"
        native, ours, moved = walk(address, expected, self.reference.data), walk(at, actual, self.candidate.data), []
        for code in (native, ours):
            while code and code[-1][1] in (0x0009, 0x0000):
                code.pop()
        if len(native) != len(ours):
            return "different"
        for (_, word, target), (_, mine, landing) in zip(native, ours):
            kind = word >> 12
            if (kind in (0xD, 0x9) or word >> 8 == 0xC7) and word >> 8 == mine >> 8:
                width = 2 if kind == 0x9 else 4
                first, second = self.reference.value(address + target, width), self.candidate.value(at + landing, width)
                if first != second and (kind != 0xD or not self.relate(first, second, moved)):
                    return "different"
                if first == second and word != mine:
                    moved.append(None)
            elif kind in (0xA, 0xB) and kind == mine >> 12 and not 0 <= target < size and not 0 <= landing < length:
                if (word != mine or address != at) and not self.relate(address + target, at + landing, moved if word != mine else None):
                    return "different"
            elif word != mine:
                return "different"
        return moved

    def settle(self, moved):
        verified = True
        for anchor, origin in filter(None, moved):
            counter = self.votes[anchor]
            best, count = counter.most_common(1)[0]
            if best != origin or count * 2 <= sum(counter.values()):
                return "different"
            verified = verified and count > 1
        return "relocated_only" if verified else "unverified_addresses"


def check(reference, candidate, rows, locate, scopes):
    """Classify every function row; locate() gives our address and size, or the reason a row has none."""
    checker, pending = Checker(reference, candidate), []
    for name, address, size, kind in rows:
        if kind != "func":
            continue
        place = locate(name, address, size)
        state = place if isinstance(place, str) else checker.row(address, size, place[0], place[1]) if size else "unsized"
        pending.append([name, address, size, None if isinstance(place, str) else place[0], state])
    totals = {scope: collections.Counter() for scope in scopes}
    for entry in pending:
        if isinstance(entry[4], list):
            entry[4] = checker.settle(entry[4])
        for scope, (low, high) in scopes.items():
            if low <= entry[1] < high:
                totals[scope]["total"] += 1
                totals[scope][entry[4]] += 1
    report = {}
    for scope, counts in totals.items():
        total, exact = counts["total"], counts["raw_exact"] + counts["trimmed_exact"]
        summary = {"total": total, "raw_exact": counts["raw_exact"], "trimmed_exact": exact}
        summary.update((name, counts[name]) for name in CLASSES[2:])
        summary.update((name, counts[name]) for name in sorted(counts) if name not in CLASSES and name != "total")
        for name, value in (("raw_exact", counts["raw_exact"]), ("trimmed_exact", exact), ("relocated", exact + counts["relocated_only"])):
            summary[name + "_percent"] = round(100 * value / total, 2) if total else 0.0
        report[scope] = summary
    report["meaning"] = ("raw_exact: every byte of the row; trimmed_exact: also rows equal once trailing NOP and zero padding is dropped; "
                         "relocated_only: the same instructions and literal values, differing only in literal-pool distance, in branch targets "
                         "and addresses that name the same symbol on both sides, or in data addresses that every use agrees on at least twice; "
                         "addresses are compared without their memory-mirror bits; "
                         "unverified_addresses: as relocated_only, with a data address used once; relocated_percent: trimmed_exact plus relocated_only")
    return report, pending


def byte_classes(reference, candidate, base, sections, rows):
    """Count image bytes by owner: function rows, and outside them data, constant pools, padding and unowned bytes."""
    names = ("unowned", "functions", "constant_pools", "padding", "data")
    kinds = bytearray(len(reference))
    code = []
    for section in sections:
        start, end = max(section["start"] - base, 0), min(section["end"] - base, len(reference))
        if section["kind"] == "data" and start < end:
            kinds[start:end] = bytes((4,)) * (end - start)
        elif section["kind"] == "code":
            code.append((start, end))
    bodies = []
    for name, address, size, kind in rows:
        for start, end in code:
            low, high = max(address - base, start), min(address - base + size, end)
            if kind == "func" and low < high:
                kinds[low:high] = bytes((1,)) * (high - low)
                bodies.append((low, high))
    for low, high in bodies:
        for offset, word, target in walk(base + low, reference[low:high]):
            width = 0 if target is None or word >> 12 in (0xA, 0xB) else 2 if word >> 12 == 0x9 else 4
            for index in range(low + target, low + target + width) if width and target >= high - low else ():
                if index < len(kinds) and not kinds[index]:
                    kinds[index] = 2
    for match in re.finditer(b"\x00+", bytes(kinds)):
        start, end = match.span()
        gap = reference[start:end]
        words = start % 2 == 0 and all(gap[index:index + 2] in PAD for index in range(0, len(gap), 2))
        if words or not any(gap):
            kinds[start:end] = bytes((3,)) * (end - start)
    equal = bytes(kind if first == second else 255 for kind, first, second in zip(kinds, reference, candidate))
    return {name: {"bytes": kinds.count(index), "equal": equal.count(index)} for index, name in enumerate(names)}


def inspect(reference, candidate, native, rows, named, locate, key=str, data=frozenset()):
    """The row report, the rows themselves and the byte classes of a candidate laid out like its reference."""
    scopes = {"functions": (0, 1 << 32)}
    if "game" in native:
        scopes["game_functions"] = (native["game"]["start"], native["game"]["end"])
    known = [(address, size, None if generated(name, address) else name) for name, address, size, _ in rows]
    report, pending = check(Side(reference, native["base"], known, key), Side(candidate, native["base"], named, key, data), rows, locate, scopes)
    return report, pending, byte_classes(reference, candidate, native["base"], native["sections"], rows)


def write_rows(path, pending):
    lines = ["name\taddress\tsize\tours\tclass\n"]
    for name, address, size, at, state in pending:
        lines.append("%s\t%08x\t%d\t%s\t%s\n" % (name, address, size, "" if at is None else "%08x" % at, state))
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes("".join(lines).encode())
