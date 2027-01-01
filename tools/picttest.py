"""picttest.py : tests/picttest.c, photos as PNG and JPEG, built with MSVC and run; exit code 1 when something is wrong"""
import os
import subprocess  # noqa: F401 (before tools/types.py is in the way)
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mixtest  # noqa: E402

if __name__ == "__main__":
    sys.exit(mixtest.run("picttest", ["tests/picttest.c", "src/FIL/Specif/sdl_PictLib.c", "src/FIL/Specif/PC_Directory.c"], "/Isrc /w", "build/vcpkg/x86-windows-static/lib/jpeg.lib"))
