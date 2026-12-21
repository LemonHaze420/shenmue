import bisect, csv, json, os, re, subprocess, sys
from collections import Counter, defaultdict
from functools import lru_cache

BUILD, SYMS, REF, PLACEMENT, OUT = sys.argv[1:6]
TOOLS = __import__("os").environ["S2_BINUTILS_PREFIX"]
exec(open(__import__("os").path.join(__import__("os").path.dirname(__import__("os").path.abspath(__file__)), "placement_config.py")).read())
LIBS = ("libcri_adxs.a", "libcri_san.a", "libcri_fsel.a", "libsg_mw.a", "libsg_sd.a", "libsh4nlfzn.a", "libshinobi.a", "libninja.a")


def is_lib(obj):
    return obj.startswith("sdk-runtime/") or any("/" + l + "/" in obj for l in LIBS) or "libshenmue_dc_gcc2952.a" in obj


exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "place_sections.py")).read().split("rel = defaultdict(list)")[0].split("BUILD, SYMS, REF, OUT = sys.argv[1:5]")[1])

img = open(BUILD + "/1ST_READ.BIN", "rb").read()
place = {}
votes = {}
for r in csv.DictReader(open(PLACEMENT), delimiter="\t"):
    place[(r["section"], r["object"], int(r["our_addr"], 16))] = int(r["orig_addr"], 16)
    votes[(r["section"], r["object"])] = int(r["votes"])

align = {}


@lru_cache(maxsize=None)
def section_headers(path):
    return subprocess.run([TOOLS + "objdump", "-h", "-w", path], capture_output=True, text=True, check=True).stdout.splitlines()


for obj in sorted({s[4] for s in secs}):
    m = re.match(r"(.+\.a)\((.+)\)$", obj)
    path = BUILD + "/" + (m[1] if m else obj)
    for l in section_headers(path):
        p = l.split()
        if len(p) >= 7 and p[0].isdigit() and "**" in p[6]:
            align[(obj, p[1])] = max(align.get((obj, p[1]), 1), 1 << int(p[6].split("**")[1]))

kind_of = {".text": "text", ".rodata": "init", ".data": "init", ".bss": "bss"}
region = {"text": TEXT, "init": INIT, "bss": BSS}
items = {"text": [], "init": [], "bss": []}
overflow = {"text": [], "init": [], "bss": []}
keep_out = set()
dup = Counter((s[4], s[1]) for s in secs)
for s in secs:
    out, name, a, sz, obj = s
    if dup[(obj, name)] > 1 and kind_of.get(out) and not is_lib(obj):
        overflow[kind_of[out]].append([name, obj, out, sz, "duplicate_member"])
        continue
    k = kind_of.get(out)
    if k is None:
        continue
    if is_lib(obj):
        keep_out.add(obj)
        continue
    o = place.get((name, obj, a))
    if o is not None and k != "text":
        for k2, (lo, hi) in region.items():
            if lo <= o < hi:
                if k2 == "bss" and k == "init" and any(img[a - BASE:a - BASE + sz]):
                    break
                k = k2
                break
    lo, hi = region[k]
    if o is not None and o % min(4, align.get((obj, name), 1)):
        overflow[k].append([name, obj, out, sz, "misaligned", o, a])
        continue
    if o is not None and lo <= o and o + sz <= hi:
        items[k].append([o, sz, name, obj, out, a])
    else:
        overflow[k].append([name, obj, out, sz, "unplaced" if o is None else "outside"])

useorig = {}
uo_path = os.environ.get("GJ_USEORIG", os.path.join(os.path.dirname(os.path.abspath(__file__)), "useorig.tsv"))
if os.path.exists(uo_path):
    for l in open(uo_path):
        p_ = l.split()
        if len(p_) >= 2 and not p_[0].startswith("#"):
            useorig[p_[0]] = int(p_[1], 16)
def masked_equal(a, o, sz):
    ob, rb = img[a - BASE:a - BASE + sz], R[o - BASE:o - BASE + sz]
    if len(ob) != len(rb):
        return False
    while sz >= 2 and ob[sz - 2:sz] in (b"\x09\x00", b"\x00\x00"):
        sz -= 2
    for off in range(0, sz - 1, 2):
        if ob[off:off + 2] == rb[off:off + 2]:
            continue
        w0 = (off - (a + off) % 4)
        if w0 >= 0 and w0 + 4 <= sz:
            x, y = int.from_bytes(ob[w0:w0 + 4], "little"), int.from_bytes(rb[w0:w0 + 4], "little")
            if HI <= x < HI + 0x1000000 or HI <= y < HI + 0x1000000:
                continue
        return False
    return True


auto_uo = []
orig_starts = {f[0] for f in orig.values()}
if os.environ.get("GJ_AUTO_USEORIG", "0") == "1":
    for it in items["text"]:
        o, sz, name, obj = it[0], it[1], it[2], it[3]
        if "/platform/dc/" not in obj or votes.get((name, obj), 0) < 100 or not name.startswith(".text.") or o not in orig_starts:
            continue
        if masked_equal(it[5], o, sz):
            continue
        sym = "_" + name[6:]
        if sym not in useorig:
            useorig[sym] = o
            auto_uo.append((sym, o))
if os.environ.get("GJ_CALLER_USEORIG", "0") == "1":
    st_ = {}
    if os.path.exists(OUT + "/placed_status.tsv"):
        for l in open(OUT + "/placed_status.tsv"):
            p_ = l.rstrip("\n").split("\t")
            if len(p_) > 1:
                st_[p_[0]] = p_[1]
    fs_ = []
    for l in subprocess.run([TOOLS + "objdump", "-t", "-w", ELF], capture_output=True, text=True).stdout.splitlines():
        m_ = re.match(r"^([0-9a-f]{8}) (.{7}) (\S+)\s+([0-9a-f]{8}) (\S+)$", l)
        if m_ and "F" in m_[2]:
            fs_.append((int(m_[1], 16), m_[5]))
    fs_.sort()
    fa_ = [x[0] for x in fs_]
    callers_ = defaultdict(set)
    for l in subprocess.run([TOOLS + "readelf", "-r", "-W", ELF], capture_output=True, text=True).stdout.splitlines():
        p_ = l.split()
        if len(p_) >= 5 and re.fullmatch(r"[0-9a-f]{8}", p_[0]):
            j_ = bisect.bisect_right(fa_, int(p_[0], 16)) - 1
            if j_ >= 0:
                callers_[p_[4]].add(fs_[j_][1])
    for it in items["text"]:
        o, sz, name, obj = it[0], it[1], it[2], it[3]
        if votes.get((name, obj), 0) < 100 or not name.startswith(".text.") or o not in orig_starts or "/platform/dc/" in obj and False:
            continue
        sym = "_" + name[6:]
        cs = callers_.get(sym, set()) - {sym}
        if sym in useorig or not cs or masked_equal(it[5], o, sz):
            continue
        if all(st_.get(c) in ("exact", "equivalent") or c in useorig for c in cs):
            useorig[sym] = o
            auto_uo.append((sym, o))
uo_secs ={".text." + n.lstrip("_") for n in useorig}
keep_items = []
for it in items["text"]:
    if it[2] in uo_secs:
        overflow["text"].append([it[2], it[3], it[4], it[1], "useorig"])
    else:
        keep_items.append(it)
items["text"] = keep_items
libfn = []
libnamed = []
ours_names = {}
for n, (a, sz) in ours.items():
    k = owner(a)
    if k is not None:
        ours_names[n] = secs[k][4]
claimed = {it[0] for it in items["text"]} | {o[5] for o in overflow["text"] if o[4] == "misaligned"}
for n, (oa, osz) in orig.items():
    obj = ours_names.get(n)
    if obj is None and oa in claimed:
        continue
    if (obj and is_lib(obj)) or (obj is None and not GAME[0] <= oa < GAME[1]):
        libfn.append(oa)
        if obj or not n.startswith("FUN_"):
            libnamed.append(oa)
libfn.extend(useorig.values())
libnamed.extend(useorig.values())
libfn.sort()
libnamed.sort()
allfn = sorted(a for a, _ in orig.values()) + [TEXT[1]]

wordc = Counter(int.from_bytes(img[i:i + 4], "little") for i in range(0, len(img) - 3, 4))
placed = {"text": [], "init": [], "bss": []}
EVICT = os.environ.get("GJ_EVICT", "0") == "1"
stat = Counter()
slot_owners = set()
for k in items:
    seq = sorted(items[k], key=lambda it: (it[0], -wordc[it[5]], -votes.get((it[2], it[3]), 0), it[1:5]))
    seqo = [it[0] for it in seq]
    taken = set()
    for i, it in enumerate(seq):
        o, sz = it[0], it[1]
        if o in taken:
            overflow[k].append([it[2], it[3], it[4], sz, "collides"])
            if it[2].startswith(".text.") and orig.get(norm("_" + it[2][6:]), (None,))[0] == o:
                slot_owners.add((it[2], it[3]))
            continue
        taken.add(o)
        j = bisect.bisect_right(seqo, o)
        nxt = seq[j][0] if j < len(seq) else region[k][1]
        if k == "text":
            j = bisect.bisect_right(libnamed, o)
            if j < len(libnamed):
                nxt = min(nxt, libnamed[j])
        if placed[k] and o < placed[k][-1][0] + placed[k][-1][1]:
            overflow[k].append([it[2], it[3], it[4], sz, "collides"])
            continue
        if o + sz > nxt:
            blk = [s2 for s2 in seq[j:] if s2[0] < o + sz]
            if not (EVICT and k != "text" and o + sz <= region[k][1] and votes.get((it[2], it[3]), 0) > sum(votes.get((s2[2], s2[3]), 0) for s2 in blk)):
                overflow[k].append([it[2], it[3], it[4], sz, "too_big", o, it[5], nxt - o])
                continue
        placed[k].append(it)

ref = []
for oa in libfn:
    if not TEXT[0] <= oa < TEXT[1]:
        continue
    end = allfn[bisect.bisect_right(allfn, oa)]
    ref.append([oa, end])
cover = sorted((p[0], p[0] + p[1]) for p in placed["text"])
starts_c = [c[0] for c in cover]
refc = []
for a, e in ref:
    j = bisect.bisect_right(starts_c, a) - 1
    if j >= 0 and cover[j][1] > a:
        a = cover[j][1]
    j = bisect.bisect_left(starts_c, a)
    if j < len(cover) and cover[j][0] < e:
        e = cover[j][0]
    if e > a:
        if refc and refc[-1][1] == a:
            refc[-1][1] = e
        else:
            refc.append([a, e])
cover = sorted((p[0], p[0] + p[1]) for p in placed["init"])
refd, pos = [], INIT[0]
for a, e in cover + [(INIT[1], INIT[1])]:
    if a > pos:
        refd.append([pos, a])
    pos = max(pos, e)



def q(obj):
    m = re.match(r"(.+\.a)\((.+)\)$", obj)
    return '"%s:%s"' % (m[1], m[2]) if m else '"%s"' % obj


def body(k, refs, tag):
    ev = [(p[0], ('%s = .;\n        ' % stubbed[(p[2], p[3])][0] if (p[2], p[3]) in stubbed else '') + 'KEEP(%s(%s))' % (q(p[3]), p[2])) for p in placed[k]]
    ev += [(a, "KEEP(*(.ref.%s.%08x))" % (tag, a)) for a, e in refs]
    ev += stubs if k == "text" else []
    if k == "init":
        ev.append((arr_at, "__dc_arr_preinit_lo = .; KEEP(*(.preinit_array)) __dc_arr_preinit_hi = .;\n"
                           "        __dc_arr_init_lo = .; KEEP(*(.init_array)) __dc_arr_init_hi = .;\n"
                           "        __dc_arr_fini_lo = .; KEEP(*(.fini_array)) __dc_arr_fini_hi = .;\n"
                           "        __dc_arr_ctors_lo = .; KEEP(*(.ctors)) __dc_arr_ctors_hi = .;"))
    ev.sort()
    return "\n".join("        . = 0x%x;\n        %s" % (a - region[k][0], s) for a, s in ev)


symtab = []
for l in subprocess.run([TOOLS + "objdump", "-t", "-w", ELF], capture_output=True, text=True).stdout.splitlines():
    m = re.match(r"^([0-9a-f]{8}) (.{7}) (\S+)\s+([0-9a-f]{8}) (\S+)$", l)
    if m:
        symtab.append((int(m[1], 16), m[2], m[5]))
fnstarts = sorted({a for a, f, n in symtab})


def find_lib(a, k):
    s = secs[k]
    j = bisect.bisect_right(fnstarts, a)
    e = min(fnstarts[j] if j < len(fnstarts) else s[2] + s[3], s[2] + s[3])
    ob = img[a - BASE:e - BASE]
    while len(ob) > 2 and ob[-2:] in (b"\x09\x00", b"\x00\x00"):
        ob = ob[:-2]
    if len(ob) < 8:
        return None
    m = bytearray(len(ob))
    for off in range((4 - a % 4) % 4, len(ob) - 3, 4):
        if HI <= int.from_bytes(ob[off:off + 4], "little") < HI + 0x1000000:
            m[off:off + 4] = b"\1\1\1\1"
    run, best = 0, (0, 0)
    for j in range(len(ob) + 1):
        if j < len(ob) and not m[j]:
            run += 1
            if run > best[1]:
                best = (j - run + 1, run)
        else:
            run = 0
    if best[1] < 8:
        return None
    lit, hits = ob[best[0]:best[0] + best[1]], []
    p = R.find(lit)
    while p >= 0:
        w = p - best[0] + BASE
        if w % 2 == 0 and TEXT[0] <= w < TEXT[1] and all(m[j] or ob[j] == R[w - BASE + j] for j in range(len(ob))):
            hits.append(w)
        p = R.find(lit, p + 1)
    return hits[0] if len(hits) == 1 else None


import difflib
shingle = {}
for ra, re_ in refc:
    for p in range(ra - BASE, re_ - BASE - 8, 2):
        shingle.setdefault(R[p:p + 8], []).append(p + BASE)


def check_offset(a, k, x):
    s = secs[k]
    j = bisect.bisect_right(fnstarts, a)
    e = min(fnstarts[j] if j < len(fnstarts) else s[2] + s[3], s[2] + s[3], a + 64)
    ob = img[a - BASE:e - BASE]
    if len(ob) < 8:
        return x
    w1 = [ob[i:i + 2] for i in range(0, len(ob) - 1, 2)]
    for off in range((4 - a % 4) % 4, len(ob) - 3, 4):
        if HI <= int.from_bytes(ob[off:off + 4], "little") < HI + 0x1000000:
            w1[off // 2] = w1[off // 2 + 1] = None
    best, bq = None, 0.0
    for d in range(0, 0x400, 2):
        for st in ((x + d, x - d) if d else (x,)):
            rb = R[st - BASE:st - BASE + len(ob)]
            if len(rb) < len(ob):
                continue
            n = sum(1 for i, w in enumerate(w1) if w is not None and rb[2 * i:2 * i + 2] == w)
            q = n / max(1, sum(1 for w in w1 if w is not None))
            if q > bq:
                best, bq = st, q
        if bq >= 0.9:
            break
    return best if bq >= 0.75 else None


def fuzzy_lib(a, k):
    s = secs[k]
    j = bisect.bisect_right(fnstarts, a)
    e = min(fnstarts[j] if j < len(fnstarts) else s[2] + s[3], s[2] + s[3])
    ob = img[a - BASE:e - BASE]
    if len(ob) < 8:
        return None
    w1 = []
    for i in range(0, len(ob) - 1, 2):
        w1.append(ob[i:i + 2])
    for off in range((4 - a % 4) % 4, len(ob) - 3, 4):
        if HI <= int.from_bytes(ob[off:off + 4], "little") < HI + 0x1000000:
            w1[off // 2] = w1[off // 2 + 1] = None
    votes = Counter()
    for i in range(len(w1) - 3):
        if None in w1[i:i + 4]:
            continue
        for p in shingle.get(b"".join(w1[i:i + 4]), [])[:20]:
            votes[p - 2 * i] += 1
    best, bq = None, 0.0
    for p, _ in votes.most_common(3):
        q_ = bisect.bisect_left(allfn, p - 16)
        while q_ < len(allfn) and allfn[q_] <= p + 16:
            st = allfn[q_]
            rb = R[st - BASE:st - BASE + len(ob)]
            w2 = [rb[i:i + 2] if w1[i // 2] is not None else None for i in range(0, len(rb) - 1, 2)]
            r = difflib.SequenceMatcher(None, w1, w2, autojunk=False).ratio()
            if r > bq:
                best, bq = st, r
            q_ += 1
    return best if bq >= 0.6 else None


itemmap = {}
for r in csv.DictReader(open(os.path.join(os.path.dirname(PLACEMENT), "items.tsv")), delimiter="	"):
    itemmap[int(r["our_addr"], 16)] = int(r["orig_addr"], 16)
libmap = {}
for fn_ in (os.environ["GJ_LIBMAP"],):
    if os.path.exists(fn_):
        for l in open(fn_):
            p_ = l.split()
            if len(p_) >= 2 and not p_[0].startswith("#"):
                libmap.setdefault(p_[0], None if p_[1] == "NONE" else int(p_[1], 16))
syms = []
lib_how = {}
lib_tr = Counter()
unresolved = []
lib_conflicts = []
gcov = sorted((p[0], p[0] + p[1]) for k in placed for p in placed[k])
gcs = [c[0] for c in gcov]


def in_game(v):
    j = bisect.bisect_right(gcs, v) - 1
    return j >= 0 and gcov[j][1] > v
abs_syms = set(m_.split()[-1] for m_ in subprocess.run([TOOLS + "objdump", "-t", "-w", ELF], capture_output=True, text=True).stdout.splitlines() if "*ABS*" in m_)
for a, flags, n in symtab:
    if not flags.startswith("g") or n in abs_syms:
        continue
    k = owner(a)
    if k is None or not is_lib(secs[k][4]):
        continue
    x = orig.get(norm(n), (None,))[0]
    how = "name"
    if n in libmap:
        x, how = libmap[n], "map"
        if x is None:
            unresolved.append((n, secs[k][4]))
            continue
    sx = place.get((secs[k][1], secs[k][4], secs[k][2]))
    if x is None and a in itemmap:
        x, how = itemmap[a], "reference"
    if x is None and sx is not None and a == secs[k][2]:
        x, how = sx, "section"
    if x is None and "F" in flags:
        x, how = find_lib(a, k), "content"
    if x is None and "F" in flags:
        x, how = fuzzy_lib(a, k), "similar"
    if x is None and sx is not None:
        x, how = sx + a - secs[k][2], "section_offset"
        if "F" in flags and os.environ.get("GJ_CHECK_OFFSET", "0") == "1":
            x = check_offset(a, k, x)
    if x is not None and (x in claimed or in_game(x)):
        lib_conflicts.append((n, x, how))
        x = None
    if x is not None:
        syms.append("%s = 0x%08x;" % (n, x))
        lib_tr[how] += 1
        lib_how[n] = (how, x)
    else:
        unresolved.append((n, secs[k][4]))
with open(OUT + "/lib_conflicts.tsv", "w") as f:
    for n_, x_, h_ in lib_conflicts:
        f.write("%s\t%08x\t%s\n" % (n_, x_, h_))
with open(OUT + "/lib_resolved.tsv", "w") as f:
    for n_, (h_, x_) in sorted(lib_how.items()):
        f.write("%s\t%08x\t%s\n" % (n_, x_, h_))
with open(OUT + "/lib_unresolved.tsv", "w") as f:
    for n, o in unresolved:
        f.write("%s\t%s\n" % (n, o))

occ = sorted([(p[0], p[0] + p[1]) for p in placed["text"]] + [(a, e) for a, e in refc])
occs = [c[0] for c in occ]
gsym = {}
for a, flags, n in symtab:
    if (flags[0] == "g" or flags[1] == "w") and "F" in flags:
        gsym.setdefault(a, []).append(n)
stubs = []
stubbed = {}
last = 0
for o in sorted((o for o in overflow["text"] if o[4] in ("too_big", "misaligned") and o[6] in gsym), key=lambda o: o[5]):
    so = o[5]
    ssz = 12 if so % 4 == 0 else 10
    j = bisect.bisect_right(occs, so) - 1
    if so < last or (j >= 0 and occ[j][1] > so):
        continue
    j = bisect.bisect_left(occs, so)
    if j < len(occ) and occ[j][0] < so + ssz:
        continue
    lab = "__ovt_%08x" % so
    stubs.append((so, "SHORT(0xd001) SHORT(0x402b) SHORT(0x0009) %sLONG(%s)" % ("SHORT(0x0009) " if so % 4 == 0 else "", lab)))
    stubbed[(o[0], o[1])] = (lab, max(2, align.get((o[1], o[0]), 1)))
    syms.extend("%s = 0x%08x;" % (n, so) for n in gsym[o[6]])
    last = so + ssz

libsyms = {}
for a, flags, n in symtab:
    k = owner(a)
    if flags[0] in "gw" or flags[1] == "w":
        if k is not None and is_lib(secs[k][4]):
            libsyms[n] = a
used = set()
for l in subprocess.run([TOOLS + "readelf", "-r", "-W", ELF], capture_output=True, text=True).stdout.splitlines():
    p_ = l.split()
    if len(p_) >= 5 and re.fullmatch(r"[0-9a-f]{8}", p_[0]) and p_[4] in libsyms:
        k = owner(int(p_[0], 16))
        if k is not None and not is_lib(secs[k][4]):
            used.add(p_[4])
gen_items = sorted((it[5], it[5] + it[1], it[0]) for k in placed for it in placed[k] if "/generated/" in it[3])
gen_plain = [g[0] for g in gen_items]
plain_items = sorted((it[5], it[5] + it[1], it[0]) for k in placed for it in placed[k])
plain_starts = [g[0] for g in plain_items]
gen_refs = defaultdict(set)
gen_words = defaultdict(dict)
for l in subprocess.run([TOOLS + "readelf", "-r", "-W", ELF], capture_output=True, text=True).stdout.splitlines():
    p_ = l.split()
    if len(p_) < 5 or not re.fullmatch(r"[0-9a-f]{8}", p_[0]) or not re.fullmatch(r"[0-9a-f]{8}", p_[3]):
        continue
    off = int(p_[0], 16)
    j = bisect.bisect_right(gen_plain, off) - 1
    if j < 0 or off >= gen_items[j][1]:
        continue
    add = int(p_[6], 16) if len(p_) > 6 and p_[5] == "+" else (-int(p_[6], 16) if len(p_) > 6 and p_[5] == "-" else 0)
    name, val = p_[4], int(p_[3], 16)
    if name in abs_syms:
        target = val + add
    elif name in lib_how:
        target = lib_how[name][1] + add
    else:
        i = bisect.bisect_right(plain_starts, val) - 1
        if i < 0 or val >= plain_items[i][1] and not (val == plain_items[i][1] and add > 0):
            continue
        target = plain_items[i][2] + val + add - plain_items[i][0]
    gen_refs[gen_items[j][2]].add(target)
    if p_[2] == "R_SH_DIR32":
        gen_words[gen_items[j][2]][off - gen_items[j][0]] = target & 0xffffffff
gen_plain_at = {g[2]: g[0] for g in gen_items if TEXT[0] <= g[2] < TEXT[1]}
gen_orig = sorted((g[2], g[2] + g[1] - g[0]) for g in gen_items)
gen_os = [g[0] for g in gen_orig]


def generated_at(v):
    j = bisect.bisect_right(gen_os, v) - 1
    return gen_orig[j][0] if j >= 0 and gen_orig[j][1] > v else None


gen_end = dict(gen_orig)


roots = [lib_how[n][1] for n in used if n in lib_how] + list(useorig.values())
kr_path = os.environ.get("GJ_KEEP_RANGES", os.path.join(os.path.dirname(os.path.abspath(__file__)), "keep_ranges.tsv"))
if os.path.exists(kr_path):
    for l in open(kr_path):
        p_ = l.split()
        if len(p_) >= 2 and not l.startswith("#"):
            a0, a1 = int(p_[0], 16), int(p_[1], 16)
            roots += [a for a, s in set(orig.values()) if a0 <= a < a1]
syms.extend("%s = 0x%08x;" % (n, a) for n, a in useorig.items())
th_path = os.environ.get("GJ_THUNKS", os.path.join(os.path.dirname(os.path.abspath(__file__)), "thunks.tsv"))
if os.path.exists(th_path):
    for l in open(th_path):
        p_ = l.split()
        if len(p_) >= 2:
            syms.append("%s = 0x%s;" % (p_[0], p_[1]))
ofn = sorted(set(orig.values()))
ofa = [x[0] for x in ofn]
pcov = sorted((p[0], p[0] + p[1]) for k in placed for p in placed[k])
pcs = [c[0] for c in pcov]


def in_placed(v):
    j = bisect.bisect_right(pcs, v) - 1
    return j >= 0 and pcov[j][1] > v


words = {}
dref = set()
for off in range(0, len(R) - 3, 4):
    w = int.from_bytes(R[off:off + 4], "little")
    if INIT[0] <= w < BSS[1]:
        dref.add(w)
fixed_starts = {p[0] for k in ("init", "bss") for p in placed[k]} | {INIT[1], BSS[1]}
claimed_all = set(claimed) | {o[5] for k in overflow for o in overflow[k] if len(o) > 5 and o[5] is not None} | {so for so, _ in stubs}
term = lambda h: h in (0x000B, 0x002B) or (h & 0xF0FF) in (0x402B, 0x0023) or (h >> 12) == 0xA
uo_addrs = set(useorig.values())
live_starts = set()
for live_round in range(20):
    dstarts = sorted(live_starts | fixed_starts)
    dstart_set = set(dstarts)
    live_fn, live_obj = set(), {}
    pool_refs = []
    todo = list(roots)
    gen_seen = set()
    gen_tails = set()
    while todo:
        v = todo.pop()
        g = generated_at(v)
        if g is not None:
            if g not in gen_seen:
                gen_seen.add(g)
                todo.extend(gen_refs.get(g, ()))
                j = bisect.bisect_left(ofa, g)
                if g in gen_plain_at and j < len(ofa) and ofa[j] == g:
                    pa, fs = gen_plain_at[g], ofn[j][1]
                    gb = bytearray(img[pa - BASE:pa - BASE + fs])
                    for wo, wv in gen_words[g].items():
                        if wo + 4 <= fs:
                            gb[wo:wo + 4] = wv.to_bytes(4, "little")
                    for off in range((4 - g % 4) % 4, fs - 3, 4):
                        todo.append(int.from_bytes(gb[off:off + 4], "little"))
                    for off in range(0, fs - 1, 2):
                        h = int.from_bytes(gb[off:off + 2], "little")
                        if (h >> 12) in (0xA, 0xB):
                            d = h & 0xFFF
                            d = d - 0x1000 if d & 0x800 else d
                            todo.append(g + off + 4 + 2 * d)
                        lit = None
                        if (h >> 12) == 0xD or (h >> 8) == 0xC7:
                            lit, ln = ((g + off) & ~3) + 4 + (h & 0xFF) * 4, 4
                        elif (h >> 12) == 0x9:
                            lit, ln = g + off + 4 + (h & 0xFF) * 2, 2
                        if lit is not None and not g <= lit < g + fs and TEXT[0] <= lit < TEXT[1]:
                            pool_refs.append((lit, ln))
                            if (h >> 8) == 0xC7:
                                todo.append(lit)
                            if ln == 4 and generated_at(lit) is None:
                                todo.append(int.from_bytes(R[lit - BASE:lit - BASE + 4], "little"))
                    tail = [int.from_bytes(gb[o_:o_ + 2], "little") for o_ in range(max(0, fs - 8), fs - 1, 2)]
                    if not any(term(h) for h in tail) and j + 1 < len(ofn):
                        todo.append(ofn[j + 1][0])
                elif not TEXT[0] <= g < TEXT[1]:
                    e = gen_end[g]
                    k = bisect.bisect_right(dstarts, g)
                    nxd = dstarts[k] if k < len(dstarts) else BSS[1]
                    if e < nxd and generated_at(e) == e:
                        todo.append(e)
                    elif e < nxd and not in_placed(e) and e not in live_obj:
                        jj = bisect.bisect_right(pcs, e)
                        nx2 = min(nxd, pcs[jj]) if jj < len(pcs) else nxd
                        live_obj[e] = nx2
                        gen_tails.add(e)
                        if e < BSS[0]:
                            for off in range((4 - e % 4) % 4, nx2 - e - 3, 4):
                                todo.append(int.from_bytes(R[e - BASE + off:e - BASE + off + 4], "little"))
                        if nx2 < nxd and generated_at(nx2) == nx2:
                            todo.append(nx2)
            continue
        if not BASE <= v < BSS[1] or (GAME[0] <= v < GAME[1] and v not in uo_addrs) or in_placed(v):
            continue
        if v in claimed_all:
            continue
        j = bisect.bisect_right(ofa, v) - 1
        if TEXT[0] <= v < TEXT[1] and j >= 0 and v < ofn[j][0] + ofn[j][1]:
            fa, fs = ofn[j]
            if fa in claimed_all:
                continue
            if fa in live_fn:
                continue
            live_fn.add(fa)
            b = R[fa - BASE:fa + fs - BASE]
            for off in range((4 - fa % 4) % 4, fs - 3, 4):
                todo.append(int.from_bytes(b[off:off + 4], "little"))
            for off in range(0, fs - 1, 2):
                h = int.from_bytes(b[off:off + 2], "little")
                if (h >> 12) in (0xA, 0xB):
                    d = h & 0xFFF
                    d = d - 0x1000 if d & 0x800 else d
                    todo.append(fa + off + 4 + 2 * d)
                pc = fa + off
                lit = None
                if (h >> 12) == 0xD or (h >> 8) == 0xC7:
                    lit, ln = ((pc & ~3) + 4 + (h & 0xFF) * 4), 4
                elif (h >> 12) == 0x9:
                    lit, ln = pc + 4 + (h & 0xFF) * 2, 2
                if lit is not None and not fa <= lit < fa + fs and TEXT[0] <= lit < TEXT[1]:
                    pool_refs.append((lit, ln))
                    if (h >> 8) == 0xC7:
                        todo.append(lit)
                    if ln == 4:
                        todo.append(int.from_bytes(R[lit - BASE:lit - BASE + 4], "little"))
            tail =[int.from_bytes(b[o_:o_ + 2], "little") for o_ in range(max(0, fs - 8), fs - 1, 2)]
            if not any(term(h) for h in tail) and j + 1 < len(ofn):
                todo.append(ofn[j + 1][0])
            continue
        if v in live_obj:
            gen_tails.discard(v)
            continue
        if TEXT[0] <= v < TEXT[1]:
            nx = ofa[j + 1] if j + 1 < len(ofa) else TEXT[1]
        else:
            nx = dstarts[bisect.bisect_right(dstarts, v)]
        jj = bisect.bisect_right(pcs, v)
        if jj < len(pcs):
            nx = min(nx, pcs[jj])
            if nx == pcs[jj] and not TEXT[0] <= nx < TEXT[1] and generated_at(nx) == nx:
                todo.append(nx)
        live_obj[v] = nx
        if v < BSS[0]:
            b = R[v - BASE:nx - BASE]
            for off in range((4 - v % 4) % 4, len(b) - 3, 4):
                todo.append(int.from_bytes(b[off:off + 4], "little"))
    if set(live_obj) - gen_tails <= live_starts:
        break
    live_starts |= set(live_obj) - gen_tails


def merge(rs):
    out = []
    for a, e in sorted(rs):
        if out and a <= out[-1][1]:
            out[-1][1] = max(out[-1][1], e)
        else:
            out.append([a, e])
    return out


ofsz = dict(ofn)
keep_t = merge([[a_, a_ + l_] for a_, l_ in pool_refs] + [[fa, fa + ofsz[fa]] for fa in live_fn] + [[a, e] for a, e in live_obj.items() if a < INIT[0]])
keep_d = merge([[a, e] for a, e in live_obj.items() if INIT[0] <= a < INIT[1]])
keep_b = merge([[a, e] for a, e in live_obj.items() if BSS[0] <= a])


def clip(rs, cover):
    out = []
    for a, e in rs:
        pos = a
        for c0, c1 in cover:
            if c1 <= pos or c0 >= e:
                continue
            if c0 > pos:
                out.append([pos, c0])
            pos = max(pos, c1)
        if pos < e:
            out.append([pos, e])
    return out


refc = [r for r in clip(keep_t, pcov) if TEXT[0] <= r[0] and r[1] <= TEXT[1]]
refd = [r for r in clip(keep_d, pcov) if INIT[0] <= r[0] and r[1] <= INIT[1]]
refb = [r for r in clip(keep_b, pcov) if BSS[0] <= r[0] and r[1] <= BSS[1]]
fixed = {"text": [(p[0], p[0] + p[1]) for p in placed["text"]] + [(a, e) for a, e in refc] + [(so, so + 12) for so, _ in stubs],
         "init": [(p[0], p[0] + p[1]) for p in placed["init"]] + [(a, e) for a, e in refd],
         "bss": [(p[0], p[0] + p[1]) for p in placed["bss"]] + [(a, e) for a, e in refb]}
if os.environ.get("GJ_OBJ_EXTENTS", "1") == "1":
    ds = sorted(dref | {INIT[1], BSS[1]})
    live_ref = set()
    for a_, e_ in refc + [(p[0], p[0] + p[1]) for p in placed["text"] if not GAME[0] <= p[0] < GAME[1]]:
        for off in range(a_ + (4 - a_ % 4) % 4, e_ - 3, 4):
            live_ref.add(int.from_bytes(R[off - BASE:off - BASE + 4], "little"))
    for k, (r0, r1) in (("bss", BSS),):
        for i, d in enumerate(ds[:-1]):
            if r0 <= d < r1 and d in live_ref:
                fixed[k].append((d, min(ds[i + 1], r1)))
free = {}
for k in fixed:
    pos, hs = region[k][0], []
    for a, e in sorted(fixed[k]) + [(region[k][1], region[k][1])]:
        if a > pos:
            hs.append([pos, a])
        pos = max(pos, e)
    free[k] = hs
LOW = (HI + 0x21000, HI + 0x39000)
region["low"] = LOW
placed["low"] = []
free["low"] = [list(LOW)]
free_before = {k: sum(e - a for a, e in free[k]) for k in free}
order = {"text": ("text", "init", "low"), "init": ("init", "text", "low"), "bss": ("bss",)}
arr_h = max(free["init"], key=lambda h: h[1] - h[0])
arr_at = (arr_h[0] + 31) // 32 * 32
arr_h[0] = arr_at + 0x200
surv_path = os.path.join(OUT, "survivors.tsv")
surv = set()
if os.path.exists(surv_path) and not os.environ.get("GJ_PASS1"):
    surv = set(tuple(l.rstrip("\n").split("\t")[:2]) for l in open(surv_path) if l.strip())
    for k in overflow:
        overflow[k] = [o for o in overflow[k] if o[4] in ("useorig", "extra") or (o[0], o[1]) in surv or (o[0], o[1]) in stubbed
                       or (o[0], o[1]) in slot_owners
                       or (o[0], "libshenmue2_dc_core.a(%s)" % o[1].split("/")[-1]) in surv]
pass1 = bool(os.environ.get("GJ_PASS1"))
packed = Counter()
loaded_in_bss = []
extra = os.path.join(OUT, "extra_overflow.tsv")
if os.path.exists(extra):
    for l in open(extra):
        sec_, obj_, sz_, k_ = l.rstrip("\n").split("\t")
        overflow[k_].append([sec_, obj_, ".extra", int(sz_, 16), "extra"])
        align[(obj_, sec_)] = 4
secaddr ={(s[1], s[4]): s[2] for s in secs}


def zero_data(o):
    a = secaddr.get((o[0], o[1]))
    return a is not None and not any(img[a - BASE:a - BASE + o[3]])


with open(OUT + "/overflow_all.tsv", "w") as f_:
    for k_, rows_ in overflow.items():
        for o_ in rows_:
            f_.write(chr(9).join([k_] + [("%08x" % x) if isinstance(x, int) and x > 0xffffff else str(x) for x in o_]) + chr(10))
for k in ("bss", "text", "init"):
    keep = []
    for o in sorted(overflow[k], key=lambda o: ((o[0], o[1]) in slot_owners, -o[3])):
        uo_dead = o[4] == "useorig" and (o[0], o[1]) not in surv and (o[0], "libshenmue2_dc_core.a(%s)" % o[1].split("/")[-1]) not in surv
        if uo_dead or pass1:
            keep.append(o)
            continue
        al = max(2, align.get((o[1], o[0]), 1))
        if (o[0], o[1]) in stubbed:
            al = max(al, 4)
        put = None
        for r in (("bss",) + order[k] if k == "init" and zero_data(o) else order[k]):
            for h in free[r]:
                st = (h[0] + al - 1) // al * al
                if st + o[3] <= h[1]:
                    put = (r, st)
                    h[0] = st + o[3]
                    break
            if put:
                break
        if not put and k in ("text", "init"):
            for h in reversed(free["bss"]):
                st = (h[1] - o[3]) // al * al
                if st >= h[0]:
                    put = ("bss", st)
                    h[1] = st
                    break
            if put:
                loaded_in_bss.append(put[1])
        if put and o[3]:
            placed[put[0]].append([put[1], o[3], o[0], o[1], o[2], 0, "packed"])
            packed[put[0]] += o[3]
        else:
            keep.append(o)
    overflow[k] = keep
heap = max(((e - a, a, e) for a, e in free["bss"]), default=(0, 0, 0))
with open(OUT + "/ref.S", "w") as f:
    for a, e in refc:
        f.write('.section .ref.t.%08x,"ax"\n.incbin "%s", %d, %d\n' % (a, REF, a - BASE, e - a))
    for a, e in refd:
        f.write('.section .ref.d.%08x,"aw"\n.incbin "%s", %d, %d\n' % (a, REF, a - BASE, e - a))
syms.append("__dc_bss_clear_end = 0x%08x;" % (min(loaded_in_bss) if loaded_in_bss else BSS[1]))
syms.append("__dc_heap_lo = 0x%08x;" % ((heap[1] + 31) // 32 * 32))
syms.append("__dc_heap_hi = 0x%08x;" % (heap[2] // 32 * 32))
live_report = {"roots": len(roots), "live_functions": len(live_fn), "live_objects": len(live_obj), "kept_text": sum(e - a for a, e in refc),
               "kept_data": sum(e - a for a, e in refd), "kept_bss": sum(e - a for a, e in refb), "free": free_before, "packed": dict(packed),
               "heap": hex(heap[0])}

ovf = {}
for k in overflow:
    ovf[k] = "\n".join(("        . = ALIGN(%d);\n        %s = .;\n" % (stubbed[(o[0], o[1])][1], stubbed[(o[0], o[1])][0]) if (o[0], o[1]) in stubbed else "") +
                       ("        %s(%s)" if pass1 else "        KEEP(%s(%s))") % (q(o[1]), o[0]) for o in overflow[k] if o[4] != "useorig" or (o[0], o[1]) in surv)

script = """SECTIONS
{
    .lowpack 0x%08x : SUBALIGN(2)
    {
%s
    }
    .text 0x%08x : SUBALIGN(2)
    {
%s
        . = 0x%x;
    }
    .rodata 0x%08x : { }
    .data 0x%08x : SUBALIGN(1)
    {
%s
        . = 0x%x;
    }
    .bss 0x%08x : SUBALIGN(1)
    {
%s
        . = 0x%x;
    }
    .text_overflow ALIGN(32) : { . = ALIGN(32);
%s
        *(.text .text.* .gnu.linkonce.t.* PSG PSG32)
    }
    .data_overflow ALIGN(32) : {
%s
        *(.rodata .rodata.* .gnu.linkonce.r.* .data .data.* .gnu.linkonce.d.* CSG DSG CSG32 DSG32)
    }
    .preinit_array : { KEEP(*(.preinit_array)) }
    .init_array : { KEEP(*(.init_array)) }
    .fini_array : { KEEP(*(.fini_array)) }
    .ctors : { KEEP(*(.ctors)) }
    .bss_overflow ALIGN(32) : {
%s
        *(.bss .bss.* .gnu.linkonce.b.* COMMON BSG BSG32)
        . = ALIGN(32);
    }
    __dc_overflow_end = .;
}
%s
""" % (LOW[0], body("low", [], ""), TEXT[0], body("text", refc, "t"), TEXT[1] - TEXT[0], INIT[0], INIT[0], body("init", refd, "d"), INIT[1] - INIT[0], BSS[0], body("bss", [], ""), BSS[1] - BSS[0],
       ovf["text"], ovf["init"], ovf["bss"], "\n".join(syms))
open(OUT + "/placed.ld", "w").write(script)
with open(OUT + "/overflow.tsv", "w") as f:
    f.write("kind\tsection\tobject\tsize\twhy\torig_addr\troom\n")
    for k in overflow:
        for o in overflow[k]:
            f.write("%s\t%s\t%s\t%x\t%s\t%s\t%s\n" % (k, o[0], o[1], o[3], o[4], "%08x" % o[5] if len(o) > 5 else "", "%x" % o[7] if len(o) > 7 else ""))
res = {k: {"placed": len(placed[k]), "placed_bytes": sum(p[1] for p in placed[k]), "overflow": len(overflow.get(k, [])),
           "overflow_bytes": sum(o[3] for o in overflow.get(k, []))} for k in placed}
res["ref_text_bytes"] = sum(e - a for a, e in refc)
res["ref_data_bytes"] = sum(e - a for a, e in refd)
res["lib_symbols"] = lib_tr
res["stubs"] = len(stubs)
res["auto_useorig"] = len(auto_uo)
open(OUT + "/auto_useorig.tsv", "w").write("".join("%s\t%08x\n" % x for x in auto_uo))
res["live"] = live_report
res["overflow_why"] = Counter(o[4] for k in overflow for o in overflow[k])
print(json.dumps(res, indent=1))
