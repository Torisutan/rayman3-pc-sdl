"""userdirtest.py : tests/userdirtest.c, where settings and saved games are, built with MSVC and run; exit code 1 when something is wrong"""
import os
import shutil
import subprocess  # noqa: F401  (before tools/types.py is in the way)
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mixtest  # noqa: E402

if __name__ == "__main__":
    shutil.rmtree(os.path.join(mixtest.build.ROOT, "build", "userdirtest", "folders"), ignore_errors=True)
    sys.exit(mixtest.run("userdirtest", ["tests/userdirtest.c", "src/DPT/Specif/sdl_userdir.c", "src/DPT/Specif/PC_UserDir.c", "src/FIL/FIL_Ini.c", "src/FIL/Specif/sdl_Path.c"], options="/Isrc",
                         link="/MANIFEST:EMBED /MANIFESTINPUT:src/rm3/Specif/PC_Rayman3.manifest",
                         arguments=[os.path.join(mixtest.build.ROOT, "build", "userdirtest", "folders"), "x"]))
