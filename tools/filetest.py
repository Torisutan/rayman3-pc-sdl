"""filetest.py : tests/filetest.c, the paths of the game on this system's disk, built with MSVC (on Linux gcc, 32 bits) and run; exit code 1 when something is wrong"""
import os
import shutil
import subprocess
import sys

SOURCES = ["tests/filetest.c", "src/FIL/Specif/sdl_Path.c"]


def linux():
    out = os.path.join("build", "filetest")
    os.makedirs(out, exist_ok=True)
    subprocess.run(["gcc", "-m32", "-Wall", "-funsigned-char", "-fms-extensions", "-D_GNU_SOURCE", "-D__cdecl=", "-Iinclude", *(["-I" + os.environ["SDL_INCLUDE"]] if "SDL_INCLUDE" in os.environ else []), *SOURCES,
                    "-o", out + "/filetest", "-lSDL3"], check=True)
    return subprocess.run([out + "/filetest", os.path.abspath(out + "/Folders/Of The Test")]).returncode


if __name__ == "__main__":
    ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    os.chdir(ROOT)
    shutil.rmtree("build/filetest/Folders", ignore_errors=True)
    if sys.platform == "linux":
        sys.exit(linux())
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import mixtest
    sys.exit(mixtest.run("filetest", SOURCES, options="/Isrc", arguments=[os.path.join(ROOT, "build", "filetest", "Folders", "Of The Test")]))
