import os, re, sys
P = sys.argv[1]
T = os.environ.get("GJ_DATAPLACE", os.path.join(os.path.dirname(os.path.abspath(__file__)), "dataplace.tsv"))
MAP = os.environ["GJ_NORMAL_MAP"]
ov = {}
for l in open(T):
    p = l.split()
    if len(p) >= 2 and not l.startswith("#"):
        ov[p[0]] = p[1]
rows = open(P).read().splitlines()
n = 0
have = set()
for i, r in enumerate(rows[1:], 1):
    c = r.split("\t")
    if c[1] in ov:
        c[5] = ov[c[1]]
        rows[i] = "\t".join(c)
        n += 1
        have.add(c[1])
missing = set(ov) - have
if missing:
    lines = open(MAP).read().splitlines()
    for i, l in enumerate(lines):
        s = l.strip()
        if s in missing and i + 1 < len(lines):
            m = re.match(r"\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)", lines[i + 1])
            if m:
                out = ".bss" if int(ov[s], 16) >= int(os.environ.get("GJ_BSS_START", "0x0c25af00"), 16) else ".data"
                rows.append("\t".join([out, s, m[3], "%08x" % int(m[1], 16), "%x" % int(m[2], 16), ov[s], "1", "1"]))
                n += 1
                missing.discard(s)
open(P, "w").write("\n".join(rows) + "\n")
print("dataplace overrides", n, "of", len(ov), "unresolved", sorted(missing))
