"""lnxmath.py [FUNCTION [RECORD]] : on Linux, the arithmetic of the Linux program against retail's: tests/mathtest.c with the objects of build/linux,
its sums against build/mathtest/expected.txt, which mathtest.py writes on Windows. With FUNCTION: what mathtest.c prints then. Exit code 0 when all are equal."""
import glob
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
OUT = "build/mathtest/lnxmath"
FLAGS = ["-m32", "-O2", "-msse2", "-mfpmath=sse", "-ffp-contract=off", "-fms-extensions", "-w"]

if __name__ == "__main__":
    os.makedirs("build/mathtest", exist_ok=True)
    objects = [f for f in glob.glob("build/linux/CMakeFiles/Rayman3.dir/**/*.o", recursive=True) if not f.endswith("sdl_main.c.o")]
    subprocess.run(["gcc", *FLAGS, "-D_GNU_SOURCE", "-D__cdecl=", "-Iinclude", "-Isrc", "-c", "tests/mathtest.c", "-o", OUT + ".o"], check=True)
    subprocess.run(["g++", "-m32", "-no-pie", "-o", OUT, OUT + ".o", *objects, "-Wl,--start-group", *glob.glob("build/linux/*.a"), *glob.glob(os.environ.get("R3_FFMPEG", "build/ffmpeg/out") + "/lib/*.a"), "-Wl,--end-group", "-lSDL3", "-lm"], check=True)
    have = subprocess.run([OUT, *sys.argv[1:]], capture_output=True, text=True)
    if have.returncode or sys.argv[1:]:
        sys.exit(have.stdout + "code %d" % have.returncode)
    want = open("build/mathtest/expected.txt").read().split("\n")[:-1]
    have = have.stdout.split("\n")[:-1]
    differ = [a.split()[0] for a, b in zip(want, have) if a != b]
    print("%d of %d differ from retail %s" % (len(differ), len(want), " ".join(differ)))
    sys.exit(bool(differ) or len(want) != len(have))
