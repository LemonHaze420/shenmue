import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
PROJECT = HERE.parents[1]
SYSTEM_LIBRARIES = {
    "libc", "libm", "libmvec", "libpthread", "libdl", "librt", "libanl", "libresolv", "libutil",
    "libstdc++", "libgcc_s", "libc++", "libc++abi", "libunwind",
    "libGL", "libGLX", "libGLdispatch", "libOpenGL", "libGLESv1_CM", "libGLESv2", "libEGL",
    "libgbm", "libdrm", "libvulkan", "libOpenCL", "libcuda", "libvdpau", "libva",
}
DRIVER_PREFIXES = ("libnvidia-", "libdrm_", "libvulkan_", "libGLX_", "libEGL_", "libva-")


def needed(path):
    return subprocess.check_output(["patchelf", "--print-needed", path], text=True).splitlines()


def stage_program(source, appdir):
    interpreter = subprocess.check_output(["patchelf", "--print-interpreter", source], text=True).strip()
    dependencies = subprocess.check_output([interpreter, "--list", source], text=True)
    with source.open("rb") as binary:
        bits = {1: 32, 2: 64}[binary.read(5)[4]]
    libdir = appdir / "usr" / f"lib{bits}"
    libdir.mkdir(exist_ok=True)
    resolved = {}
    for line in dependencies.splitlines():
        name, separator, location = line.strip().partition(" => ")
        if separator:
            resolved[name] = Path(location.rsplit(" (", 1)[0])

    pending = needed(source)
    while pending:
        name = pending.pop()
        if name == Path(interpreter).name or name.partition(".so")[0] in SYSTEM_LIBRARIES or name.startswith(DRIVER_PREFIXES):
            continue
        if name not in resolved or "/" in name:
            raise SystemExit(f"Cannot bundle dependency {name} of {source}")
        target = libdir / name
        if target.exists():
            continue
        library = resolved[name]
        pending.extend(needed(library))
        shutil.copyfile(library, target)
        subprocess.run(["patchelf", "--set-rpath", "$ORIGIN", target], check=True)

    program = appdir / "usr/bin" / source.name
    shutil.copyfile(source, program)
    program.chmod(0o755)
    subprocess.run(["patchelf", "--set-rpath", f"$ORIGIN/../{libdir.name}", program], check=True)
    subprocess.run([interpreter, "--list", program], check=True, stdout=subprocess.DEVNULL)


def package(args):
    if not args.runtime.is_file():
        raise SystemExit("Set SHENMUE_APPIMAGE_RUNTIME to the path of an AppImage type 2 runtime")
    with args.runtime.open("rb") as runtime:
        header = runtime.read(11)
        if header[:4] != b"\x7fELF" or header[8:] != b"AI\x02":
            raise SystemExit(f"{args.runtime} is not an AppImage type 2 runtime")
    for tool in ("patchelf", "mksquashfs"):
        if not shutil.which(tool):
            raise SystemExit(f"Install {tool} to build AppImages")

    with tempfile.TemporaryDirectory(dir=args.output.parent) as temp:
        appdir = Path(temp) / "AppDir"
        bindir = appdir / "usr/bin"
        bindir.mkdir(parents=True)
        stage_program(args.game, appdir)
        if args.helper:
            stage_program(Path(args.helper), appdir)
        (bindir / "game").symlink_to(args.game.name)

        (appdir / "AppRun").write_text((HERE / "AppRun").read_text(encoding="utf-8"), encoding="utf-8")
        (appdir / "AppRun").chmod(0o755)
        shutil.copyfile(HERE / "shenmue.svg", appdir / "shenmue.svg")
        (appdir / ".DirIcon").symlink_to("shenmue.svg")
        (appdir / "shenmue.desktop").write_text(
            f"[Desktop Entry]\nType=Application\nName={args.title}\nExec=AppRun %f\n"
            "Icon=shenmue\nCategories=Game;\nTerminal=false\n", encoding="utf-8")
        shutil.copyfile(PROJECT / "LICENSE.md", appdir / "LICENSE.md")
        shutil.copyfile(PROJECT / "libs/ShenmueDK/LICENSE", appdir / "ShenmueDK-LICENSE")

        if os.environ.get("CI"):
            for path in (appdir / "usr").rglob("*"):
                if path.is_file() and not path.is_symlink():
                    data = path.read_bytes()
                    if b"/home/" in data or b"/mnt/c/Users/" in data:
                        raise ValueError(f"User profile path in {path.name}")

        image = Path(temp) / args.output.name
        subprocess.run(["mksquashfs", appdir, image, "-offset", str(args.runtime.stat().st_size),
                        "-all-root", "-noappend", "-processors", "2", "-no-progress"], check=True)
        with image.open("r+b") as output, args.runtime.open("rb") as runtime:
            shutil.copyfileobj(runtime, output)
        image.chmod(0o755)
        image.replace(args.output)
        print(f"Created {args.output}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--runtime", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--title", required=True)
    parser.add_argument("--helper")
    parser.add_argument("game", type=Path)
    package(parser.parse_args())
