#!/usr/bin/env python3
"""Report how far the unplaced S2 link extends past the native heap boundary."""

import re
import sys
from pathlib import Path


def symbol(text, name):
    match = re.search(r"^\s+0x([0-9a-f]+)\s+(?:PROVIDE \()?" + re.escape(name) + r" = ", text, re.M)
    if not match:
        sys.exit("plain link budget: %s missing from map" % name)
    return int(match[1], 16)


def main():
    map_path, target, output = Path(sys.argv[1]), sys.argv[2], Path(sys.argv[3])
    text = map_path.read_text()
    end, limit = symbol(text, "__dc_bss_end"), symbol(text, "__dc_image_limit")
    overshoot = end - limit
    output.write_text("target\t%s\nbss_end\t0x%08x\nimage_limit\t0x%08x\novershoot\t%d\n" % (target, end, limit, overshoot))
    print("S2 plain link budget %s: bss_end 0x%08x image_limit 0x%08x overshoot %d bytes (%s0x%x)"
          % (target, end, limit, overshoot, "-" if overshoot < 0 else "", abs(overshoot)))


if __name__ == "__main__":
    main()
