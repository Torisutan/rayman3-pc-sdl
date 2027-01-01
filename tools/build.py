"""build.py [NAME] [-DOPTION=VALUE ...] : the port with the current MSVC and CMake -> build/NAME/Rayman3.exe (NAME: msvc)

A NAME that starts with "clang" is built with the clang-cl that comes with Visual Studio, one that starts with "x64" with 64 bits.

On Linux: the 32-bit Linux program with gcc -> build/NAME/Rayman3 (NAME: linux), FFmpeg first if it is not there yet; the 64-bit one of the computer
(x86_64, aarch64) with a NAME that starts with "x64", and always where the computer is no x86. Needs cmake, ninja, glslc, SDL 3.4, libjpeg and the
headers of Vulkan; for 32 bits gcc-multilib, g++-multilib, libsdl3-dev:i386 and libjpeg-turbo8-dev:i386 (elsewhere the 32-bit libjpeg).

Paths of the DirectX 8 libraries from local.json; without them the program has no Direct3D 8 renderer. Low priority, six compilers (R3_JOBS: another number)."""
import hashlib
import json
import os
import platform
import re
import shutil
import subprocess
import sys
import urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import lowprio  # noqa: E402,F401

ROOT = os.path.dirname(HERE)
LOCAL = json.load(open(os.path.join(ROOT, "local.json"))) if sys.platform == "win32" and os.path.exists(os.path.join(ROOT, "local.json")) else {}
VSWHERE = "C:/Program Files (x86)/Microsoft Visual Studio/Installer/vswhere.exe"


def environment(bits=32):
    """what an x86 or x64 prompt of the newest Visual Studio has"""
    vs = subprocess.run([VSWHERE, "-latest", "-products", "*", "-property", "installationPath"], capture_output=True, text=True, check=True).stdout.strip()
    out = subprocess.run('"%s\\VC\\Auxiliary\\Build\\vcvars%d.bat" >nul 2>nul && set' % (vs, bits), shell=True, capture_output=True, text=True, errors="replace").stdout
    return dict(line.split("=", 1) for line in out.splitlines() if "=" in line)


def libraries(env, bits=32):
    """what vcpkg.json asks for -> build/vcpkg/x86-windows-static or build/vcpkg64/x64-windows-static; again when that file or a port changes"""
    root, triplet = ("vcpkg", "x86-windows-static") if bits == 32 else ("vcpkg64", "x64-windows-static")
    done, wanted = os.path.join(ROOT, "build", root, "done.json"), "".join(open(os.path.join(ROOT, *x)).read() for x in (("vcpkg.json",), ("ports", "ffmpeg", "portfile.cmake"), ("ports", "ffmpeg", "vcpkg.json")))
    if not os.path.exists(done) or open(done).read() != wanted:
        vcpkg = os.path.join(env["VSINSTALLDIR"], "VC", "vcpkg", "vcpkg.exe")
        if not os.path.exists(vcpkg):       # not chosen when Visual Studio was installed: one of its own
            vcpkg = os.path.join(os.environ.get("VCPKG_INSTALLATION_ROOT", "C:/vcpkg"), "vcpkg.exe")
        p = subprocess.run([vcpkg, "install", "--triplet", triplet, "--x-install-root=build/" + root],
                           cwd=ROOT, env=env, capture_output=True, text=True, errors="replace")
        if p.returncode:
            sys.exit(p.stdout[-3000:] + p.stderr)
        open(done, "w").write(wanted)
    return os.path.join(ROOT, "build", root, triplet).replace("\\", "/")


def build(name="msvc", options=()):
    """(exit code, output)"""
    bits = 64 if name.startswith("x64") else 32
    env, folder = environment(bits), os.path.join(ROOT, "build", name)
    os.environ["PATH"] = next(v for k, v in env.items() if k.upper() == "PATH")
    if name.startswith("clang"):
        clang = os.path.join(env["VSINSTALLDIR"], "VC", "Tools", "Llvm", "x64", "bin", "clang-cl.exe").replace("\\", "/")
        options = ["-DCMAKE_%s_COMPILER%s" % (x, y) for x in ("C", "CXX") for y in ("=" + clang, "_TARGET=i686-pc-windows-msvc")] + list(options)
    text = ""
    for command in (["cmake", "-G", "Ninja", "-S", ROOT, "-B", folder, "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_PREFIX_PATH=" + libraries(env, bits), "-DR3_DX8=" + (LOCAL.get("dx8", "") if bits == 32 else ""), "-DR3_D3DX81=" + (LOCAL.get("d3dx81", "") if bits == 32 else ""), *options],
                    ["cmake", "--build", folder, "-j", os.environ.get("R3_JOBS", "6"), "--", "-k", "0"]):
        p = subprocess.run(command, env=env, capture_output=True, text=True, errors="replace")
        text += p.stdout + p.stderr
        if p.returncode:
            break
    open(os.path.join(folder, "build.log"), "w", encoding="utf8").write(text)
    return p.returncode, text


def ffmpeg(bits=32):
    """FFmpeg as ports/ffmpeg describes it, for Linux -> build/ffmpeg/out, with 64 bits build/ffmpeg64/out; again when the description changes"""
    port, folder = open(os.path.join(ROOT, "ports", "ffmpeg", "portfile.cmake")).read(), os.path.join(ROOT, "build", "ffmpeg" if bits == 32 else "ffmpeg64")
    version = json.load(open(os.path.join(ROOT, "ports", "ffmpeg", "vcpkg.json")))["version"]
    done, out = os.path.join(folder, "done.txt"), os.path.join(folder, "out")
    if os.path.exists(done) and open(done).read() == port + version:
        return out
    archive, objects = os.path.join(folder, "ffmpeg-%s.tar.gz" % version), os.path.join(folder, "objects")
    os.makedirs(folder, exist_ok=True)
    if not os.path.exists(archive):
        urllib.request.urlretrieve("https://github.com/FFmpeg/FFmpeg/archive/n%s.tar.gz" % version, archive)
    if hashlib.sha512(open(archive, "rb").read()).hexdigest() != re.search(r"SHA512 (\w+)", port)[1]:
        sys.exit("%s is not the archive ports/ffmpeg names" % archive)
    for d in (objects, out):
        shutil.rmtree(d, ignore_errors=True)
    os.makedirs(objects)
    options = [x for x in re.search(r"set\(OPTIONS (.*?)\)", port, re.S)[1].split()]
    with open(os.path.join(folder, "build.log"), "w") as log:
        for command, where in ((["tar", "xzf", archive, "-C", folder], folder),
                               ([os.path.join(folder, "FFmpeg-n%s" % version, "configure"), "--prefix=" + out, *options,
                                 *(["--arch=x86_32", "--extra-cflags=-m32 -msse2 -mfpmath=sse", "--extra-ldflags=-m32"] if bits == 32 else [])], objects),
                               (["make", "-j", os.environ.get("R3_JOBS", "6")], objects), (["make", "install"], objects)):
            if subprocess.run(command, cwd=where, stdout=log, stderr=subprocess.STDOUT).returncode:
                sys.exit("FFmpeg: %s failed, see %s" % (os.path.basename(command[0]), log.name))
    open(done, "w").write(port + version)
    return out


def linux(name="linux", options=()):
    """the Linux program -> build/NAME/Rayman3: (exit code, output)"""
    folder = os.path.join(ROOT, "build", name)
    bits = 64 if name.startswith("x64") or platform.machine() not in ("x86_64", "i686") else 32
    toolchain = ["-DCMAKE_TOOLCHAIN_FILE=" + os.path.join(ROOT, "tools", "linux-i686.cmake")] if bits == 32 else []
    text = ""
    for command in (["cmake", "-G", "Ninja", "-S", ROOT, "-B", folder, "-DCMAKE_BUILD_TYPE=Release", *toolchain, "-DCMAKE_PREFIX_PATH=" + ffmpeg(bits), *options],
                    ["cmake", "--build", folder, "-j", os.environ.get("R3_JOBS", "6"), "--", "-k", "0"]):
        p = subprocess.run(command, capture_output=True, text=True, errors="replace")
        text += p.stdout + p.stderr
        if p.returncode:
            break
    open(os.path.join(folder, "build.log"), "w", encoding="utf8").write(text)
    return p.returncode, text


def main():
    if sys.platform == "linux":
        code, text = linux(*[x for x in sys.argv[1:] if x[:2] != "-D"][:1], options=[x for x in sys.argv[1:] if x[:2] == "-D"])
        print("\n".join(dict.fromkeys(x[:220] for x in text.splitlines() if re.search(r"\berror\b|undefined reference|multiple definition|Error at", x) and "Building" not in x)) or text.splitlines()[-1])
        sys.exit(code)
    code, text = build(*[x for x in sys.argv[1:] if x[:2] != "-D"][:1], options=[x for x in sys.argv[1:] if x[:2] == "-D"])
    bad, missing = [], {}
    for x in text.splitlines():
        m = re.search(r"(\S+)\.obj : error LNK20(?:01|19): unresolved external symbol (.+?)(?: referenced in .*)?$", x)
        if m:
            missing.setdefault(m[2], []).append(m[1])
        elif re.search(r"\berror\b", x) and "Building" not in x:
            bad.append(x.replace(ROOT + os.sep, "")[:220])
    print("\n".join(list(dict.fromkeys(bad)) + ["missing %s: %d files, %s" % (k[:150], len(v), v[0]) for k, v in missing.items()]) or text.splitlines()[-1])
    sys.exit(code)


if __name__ == "__main__":
    main()
