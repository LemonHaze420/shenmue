#!/usr/bin/env python3
import argparse
import contextlib
import io
import re
import shutil
import subprocess
import sys
from pathlib import Path


def run(shc, compiler, tool, arguments, directory):
    output = io.StringIO()
    try:
        with contextlib.redirect_stdout(output):
            shc.run_tool(compiler, tool, arguments, directory)
    except ValueError:
        pass
    return output.getvalue()


def module_object(shc, args):
    directory = args.output.parent
    directory.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(args.library, directory / "in.lib")
    args.output.unlink(missing_ok=True)
    (directory / "module.sub").write_bytes(f"input in.lib({args.module})\r\nform r\r\noutput {args.output.name}\r\nexit\r\n".encode())
    text = run(shc, args.compiler_root, "lnk", ["-SUB=module.sub"], directory)
    (directory / "in.lib").unlink(missing_ok=True)
    errors = [line for line in text.splitlines() if re.match(r"\*\*\s+(?!10[57]\b)\d+", line)]
    if errors or not args.output.is_file():
        print(text, end="")
        raise SystemExit(f"[dc_layout] cannot extract {args.module} from {args.library}")
    if args.realign:
        retarget(args.output, args.realign, args.realign, 4)
    if args.rename:
        section, name = args.rename.split("=")
        retarget(args.output, section, name, 0)


def retarget(path, section, name, alignment):
    data, old, position = bytearray(path.read_bytes()), section.encode(), 0
    while (k := data.find(b"\xff\xc0" + bytes([len(old)]) + old, position)) >= 0:
        start, position = k - 16, k + 1
        size = data[start + 1]
        if data[start] == 0x88 and start + size == k + len(old) + 4 and sum(data[start:start + size]) & 0xFF == 0xFF:
            record = data[start:k + 2] + bytes([len(name)]) + name.encode()
            record[1] = len(record) + 1
            if alignment:
                record[11:15] = alignment.to_bytes(4, "big")
            record.append((0xFF - sum(record)) & 0xFF)
            data[start:start + size] = record
            position = start + len(record)
    path.write_bytes(bytes(data))


def pad_object(shc, args):
    directory = args.output.parent
    directory.mkdir(parents=True, exist_ok=True)
    source = directory / (args.output.stem + ".src")
    source.write_bytes(f" .SECTION {args.section},CODE,ALIGN=4\r\n .DATAB.B {args.size},0\r\n .END\r\n".encode())
    args.output.unlink(missing_ok=True)
    text = run(shc, args.compiler_root, "asmsh", [source.name, "-cpu=sh4", "-object=" + args.output.name], directory)
    if not args.output.is_file():
        print(text, end="")
        raise SystemExit(f"[dc_layout] cannot assemble {source}")


def module_starts(path):
    starts, lines, section = {}, path.read_text(errors="replace").splitlines(), None
    for i, line in enumerate(lines[:-1]):
        m = re.match(r"^(\S+)?\s+H'([0-9A-F]{8})\s+-\s+H'([0-9A-F]{8})\s+H'([0-9A-F]{8})\s*$", line)
        section = m[1] if m and m[1] else section
        unit = lines[i + 1].split()
        if m and int(m[4], 16) and len(unit) >= 2 and not unit[0].startswith("H'"):
            starts.setdefault((unit[1], section), int(m[2], 16))
    return starts


def link(shc, args, forward):
    rows = [line.split("\t") for line in args.dynamic.read_text().splitlines() if line.strip()]
    alignments = [int(row.pop()) for row in rows]
    objects = [line for line in args.objects_file.read_text().splitlines() if line.strip()]
    pads = [0] * len(rows)
    assembled = {}
    directory = args.dynamic.parent
    listing = directory / "objects_dynamic.txt"
    output = Path(forward[forward.index("--output") + 1]).resolve()
    for _ in range(6):
        inputs = list(objects)
        for k, (path, section, module, target) in enumerate(rows):
            if pads[k]:
                pad = directory / f"dynamic{k}.obj"
                if assembled.get(pad) != pads[k]:
                    pad_object(shc, argparse.Namespace(compiler_root=args.compiler_root, section=section, size=pads[k], output=pad))
                    assembled[pad] = pads[k]
                inputs.insert(inputs.index(path), str(pad))
        listing.write_text("\n".join(inputs) + "\n")
        status = subprocess.run([sys.executable, str(args.tools / "shc.py"), "link", "--compiler-root", str(args.compiler_root),
                                 "--objects-file", str(listing), *forward]).returncode
        if status:
            raise SystemExit(status)
        starts = module_starts(output.with_suffix(".map"))
        shift, changed = 0, False
        for k, (path, section, module, target) in enumerate(rows):
            if (module, section) not in starts:
                continue
            want = (int(target, 16) & 0x1fffffff) - (starts[module, section] & 0x1fffffff) - shift
            want -= want % 4
            if want >= 4:
                pads[k] += want
                shift += want
                changed = True
        if not changed:
            for (path, section, module, target), alignment in zip(rows, alignments):
                if starts.get((module, section), 0) % alignment:
                    raise SystemExit(f"[dc_layout] {module} is not {alignment}-byte aligned")
            return
    raise SystemExit("[dc_layout] dynamic padding did not settle")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--tools", type=Path, required=True)
    parser.add_argument("--compiler-root", type=Path, required=True)
    modes = parser.add_subparsers(dest="mode", required=True)
    module = modes.add_parser("module")
    module.add_argument("--library", type=Path, required=True)
    module.add_argument("--module", required=True)
    module.add_argument("--output", type=Path, required=True)
    module.add_argument("--realign")
    module.add_argument("--rename")
    pad = modes.add_parser("pad")
    pad.add_argument("--section", required=True)
    pad.add_argument("--size", type=int, required=True)
    pad.add_argument("--output", type=Path, required=True)
    linker = modes.add_parser("link")
    linker.add_argument("--objects-file", type=Path, required=True)
    linker.add_argument("--dynamic", type=Path, required=True)
    args, forward = parser.parse_known_args()
    sys.path.insert(0, str(args.tools))
    import shc
    args.compiler_root = args.compiler_root.resolve()
    if args.mode == "link":
        link(shc, args, forward)
        return
    if forward:
        parser.error("unrecognized arguments: " + " ".join(forward))
    args.output = args.output.resolve()
    if args.mode == "module":
        module_object(shc, args)
    else:
        pad_object(shc, args)


if __name__ == "__main__":
    main()
