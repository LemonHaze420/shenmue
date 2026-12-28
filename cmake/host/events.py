#!/usr/bin/env python3
"""Build native Dreamcast event DLLs from the shared recovered C sources."""

import argparse
import concurrent.futures
import functools
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys


class BuildError(RuntimeError):
    pass


RESIDENT_DATA = {
    "FTBL": "EventFunctionTable",
    "g_frameCounter": "unsigned int",
    "g_actNumber": "int",
    "g_currentMap": "shen_name",
    "g_entryPoint": "int",
    "g_storyStep": "int",
    "g_hotLoadModule": "int",
    "g_eventTaskFlags1": "unsigned int[4]",
    "g_eventTaskFlags2": "unsigned int[4]",
    "g_eventTaskFlags3": "unsigned int[4]",
}


def run(arguments, log, output=None, discovery=False):
    log.parent.mkdir(parents=True, exist_ok=True)
    with log.open("wb") as errors:
        if output is None:
            result = subprocess.run([str(x) for x in arguments], stdout=errors, stderr=subprocess.STDOUT)
        else:
            with output.open("wb") as result_file:
                result = subprocess.run([str(x) for x in arguments], stdout=result_file, stderr=errors)
    if result.returncode:
        if discovery and output is not None and output.is_file():
            diagnostics = re.findall(r"^.*: (?:fatal )?error: (.*)$", log.read_text(encoding="utf-8"), re.M)
            allowed = r"unknown register name '(?:fr|r)(?:[0-9]|1[0-5])' in asm"
            if diagnostics and all(re.fullmatch(allowed, item) for item in diagnostics):
                return
        raise BuildError(f"Command failed ({result.returncode}); see {log}")


def compiler_path(path):
    return str(path)


def ast_path(value):
    if not value:
        return None
    value = value.replace("\\", "/")
    return Path(value)


def literal_bytes(source):
    """Keep comments/escapes intact; spell non-ASCII narrow literals as EUC-JP octets."""
    output = []
    index = 0
    while index < len(source):
        if source.startswith("//", index):
            end = source.find("\n", index + 2)
            end = len(source) if end < 0 else end
            output.append(source[index:end])
            index = end
            continue
        if source.startswith("/*", index):
            end = source.find("*/", index + 2)
            end = len(source) if end < 0 else end + 2
            output.append(source[index:end])
            index = end
            continue
        character = source[index]
        output.append(character)
        index += 1
        if character not in ('"', "'"):
            continue
        quote = character
        while index < len(source):
            character = source[index]
            index += 1
            if character == "\\":
                output.append(character)
                if index < len(source):
                    output.append(source[index])
                    index += 1
            elif character == quote:
                output.append(character)
                break
            elif ord(character) > 127:
                # GNU iconv maps FULLWIDTH TILDE to JIS X0212 row 2, column 23.
                # Python's codec decodes that cell as ASCII tilde but cannot encode U+FF5E.
                encoded = b"\x8f\xa2\xb7" if character == "\uff5e" else character.encode("euc_jp")
                output.extend(f"\\{byte:03o}" for byte in encoded)
            else:
                output.append(character)
    return "".join(output)


def host_assembly(source):
    source = re.sub(r'__asm__\s*\(\s*"(?:fr|r)(?:[0-9]|1[0-5])"\s*\)', "", source)
    source = re.sub(r'__asm__\s*\(\s*"fsqrt %0"\s*:\s*"=f"\s*\((\w+)\)\s*:\s*"0"\s*\((\w+)\)\s*\)', r"\1 = __builtin_sqrtf(\2)", source)
    return re.sub(r'__asm__\s*\(\s*""\s*:\s*"\+f"\s*\(\w+\)\s*(?::\s*"f"\s*\(\w+\)\s*)?\)', "((void)0)", source)


def event_header(source, table_entries=850):
    source = literal_bytes(source)
    replacements = {
        '#define SHENMUE_EVENT_CLOBBER(reg) __asm__ ("" : : : reg)':
            '#define SHENMUE_EVENT_CLOBBER(reg) __asm__ ("" : : : "memory")',
    }
    for old, new in replacements.items():
        if source.count(old) != 1:
            raise BuildError(f"Unexpected event ABI macro: {old}")
        source = source.replace(old, new)
    for name, native_type in RESIDENT_DATA.items():
        pattern = re.compile(r"^extern ([^;\n]*\b" + name + r"(?:\[[^]]*\])?)\s*;", re.M)
        source, count = pattern.subn(r"__declspec(dllimport) extern \1;", source)
        if count > 1:
            raise BuildError(f"Duplicate resident declaration: {name}")
        if count == 0:
            if "[" in native_type:
                element, array = native_type.split("[", 1)
                declaration = f"{element} {name}[{array}"
            else:
                declaration = f"{native_type} {name}"
            source += f"\n__declspec(dllimport) extern {declaration};\n"
    source += '\nvoid *memset(void *destination, int value, unsigned int size);\n'
    source += '\nvoid QueueEventMessage(const char *text, int delay, int frames);\n'
    source += f'\n_Static_assert(sizeof(EventFunctionTable) == {table_entries} * 4, "Native event table layout");\n'
    return source


def qualify(trees, repository, directory):
    bodies, imports, inputs, register_labels = {}, {}, {}, {}
    last_file = None

    def destination(path):
        if path is None:
            return None
        if path.is_relative_to(directory):
            return path
        if path.is_relative_to(repository / "src"):
            return directory / "include" / path.relative_to(repository / "src")
        return None

    def input_bytes(path):
        if path not in inputs:
            try:
                inputs[path] = path.read_bytes()
            except FileNotFoundError:
                inputs[path] = None
        return inputs[path]

    def walk(node, current=None):
        nonlocal last_file
        explicit = node.get("loc", {}).get("file")
        if explicit:
            last_file = explicit
        current = explicit or current or last_file
        kind = node.get("kind")
        name = node.get("name", "")
        location = node.get("loc", {})
        beginning = node.get("range", {}).get("begin", {})
        if kind == "VarDecl" and node.get("storageClass") == "extern" and name in RESIDENT_DATA:
            if "offset" in location and "offset" in beginning:
                for value in (current, last_file):
                    path = ast_path(value)
                    target = destination(path)
                    if path is None or target is None:
                        continue
                    data = input_bytes(path)
                    if data is None:
                        continue
                    offset, start = location["offset"], beginning["offset"]
                    if data[offset:offset + len(name)] != name.encode():
                        continue
                    line_start = data.rfind(b"\n", 0, start) + 1
                    if b"dllimport" not in data[line_start:offset] and data[start:start + 6] == b"extern":
                        bodies.setdefault(target, data)
                        imports.setdefault(target, set()).add(start)
                    break
        if kind == "VarDecl" and node.get("storageClass") == "register" and "offset" in location:
            for attribute in node.get("inner", []):
                begin = attribute.get("range", {}).get("begin", {})
                if attribute.get("kind") != "AsmLabelAttr" or "offset" not in begin:
                    continue
                for value in (current, last_file):
                    path = ast_path(value)
                    target = destination(path)
                    if path is None or target is None:
                        continue
                    data = input_bytes(path)
                    if data is None:
                        continue
                    offset = location["offset"]
                    if data[offset:offset + len(name)] != name.encode():
                        continue
                    start = data.rfind(b"__asm__", offset, begin["offset"])
                    if start < 0:
                        continue
                    label = re.match(rb'__asm__\s*\(\s*"(?:fr|r)(?:[0-9]|1[0-5])"\s*\)', data[start:])
                    if label is None:
                        raise BuildError(f"Unsupported native register annotation: {name}")
                    bodies.setdefault(target, data)
                    register_labels.setdefault(target, set()).add((start, start + label.end()))
                    break
        for child in node.get("inner", []):
            walk(child, current)

    for file in trees:
        last_file = None
        tree = json.loads(file.read_text(encoding="utf-8"))
        walk(tree)
        file.unlink()
    for path in imports.keys() | register_labels.keys():
        data = bodies[path]
        # Physical SH4 allocation hints have no host-register equivalent.
        for start, end in register_labels.get(path, ()):
            data = data[:start] + b" " * (end - start) + data[end:]
        for offset in sorted(imports.get(path, ()), reverse=True):
            data = data[:offset] + b"__declspec(dllimport) " + data[offset:]
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)


def global_references(source, bindings):
    output, index = [], 0
    while index < len(source):
        if source[index] == '"':
            end = index + 1
            while end < len(source):
                if source[end] == "\\":
                    end += 2
                    continue
                if source[end] == '"':
                    end += 1
                    break
                end += 1
            output.append(source[index:end])
            index = end
        elif source[index] == "@":
            match = re.match(r"@([-A-Za-z$._0-9]+)", source[index:])
            if match and match[1] in bindings:
                output.append(f"inttoptr (i64 {bindings[match[1]][0]} to ptr)")
                index += len(match[0])
            else:
                output.append(source[index])
                index += 1
        else:
            output.append(source[index])
            index += 1
    return "".join(output)


def llvm_type(value):
    depth = 0
    for index, character in enumerate(value):
        if character in "[{<(":
            depth += 1
        elif character in "]}>)":
            depth -= 1
        elif character == " " and not depth:
            return value[:index]
    raise BuildError(f"Unsupported native local initializer: {value[:80]}")


def bind_globals(source, owned, bindings, initializer):
    lines, copies, locals_, seen = [], [], [], set()
    for line in source.splitlines(True):
        match = re.match(r"@([A-Za-z_][A-Za-z_0-9]*) = ", line)
        if match and match[1].startswith("__host_size_"):
            symbol = match[1][len("__host_size_"):]
            size = re.search(r"constant i32 (\d+)", line)
            if not size or int(size[1]) != bindings[symbol][1]:
                raise BuildError(f"Native global layout differs: {initializer}/{symbol}: {line.strip()}")
            seen.add(symbol)
            continue
        if match and match[1] in bindings:
            if "external " in line:
                continue
            address, size, section = bindings[match[1]]
            if section != ".bss":
                template = f"__host_initial_{initializer}_{match[1]}"
                line = line.replace("@" + match[1] + " = ", "@" + template + " = ", 1)
                line, count = re.subn(
                    r"= (?:dso_local |internal |private )?(?:unnamed_addr )?(?:local_unnamed_addr )?(?:global|constant) ",
                    "= private constant ", line, count=1,
                )
                if count != 1:
                    raise BuildError(f"Unsupported native initializer: {initializer}/{match[1]}")
                copies.append((template, address, size))
                lines.append(line)
            continue
        local = re.match(r"@([A-Za-z_][A-Za-z_0-9]*\.[A-Za-z_0-9.]+) = internal (?:unnamed_addr )?global (.*), align \d+\s*$", line)
        if local:
            element = llvm_type(local[2])
            template = f"__host_initial_{initializer}_{local[1]}"
            lines.append(f"@{template} = private constant {local[2]}, align 8\n")
            size = f"ptrtoint (ptr getelementptr ({element}, ptr null, i32 1) to i64)"
            locals_.append((template, local[1], size))
        if match and "external " not in line:
            raise BuildError(f"Unmapped game global: {initializer}/{match[1]}")
        if not line.startswith(("@", "!", "attributes ")):
            line = re.sub(r"\balign (\d+)", lambda item: "align " + str(min(int(item[1]), 4)), line)
        lines.append(line)
    if seen != set(owned):
        raise BuildError(f"Missing native sizeof checks: {initializer}: {sorted(set(owned) - seen)}")
    source = global_references("".join(lines), bindings)
    source += f"\ndefine dso_local void @__host_init_{initializer}() {{\nentry:\n"
    for template, address, size in copies:
        source += f"  call void @llvm.memcpy.p0.p0.i64(ptr align 1 inttoptr (i64 {address} to ptr), ptr align 1 @{template}, i64 {size}, i1 false)\n"
    for template, symbol, size in locals_:
        source += f"  call void @llvm.memcpy.p0.p0.i64(ptr align 1 @{symbol}, ptr align 1 @{template}, i64 {size}, i1 false)\n"
    source += "  ret void\n}\n"
    if not re.search(r"^declare .*@llvm.memcpy.p0.p0.i64\(", source, re.M):
        source += "\ndeclare void @llvm.memcpy.p0.p0.i64(ptr, ptr, i64, i1 immarg)\n"
    return source


def generate(manifest, output, platform="windows"):
    include = output / "include"
    include.mkdir(parents=True, exist_ok=True)
    rows = ["EventModule modules[] = {\n"]
    declarations = []
    for module in manifest["modules"]:
        digest = bytes.fromhex(module["sha256"])
        if len(digest) != 32:
            raise BuildError(f"Invalid payload digest: {module['name']}")
        fields = ", ".join(f"0x{byte:02x}" for byte in digest)
        if platform == "linux":
            prefix = "s2ev_" + module["name"]
            declarations.append(f'extern "C" void {prefix}_entry(std::uintptr_t);\nextern "C" void {prefix}_init_data();\n'
                                f'extern "C" unsigned {prefix}_table_bytes();\nextern "C" const void *{prefix}_resident_table();\n')
            rows.append(f'    {{{json.dumps(module["event"])}, {module["bytes"]}, {{{fields}}}, false, {prefix}_entry, {prefix}_init_data, '
                        f'{prefix}_table_bytes, {prefix}_resident_table}},\n')
        else:
            rows.append(f'    {{{json.dumps(module["event"])}, L"{module["name"]}.dll", {module["bytes"]}, {{{fields}}}, nullptr, nullptr, nullptr}},\n')
    rows = declarations + rows
    rows.append("};\n")
    (include / "event_modules.inc").write_text("".join(rows), encoding="utf-8")


@functools.lru_cache(maxsize=None)
def file_digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


@functools.lru_cache(maxsize=None)
def direct_dependencies(path, source_root):
    path = Path(path)
    if not path.is_file():
        raise BuildError(f"Missing recovered event input: {path}")
    result = []
    for name in re.findall(r'^\s*#\s*include\s*"([^"\n]+)"', path.read_text(encoding="utf-8"), re.M):
        for candidate in (path.parent / name, source_root / name):
            candidate = Path(os.path.normpath(candidate))
            if candidate.is_file():
                result.append(candidate)
                break
    return tuple(result)


def source_dependencies(paths, repository):
    found = set()
    pending = list(paths)
    source_root = repository / "src"
    while pending:
        path = Path(os.path.normpath(pending.pop()))
        if path in found:
            continue
        found.add(path)
        pending.extend(direct_dependencies(path, source_root))
    return {str(path.relative_to(repository)): file_digest(path) for path in sorted(found)}


def module_inputs(module, repository):
    paths = [repository / unit["source"] for unit in module["units"]]
    paths.append(repository / "src/s2/events/event_dc.h")
    if module["entry"].get("header"):
        paths.append(repository / "src" / module["entry"]["header"])
    return source_dependencies(paths, repository)


@functools.lru_cache(maxsize=None)
def encoded_header(path):
    original = Path(path).read_text(encoding="utf-8")
    encoded = host_assembly(literal_bytes(original))
    return encoded if encoded != original else None


def module_fingerprint(module, manifest, options, imports):
    inputs = {
        "module": module,
        "definitions": manifest["definitions"],
        "dependencies": module_inputs(module, options.source_dir),
        "script": file_digest(Path(__file__)),
        "resident_data": file_digest(options.source_dir / "src/s2/events/event_resident.ld"),
        "compiler": file_digest(Path(options.clang)),
        "imports": file_digest(imports) if imports else "",
        "platform": options.platform,
        "environment": {name: os.environ.get(name, "") for name in ("INCLUDE", "LIB", "LIBPATH", "CL", "_CL_")},
    }
    return hashlib.sha256(json.dumps(inputs, sort_keys=True).encode()).hexdigest()


@functools.lru_cache(maxsize=None)
def resident_data_bindings(repository):
    script = (repository / "src/s2/events/event_resident.ld").read_text(encoding="utf-8")
    bindings = {}
    for name in ("g_eventCallResult",):
        matches = re.findall(r"^_" + re.escape(name) + r"\s*=\s*(0x[0-9a-fA-F]+)\s*;", script, re.M)
        if len(matches) != 1:
            raise BuildError(f"Missing or ambiguous resident data alias: {name}")
        address = int(matches[0], 0)
        if not 0x0c000000 <= address < 0x0d000000:
            raise BuildError(f"Resident data alias is outside native RAM: {name}")
        bindings[name] = (address, 4, ".bss")
    return bindings


def build_module(module, manifest, options, imports):
    directory = options.build_dir / module["name"]
    directory.mkdir(parents=True, exist_ok=True)
    linux = options.platform == "linux"
    destination = options.build_dir / "events" / (module["name"] + (".o" if linux else ".dll"))
    fingerprint = module_fingerprint(module, manifest, options, imports)
    cache_file = directory / "state.json"
    if cache_file.is_file() and destination.is_file():
        cached = json.loads(cache_file.read_text(encoding="utf-8"))
        if cached.get("fingerprint") == fingerprint and cached.get("dll_sha256") == hashlib.sha256(destination.read_bytes()).hexdigest():
            return module["name"] + " (unchanged)"
    # Generated qualification overlays must never outlive their source headers.
    shutil.rmtree(directory / "include", ignore_errors=True)
    event = directory / "include/s2/events/event_dc.h"
    event.parent.mkdir(parents=True, exist_ok=True)
    event.write_text(event_header((options.source_dir / "src/s2/events/event_dc.h").read_text(encoding="utf-8"), manifest["table_entries"]), encoding="utf-8")
    source_root = options.source_dir / "src"
    for dependency in module_inputs(module, options.source_dir):
        header = options.source_dir / dependency
        if header.suffix not in (".h", ".hpp", ".inc", ".inl", ".c", ".cpp") or header == source_root / "s2/events/event_dc.h":
            continue
        encoded = encoded_header(header)
        if encoded is not None:
            target = directory / "include" / header.relative_to(source_root)
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(encoded, encoding="utf-8")
    includes = [directory / "include", source_root]
    definitions = ["-D" + value for value in manifest["definitions"]]
    triple = "i686-pc-linux-gnu" if linux else "i686-pc-windows-msvc"
    runtime = ["-fno-pic", "-fno-pie", "-fno-trigraphs", "-msse2", "-mfpmath=sse"] if linux else ["-fms-runtime-lib=static"]
    flags = ["-x", "c", "-std=gnu11", "-target", triple, "-fpack-struct=4", "-mno-ms-bitfields",
             "-fms-extensions", "-fno-builtin", "-Wno-incompatible-library-redeclaration", "-Wno-microsoft-cast",
             "-Wno-int-conversion", "-Wno-pointer-to-int-cast", "-Wno-builtin-macro-redefined",
             "-Wno-implicit-function-declaration", "-Wno-error=return-type" if linux else "-Wno-return-mismatch",
             "-Wno-error=incompatible-function-pointer-types", "-ferror-limit=10"]
    prepared = []
    bindings = dict(resident_data_bindings(options.source_dir))
    slot = int(module["event"][-1])
    native_base = (0, 0x0c328000, 0x0c338000, 0x0c348000)[slot]
    native_end = native_base + (0x18000 if slot == 3 else 0x10000)
    for unit in module["units"]:
        original = (options.source_dir / unit["source"]).resolve()
        if not original.is_relative_to(source_root) or not original.is_file():
            raise BuildError(f"Missing/invalid recovered event source: {unit['source']}")
        file = directory / (unit["name"] + ".c")
        source = host_assembly(literal_bytes(original.read_text(encoding="utf-8")))
        if unit["source"] == "src/s2/areas/common/et_abort.c":
            # event_resident.ld aliases these fields to three distinct resident arrays.
            # Their host objects need not be contiguous, so import each real provider.
            for selected_slot in (1, 2, 3):
                old = f"&g_eventSlotStates[{selected_slot}].flags"
                if source.count(old) != 1:
                    raise BuildError(f"Changed native event-abort slot selection: {selected_slot}")
                source = source.replace(old, f"&g_eventTaskFlags{selected_slot}[0]")
        owned = {}
        for symbol, address, size, section in unit["globals"]:
            address = int(address, 0)
            if not native_base <= address <= native_end - size or section not in (".data", ".rodata", ".bss"):
                raise BuildError(f"Invalid native global binding: {module['name']}/{symbol}")
            value = (address, size, section)
            bindings.setdefault(symbol, value)
            owned[symbol] = value
            source += f"\nconst unsigned __host_size_{symbol} = sizeof({symbol});\n"
        file.write_text(source, encoding="utf-8")
        qualified_parent = directory / "include" / original.parent.relative_to(source_root)
        arguments = flags + ["-I" + compiler_path(path) for path in includes + [qualified_parent, original.parent]] + definitions
        arguments += ["-D" + value for value in unit["definitions"]]
        arguments += ['-D__FILE__=' + json.dumps(unit["file"])]
        ast = directory / (unit["name"] + ".ast.json")
        run([options.clang] + arguments + ["-Xclang", "-ast-dump=json", "-fsyntax-only", compiler_path(file)],
            directory / (unit["name"] + ".ast.log"), ast, discovery=True)
        prepared.append((unit, file, arguments, owned, ast))
    qualify([item[4] for item in prepared], options.source_dir, directory)
    objects = []
    backend = ["-target", triple, "-O2", "-ffunction-sections", "-fdata-sections"] + runtime + ["-c"]
    for unit, file, arguments, owned, ast in prepared:
        name = module["name"] + "_" + unit["name"]
        raw = directory / (unit["name"] + ".raw.ll")
        run([options.clang] + arguments + ["-O2"] + runtime + ["-S", "-emit-llvm", "-Xclang", "-disable-llvm-passes",
            compiler_path(file), "-o", compiler_path(raw)], directory / (unit["name"] + ".frontend.log"))
        source = bind_globals(raw.read_text(encoding="utf-8"), owned, {**bindings, **owned}, name)
        lowered = directory / (unit["name"] + ".ll")
        lowered.write_text(source, encoding="utf-8")
        obj = directory / (unit["name"] + ".obj")
        run([options.clang] + backend + [compiler_path(lowered), "-o", compiler_path(obj)], directory / (unit["name"] + ".backend.log"))
        objects.append(obj)
    entry = module["entry"]
    parameter = entry["parameter"]
    calls = [module["name"] + "_" + item["name"] for item in module["units"]]
    wrapper = '#include "s2/events/event_dc.h"\n'
    if entry.get("header"):
        wrapper += '#include "' + entry["header"] + '"\n'
    wrapper += "".join(f"void __host_init_{name}(void);\n" for name in calls)
    export, prefix = ("", "s2ev_" + module["name"]) if linux else ("__declspec(dllexport) ", "s2")
    exported = prefix + ("_" if linux else "_event_")
    wrapper += f"{export}void {exported}init_data(void) {{\n" + "".join(f"    __host_init_{name}();\n" for name in calls) + "}\n"
    wrapper += f"{export}unsigned {exported}table_bytes(void) {{ return sizeof(FTBL); }}\n"
    wrapper += f"{export}const void *{exported}resident_table(void) {{ return &FTBL; }}\n"
    wrapper += f"void {entry['name']}({parameter or ''});\n"
    wrapper += "float fabsf(float value) { return __builtin_fabsf(value); }\n"
    call = "" if parameter == "void" else "argument" if parameter is None else f"({parameter})argument"
    wrapper += f"{export}void {exported}entry(unsigned argument) {{ "
    wrapper += "(void)argument; " if parameter == "void" else ""
    wrapper += f"{entry['name']}({call}); }}\n"
    driver = directory / "entry.c"
    driver.write_text(wrapper, encoding="utf-8")
    driver_object = directory / "entry.obj"
    run([options.clang] + flags + ["-I" + compiler_path(path) for path in includes] + definitions +
        ["-O2"] + runtime + ["-c", compiler_path(driver), "-o", compiler_path(driver_object)], directory / "entry.log")
    destination.parent.mkdir(exist_ok=True)
    if linux:
        combined = directory / "combined.o"
        run([options.linker, "-r", "-o", combined] + objects + [driver_object], directory / "link.log")
        kept = [f"--keep-global-symbol={exported}{name}" for name in ("init_data", "table_bytes", "resident_table", "entry")]
        run([options.objcopy] + kept + [combined, destination], directory / "localize.log")
        cache_file.write_text(json.dumps({"fingerprint": fingerprint,
                                        "dll_sha256": hashlib.sha256(destination.read_bytes()).hexdigest()}, indent=2) + "\n", encoding="utf-8")
        return module["name"]
    arguments = [options.clang, "-target", "i686-pc-windows-msvc", "-shared", "-fuse-ld=lld", "-fms-runtime-lib=static"]
    arguments += [compiler_path(path) for path in objects + [driver_object, imports]]
    arguments += ["-Xlinker", "/Brepro", "-Xlinker", "/BASE:" + module["base"], "-Xlinker", "/DYNAMICBASE:NO",
                  "-Xlinker", "legacy_stdio_definitions.lib", "-o", compiler_path(destination)]
    run(arguments, directory / "link.log")
    cache_file.write_text(json.dumps({"fingerprint": fingerprint,
                                    "dll_sha256": hashlib.sha256(destination.read_bytes()).hexdigest()}, indent=2) + "\n", encoding="utf-8")
    return module["name"]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source-dir", type=Path, required=True)
    parser.add_argument("--build-dir", type=Path, required=True)
    parser.add_argument("--clang", default="clang")
    parser.add_argument("--dlltool", default="llvm-dlltool")
    parser.add_argument("--resident-name", default="gamejam-native.exe")
    parser.add_argument("--manifest", type=Path)
    parser.add_argument("--import-library", type=Path)
    parser.add_argument("--module", action="append", default=[])
    parser.add_argument("--jobs", type=int, default=2)
    parser.add_argument("--generate-only", action="store_true")
    parser.add_argument("--platform", choices=["windows", "linux"], default="windows")
    parser.add_argument("--linker", default="ld.lld")
    parser.add_argument("--objcopy", default="llvm-objcopy")
    options = parser.parse_args()
    options.source_dir = options.source_dir.resolve()
    options.build_dir = options.build_dir.resolve()
    manifest_path = options.manifest or options.source_dir / "src/platform/dc/host/events/modules.json"
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    if manifest["version"] != 1 or manifest["table_entries"] not in (850, 893, 895):
        raise BuildError("Unsupported event manifest ABI")
    generate(manifest, options.build_dir, options.platform)
    if options.generate_only:
        return
    imports = options.import_library
    if imports is None and options.platform == "windows":
        definition = options.build_dir / "gamejam-native.def"
        content = "LIBRARY " + options.resident_name + "\nEXPORTS\n" + "".join("    " + name + " DATA\n" for name in RESIDENT_DATA)
        imports = options.build_dir / "gamejam-native.lib"
        if not imports.is_file() or not definition.is_file() or definition.read_text(encoding="utf-8") != content:
            definition.write_text(content, encoding="utf-8")
            run([options.dlltool, "-m", "i386", "-d", compiler_path(definition), "-l", compiler_path(imports)],
                options.build_dir / "imports.log")
    modules = [item for item in manifest["modules"] if not options.module or item["name"] in options.module]
    if options.module and len(modules) != len(set(options.module)):
        raise BuildError("Unknown or duplicate event module selection")
    executor = concurrent.futures.ThreadPoolExecutor(max_workers=max(1, options.jobs))
    pending = [executor.submit(build_module, module, manifest, options, imports) for module in modules]
    try:
        for future in concurrent.futures.as_completed(pending):
            print("Built event", future.result(), flush=True)
    except BaseException:
        for future in pending:
            future.cancel()
        executor.shutdown(wait=True, cancel_futures=True)
        raise
    finally:
        executor.shutdown(wait=True)


if __name__ == "__main__":
    try:
        main()
    except (BuildError, UnicodeError) as error:
        sys.exit(str(error))
