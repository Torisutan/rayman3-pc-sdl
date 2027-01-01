"""package.py VERSION [NAME] : the zip of a Windows release -> dist/rayman3-pc-sdl-vVERSION-win32.zip, with a NAME that starts with x64 ...-win64.zip, with the SHA-256 of what is in it

The program of build/NAME (release), built here without Direct3D 8, tools/win/README.txt and the licences of the libraries inside.
It stops when the program needs a library that Windows does not have."""
import hashlib
import os
import re
import struct
import subprocess  # noqa: F401  (this and warnings before tools/types.py and tools/warnings.py are in the way)
import sys
import warnings  # noqa: F401
import zipfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import build  # noqa: E402

LIBRARIES = ("sdl3", "ffmpeg", "libjpeg-turbo")
SYSTEM = set("advapi32 bcrypt cfgmgr32 gdi32 imm32 kernel32 ole32 oleaut32 setupapi shell32 shlwapi user32 version winmm".split())


def imports(data):
    """names of the libraries in the import table of a program"""
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    sections, size = struct.unpack_from("<H", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
    table = [struct.unpack_from("<4I", data, pe + 24 + size + 40 * i + 8) for i in range(sections)]

    def place(address):
        return next(address - start + raw for length, start, _, raw in table if start <= address < start + length)
    wide = struct.unpack_from("<H", data, pe + 24)[0] == 0x20B
    at, names = place(struct.unpack_from("<I", data, pe + 24 + (120 if wide else 104))[0]), []
    while struct.unpack_from("<I", data, at + 12)[0]:
        name = place(struct.unpack_from("<I", data, at + 12)[0])
        names.append(data[name:data.index(b"\0", name)].decode().lower())
        at += 20
    return names


def main():
    if len(sys.argv) < 2 or not re.fullmatch(r"\d+\.\d+\.\d+\S*", sys.argv[1]):
        sys.exit(__doc__)
    version, name = sys.argv[1], (sys.argv[2:] or ["release"])[0]
    bits, libraries = (64, ("vcpkg64", "x64-windows-static")) if name.startswith("x64") else (32, ("vcpkg", "x86-windows-static"))
    code, text = build.build(name, ["-DR3_DX8=", "-DR3_D3DX81="])
    if code:
        sys.exit("the build failed, see build/%s/build.log" % name)
    cache = open(os.path.join(build.ROOT, "build", name, "CMakeCache.txt"), encoding="utf-8").read()
    if "VULKAN_INCLUDE-NOTFOUND" in cache or "GLSLC-NOTFOUND" in cache:
        sys.exit("no Vulkan SDK: the program would have no Vulkan renderer")
    program = open(os.path.join(build.ROOT, "build", name, "Rayman3.exe"), "rb").read()
    foreign = [x for x in imports(program) if x.rsplit(".", 1)[0] not in SYSTEM]
    if foreign:
        sys.exit("needs libraries that Windows does not bring: " + ", ".join(foreign))
    readme = open(os.path.join(build.ROOT, "tools", "win", "README.txt"), encoding="utf-8", newline="").read().replace("\r\n", "\n")
    files = {"Rayman3.exe": program, "recomplauncher.json": open(os.path.join(build.ROOT, "recomplauncher.json"), "rb").read(), "README.txt": readme.replace("{version}", "v" + version).replace("{bits}", str(bits)).replace("\n", "\r\n").encode()}
    for x in LIBRARIES:
        files["licenses/%s.txt" % x] = open(os.path.join(build.ROOT, "build", *libraries, "share", x, "copyright"), "rb").read()
    os.makedirs(os.path.join(build.ROOT, "dist"), exist_ok=True)
    path = os.path.join(build.ROOT, "dist", "rayman3-pc-sdl-v%s-win%d.zip" % (version, bits))
    with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for x, data in files.items():
            z.writestr(x, data)
            print("%s  %8d  %s" % (hashlib.sha256(data).hexdigest(), len(data), x))
    print("%s  %8d  %s" % (hashlib.sha256(open(path, "rb").read()).hexdigest(), os.path.getsize(path), os.path.basename(path)))


if __name__ == "__main__":
    main()
