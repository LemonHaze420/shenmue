import os, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from match_image import function_key
P = sys.argv[1]
T = os.environ.get("GJ_DATAPLACE", os.path.join(os.path.dirname(os.path.abspath(__file__)), "dataplace.tsv"))
MAP = os.environ["GJ_NORMAL_MAP"]
ov = {}
for l in open(T):
    p = l.split()
    if len(p) >= 2 and not l.startswith("#"):
        ov[function_key(p[0])] = p[1]
rows = open(P).read().splitlines()
n = 0
have = set()
for i, r in enumerate(rows[1:], 1):
    c = r.split("\t")
    if function_key(c[1]) in ov:
        c[5] = ov[function_key(c[1])]
        rows[i] = "\t".join(c)
        n += 1
        have.add(function_key(c[1]))
missing = set(ov) - have
if missing:
    lines = open(MAP).read().splitlines()
    for i, l in enumerate(lines):
        one = re.match(r"\s*(\S+)\s+(0x[0-9a-f]+\s+0x[0-9a-f]+ \S+)$", l)
        s = one[1] if one else l.strip()
        key = function_key(s)
        if key in missing and (one or i + 1 < len(lines)):
            m = re.match(r"\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)", " " + one[2] if one else lines[i + 1])
            if m:
                out = ".text" if s.startswith(".text.") else ".bss" if int(ov[key], 16) >= int(os.environ.get("GJ_BSS_START", "0x0c25af00"), 16) else ".data"
                rows.append("\t".join([out, s, m[3], "%08x" % int(m[1], 16), "%x" % int(m[2], 16), ov[key], "1", "1"]))
                n += 1
                missing.discard(key)
open(P, "w").write("\n".join(rows) + "\n")
print("dataplace overrides", n, "of", len(ov), "unresolved", sorted(missing))
