#!/usr/bin/env python3
"""Place recovered functions at native addresses over an external reference and measure the result."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shlex
import subprocess
import sys

from check_image import generated, inspect, read_symbols, write_rows
from match_image import Elf, compare, reference_bytes, write


def run(command, build, env, log):
    with log.open("w") as stream:
        result = subprocess.run(command, cwd=build, env=env, stdout=stream, stderr=subprocess.STDOUT)
    if result.returncode:
        raise ValueError(f"Command failed ({result.returncode}); see {log}")


def merge_rows(destination, source):
    previous = destination.read_text().splitlines() if destination.exists() else []
    write(destination, "\n".join(sorted(set(previous + source.read_text().splitlines()))) + "\n")


def measure(elf_path, binary, reference, config, config_dir, output):
    image = binary.read_bytes()
    result = compare(reference, image, config["base"])
    if len(reference) != len(image):
        raise ValueError("Placed image does not have the original file size")
    elf = Elf(elf_path.read_bytes())
    names = {}
    norm = lambda n: re.sub(r"(_GLOBAL_\.N\.src_[A-Za-z0-9_]*?\.cpp)[A-Za-z0-9]{6}", r"\1XXXXXX",
                            re.sub(r"\d+_GLOBAL_\.N\.(?:[A-Za-z0-9_.]*?_)?src_", "_GLOBAL_.N.src_", n))
    for _, name, symbol in elf.symbols():
        if symbol[3] & 15 == 2:
            names.setdefault(norm(name), symbol[1])
    original = {norm(line.split()[0]) for line in (config_dir / "placed/useorig.tsv").read_text().splitlines()
                if line.strip() and not line.startswith("#")}
    auto = output / "auto_useorig.tsv"
    if auto.exists():
        original.update(norm(line.split()[0]) for line in auto.read_text().splitlines() if line.strip())
    counts = dict(total=0, exact=0, original_used=0, unpaired=0, relocated=0, different=0)
    trim = lambda b: re.sub(b"(?:\x09\x00|\x00\x00)+$", b"", b)
    for line in (config_dir / "symbols.txt").read_text().splitlines():
        match = re.fullmatch(r"(\S+) = (0x[0-9a-fA-F]+); // type:func size:(0x[0-9a-fA-F]+)", line.strip())
        if not match:
            continue
        name, address, size = norm(match[1]), int(match[2], 16), int(match[3], 16)
        if not config["game"]["start"] <= address < config["game"]["end"]:
            continue
        counts["total"] += 1
        if name in original:
            counts["original_used"] += 1
        elif name not in names:
            counts["unpaired"] += 1
        elif names[name] != address:
            counts["relocated"] += 1
        else:
            offset = address - config["base"]
            exact = trim(reference[offset:offset + size]) == trim(image[offset:offset + size])
            counts["exact" if exact else "different"] += 1
    named = [(symbol[1], symbol[2], name) for _, name, symbol in elf.symbols() if name and 0 < symbol[5] < len(elf.sections)]

    def locate(name, address, size):
        name = norm(name)
        return "original_used" if name in original else (names[name], size) if name in names else "unpaired"

    report = inspect(reference, image, config, read_symbols(config_dir / "symbols.txt"), named, locate, norm)
    finish(result, counts, report, reference, image, output, "s2-dc")


def finish(result, counts, report, reference, image, output, label):
    counts["exact_percent"] = round(100 * counts["exact"] / counts["total"], 2)
    result.update(game_functions=counts, file_percent=round(100 * result["equal_bytes"] / len(reference), 2),
                  reference_sha256=hashlib.sha256(reference).hexdigest(), candidate_sha256=hashlib.sha256(image).hexdigest(),
                  reference_backed=True, comparison="Whole placed image; retained original boot, library and data bytes included",
                  checker=report[0], byte_classes=report[2])
    write(output / "image.json", json.dumps(result, indent=2) + "\n")
    write_rows(output / "functions.tsv", report[1])
    print(f"[{label}] file: {result['file_percent']:.2f}%; recovered game functions: "
          f"{counts['exact']}/{counts['total']} ({counts['exact_percent']:.2f}%); retained originals excluded from function count", flush=True)
    rows = report[0].get("game_functions", report[0]["functions"])
    print(f"[{label}] game function rows: {rows['raw_exact']} raw-exact, {rows['trimmed_exact']} trimmed-exact, "
          f"{rows['relocated_only']} relocated only, {rows['unverified_addresses']} unverified addresses, {rows['different']} different", flush=True)


def place_listing(args, build, config, config_dir, reference, output):
    """SHC compiles one code section per file, so its functions are placed as bytes over the reference instead of by a link."""
    from placement.shc_functions import place
    rows = read_symbols(config_dir / "symbols.txt")
    atoms = json.loads(args.atoms.read_text())["atoms"] if args.atoms else None
    image, placer, status, placed, states = place(build, reference, rows, args.safe, args.extend_pool, atoms)
    write(output / "1ST_READ.BIN", image)
    write(output / "placed.tsv", "".join("%s\t%08x\t%d\n" % (name, address, length) for address, (name, length) in sorted(placed.items())))
    suspects = []
    for name in sorted(placer.pairs, key=lambda n: placer.pairs[n]):
        if name.startswith("@") or name not in placer.byname or not placer.sizes.get(placer.pairs[name]):
            continue
        data, _, _ = placer.build_function(name, reference)
        if data is not None:
            address = placer.pairs[name]
            native = reference[address - config["base"]:address - config["base"] + len(data)]
            same = sum(data[i:i + 2] == native[i:i + 2] for i in range(0, len(data) - 1, 2))
            if same * 4 < len(data) // 2:
                suspects.append("%s\t%08x\t%d\t%d\n" % (name[1:], address, len(data), same))
    write(output / "suspect.tsv", "".join(suspects))

    def locate(name, address, size):
        if address in placed:
            return address, min(placed[address][1] or size, size)
        return "unpaired" if generated(name, address) or name not in placer.byname else "original_used"

    known = [(address, size, None if generated(name, address) else name) for name, address, size, _ in rows]
    report = inspect(reference, image, config, rows, known, locate)
    game = report[0]["game_functions"]
    counts = dict(total=game["total"], exact=game["trimmed_exact"], original_used=game.get("original_used", 0), unpaired=game.get("unpaired", 0),
                  relocated=0, different=game["relocated_only"] + game["unverified_addresses"] + game["different"] + game.get("unsized", 0))
    result = compare(reference, image, config["base"])
    result.update(placement=dict(status), points=len(placer.point), regions=len(placer.delta))
    finish(result, counts, report, reference, image, output, "s1-dc")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--config", type=Path, required=True)
    parser.add_argument("--build-dir", type=Path, required=True)
    parser.add_argument("--reference", type=Path, required=True)
    parser.add_argument("--binutils-prefix")
    parser.add_argument("--safe", action="store_true", help="SHC: place only functions that reproduce the reference")
    parser.add_argument("--extend-pool", action="store_true", help="SHC: let a function use the bytes up to the next row")
    parser.add_argument("--atoms", type=Path, help="SHC: translation-unit atoms from configure.py to place as groups")
    args = parser.parse_args()
    try:
        import yaml
        build, config_path = args.build_dir.resolve(), args.config.resolve()
        config_dir, settings = config_path.parent, yaml.safe_load(config_path.read_text())
        config = settings["reference"]
        reference = reference_bytes(args.reference.resolve(), config)
        output = build / "placed"
        output.mkdir(exist_ok=True)
        if settings["options"]["compiler"] == "SHC":
            place_listing(args, build, config, config_dir, reference, output)
            return 0
        if not args.binutils_prefix:
            raise ValueError("A GCC placement requires --binutils-prefix")
        write(output / "reference.bin", reference)
        env = dict(os.environ, S2_BINUTILS_PREFIX=args.binutils_prefix, GJ_CONFIG=str(config_path),
                   GJ_NORMAL_MAP=str(build / "shenmue2_dc.map"), GJ_BSS_START=hex(config["sections"][-1]["start"]),
                   GJ_AUTO_USEORIG="0", GJ_CALLER_USEORIG="0", GJ_EVICT="0", GJ_OBJ_EXTENTS="1")
        env.pop("GJ_PASS1", None)
        for variable, filename in (("USEORIG", "useorig"), ("LIBMAP", "libmap"), ("KEEP_RANGES", "keep_ranges"),
                                   ("THUNKS", "thunks"), ("DATAPLACE", "dataplace")):
            env["GJ_" + variable] = str(config_dir / "placed" / (filename + ".tsv"))
        env["GJ_CHECK_OFFSET"] = "0" if config_dir.name == "S2_JP_GAMEJAM" else "1"
        helper = Path(__file__).resolve().parent / "placement"
        def tool(name, *arguments, pass1=False):
            run([sys.executable, str(helper / (name + ".py")), *map(str, arguments)], build,
                dict(env, GJ_PASS1="1") if pass1 else env, output / (name + ".log"))
        tool("place_sections", build, config_dir / "symbols.txt", output / "reference.bin", output)
        tool("place_data", output / "placement.tsv")
        source = Path(__file__).resolve().parents[2]
        script = (source / "src/platform/dc/shenmue2_placed.ld").read_text().replace("INCLUDE placed.ld", 'INCLUDE "placed/placed.ld"')
        write(output / "shenmue2.ld", script)
        first = script.replace("__dc_segment + 0x328000)", "__dc_segment + 0x800000)")
        first = "\n".join(line for line in first.splitlines() if "overlaps the event overlay region" not in line) + "\n"
        write(output / "first.ld", first)
        command = shlex.split((build / "CMakeFiles/shenmue2_dc.dir/link.txt").read_text())
        def link(first=False):
            destination = output / ("first.elf" if first else "shenmue2_dc.elf")
            destination.unlink(missing_ok=True)
            linked, skip = [], False
            for item in command:
                if skip:
                    skip = False
                    continue
                if item == "-o":
                    linked.extend(["-o", str(destination), str(output / "ref.o"), str(output / "palette.o")])
                    skip = True
                    continue
                if item.startswith("-Wl,") and ",-T," in item:
                    item = re.sub(r",-T,[^,]+", ",-T," + str(output / ("first.ld" if first else "shenmue2.ld")), item)
                    item = re.sub(r",-Map,[^,]+", ",-Map," + str(output / ("first.map" if first else "shenmue2_dc.map")), item)
                linked.append(item)
            run(linked, build, env, output / "link.log")
        def place_link(first=False):
            tool("link_sections", build, config_dir / "symbols.txt", output / "reference.bin", output / "placement.tsv", output, pass1=first)
            run([args.binutils_prefix + "as", "--little", "-o", str(output / "ref.o"), str(output / "ref.S")], build, env, output / "assemble.log")
            link(first)
        run([args.binutils_prefix + "as", "--little", "-o", str(output / "palette.o"), str(config_dir / "placed/palette.S")],
            build, env, output / "palette.log")
        for name in ("survivors.tsv", "extra_overflow.tsv"):
            (output / name).unlink(missing_ok=True)
        place_link(True)
        tool("overflow_sections", output / "first.map", output / "survivors.tsv")
        def state():
            return tuple((output / name).read_bytes() if (output / name).exists() else b""
                         for name in ("placed.ld", "survivors.tsv", "extra_overflow.tsv"))
        for iteration in range(4):
            previous = state()
            place_link()
            for _ in range(3):
                before_extra = (output / "extra_overflow.tsv").read_bytes() if (output / "extra_overflow.tsv").exists() else b""
                tool("runtime_sections", output / "shenmue2_dc.map", output / "extra_more.tsv")
                merge_rows(output / "extra_overflow.tsv", output / "extra_more.tsv")
                extra = output / "extra_overflow.tsv"
                row = f".text.boot_shim_njSetPaletteData\t{output}/palette.o\t10\ttext\n"
                if row not in extra.read_text():
                    with extra.open("a") as stream:
                        stream.write(row)
                if extra.read_bytes() == before_extra:
                    break
                place_link()
            tool("overflow_sections", output / "shenmue2_dc.map", output / "surv_more.tsv")
            merge_rows(output / "survivors.tsv", output / "surv_more.tsv")
            print(f"[s2-dc] placement pass {iteration + 1}/4 complete", flush=True)
            if state() == previous:
                break
        binary = output / "1ST_READ.BIN"
        binary.unlink(missing_ok=True)
        run([args.binutils_prefix + "objcopy", "-O", "binary", "--gap-fill", "0", "--pad-to", hex(config["end"]),
             str(output / "shenmue2_dc.elf"), str(binary)], build, env, output / "binary.log")
        measure(output / "shenmue2_dc.elf", binary, reference, config, config_dir, output)
        return 0
    except (ImportError, OSError, ValueError, KeyError) as error:
        parser.exit(2, f"[s2-dc] {error}\n")


if __name__ == "__main__":
    raise SystemExit(main())
