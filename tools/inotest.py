"""inotest.py : tests/inotest.c, pads and their vibration, built with MSVC (on Linux gcc, 32 bits) and run; exit code 1 when something is wrong"""
import os
import subprocess  # (before tools/types.py is in the way)
import sys

SOURCES = ["tests/inotest.c", "src/Ino/INO.c", "src/Ino/effect.c", "src/Ino/Specif/sdl_ino.c"]


def linux():
    out = os.path.join("build", "inotest")
    os.makedirs(out, exist_ok=True)
    subprocess.run(["gcc", "-m32", "-msse2", "-mfpmath=sse", "-O2", "-w", "-fms-extensions", "-fno-strict-aliasing", "-D_GNU_SOURCE", "-D__cdecl=", "-D__stdcall=", "-D__fastcall=", "-Iinclude", "-Isrc",
                    *SOURCES, "src/ACP/Specif/LNX_CLib.c", "-o", out + "/inotest", "-lSDL3", "-lm"], check=True)
    return subprocess.run([out + "/inotest"]).returncode


if __name__ == "__main__":
    if sys.platform == "linux":
        os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
        sys.exit(linux())
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import mixtest
    sys.exit(mixtest.run("inotest", SOURCES))
