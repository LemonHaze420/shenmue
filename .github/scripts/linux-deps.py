import argparse
import fcntl
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory, TemporaryFile


SOURCES = Path(__file__).with_name("linux-deps.lock")


def run(*args, cwd=None):
    with TemporaryFile() as log:
        try:
            subprocess.run(args, cwd=cwd, check=True, stdout=log, stderr=subprocess.STDOUT)
        except subprocess.CalledProcessError:
            log.seek(max(0, log.tell() - 8192))
            print(log.read().decode(errors="replace"), file=sys.stderr)
            raise


def download(cache, checksum, url):
    path = cache / checksum
    if not path.is_file() or hashlib.sha256(path.read_bytes()).hexdigest() != checksum:
        with TemporaryDirectory(dir=cache) as temp:
            partial = Path(temp) / "archive"
            run("curl", "-fsSL", "--proto", "=https", "--retry", "3", "--connect-timeout", "30",
                "-H", "Accept: application/octet-stream", "-o", partial, url)
            if hashlib.sha256(partial.read_bytes()).hexdigest() != checksum:
                raise ValueError(f"SHA-256 mismatch for {url}")
            partial.replace(path)
    return path


def openssl_headers(prefix):
    lib = Path("/usr/lib/i386-linux-gnu/libcrypto.so.3")
    if not lib.is_file():
        raise SystemExit("Missing libssl3:i386")
    include = prefix / "ssl/include"
    if include.is_dir():
        return
    include.parent.mkdir(exist_ok=True)
    if Path("/usr/include/i386-linux-gnu/openssl/opensslconf.h").is_file():
        include.symlink_to("/usr/include")
        return
    with TemporaryDirectory(dir=prefix) as temp:
        root = Path(temp)
        run("apt-get", "download", "libssl-dev:i386", cwd=root)
        package, = root.glob("*.deb")
        run("dpkg-deb", "-x", package, root)
        headers = root / "usr/include"
        shutil.copytree(headers / "i386-linux-gnu/openssl", headers / "openssl", dirs_exist_ok=True)
        headers.rename(include)


def build(cache, prefix, work, jobs, native):
    sources = {}
    for line in SOURCES.read_text().splitlines():
        name, checksum, url = line.split()
        sources[name] = checksum, url

    def unpack(name, target=None):
        print(f"Preparing {name}", file=sys.stderr)
        archive = download(cache, *sources[name])
        directory = target or work / name
        directory.mkdir(parents=True, exist_ok=True)
        run("tar", "xf", archive, "--strip-components=1", "-C", directory)
        return directory

    def cmake(name, *options):
        directory = work / f"build-{name}"
        run("cmake", "-S", unpack(name), "-B", directory, "-G", "Ninja",
            "-DCMAKE_BUILD_TYPE=Release", f"-DCMAKE_INSTALL_PREFIX={prefix}",
            f"-DCMAKE_PREFIX_PATH={prefix}", *options)
        run("cmake", "--build", directory, "--parallel", jobs, "--target", "install")

    (prefix / "bin").mkdir(parents=True, exist_ok=True)
    shutil.copyfile(download(cache, *sources["runtime"]), prefix / "bin/runtime-x86_64")
    unpack("stb", prefix / "stb")
    unpack("jsoncpp", prefix / "jsoncpp")
    flags = f"-ffile-prefix-map={work}=."
    target = []
    ffmpeg = []
    if native:
        target = ["-DCMAKE_C_COMPILER=clang-17", "-DCMAKE_CXX_COMPILER=clang++-17",
                  "-DCMAKE_C_COMPILER_TARGET=i686-linux-gnu", "-DCMAKE_CXX_COMPILER_TARGET=i686-linux-gnu"]
        ffmpeg = ["--arch=x86", "--cc=clang-17 -m32", "--extra-cflags=-msse2"]
    cmake("SDL", *target, "-DSDL_SHARED=ON", "-DSDL_STATIC=OFF", "-DSDL_TEST=OFF", "-DSDL_TESTS=OFF",
          f"-DCMAKE_C_FLAGS={flags}")
    cmake("FAudio", *target, "-DBUILD_SDL3=OFF", "-DBUILD_SHARED_LIBS=ON", f"-DCMAKE_C_FLAGS={flags}")
    audio = unpack("FFmpeg")
    run("./configure", f"--prefix={prefix}", "--enable-pic", "--disable-programs", "--disable-doc",
        "--disable-everything", "--disable-avdevice", "--disable-avformat", "--disable-swscale",
        "--disable-swresample", "--disable-avfilter", "--disable-network", "--disable-x86asm",
        "--disable-autodetect", "--enable-decoder=wmav1,wmav2,wmapro", *ffmpeg, cwd=audio)
    run("make", "-j", jobs, "install", cwd=audio)
    if native:
        openssl_headers(prefix)
        return

    cmake("glslang", "-DENABLE_OPT=OFF", "-DGLSLANG_TESTS=OFF")
    dxvk = unpack("dxvk")
    unpack("directx", dxvk / "include/native/directx")
    unpack("vulkan", dxvk / "include/vulkan")
    unpack("spirv", dxvk / "include/spirv")
    unpack("display", dxvk / "subprojects/libdisplay-info")
    meson = unpack("meson") / "meson.py"
    run("python3", meson, "setup", work / "build-dxvk", dxvk, "--prefix", prefix, "--libdir", "lib",
        "--buildtype=release", "--wrap-mode=nodownload", "-Dnative_sdl2=enabled", "-Dnative_sdl3=disabled",
        "-Dnative_glfw=disabled", "-Denable_d3d8=false", "-Denable_d3d9=false", "-Denable_d3d10=false",
        "-Dcpp_link_args=-Wl,-rpath,$ORIGIN")
    run("ninja", "-C", work / "build-dxvk", "-j", jobs, "install")

    os.environ["PERL5LIB"] = str(unpack("perl-json") / "lib")
    shader = unpack("vkd3d")
    run("./configure", f"--prefix={prefix}", "--disable-tests", "--disable-demos", "--without-ncurses",
        "--without-xcb", "--disable-doxygen-doc",
        f"CPPFLAGS=-I{dxvk}/include/spirv/include -I{dxvk}/include/vulkan/include", cwd=shader)
    run("make", "-j", jobs, "install", cwd=shader)


def prepare(family, jobs):
    cache = Path(os.environ.get("XDG_CACHE_HOME") or Path.home() / ".cache") / "shenmue"
    key = hashlib.sha256((Path(__file__).read_text() + SOURCES.read_text()).encode()).hexdigest()[:16]
    prefix = cache / f"{family}-{key}"
    prefix.mkdir(parents=True, exist_ok=True)
    os.environ["PATH"] = os.pathsep.join([str(prefix / "bin"), os.environ["PATH"]])
    os.environ["PKG_CONFIG_PATH"] = f"{prefix}/lib/pkgconfig:{prefix}/share/pkgconfig"
    native = family == "linux-dc"
    if native:
        os.environ["PKG_CONFIG_LIBDIR"] = "/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig"
    with (prefix / "lock").open("w") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        ready = prefix / "ready"
        if not ready.exists():
            with TemporaryDirectory(dir=cache) as work:
                build(cache, prefix, Path(work), jobs, native)
            ready.touch()
    return prefix


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("family", choices=["linux-d3t", "linux-dc"])
    parser.add_argument("--jobs", default="4")
    args = parser.parse_args()
    print(prepare(args.family, args.jobs))
