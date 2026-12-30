#!/usr/bin/env python3
"""Run the external Hitachi SHC tools on Windows or through WSL."""

import argparse
import base64
import hashlib
import json
import ntpath
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile


def write_changed(path, contents):
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_bytes() != contents:
        temporary = path.with_name(path.name + ".tmp")
        temporary.write_bytes(contents)
        temporary.replace(path)


def prepare_text(contents, name, header=False):
    source = contents.replace(b"\r\n", b"\n")
    output = bytearray()
    protected = []
    position = 0
    while position < len(source):
        start = position
        if source.startswith(b"//", position):
            end = source.find(b"\n", position)
            while end != -1 and source[end - 1:end] == b"\\":
                end = source.find(b"\n", end + 1)
            if end == -1:
                end = len(source)
            comment = source[position + 2:end].replace(b"/*", b"/ *").replace(b"*/", b"* /")
            begin = len(output)
            output.extend(b"/*" + comment + b" */")
            protected.append((begin, len(output)))
            position = end
        elif source.startswith(b"/*", position):
            end = source.find(b"*/", position + 2)
            if end == -1:
                raise ValueError(f"Unterminated comment: {name}")
            end += 2
            begin = len(output)
            output.extend(source[position:end])
            protected.append((begin, len(output)))
            position = end
        elif source.startswith(b'R"', position):
            opening = source.find(b"(", position + 2, position + 19)
            if opening == -1:
                output.append(source[position])
                position += 1
                continue
            delimiter = source[position + 2:opening]
            ending = b")" + delimiter + b'"'
            end = source.find(ending, opening + 1)
            if end == -1:
                raise ValueError(f"Unterminated raw string: {name}")
            end += len(ending)
            begin = len(output)
            output.extend(source[position:end])
            protected.append((begin, len(output)))
            position = end
        elif source[position] in (34, 39):
            quote = source[position]
            position += 1
            while position < len(source):
                if source[position] == 92:
                    position += 2
                elif source[position] == quote:
                    position += 1
                    break
                else:
                    position += 1
            begin = len(output)
            literal = source[start:position]
            if literal.isascii():
                output.extend(literal)
            else:
                for byte in literal.decode("utf-8").encode("euc_jp"):
                    if byte < 128:
                        output.append(byte)
                    else:
                        output.extend(b"\\%03o" % byte)
            protected.append((begin, len(output)))
        else:
            output.append(source[position])
            position += 1

    prepared = bytes(output)
    if header:
        pragmas = []
        span = 0
        for match in re.finditer(rb"(?m)^[ \t]*#[ \t]*pragma[ \t]+once\b", prepared):
            while span < len(protected) and protected[span][1] <= match.start():
                span += 1
            if span == len(protected) or not protected[span][0] <= match.start() < protected[span][1]:
                pragmas.append(match.span())
        if pragmas:
            for begin, end in reversed(pragmas):
                prepared = prepared[:begin] + prepared[end:]
            digest = hashlib.sha256(name.replace("\\", "/").encode()).hexdigest()[:20].upper()
            guard = b"SHENMUE_SHC_HEADER_" + digest.encode()
            prepared = b"#ifndef " + guard + b"\n#define " + guard + b"\n" + prepared + b"\n#endif\n"
    return prepared.replace(b"\n", b"\r\n")


def windows_path(path):
    path = str(Path(path).resolve())
    if os.name == "nt":
        return path
    return subprocess.check_output(["wslpath", "-a", "-w", path], text=True).strip()


def run_tool(compiler, name, arguments, directory, includes=(), links=()):
    executable = compiler / "bin" / (name + ".exe")
    if not executable.is_file():
        raise ValueError(f"Missing Hitachi tool: {executable}")
    spec = {
        "executable": windows_path(executable),
        "arguments": arguments,
        "directory": windows_path(directory),
        "links": list(links),
        "environment": {
            "SHC_LIB": windows_path(compiler / "bin"),
            "SHC_INC": ",".join(windows_path(p) for p in [*includes, compiler / "include"]),
            "SHC_TMP": windows_path(directory),
        },
    }
    if os.name != "nt" and not links:
        environment = dict(os.environ)
        environment.update(spec["environment"])
        environment["WSLENV"] = ":".join(spec["environment"])
        result = subprocess.run([str(executable), *arguments], cwd=directory, env=environment,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        output = result.stdout.decode(errors="replace")
        print(output, end="", flush=True)
        if name == "lnk" and re.search(r"(?m)^\*\*\s+(?!107\b)\d+\s+", output):
            raise ValueError("Hitachi linker reported errors")
        return result.returncode
    payload = base64.b64encode(json.dumps(spec).encode()).decode()
    command = """
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
$spec = [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String('PAYLOAD')) | ConvertFrom-Json
foreach ($link in $spec.links) {
  $path = Join-Path $spec.directory $link.name
  $existing = Get-Item -LiteralPath $path -Force -ErrorAction SilentlyContinue
  if ($existing) {
    if ($existing.LinkType -ne 'Junction' -or [string]$existing.Target -ne $link.target) {
      throw ('Unexpected linker input directory: ' + $path)
    }
  } else {
    New-Item -ItemType Junction -Path $path -Target $link.target | Out-Null
  }
}
foreach ($entry in $spec.environment.PSObject.Properties) {
  [Environment]::SetEnvironmentVariable($entry.Name, [string]$entry.Value, 'Process')
}
$process = Start-Process -FilePath $spec.executable -ArgumentList $spec.arguments `
  -WorkingDirectory $spec.directory -NoNewWindow -Wait -PassThru
Write-Output ('[shc-status] ' + $process.ExitCode)
""".replace("PAYLOAD", payload)
    powershell = shutil.which("powershell.exe")
    if not powershell and os.name != "nt":
        powershell = "/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"
    if not powershell:
        raise ValueError("Windows PowerShell is required to run the Hitachi tools")
    result = subprocess.run(
        [powershell, "-NoLogo", "-NoProfile", "-NonInteractive", "-EncodedCommand",
         base64.b64encode(command.encode("utf-16le")).decode()],
        stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
    )
    output = result.stdout.decode(errors="replace")
    status = re.search(r"(?m)^\[shc-status\] (-?\d+)(?=\s|<|$)", output)
    if status:
        print(output[:status.start()], end="", flush=True)
    else:
        print(output, end="", flush=True)
    if result.returncode or not status:
        raise ValueError(f"Cannot run {name}")
    if name == "lnk" and re.search(r"(?m)^\*\*\s+(?!107\b)\d+\s+", output):
        raise ValueError("Hitachi linker reported errors")
    return int(status[1])


def check_object(path):
    data = path.read_bytes()
    position = 0
    if not data or data[0] != 0x80:
        raise ValueError(f"Not a SYSROF object: {path}")
    while position < len(data):
        if position + 2 > len(data):
            raise ValueError(f"Truncated SYSROF record: {path}")
        size = data[position + 1]
        if size < 3 or position + size > len(data) or sum(data[position:position + size]) & 255 != 255:
            raise ValueError(f"Invalid SYSROF record: {path}")
        kind = data[position]
        position += size
    if kind != 0xff:
        raise ValueError(f"Missing SYSROF end record: {path}")


def prepare(args):
    root = args.source_root.resolve()
    destination = args.output.resolve()
    if root == destination or root in destination.parents:
        raise ValueError("The header cache must be outside the source tree")
    if root.is_file():
        write_changed(destination, prepare_text(root.read_bytes(), root.name, header=True))
        return
    if args.list:
        paths = [root / line for line in args.list.read_text().splitlines() if line.strip()]
    else:
        paths = root.rglob("*")
    for path in paths:
        if path.is_file() and path.suffix in (".h", ".hpp", ".inl", ".inc", ".def"):
            relative = path.relative_to(root)
            name = (Path(args.guard_prefix) / relative).as_posix()
            write_changed(destination / relative, prepare_text(path.read_bytes(), name, header=True))


def check_layout_values(path):
    data = path.read_bytes()
    groups = []
    payload = bytearray()
    pending = None
    position = 0
    while position < len(data):
        record = data[position:position + data[position + 1]]
        position += len(record)
        kind = record[0] & 0x7f
        if pending is not None and pending != kind:
            raise ValueError("Invalid SYSROF continuation")
        pending = kind
        payload.extend(record[2:-1])
        if record[0] & 0x80:
            groups.append((kind, bytes(payload)))
            payload.clear()
            pending = None
    symbols = {}
    sections = {}
    section = None
    for kind, record in groups:
        if kind == 0x14:
            cursor = 0
            while cursor < len(record):
                number = int.from_bytes(record[cursor:cursor + 2], "big")
                offset = int.from_bytes(record[cursor + 3:cursor + 7], "big")
                size = record[cursor + 7]
                name = record[cursor + 8:cursor + 8 + size]
                if name.startswith(b"_shenmue_shc_layout_"):
                    symbols[name.decode()] = number, offset
                cursor += 8 + size
        elif kind == 0x1a:
            section = int.from_bytes(record, "big")
        elif kind == 0x1c and section is not None:
            cursor = 0
            while cursor < len(record):
                mode = record[cursor]
                header = 10 if mode == 0xc0 else 6
                if mode not in (0x80, 0xc0) or cursor + header > len(record):
                    raise ValueError("Unsupported SYSROF layout data")
                offset = int.from_bytes(record[cursor + 1:cursor + 5], "big")
                count = int.from_bytes(record[cursor + 5:cursor + 9], "big") if mode == 0xc0 else 1
                cursor += header
                size = record[cursor - 1]
                if cursor + size > len(record):
                    raise ValueError("Truncated SYSROF layout data")
                for index, byte in enumerate(record[cursor:cursor + size] * count):
                    sections[section, offset + index] = byte
                cursor += size
    if not symbols:
        raise ValueError("SHC emitted no layout checks")
    for name, (section, offset) in symbols.items():
        try:
            value = bytes(sections[section, offset + index] for index in range(4))
        except KeyError:
            raise ValueError(f"Missing native layout result: {name}") from None
        if int.from_bytes(value, "little", signed=True) != 1:
            raise ValueError(f"Native layout check failed: {name}")
    print(f"[shc] {len(symbols)} native layout checks passed", flush=True)


def check_layouts(args):
    includes = args.include
    headers = []
    for path in includes[0].rglob("*.h"):
        if re.search(rb"(?m)^SHEN_CHECK_LAYOUT\(", path.read_bytes()):
            headers.append(path.relative_to(includes[0]).as_posix())
    source = args.output.with_suffix(".c")
    contents = b'#include "shenmue_dc.h"\n'
    contents += b'SHEN_CHECK_LAYOUT(compiler_check, 1);\n'
    contents += b"".join(f'#include "{name}"\n'.encode() for name in sorted(headers))
    write_changed(source, contents)
    args.source = source
    args.define += ["SHENMUE_SHC_LAYOUT_CHECKS"]
    args.option = []
    compile_source(args)
    check_layout_values(args.output)


INCLUDE_LINE = re.compile(rb'(?m)^[ \t]*#[ \t]*include[ \t]*([<"])([^>"\r\n]+)[>"]')
MACRO_INCLUDE = re.compile(rb'(?m)^[ \t]*#[ \t]*include[ \t]*[A-Za-z_]')
CACHE_ENVIRONMENT = re.compile(r"^(ASM|MDL|GEN|PEP|SHC)_")


def tree_relative(path):
    root = Path(__file__).resolve().parents[2]
    return path.relative_to(root).as_posix() if path.is_relative_to(root) else str(path)


def build_relative(path):
    build = os.getcwd()
    return "@build" + path[len(build):] if path == build or path.startswith(build + os.sep) else path


def include_closure(text, directories):
    roots = [os.path.normpath(str(d)) for d in directories]
    listings = {}

    def exists(directory, name):
        full = os.path.normpath(os.path.join(directory, name))
        folder, leaf = os.path.split(full)
        if folder not in listings:
            try:
                listings[folder] = {entry.name for entry in os.scandir(folder) if entry.is_file()}
            except OSError:
                listings[folder] = set()
        return full if leaf in listings[folder] else None

    found, missing, pending = {}, set(), [(None, text)]
    while pending:
        current, contents = pending.pop()
        if MACRO_INCLUDE.search(contents):
            return None
        for kind, name in INCLUDE_LINE.findall(contents):
            name = name.decode(errors="replace").strip()
            candidates = ([current] if kind == b'"' and current else []) + roots
            for directory in candidates:
                candidate = exists(directory, name)
                if candidate:
                    if candidate not in found:
                        with open(candidate, "rb") as handle:
                            data = handle.read()
                        found[candidate] = hashlib.sha256(data).hexdigest()
                        pending.append((os.path.dirname(candidate), data))
                    break
            else:
                missing.add((kind.decode(), name, current or ""))
    entries = []
    for header, digest in found.items():
        for index, root in enumerate(roots):
            if header.startswith(root + os.sep):
                entries.append("%d:%s:%s" % (index, header[len(root) + 1:], digest))
                break
        else:
            entries.append("abs:%s:%s" % (build_relative(header), digest))
    return sorted(entries) + sorted("missing:%s:%s:%s" % (kind, name, build_relative(current)) for kind, name, current in missing)


def compiler_identity(compiler):
    parts = [compiler.as_posix()]
    for item in sorted((compiler / "bin").iterdir()):
        if item.is_file():
            status = item.stat()
            parts.append("%s:%d:%d" % (item.name, status.st_size, status.st_mtime_ns))
    return parts


def cache_key(compiler, options, source_bytes, includes, assembly, aligned):
    if os.environ.get("SHC_CACHE", "1") == "0":
        return None
    closure = include_closure(source_bytes, [*includes, compiler / "include"])
    if closure is None:
        return None
    digest = hashlib.sha256()
    for part in [Path(__file__).read_bytes().hex(), *compiler_identity(compiler), repr(options), repr((assembly, bool(aligned))),
                 *("%s=%s" % item for item in sorted(os.environ.items()) if CACHE_ENVIRONMENT.match(item[0]) and item[0] != "SHC_CACHE"),
                 hashlib.sha256(source_bytes).hexdigest(), *closure]:
        digest.update(part.encode() if isinstance(part, str) else part)
        digest.update(b"\0")
    return digest.hexdigest()


def cache_directory():
    override = os.environ.get("SHC_CACHE_DIR")
    if override:
        return Path(override)
    root = os.environ.get("LOCALAPPDATA" if os.name == "nt" else "XDG_CACHE_HOME")
    return (Path(root) if root else Path.home() / ".cache") / "shenmue" / "shc"


def cache_store(key, obj, listing):
    entry = cache_directory() / key[:2] / key
    entry.mkdir(parents=True, exist_ok=True)
    for name, data in (("obj", obj), ("lst", listing)):
        if data is None:
            continue
        temporary = entry / ("%s.%d.tmp" % (name, os.getpid()))
        temporary.write_bytes(data)
        temporary.replace(entry / name)
    (entry / "ok").write_bytes(b"1" if listing is not None else b"0")


def cache_fetch(key):
    entry = cache_directory() / key[:2] / key
    marker = entry / "ok"
    if not marker.is_file():
        return None
    listing = entry / "lst"
    return (entry / "obj").read_bytes(), listing.read_bytes() if marker.read_bytes() == b"1" else None


def compile_source(args):
    compiler = args.compiler_root.resolve()
    source = args.source.resolve()
    output = args.output.resolve()
    unit = "u" + hashlib.sha256(tree_relative(source).encode()).hexdigest()[:16]
    directory = output.parent / "shc" / unit
    directory.mkdir(parents=True, exist_ok=True)
    assembly = source.suffix.lower() == ".src"
    staged_source = directory / (unit + (".src" if assembly else ".c"))
    staged_object = directory / (unit + ".obj")
    write_changed(staged_source, prepare_text(source.read_bytes(), source.name))
    if staged_object.exists():
        staged_object.unlink()
    options = ["-cpu=sh4", "-endian=little"]
    if not assembly:
        options.append("-fpu=single")
        if not any(option.startswith("-optimize=") for option in args.option):
            options.append("-optimize=1")
        if not any(option in ("-speed", "-nospeed", "-size") for option in args.option):
            options.append("-speed")
    if args.define and not assembly:
        options.append("-define=" + ",".join(args.define))
    options.extend(args.option)
    options.extend(["-object=" + staged_object.name])
    if assembly:
        options.insert(0, staged_source.name)
    else:
        options.append(staged_source.name)
    aligned = not assembly and (
        "-align16" in args.option
        or re.search(rb"(?m)^[ \t]*#[ \t]*pragma[ \t]+section[ \t]+ALIGN32", staged_source.read_bytes())
    )
    listing = directory / (unit + ".lst")
    if listing.exists():
        listing.unlink()
    plain = list(options)
    if assembly:
        options.append("-list=" + listing.name)
    elif not aligned:
        options.insert(len(options) - 1, "-listfile=" + listing.name)
    if aligned:
        generated = directory / (unit + "a.src")
        options[options.index("-object=" + staged_object.name)] = "-object=" + generated.name
        options.insert(len(options) - 1, "-code=asmcode")
    key = cache_key(compiler, [unit] + [o for o in options if not o.startswith(("-object=", "-listfile=")) and o != staged_source.name],
                    staged_source.read_bytes(), [p.resolve() for p in args.include], assembly, aligned)
    cached = cache_fetch(key) if key else None
    if cached:
        write_changed(output, cached[0])
        if cached[1] is not None:
            write_changed(output.with_suffix(".lst"), cached[1])
        return
    status = run_tool(compiler, "asmsh" if assembly else "shc", options, directory, [p.resolve() for p in args.include])
    if aligned and not status:
        text = generated.read_bytes()
        text = re.sub(rb"(\.SECTION[ \t]+[A-Z]*ALIGN32[A-Z]*,(?:CODE|DATA),ALIGN=)[0-9]+", rb"\g<1>32", text)
        generated.write_bytes(text)
        status = run_tool(compiler, "asmsh", [generated.name, "-cpu=sh4", "-endian=little", "-object=" + staged_object.name], directory)
    if aligned and not status:
        listed = list(plain)
        listed[listed.index("-object=" + staged_object.name)] = "-object=" + unit + "l.obj"
        listed.insert(len(listed) - 1, "-listfile=" + listing.name)
        status = run_tool(compiler, "shc", listed, directory, [p.resolve() for p in args.include])
    if status or not staged_object.is_file():
        raise ValueError(f"SHC compilation failed ({status}): {source}")
    check_object(staged_object)
    write_changed(output, staged_object.read_bytes())
    if listing.is_file():
        write_changed(output.with_suffix(".lst"), listing.read_bytes())
    if key:
        cache_store(key, staged_object.read_bytes(), listing.read_bytes() if listing.is_file() else None)


def link_objects(args):
    compiler = args.compiler_root.resolve()
    output = args.output.resolve()
    unit = hashlib.sha256(str(output).encode()).hexdigest()[:16]
    directory = output.parent / "shc" / ("link" + unit)
    directory.mkdir(parents=True, exist_ok=True)
    image, commands = directory / "image.abs", directory / "link.sub"
    lines = ["output image.abs", "print image.map"]
    links = {}
    link_directory = windows_path(directory)
    # Windows cannot create directory junctions on a UNC share.
    copy_inputs = link_directory.startswith("\\\\")

    def input_path(path):
        if os.name != "nt":
            value = os.path.relpath(path, directory).replace("/", "\\")
            if path.is_relative_to(output.parent) and "-" not in value and not any(c.isspace() for c in value):
                return value
            key = hashlib.sha256(str(path).encode()).hexdigest()[:16]
            local = directory / "inputs" / (key + path.suffix)
            write_changed(local, path.read_bytes())
            return ntpath.join("inputs", local.name)
        try:
            value = ntpath.relpath(windows_path(path), link_directory)
        except ValueError:
            value = windows_path(path)
        if "-" in value or ":" in value or any(character.isspace() for character in value):
            parent = windows_path(path.parent)
            if parent not in links:
                links[parent] = "input" + str(len(links))
            name = path.name
            if "-" in name or any(character.isspace() for character in name):
                raise ValueError(f"Hitachi linker input filenames cannot contain spaces or hyphens: {path}")
            if copy_inputs:
                write_changed(directory / links[parent] / name, path.read_bytes())
            value = links[parent] + "\\" + name
        return value

    objects = list(args.object)
    if args.objects_file:
        objects.extend(Path(line) for line in args.objects_file.read_text().splitlines() if line.strip())
    for path in objects:
        path = path.resolve()
        check_object(path)
        lines.append("input " + input_path(path))
    for path in args.library:
        if not path.is_file():
            raise ValueError(f"Missing Hitachi library: {path}")
        lines.append("library " + input_path(path))
    lines.extend(("form a", "entry " + args.entry, "start " + args.sections, "exit"))
    write_changed(commands, ("\r\n".join(lines) + "\r\n").encode())
    if image.exists():
        image.unlink()
    status = run_tool(compiler, "lnk", ["-SUB=" + commands.name], directory,
                      links=[] if copy_inputs else [{"name": name, "target": target} for target, name in links.items()])
    if status or not image.is_file():
        raise ValueError(f"Hitachi link failed ({status})")
    check_object(image)
    write_changed(output, image.read_bytes())
    write_changed(output.with_suffix(".map"), (directory / "image.map").read_bytes())


def export_image(args):
    if args.end is None:
        link_map = args.map or args.input.with_suffix(".map")
        matches = re.findall(rb"(?m)^B[ \t]+H'([0-9A-Fa-f]+)[ \t]+-", link_map.read_bytes())
        if not matches:
            raise ValueError(f"Missing B section in the link map: {link_map}")
        args.end = min(int(address, 16) for address in matches)
    if not 0 <= args.base < args.end <= 0xffffffff:
        raise ValueError("Invalid binary address range")
    output = args.output.resolve()
    # ROF2BIN needs a drive-backed working directory for its scratch file.
    if windows_path(output.parent).startswith("\\\\"):
        temp = None
        if os.name != "nt":
            win_temp = subprocess.check_output(["powershell.exe", "-NoProfile", "-NonInteractive", "-Command",
                                                "[IO.Path]::GetTempPath()"], text=True).strip()
            temp = subprocess.check_output(["wslpath", "-u", win_temp], text=True).strip()
        with tempfile.TemporaryDirectory(dir=temp) as folder:
            return convert_image(args, output, Path(folder))
    unit = hashlib.sha256(str(output).encode()).hexdigest()[:16]
    convert_image(args, output, output.parent / "shc" / ("binary" + unit))


def convert_image(args, output, directory):
    directory.mkdir(parents=True, exist_ok=True)
    source, binary = directory / "image.abs", directory / "image.bin"
    contents = args.input.read_bytes()
    check_object(args.input)
    write_changed(source, contents)
    if binary.exists():
        binary.unlink()
    status = run_tool(args.compiler_root.resolve(), "rof2bin",
                      ["-q", f"-s={args.base:08X}", f"-e={args.end:08X}", "-v=00", source.name], directory)
    if status or not binary.is_file():
        raise ValueError(f"Binary export failed ({status}): {args.input}")
    data = binary.read_bytes()
    if len(data) != args.end - args.base:
        raise ValueError(f"Binary extent differs from the configured range: {len(data)} bytes")
    write_changed(output, data)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_subparsers(dest="mode", required=True)
    headers = modes.add_parser("prepare")
    headers.add_argument("--source-root", type=Path, required=True)
    headers.add_argument("--output", type=Path, required=True)
    headers.add_argument("--guard-prefix", default="")
    headers.add_argument("--list", type=Path)
    headers.set_defaults(run=prepare)
    layout = modes.add_parser("layout")
    layout.add_argument("--compiler-root", type=Path, required=True)
    layout.add_argument("--include", type=Path, action="append", required=True)
    layout.add_argument("--define", action="append", default=[])
    layout.add_argument("--output", type=Path, required=True)
    layout.set_defaults(run=check_layouts)
    compile = modes.add_parser("compile")
    compile.add_argument("--compiler-root", type=Path, required=True)
    compile.add_argument("--source", type=Path, required=True)
    compile.add_argument("--output", type=Path, required=True)
    compile.add_argument("--include", type=Path, action="append", default=[])
    compile.add_argument("--define", action="append", default=[])
    compile.add_argument("--option", action="append", default=[])
    compile.set_defaults(run=compile_source)
    link = modes.add_parser("link")
    link.add_argument("--compiler-root", type=Path, required=True)
    link.add_argument("--object", type=Path, action="append", default=[])
    link.add_argument("--objects-file", type=Path)
    link.add_argument("--library", type=Path, action="append", default=[])
    link.add_argument("--entry", required=True)
    link.add_argument("--sections", required=True)
    link.add_argument("--output", type=Path, required=True)
    link.set_defaults(run=link_objects)
    binary = modes.add_parser("binary")
    binary.add_argument("--compiler-root", type=Path, required=True)
    binary.add_argument("--input", type=Path, required=True)
    binary.add_argument("--output", type=Path, required=True)
    binary.add_argument("--base", type=lambda value: int(value, 0), required=True)
    binary.add_argument("--end", type=lambda value: int(value, 0))
    binary.add_argument("--map", type=Path)
    binary.set_defaults(run=export_image)
    args = parser.parse_args()
    try:
        args.run(args)
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        parser.exit(1, f"[shc] {error}\n")


if __name__ == "__main__":
    main()
