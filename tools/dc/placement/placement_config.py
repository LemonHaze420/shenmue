import os
import re

CFG = os.environ["GJ_CONFIG"]
_t = open(CFG).read()
BASE = int(re.search(r"\n  base: (0x[0-9a-fA-F]+)", _t)[1], 16)
_m = re.search(r"game: \{start: (0x[0-9a-fA-F]+), end: (0x[0-9a-fA-F]+)\}", _t)
GAME = (int(_m[1], 16), int(_m[2], 16))
_s = {n: (int(a, 16), int(b, 16)) for n, a, b in re.findall(r"name: (\.\w+), kind: \w+, start: (0x[0-9a-fA-F]+), end: (0x[0-9a-fA-F]+)", _t)}
TEXT, INIT, BSS = _s[".text"], _s[".data"], _s[".bss"]
HI = BASE & 0xFF000000
