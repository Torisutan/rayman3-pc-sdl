"""lnxmath.py [FUNCTION [RECORD]] : on Linux, the arithmetic of the Linux program against retail's: tests/mathtest.c with the objects of build/linux
(R3_BUILD: another folder), 32 or 64 bits, x86 or ARM, its sums against build/mathtest/expected.txt, which mathtest.py writes on Windows. With FUNCTION: what mathtest.c prints then. Exit code 0 when all are equal.
On Windows: the same with the 64-bit program of build/x64."""
import glob
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
OUT = "build/mathtest/lnxmath"
BUILD = os.environ.get("R3_BUILD", "build/linux")
FLAGS = ["-O2", "-ffp-contract=off", "-fsigned-char", "-fms-extensions", "-w"]


def windows():
    """the program of the test, from the objects of the 64-bit Windows program"""
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import build
    env = build.environment(64)
    path = next(v for k, v in env.items() if k.upper() == "PATH")
    folder, libraries = os.environ.get("R3_BUILD", "build/x64"), build.libraries(env, 64) + "/lib/"
    objects = [f for f in glob.glob(folder + "/CMakeFiles/Rayman3.dir/**/*.obj", recursive=True) if not f.endswith("sdl_main.c.obj")]
    flags = ["/nologo", "/c", "/O2", "/fp:precise", "/MT", "/W0", "/DWIN32", "/D_CRT_SECURE_NO_WARNINGS", "/Iinclude", "/Isrc"]
    with open(OUT + ".rsp", "w") as f:
        f.write("\n".join('"%s"' % x for x in objects + glob.glob(libraries + "*.lib")))
    for command in (["cl.exe", *flags, "/Fobuild/mathtest/", "tests/mathtest.c", "tests/mathwide.c"],
                    ["link.exe", "/nologo", "/subsystem:console", "/out:" + OUT + ".exe", "build/mathtest/mathtest.obj", "build/mathtest/mathwide.obj", "@" + OUT + ".rsp",
                     *(x + ".lib" for x in "kernel32 user32 gdi32 shell32 winmm advapi32 ole32 oleaut32 uuid imm32 version setupapi cfgmgr32 shlwapi bcrypt legacy_stdio_definitions".split())]):
        p = subprocess.run([shutil.which(command[0], path=path), *command[1:]], env=env, capture_output=True, text=True, errors="replace")
        if p.returncode:
            sys.exit(p.stdout[-3000:])


def linux():
    """the same from those of the Linux program"""
    objects = [f for f in glob.glob(BUILD + "/CMakeFiles/Rayman3.dir/**/*.o", recursive=True) if not f.endswith("sdl_main.c.o")]
    with open(objects[0], "rb") as f:
        wide = ["-m32"] if f.read(5)[4] == 1 else []
    flags = FLAGS + (wide and wide + ["-msse2", "-mfpmath=sse"])
    for name in ["mathtest"] + ["mathwide"] * (not wide):
        subprocess.run(["gcc", *flags, "-D_GNU_SOURCE", "-D__cdecl=", "-D__stdcall=", "-D__fastcall=", "-Iinclude", "-Isrc", "-c", "tests/%s.c" % name, "-o", "build/mathtest/%s.o" % name], check=True)
        objects.insert(0, "build/mathtest/%s.o" % name)
    subprocess.run(["g++", *wide, "-no-pie", "-o", OUT, *objects, "-Wl,--start-group", *glob.glob(BUILD + "/*.a"), *glob.glob(os.environ.get("R3_FFMPEG", "build/ffmpeg/out") + "/lib/*.a"), "-Wl,--end-group", *os.environ.get("R3_JPEG", "-ljpeg").split(), "-lSDL3", "-lm"], check=True)


if __name__ == "__main__":
    os.makedirs("build/mathtest", exist_ok=True)
    windows() if sys.platform == "win32" else linux()
    have = subprocess.run([os.path.abspath(OUT), *sys.argv[1:]], capture_output=True, text=True)
    if have.returncode or sys.argv[1:]:
        sys.exit(have.stdout + "code %d" % have.returncode)
    want = open("build/mathtest/expected.txt").read().split("\n")[:-1]
    have = have.stdout.split("\n")[:-1]
    differ = [a.split()[0] for a, b in zip(want, have) if a != b]
    print("%d of %d differ from retail %s" % (len(differ), len(want), " ".join(differ)))
    sys.exit(bool(differ) or len(want) != len(have))
