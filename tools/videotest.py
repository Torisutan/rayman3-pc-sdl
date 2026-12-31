"""videotest.py [PART ..] : tests/videotest.c, the videos (those with PART in their name) against the original's Bink library; exit code 1 when something is wrong"""
import concurrent.futures as cf
import glob
import os
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import mixtest  # noqa: E402

FFMPEG = "avformat.lib avcodec.lib avutil.lib bcrypt.lib"

if __name__ == "__main__":
    game = os.path.dirname(build.LOCAL["retail"])
    out = os.path.join(build.ROOT, "build", "videotest")
    os.makedirs(out, exist_ok=True)
    shutil.copy2(os.path.join(game, "binkw32.dll"), out)
    lib = os.path.join(build.ROOT, "build", "vcpkg", "x86-windows-static", "lib")
    code = mixtest.run("videotest", ["tests/videotest.c", "src/VID/Specif/sdl_video.c", "src/FIL/Specif/sdl_Path.c"], options="/Isrc", link='/LIBPATH:"%s" %s build/ref/lib/binkw32.lib' % (lib, FFMPEG))
    exe = os.path.join(out, "videotest.exe")
    files = sorted((p.replace("\\", "/") for p in glob.glob(os.path.join(game, "videos", "*.bik")) if not sys.argv[1:] or any(x.lower() in os.path.basename(p).lower() for x in sys.argv[1:])),
                   key=os.path.getsize, reverse=True)
    with cf.ThreadPoolExecutor(5) as ex:
        for p in ex.map(lambda f: subprocess.run([exe, f], cwd=build.ROOT, capture_output=True, text=True), files):
            print(p.stdout.splitlines()[0] if p.stdout else "no answer, code %x" % (p.returncode & 0xFFFFFFFF))
            code |= p.returncode
    sys.exit(1 if code else 0)
