import json
import platform
import shutil
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/dc"))
from sysrof_to_elf import parse


def assemble(assembler, sources, directory):
    tool = [assembler]
    if sys.platform != "win32" and "microsoft" not in platform.release().lower():
        tool.insert(0, "wine")
    directory.mkdir(parents=True, exist_ok=True)
    words, exports, imports, callbacks = [], {}, {}, set()
    for source in sources:
        shutil.copyfile(source, directory / source.name)
        obj = source.with_suffix(".obj").name
        subprocess.run([*tool, source.name, "-cpu=sh4", "-endian=little", "-object=" + obj], cwd=directory, check=True)
        _, (section,), names, symbols = parse((directory / obj).read_bytes(), True)
        base = len(words) * 4
        words.extend(f"0x{value:08x}" for value, in struct.iter_unpack("<I", section["data"]))
        for name, _, offset, _ in symbols:
            exports[name.removeprefix("_")] = base + offset
        for offset, (kind, index), addend in section["relocations"]:
            if offset % 4:
                raise ValueError(f"{source}: unaligned relocation at {offset}")
            word = (base + offset) // 4
            if kind == "section":
                words[word] = f"(uint32_t)wsCode + {base + addend}"
                if source.name == "wave_kernel_code_dc.src":
                    callbacks.add(base + addend)
            else:
                imports[word] = names[index].removeprefix("_"), addend
    runtime = {"shenmue_dc_signed_divide": "SignedDivide", "shenmue_dc_signed_modulo": "SignedModulo",
               "shenmue_vf_signed_divmod_adapter": "shenmue_vf_signed_divmod"}
    for word, (name, offset) in imports.items():
        if name in exports:
            words[word] = f"(uint32_t)wsCode + {exports[name] + offset}"
        else:
            words[word] = f"(uint32_t)&{runtime.get(name, name)} + {offset}"
    return words, exports, {name for name, _ in imports.values()} - exports.keys() - runtime.keys(), callbacks


def declarations(clang, output):
    ast = subprocess.check_output([*clang, "-Xclang", "-ast-dump=json", "-fsyntax-only",
                                   "-MD", "-MF", str(output) + ".d", "-MT", str(output)])
    for node in json.loads(ast)["inner"]:
        if node["kind"] == "FunctionDecl":
            result = node["type"]["qualType"].partition("(")[0].strip()
            params = [p["type"]["qualType"] for p in node.get("inner", []) if p["kind"] == "ParmVarDecl"]
            yield node["name"], (result, params)


def arguments(params):
    registers = {False: iter(range(4, 8)), True: iter(range(4, 12))}
    stack = 0
    for i, param in enumerate(params):
        floating = param == "float"
        reg = next(registers[floating], None)
        if reg is None:
            slot = f"((uint32_t *)cpu->r[15])[{stack}]"
            stack += 1
        else:
            slot = f"cpu->{'fr' if floating else 'r'}[{reg}]"
        if param in ("TaskCallback", "RenderCallback"):
            slot = f"wsCallback({slot})"
        yield slot, f"sh4Float({slot})" if floating else f"({param}){slot}", f"sh4Bits(a{i})" if floating else f"(uint32_t)a{i}"


def entry(name, result, params, offset, linkage=""):
    signature = ", ".join(f"{p} a{i}" for i, p in enumerate(params)) or "void"
    yield f"{linkage}{result} {name}({signature}) {{"
    yield "    ScenarioSh4Cpu state = {0}, *cpu = &state;"
    yield f"    uint32_t stack[1024 + {len(params)}];"
    yield "    cpu->r[15] = (uint32_t)(stack + 1024);"
    for slot, _, value in arguments(params):
        yield f"    {slot} = {value};"
    yield f"    wsRun(cpu, {offset});"
    if result == "float":
        yield "    return sh4Float(cpu->fr[0]);"
    elif result != "void":
        yield f"    return ({result})cpu->r[0];"
    yield "}"


def generate(words, exports, imports, callbacks, functions):
    yield "static const uint32_t wsCode[] = {"
    for i in range(0, len(words), 8):
        yield "    " + ", ".join(words[i:i+8]) + ","
    yield "};"
    for name in sorted(exports.keys() & functions.keys()):
        yield from entry(name, *functions[name], exports[name])
    for offset in sorted(callbacks):
        yield from entry(f"wsWave{offset}", "void", ["void *"], offset, "static ")
    yield "static RenderCallback wsCallback(uint32_t target) {"
    yield "    switch (target - (uint32_t)wsCode) {"
    for offset in sorted(callbacks):
        yield f"    case {offset}: return wsWave{offset};"
    yield "    default: abort();"
    yield "    }"
    yield "}"
    yield "static int wsCallHost(ScenarioSh4Cpu *cpu, uint32_t target) {"
    for name in sorted(imports & functions.keys()):
        result, params = functions[name]
        args = ", ".join(value for _, value, _ in arguments(params))
        call = f"{name}({args})"
        if result == "float":
            call = f"cpu->fr[0] = sh4Bits({call})"
        elif result != "void":
            call = f"cpu->r[0] = (uint32_t){call}"
        yield f"    if (target == (uint32_t)&{name}) {{ {call}; return 1; }}"
    yield "    return 0;"
    yield "}"


if __name__ == "__main__":
    split = sys.argv.index("--")
    output = Path(sys.argv[2])
    output.parent.mkdir(parents=True, exist_ok=True)
    objects = assemble(sys.argv[1], map(Path, sys.argv[3:split]), output.parent.parent / "whats")
    functions = dict(declarations(sys.argv[split+1:], output))
    output.write_text("\n".join(generate(*objects, functions)) + "\n", encoding="utf-8")
