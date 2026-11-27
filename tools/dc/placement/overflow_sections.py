import re, sys

mp, out = sys.argv[1:3]
kind = {".text_overflow", ".data_overflow", ".bss_overflow"}
cur, pend, rows = None, None, set()
for l in open(mp):
    l = l.rstrip("\n")
    m = re.match(r"^(\.\S+)\s+0x[0-9a-f]+\s+0x[0-9a-f]+", l) or re.match(r"^(\.\S+)$", l)
    if m and not l.startswith(" "):
        cur = m[1] in kind
        pend = None
        continue
    if not cur:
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
    if sz:
        rows.add((sec, obj))
open(out, "w").write("".join("%s\t%s\n" % r for r in sorted(rows)))
print(len(rows), "surviving overflow sections")
