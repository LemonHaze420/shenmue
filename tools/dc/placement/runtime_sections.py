import re, sys

mp, out = sys.argv[1:3]
kind = {".text_overflow": "text", ".data_overflow": "init", ".bss_overflow": "bss"}
cur, pend, tot = None, None, {}
for l in open(mp):
    l = l.rstrip("\n")
    m = re.match(r"^(\.\S+)\s+0x[0-9a-f]+\s+0x[0-9a-f]+", l)
    if m and not l.startswith(" "):
        cur = kind.get(m[1])
        pend = None
        continue
    if cur is None:
        continue
    m = re.match(r"^ (\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$", l)
    if m:
        sec, sz, obj = m[1], int(m[3], 16), m[4]
    else:
        m2 = re.match(r"^ (\S+)$", l)
        if m2:
            pend = m2[1]
            continue
        m3 = re.match(r"^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$", l)
        if not (m3 and pend):
            continue
        sec, sz, obj = pend, int(m3[2], 16), m3[3]
        pend = None
    if sz and ("sdk-runtime/" in obj or "gcc2952" in obj or "libnosys" in obj):
        key = (sec, obj, cur)
        tot[key] = (tot.get(key, 0) + sz + 3) // 4 * 4
        if "gcc2952" in obj:
            tot[key] += 0x800
open(out, "w").write("".join("%s\t%s\t%x\t%s\n" % (k[0], k[1], v, k[2]) for k, v in tot.items()))
print(len(tot), "extra sections", hex(sum(tot.values())))
