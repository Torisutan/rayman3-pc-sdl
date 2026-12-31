"""inotest.py : tests/inotest.c, pads and their vibration, built with MSVC and run; exit code 1 when something is wrong"""
import os
import subprocess  # noqa: F401  (before tools/types.py is in the way)
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mixtest  # noqa: E402

if __name__ == "__main__":
    sys.exit(mixtest.run("inotest", ["tests/inotest.c", "src/Ino/INO.c", "src/Ino/effect.c", "src/Ino/Specif/sdl_ino.c"]))
