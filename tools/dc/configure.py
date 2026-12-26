#!/usr/bin/env python3
"""Generate the Dreamcast source-object link from its build configuration, or partition an SHC original into its objects."""

import argparse
import json
import os
from fnmatch import fnmatchcase
from pathlib import Path
import shlex
import sys


def elf_section_names(path):
    """Section names of a 32-bit little-endian ELF object."""
    import struct
    data = Path(path).read_bytes()
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2e)
    headers = [struct.unpack_from("<IIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    strtab_off = headers[shstrndx][4]
    return [data[strtab_off + h[0]:data.index(b"\0", strtab_off + h[0])].decode() for h in headers]


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    if isinstance(data, str):
        data = data.encode()
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


def members(path):
    raw = path.read_bytes()
    if raw[:8] != b"!<arch>\n":
        raise ValueError(f"Expected a GNU archive: {path}")
    offset, names = 8, b""
    while offset < len(raw):
        header = raw[offset:offset + 60]
        if len(header) != 60 or header[58:] != b"`\n":
            raise ValueError(f"Invalid archive member in {path}")
        size = int(header[48:58])
        contents = raw[offset + 60:offset + 60 + size]
        if len(contents) != size:
            raise ValueError(f"Truncated archive member in {path}")
        offset += 60 + size + (size & 1)
        name = header[:16].decode().strip()
        if name == "//":
            names = contents
        elif name != "/":
            if name.startswith("/") and name[1:].isdigit():
                name = names[int(name[1:]):].split(b"/\n", 1)[0].decode()
            else:
                name = name.rstrip("/")
            yield name, contents


def partition(args, parser):
    """Split an SHC-built original into translation-unit atoms and map them onto our objects."""
    import bisect
    import collections
    import re
    import struct
    try:
        import yaml
        from check_image import read_symbols
        from match_image import reference_bytes
        from placement.shc_functions import Placer, tables, units
        config = yaml.safe_load(args.config.read_text())
        native, build = config["reference"], args.build_dir.resolve()
        if config["options"]["compiler"] != "SHC":
            raise ValueError("Only an SHC configuration is partitioned")
        reference = reference_bytes(args.reference, native)
        base, end, game = native["base"], native["end"], (native["game"]["start"], native["game"]["end"])
        data0 = min(section["start"] for section in native["sections"] if section["kind"] == "data")
        pairs, sizes = tables(read_symbols(args.config.parent / config["symbols"]))
        starts = sorted(a for a in set(sizes) | set(pairs.values()) if game[0] <= a < game[1])
        limits = [starts[i + 1] if i + 1 < len(starts) else game[1] for i in range(len(starts))]
        n = len(starts)
        byaddress = {a: name for name, a in pairs.items()}

        def owner(address):
            index = bisect.bisect_right(starts, address) - 1
            return index if index >= 0 and address < limits[index] else None

        together = [0] * (n + 1)
        private = collections.defaultdict(set)
        shared = bsrs = 0
        for i, start in enumerate(starts):
            offset, stop = 0, limits[i] - start
            code_end = stop
            while offset < min(stop, code_end):
                pc = start + offset
                word = struct.unpack_from("<H", reference, pc - base)[0]
                top = word >> 12
                target = None
                if top == 0xD or word >> 8 == 0xC7:
                    target = (pc & ~3) + 4 + (word & 0xFF) * 4
                    if start < target < limits[i]:
                        code_end = min(code_end, target - start)
                    if top == 0xD and target + 4 <= end:
                        value = struct.unpack_from("<I", reference, target - base)[0]
                        value = (value & 0x0FFFFFFF) | 0x80000000
                        if data0 <= value < end + 0x400000:
                            private[value].add(i)
                elif top == 0x9:
                    target = pc + 4 + (word & 0xFF) * 2
                    if start < target < limits[i]:
                        code_end = min(code_end, target - start)
                elif top == 0xB:
                    disp = word & 0xFFF
                    disp -= 0x1000 if disp & 0x800 else 0
                    callee = owner(pc + 4 + disp * 2)
                    if callee is not None and callee != i and starts[callee] == pc + 4 + disp * 2:
                        lo, hi = min(i, callee), max(i, callee)
                        together[lo + 1] += 1
                        together[hi + 1] -= 1
                        bsrs += 1
                if target is not None and not start <= target < limits[i]:
                    other = owner(target)
                    if other is not None and abs(other - i) < 64:
                        lo, hi = min(i, other), max(i, other)
                        together[lo + 1] += 1
                        together[hi + 1] -= 1
                        shared += 1
                offset += 2
        run, joined = 0, [False] * n
        for i in range(n):
            run += together[i]
            joined[i] = run > 0
        local = {v: s for v, s in private.items() if starts[max(s)] - starts[min(s)] < 0x4000}
        refs = collections.defaultdict(list)
        for value, users in local.items():
            for i in users:
                refs[i].append(value)
        order_break = [False] * n
        for i in range(1, n):
            before = [v for f in range(max(0, i - args.window), i) for v in refs[f]]
            after = [v for f in range(i, min(n, i + args.window)) for v in refs[f]]
            for lo, hi in ((data0, end), (end, end + 0x400000)):
                b = [v for v in before if lo <= v < hi]
                a = [v for v in after if lo <= v < hi]
                if b and a and max(b) < min(a):
                    order_break[i] = True
        cuts = [0] + [i for i in range(1, n) if not joined[i] and starts[i] % 4 == 0]
        placer = Placer(build, reference, pairs, sizes)
        sequence = collections.defaultdict(list)
        for function in placer.functions:
            if function[3]:
                sequence[function[3]].append(function[2])
        position = {name: (module, index) for module, names in sequence.items() for index, name in enumerate(names)}
        paths = {unit: re.sub(r"^src/(?:s1/)?", "", entry[0]) for unit, entry in units(build).items()}
        atoms, summary = [], collections.Counter()
        for k, c in enumerate(cuts):
            e = cuts[k + 1] if k + 1 < len(cuts) else n
            members = []
            for i in range(c, e):
                name = byaddress.get(starts[i])
                where = position.get(name)
                members.append({"address": "%08x" % starts[i], "name": name[1:] if name else None,
                                "file": paths.get(where[0], where[0]) if where else None, "index": where[1] if where else None})
            paired = all(m["name"] and m["file"] for m in members)
            files = sorted({m["file"] for m in members if m["file"]})
            clean = paired and len(files) == 1 and [m["index"] for m in members] == list(range(members[0]["index"], members[0]["index"] + len(members)))
            state = "clean" if clean else "one_file" if paired and len(files) == 1 else "paired" if paired else "partial" if files else "unpaired"
            atoms.append({"start": "%08x" % starts[c], "end": "%08x" % limits[e - 1], "strong_start": order_break[c] or c == 0,
                          "state": state, "files": files, "members": members})
            summary[state] += 1
            summary[state + "_functions"] += len(members)
        summary["atoms"] = len(atoms)
        write(build / "matching" / "units.json", json.dumps({"summary": summary, "bsr_edges": bsrs, "shared_pool_edges": shared, "atoms": atoms}, indent=1))
        print(f"[link] {json.dumps(dict(summary, bsr_edges=bsrs, shared_pool_edges=shared))}; {build / 'matching' / 'units.json'}")
    except (ImportError, OSError, ValueError, KeyError) as error:
        parser.exit(2, f"[link] {error}\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--config", type=Path, required=True)
    parser.add_argument("--build-dir", type=Path, required=True)
    parser.add_argument("--sdk-dir", type=Path)
    parser.add_argument("--syscalls", type=Path)
    parser.add_argument("--library", type=Path, action="append", default=[])
    parser.add_argument("--splat-root", type=Path)
    parser.add_argument("--reference", type=Path, help="SHC: the original image to partition into translation units")
    parser.add_argument("--window", type=int, default=40, help="SHC: functions on each side that decide a data-order break")
    args = parser.parse_args()
    if args.reference:
        return partition(args, parser)
    if not args.sdk_dir or not args.syscalls:
        parser.error("the following arguments are required: --sdk-dir, --syscalls")
    if args.splat_root:
        sys.path.insert(0, str(args.splat_root.resolve() / "src"))
    try:
        from splat import __version__
        from splat.scripts.split import initialize_segments, write_linker_script
        from splat.util import conf
        import yaml
    except ImportError as error:
        parser.exit(2, f"Install tools/dc/requirements.txt: {error}\n")
    try:
        if tuple(int(part) for part in __version__.split(".")) < (0, 50, 1):
            raise ValueError("Install splat64 0.50.1 from tools/dc/requirements.txt")
        config = yaml.safe_load(args.config.read_text())
        build = args.build_dir.resolve()
        config_dir = args.config.resolve().parent
        source_objects = {}
        for entry in json.loads((build / "compile_commands.json").read_text()):
            command = entry.get("arguments") or shlex.split(entry["command"])
            obj = Path(entry["directory"]) / command[command.index("-o") + 1]
            if any(target in obj.as_posix() for target in ("CMakeFiles/shenmue2_dc.dir/", "CMakeFiles/shenmue2_dc_core.dir/")):
                source = "src/" + entry["file"].split("/src/", 1)[1]
                if source in source_objects:
                    raise ValueError(f"Ambiguous source object: {source}")
                source_objects[source] = obj
        archives = {path.name: path for path in args.sdk_dir.glob("*.a")}
        archives.update((path.name, path) for path in args.library)
        archive_contents, objects = {}, []
        order = [line for line in (config_dir / config["objects"]).read_text().splitlines() if line and not line.startswith("#")]
        order.extend(name for name in ("src/enhancements/mods_menu_dc.c", "src/s2/mods_menu_dc.cpp") if name in source_objects)
        if len(order) != len(set(order)):
            raise ValueError("Duplicate source object in input order")
        missing = set(source_objects) - set(order)
        if missing:
            raise ValueError("Source objects missing from configuration: " + ", ".join(sorted(missing)))
        for name in order:
            keep = False
            if name.startswith("src/"):
                path, keep = source_objects[name], True
            elif name.startswith("lib/"):
                _, library, member = name.split("/", 2)
                if Path(member).name != member or Path(library).name != library:
                    raise ValueError(f"Invalid archive object: {name}")
                if library not in archive_contents:
                    archive_contents[library] = dict(members(archives[library]))
                path = build / "matching" / "objects" / library / member
                write(path, archive_contents[library][member])
            elif name == "data/debug_screen_font":
                path, keep = build / "resources/debug_screen_font.obj", True
            elif name == "external/syscalls":
                path = args.syscalls.resolve()
            else:
                raise ValueError(f"Unknown source object: {name}")
            filename = str(path) if name == "external/syscalls" else os.path.relpath(path, build)
            objects.append((name, filename, keep))
        function_before, function_sections = None, []
        if config.get("function_order"):
            lines = [line for line in (config_dir / config["function_order"]).read_text().splitlines() if line]
            if lines and lines[0].startswith("before "):
                function_before, function_sections = lines[0][len("before "):], lines[1:]
        data_sections = {}
        object_paths = {name: path for name, path, _ in objects}
        if config.get("data_order"):
            for line in (config_dir / config["data_order"]).read_text().splitlines():
                if "\t" in line:
                    columns = line.split("\t")
                    if len(columns) not in (2, 3):
                        raise ValueError(f"Invalid data order: {line}")
                    group_name, section = columns[:2]
                    owner = columns[2] if len(columns) == 3 else "*"
                    if owner != "*" and owner not in object_paths:
                        raise ValueError(f"Unknown data owner: {owner}")
                    data_sections.setdefault(group_name, []).append((section, owner))
        constructors = (config_dir / config["constructors"]).read_text().splitlines()
        ranks = {name: index for index, name in enumerate(constructors)}
        if set(constructors) - set(order):
            raise ValueError("Constructor order names an unknown source object")
        patterns = [
            ("text", ".text .text.* .gnu.linkonce.t.* PSG PSG32"),
            ("rodata", ".rodata .rodata.* .gnu.linkonce.r.* CSG CSG32 C32"),
            ("data", ".data .data.* .gnu.linkonce.d.* DSG DSG32"),
            ("preinit_array", ".preinit_array .preinit_array.*"),
            ("init_array", ".init_array .init_array.*"),
            ("fini_array", ".fini_array .fini_array.*"),
            ("ctors", ".ctors .ctors.*"),
            ("bss", ".bss .bss.* .gnu.linkonce.b.* BSG BSG32 COMMON"),
        ]
        options = dict(config["options"])
        options.update(base_path=str(build), build_path=".", target_path=str(build / "1ST_READ.BIN"),
                       extensions_path=str(Path(__file__).resolve().parent / "splat_ext"),
                       ld_script_path=str(build / "s2-sections.ld"), section_order=["." + name for name, _ in patterns])
        segments = []
        for index, (name, pattern) in enumerate(patterns):
            group = {"name": name, "type": "code", "start": options["ld_rom_start"] - config["reference"]["base"] if not index else "auto", "align": 32,
                     "section_order": ["." + name], "subsegments": []}
            if not index:
                group["vram"] = options["ld_rom_start"]
            else:
                group["follows_vram"] = patterns[index - 1][0]
            ordered = sorted(objects, key=lambda obj: ranks.get(obj[0], len(ranks))) if name == "ctors" else objects
            # globals placed in .bss by data_order must not be claimed by an object's .data wildcard first
            bss_patterns = [section for section, _ in data_sections.get("bss", []) if section.startswith(".data.")]
            for number, (object_name, path, keep) in enumerate(ordered):
                if name == "data" and bss_patterns and object_name.startswith("src/"):
                    names = elf_section_names(build / path)
                    kept = [n for n in names if n.startswith(".data.") and not any(fnmatchcase(n, p) for p in bss_patterns)]
                    group["subsegments"].append({"start": "auto", "type": "object", "name": f"{name}_{number}", "object": path,
                                                 "section": " ".join([".data"] + kept + [".gnu.linkonce.d.*", "DSG", "DSG32"]),
                                                 "linker_section_order": "." + name, "keep": keep})
                    continue
                # GameJam function order: each mapped function's section, from whichever object holds it
                if name == "text" and object_name == function_before:
                    for fn_index, section in enumerate(function_sections):
                        group["subsegments"].append({"start": "auto", "type": "object", "name": f"text_fn_{fn_index}", "object": "*",
                                                     "section": section, "linker_section_order": ".text", "keep": True})
                # GameJam data order: each paired global's section, grouped by our output section
                if name in data_sections and object_name == function_before:
                    for data_index, (section, owner) in enumerate(data_sections[name]):
                        group["subsegments"].append({"start": "auto", "type": "object", "name": f"{name}_data_{data_index}",
                                                     "object": "*" if owner == "*" else object_paths[owner],
                                                     "section": section, "linker_section_order": "." + name, "keep": True})
                group["subsegments"].append({"start": "auto", "type": "object", "name": f"{name}_{number}",
                                             "object": path, "section": pattern, "linker_section_order": "." + name, "keep": keep})
            # every object is listed above; with .bss placement active the catch-all must leave .data.<name> sections alone
            unlisted = ".data .gnu.linkonce.d.* DSG DSG32" if name == "data" and bss_patterns else pattern
            group["subsegments"].append({"start": "auto", "type": "object", "name": name + "_unlisted", "object": "*",
                                         "section": unlisted, "linker_section_order": "." + name})
            segments.append(group)
        segments.append([config["reference"]["end"] - config["reference"]["base"]])
        resolved = build / "matching" / "splat.yml"
        write(resolved, yaml.safe_dump({"options": options, "segments": segments}, sort_keys=False))
        os.chdir(build)
        loaded = conf.load([resolved], modes=["ld"])
        write_linker_script(initialize_segments(loaded["segments"]))
        # .bss now also receives all-zero .data.<name> sections; it still occupies no file space
        script = build / "s2-sections.ld"
        text = script.read_text()
        text = text.replace("*(.data .gnu.linkonce.d.* DSG DSG32);", "*(.data .gnu.linkonce.d.* DSG DSG32);\n        *(.data.*);")
        import re as _re
        script.write_text(_re.sub(r"(?m)^(\s*\.bss\s+\S+)\s*:\s*AT\(", r"\1 (NOLOAD) : AT(", text, count=1))
        (build / "s2-sections.ld").touch()
        print(f"[link] {len(objects)} input objects; {build / 's2-sections.ld'}")
    except (OSError, ValueError, KeyError) as error:
        parser.exit(2, f"[link] {error}\n")


if __name__ == "__main__":
    main()
