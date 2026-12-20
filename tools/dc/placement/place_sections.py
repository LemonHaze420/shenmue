import bisect, json, re, struct, subprocess, sys
from collections import Counter, defaultdict

BUILD, SYMS, REF, OUT = sys.argv[1:5]
TOOLS = __import__("os").environ["S2_BINUTILS_PREFIX"]
exec(open(__import__("os").path.join(__import__("os").path.dirname(__import__("os").path.abspath(__file__)), "placement_config.py")).read())
R = open(REF, "rb").read()
ELF = BUILD + "/shenmue2_dc.elf"

pat = re.compile(r"(\S+) = (0x[0-9a-fA-F]+); // type:(\w+) size:(0x[0-9a-fA-F]+)")
ANON = re.compile(r"\d+_GLOBAL_\.N\.(?:[A-Za-z0-9_.]*?_)?src_")


SALT = re.compile(r"(_GLOBAL_\.N\.src_[A-Za-z0-9_]*?\.cpp)[A-Za-z0-9]{6}")


def norm(n):
    return SALT.sub(lambda m: m[1] + "XXXXXX", ANON.sub("_GLOBAL_.N.src_", n))


orig = {}
native_data = {}
for line in open(SYMS):
    m = pat.fullmatch(line.strip())
    if m and m[3] == "func":
        orig[norm(m[1])] = (int(m[2], 16), int(m[4], 16))
    elif m and m[3] == "data":
        native_data[norm(m[1])] = (int(m[2], 16), int(m[4], 16))

lines = open(BUILD + "/shenmue2_dc.map").read().splitlines()
start = next(i for i, l in enumerate(lines) if l.startswith("Linker script and memory map"))
secs = []
outsec = None
pend = None
for l in lines[start:]:
    m = re.match(r"^(\.\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)", l) or re.match(r"^(\.\S+)$", l)
    if m and not l.startswith(" "):
        outsec = m[1]
        pend = None
        continue
    m = re.match(r"^ (\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$", l)
    if m and not m[1].startswith("*"):
        secs.append([outsec, m[1], int(m[2], 16), int(m[3], 16), m[4]])
        pend = None
        continue
    m = re.match(r"^ (\S+)$", l)
    if m and not m[1].startswith("*") and "(" not in m[1]:
        pend = m[1]
        continue
    m = re.match(r"^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$", l)
    if m and pend:
        secs.append([outsec, pend, int(m[1], 16), int(m[2], 16), m[3]])
        pend = None
secs = [s for s in secs if s[3] and BASE <= s[2] < HI + 0x1000000]
secs.sort(key=lambda s: s[2])
starts = [s[2] for s in secs]


def owner(v):
    k = bisect.bisect_right(starts, v) - 1
    if k >= 0 and secs[k][2] <= v < secs[k][2] + secs[k][3]:
        return k
    if k >= 0 and v == secs[k][2] + secs[k][3]:
        return k
    return None


ours = {}
for l in subprocess.run([TOOLS + "objdump", "-t", "-w", ELF], capture_output=True, text=True).stdout.splitlines():
    m = re.match(r"^([0-9a-f]{8}) (.{7}) (\S+)\s+([0-9a-f]{8}) (\S+)", l)
    if m and "F" in m[2]:
        ours.setdefault(norm(m[5]), (int(m[1], 16), int(m[4], 16)))

rel = defaultdict(list)
relsym = {}
cur = None
for l in subprocess.run([TOOLS + "readelf", "-r", "-W", ELF], capture_output=True, text=True).stdout.splitlines():
    m = re.match(r"^Relocation section '\.rela(\S+)'", l)
    if m:
        cur = m[1]
        continue
    m = re.match(r"^([0-9a-f]{8})\s+[0-9a-f]+\s+(R_SH_\w+)\s+([0-9a-f]{8})?\s*(\S*)\s*([+-])?\s*([0-9a-f]*)", l)
    if m and cur:
        val = int(m[3] or "0", 16) + (int(m[6], 16) * (-1 if m[5] == "-" else 1) if m[6] else 0)
        rel[int(m[1], 16)].append((m[2], val & 0xFFFFFFFF))
        if m[4] and not m[4].startswith("."):
            relsym[int(m[1], 16)] = int(m[3] or "0", 16)
relk = sorted(rel)

if __import__("os").environ.get("GJ_CHECK_OFFSET", "0") == "1":
    # Explicit function ownership also anchors its native literal references.
    explicit_functions = {}
    for line in open(__import__("os").environ["GJ_DATAPLACE"]):
        fields = line.split()
        if len(fields) >= 2 and fields[0].startswith(".text."):
            explicit_functions[norm("_" + fields[0][6:])] = int(fields[1], 16)
    for section in secs:
        if section[0] == ".text" and section[1].startswith(".text."):
            name = norm("_" + section[1][6:])
            if name in explicit_functions:
                orig[name] = (explicit_functions[name], section[3])


votes = defaultdict(Counter)
items = defaultdict(Counter)
for n, (a, sz) in ours.items():
    if n in orig:
        k = owner(a)
        if k is not None:
            votes[k][orig[n][0] - a] += 100


def trim(b):
    while len(b) >= 2 and b[-2:] in (b"\x09\x00", b"\x00\x00"):
        b = b[:-2]
    return b


O = {}
for s in secs:
    pass
img = open(BUILD + "/1ST_READ.BIN", "rb").read()


def ours_bytes(a, sz):
    return img[a - BASE:a - BASE + sz]


symbase = {}


def ref_owner(v):
    s = symbase.get(v, v)
    k = owner(s) if s else None
    return k if k is not None else owner(v)


def relocs(a, e):
    i = bisect.bisect_left(relk, a)
    out = []
    while i < len(relk) and relk[i] < e:
        for t, v in rel[relk[i]]:
            if t == "R_SH_DIR32":
                v = struct.unpack_from("<I", img, relk[i] - BASE)[0]
                symbase[v] = relsym.get(relk[i], v)
            out.append((relk[i] - a, t, v))
        i += 1
    return out


pairs = []
for n, (oa, osz) in orig.items():
    if n not in ours:
        continue
    a, sz = ours[n]
    rb = trim(R[oa - BASE:oa - BASE + osz])
    ob = trim(ours_bytes(a, max(sz, osz)))
    pairs.append((n, a, oa, ob, rb))

for n, a, oa, ob, rb in pairs:
    if len(ob) != len(rb):
        continue
    rs = relocs(a, a + len(ob))
    mask = set()
    for off, t, v in rs:
        mask.update(range(off, off + (4 if t == "R_SH_DIR32" else 2)))
    if any(ob[k] != rb[k] for k in range(len(rb)) if k not in mask):
        continue
    for off, t, v in rs:
        if t == "R_SH_DIR32" and off + 4 <= len(rb):
            k = ref_owner(v)
            if k is not None:
                w = struct.unpack_from("<I", rb, off)[0]
                votes[k][w - v] += 1
                items[v][w] += 1

import difflib
weak = defaultdict(Counter)
weak_items = defaultdict(Counter)
equiv_names = set()
for n, a, oa, ob, rb in pairs:
    rs = [(off, v) for off, t, v in relocs(a, a + len(ob)) if t == "R_SH_DIR32" and off % 2 == 0]
    if not rs:
        continue
    marks = {}
    for off, v in rs:
        marks[off // 2] = ("R", v)
        marks[off // 2 + 1] = ("S", v)
    ow = [marks.get(i, ob[2 * i:2 * i + 2]) for i in range(len(ob) // 2)]
    rw = [rb[2 * i:2 * i + 2] for i in range(len(rb) // 2)]
    if len(ow) * len(rw) > 4000000:
        continue
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, ow, rw, autojunk=False).get_opcodes():
        if tag != "replace" or i2 - i1 != j2 - j1:
            continue
        for d in range(i2 - i1):
            t = ow[i1 + d]
            if isinstance(t, tuple) and t[0] == "R" and d + 1 < i2 - i1 and (j1 + d) % 2 == (i1 + d) % 2:
                w = struct.unpack_from("<I", rb, 2 * (j1 + d))[0]
                k = ref_owner(t[1])
                if k is not None:
                    weak[k][w - t[1]] += 1
                    weak_items[t[1]][w] += 1
for k, c in weak.items():
    if k not in votes:
        off, n = c.most_common(1)[0]
        if n >= 2 and n * 2 > sum(c.values()):
            votes[k][off] += 1

offset = {k: c.most_common(1)[0][0] for k, c in votes.items()}
RANGES = {".text": TEXT, ".rodata": INIT, ".data": INIT}
relset = {}
for o in relk:
    for t, v in rel[o]:
        if t == "R_SH_DIR32":
            relset[o] = 4


def sec_mask(s):
    a, sz = s[2], s[3]
    m = bytearray(sz)
    i = bisect.bisect_left(relk, a)
    while i < len(relk) and relk[i] < a + sz:
        if relk[i] in relset:
            for j in range(relk[i] - a, min(sz, relk[i] - a + 4)):
                m[j] = 1
        i += 1
    return m


def agree(s, w):
    a, sz = s[2], s[3]
    if w < BASE or w + sz > len(R) + BASE:
        return 0.0
    ob, rb, m = img[a - BASE:a - BASE + sz], R[w - BASE:w - BASE + sz], sec_mask(s)
    n = sum(1 for j in range(sz) if not m[j])
    return sum(1 for j in range(sz) if not m[j] and ob[j] == rb[j]) / n if n else 0.0


def search(s):
    a, sz = s[2], s[3]
    lo, hi = RANGES[s[0]]
    ob, m = img[a - BASE:a - BASE + sz], sec_mask(s)
    best, bs, run = (0, 0), 0, 0
    for j in range(sz + 1):
        if j < sz and not m[j]:
            run += 1
            if run > best[1]:
                best = (j - run + 1, run)
        else:
            run = 0
    if best[1] < 12 or sum(1 for b in ob if b) < 8:
        return None
    lit = ob[best[0]:best[0] + best[1]]
    hits = []
    p = R.find(lit, lo - BASE + best[0])
    while p >= 0 and p - best[0] + sz <= hi - BASE:
        w = p - best[0] + BASE
        if (s[0] != ".text" or w % 2 == 0) and all(m[j] or ob[j] == R[w - BASE + j] for j in range(sz)):
            hits.append(w)
            if len(hits) > 1:
                return None
        p = R.find(lit, p + 1)
    return hits[0] if hits else None


cstat = Counter()
for k, s in enumerate(secs):
    if s[0] not in RANGES or s[3] < 8:
        continue
    if k in offset:
        if s[4].startswith("sdk-runtime/") or ("matching/objects/lib" in s[4] and "gcc2952" not in s[4] and "zlib" not in s[4]):
            continue
        if s[0] != ".text" or max(votes[k].values()) >= 100 or agree(s, s[2] + offset[k]) >= 0.5:
            if s[0] == ".text" or agree(s, s[2] + offset[k]) >= 0.98:
                continue
            w = search(s)
            if w is not None:
                cstat["content_" + s[0] + "_moved"] += 1
                offset[k] = w - s[2]
            continue
        del offset[k]
        cstat["dropped_" + s[0]] += 1
    w = search(s)
    if w is not None:
        cstat["content_" + s[0] + ("_moved" if k in offset else "_new")] += 1
        offset[k] = w - s[2]
for rnd in range(3):
    dv = defaultdict(Counter)
    for k, s in enumerate(secs):
        if k not in offset or s[0] not in (".rodata", ".data") or agree(s, s[2] + offset[k]) < 0.9:
            continue
        i = bisect.bisect_left(relk, s[2])
        while i < len(relk) and relk[i] < s[2] + s[3]:
            r = relk[i]
            i += 1
            if r not in relset:
                continue
            v = struct.unpack_from("<I", img, r - BASE)[0]
            k2 = owner(v)
            w = r + offset[k]
            if k2 is None or k2 in offset or w + 4 > len(R) + BASE:
                continue
            dv[k2][struct.unpack_from("<I", R, w - BASE)[0] - v] += 1
    added = 0
    for k2, c in dv.items():
        off, n = c.most_common(1)[0]
        if n * 2 > sum(c.values()):
            offset[k2] = off
            votes[k2][off] += 1
            added += 1
    cstat["data_pointer_round%d" % rnd] = added
    if not added:
        break
# A retail caller's literal cannot establish ownership of a different retained
# library entry. Explicit symbol names and placement overrides are authoritative.
section_names = defaultdict(set)
for name, (address, size) in ours.items():
    k = owner(address)
    if k is not None:
        section_names[k].add(name)
native_names = defaultdict(set)
for name, (address, size) in orig.items():
    native_names[address].add(name)
for k in list(offset):
    destination = secs[k][2] + offset[k]
    if (__import__("os").environ.get("GJ_CHECK_OFFSET", "0") == "1"
            and secs[k][0] == ".text" and not GAME[0] <= destination < GAME[1]
            and native_names[destination]
            and not section_names[k].intersection(native_names[destination])
            and any(ours_name.split("__", 1)[0] == native_name.split("__", 1)[0]
                    for ours_name in section_names[k]
                    for native_name in native_names[destination])
            and agree(secs[k], destination) != 1.0):
        del offset[k]

# Declared native data owners take precedence over inferred interior objects.
owned_data = []
for k, section in enumerate(secs):
    if section[0] not in (".rodata", ".data", ".bss"):
        continue
    name = norm("_" + section[1].split(".", 2)[-1])
    if name not in native_data:
        continue
    address, size = native_data[name]
    if section[3] != size:
        raise ValueError("Native data owner changed size: " + name)
    owned_data.append((k, address, address + size))
    offset[k] = address - section[2]
# Reserve whole, uniquely matched literal pools before inferred interior data.

if __import__("os").environ.get("GJ_CHECK_OFFSET", "0") == "1":
    explicit_data = []
    explicit_sections = {}
    for line in open(__import__("os").environ["GJ_DATAPLACE"]):
        fields = line.split()
        if len(fields) >= 2 and not fields[0].startswith("#"):
            explicit_sections[norm(fields[0])] = int(fields[1], 16)
    for owner_index, section in enumerate(secs):
        if section[0] in (".rodata", ".data", ".bss") and norm(section[1]) in explicit_sections:
            address = explicit_sections[norm(section[1])]
            explicit_data.append((owner_index, address, address + section[3]))
    exact_pools = []
    for k, section in enumerate(secs):
        if section[0] != ".rodata" or section[1] != ".rodata" or k not in offset:
            continue
        address, size = section[2] + offset[k], section[3]
        declared_address = explicit_sections.get(norm(section[1]))
        if declared_address is not None and declared_address != address:
            continue
        begin = bisect.bisect_left(relk, section[2])
        if begin < len(relk) and relk[begin] < section[2] + size:
            continue
        data = img[section[2] - BASE:section[2] - BASE + size]
        if not data:
            continue
        first = R.find(data)
        if first != address - BASE or R.find(data, first + 1) >= 0:
            continue
        exact_pools.append((k, address, address + size))
    for k, address, end in sorted(exact_pools, key=lambda row: row[1] - row[2]):
        if any(k != owner and address < stop and start < end for owner, start, stop in owned_data + explicit_data):
            continue
        owned_data.append((k, address, end))
        cstat["unique_exact_readonly_pools_protected"] += 1

for k in list(offset):
    section = secs[k]
    if section[0] not in (".rodata", ".data", ".bss"):
        continue
    address = section[2] + offset[k]
    if any(k != owner and address < end and begin < address + section[3]
           for owner, begin, end in owned_data):
        del offset[k]

item = {}
stat = Counter()
for v, c in items.items():
    w, n = c.most_common(1)[0]
    k = owner(v)
    if k is not None and k in offset and v + offset[k] == w:
        stat["section_offset_agrees"] += 1
        continue
    if len(c) > 1 and n * 2 <= sum(c.values()):
        stat["inconsistent"] += 1
        continue
    s = secs[k] if k is not None else None
    if s and s[0] == ".bss" and BSS[0] <= w < BSS[1]:
        item[v] = w
        stat["bss_item"] += 1
        continue
    if s and BASE <= w < BSS[0]:
        ln = max(1, min(8, s[2] + s[3] - v))
        if img[v - BASE:v - BASE + ln] == R[w - BASE:w - BASE + ln]:
            item[v] = w
            stat["content_item"] += 1
            continue
    stat["content_differs"] += 1


libnamed = {}
for n_, (a_, sz_) in ours.items():
    k_ = owner(a_)
    if n_ in orig and k_ is not None and "matching/objects/" in secs[k_][4]:
        libnamed[a_] = orig[n_][0]


def tr(v):
    if v in item:
        return item[v]
    if v in libnamed:
        return libnamed[v]
    k = ref_owner(v)
    if k is None or k not in offset:
        return None
    return (v + offset[k]) & 0xFFFFFFFF


res = Counter()
missing = Counter()
rows = []
for n, a, oa, ob, rb in pairs:
    if not GAME[0] <= oa < GAME[1]:
        continue
    res["game_functions"] += 1
    res["game_bytes"] += len(rb)
    if len(ob) != len(rb):
        rows.append((n, "size", len(ob) - len(rb)))
        continue
    fixed = bytearray(ob)
    ok = True
    rs = relocs(a, a + len(ob))
    for off, t, v in rs:
        if off + 2 > len(rb):
            continue
        if t == "R_SH_DIR32":
            x = tr(v)
            if x is None:
                ok = False
                k = owner(v)
                missing[(secs[k][1], secs[k][4]) if k is not None else ("?", "%08x" % v)] += 1
                continue
            struct.pack_into("<I", fixed, off, x)
        elif t == "R_SH_IND12W":
            x, p = tr(v), tr(a + off)
            if x is None or p is None:
                ok = False
                continue
            d = ((x - (p + 4)) >> 1) & 0xFFF
            w = struct.unpack_from("<H", fixed, off)[0]
            struct.pack_into("<H", fixed, off, (w & 0xF000) | d)
    mask = set()
    for off, t, v in rs:
        mask.update(range(off, off + (4 if t == "R_SH_DIR32" else 2)))
    eq = all(ob[k] == rb[k] for k in range(len(rb)) if k not in mask)
    exact = ok and bytes(fixed) == rb
    if eq:
        res["equivalent"] += 1
        res["equivalent_bytes"] += len(rb)
    if exact:
        res["exact_placed"] += 1
        res["exact_placed_bytes"] += len(rb)
    if ours_bytes(oa, len(rb)) == rb and a == oa:
        res["exact_now"] += 1
    rows.append((n, "exact" if exact else ("equivalent" if eq else "different"), 0))
res.update(stat)
res.update(cstat)
res["sections"] = len(secs)
res["sections_placed"] = len(offset)
print(json.dumps(res, indent=1))
with open(OUT + "/placement.tsv", "w") as f:
    f.write("output\tsection\tobject\tour_addr\tsize\torig_addr\tvotes\tagree\n")
    for k, s in enumerate(secs):
        if k in offset:
            c = votes[k]
            f.write("%s\t%s\t%s\t%08x\t%x\t%08x\t%d\t%d\n" % (s[0], s[1], s[4], s[2], s[3], s[2] + offset[k], sum(c.values()), c[offset[k]]))
with open(OUT + "/items.tsv", "w") as f:
    f.write("our_addr\torig_addr\tvotes\tweak_votes\n")
    for v in sorted(set(items) | set(weak_items)):
        c = items.get(v) or weak_items[v]
        w, n = c.most_common(1)[0]
        if n * 2 > sum(c.values()):
            f.write("%08x\t%08x\t%d\t%d\n" % (v, w, items[v][w] if v in items else 0, weak_items[v][w] if v in weak_items else 0))
with open(OUT + "/placement_missing.tsv", "w") as f:
    f.write("section\tobject\treferences\n")
    for (a, b), c in missing.most_common():
        f.write("%s\t%s\t%d\n" % (a, b, c))
with open(OUT + "/placed_status.tsv", "w") as f:
    for r in rows:
        f.write("\t".join(map(str, r)) + "\n")
