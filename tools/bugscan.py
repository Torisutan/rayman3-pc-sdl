"""bugscan.py : candidates for bugs of the original engine, from the static analysis of the current MSVC -> build/bugscan.txt

Uninitialised reads, reads and writes past an array, wrong printf arguments, conditions that cannot be meant. Each one is
only a candidate: compare with retail's code before it goes into docs/BUGS.md (an error of the source goes into
docs/DECOMP_ERRORS.md)."""
import collections
import concurrent.futures as cf
import os
import re
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import lowprio  # noqa: E402,F401

os.chdir(os.path.dirname(HERE))
KINDS = "4700 4701 4703 4789 4716 4715 4390 4553 4552 4172 6001 6029 6054 6057 6059 6063 6064 6066 6067 6200 6201 6202 6203 6204 " \
        "6209 6217 6219 6221 6235 6236 6237 6239 6240 6268 6269 6270 6271 6272 6273 6276 6277 6281 6282 6283 6284 6286 6287 6289 6290 6291 " \
        "6293 6294 6295 6296 6302 6303 6305 6306 6308 6326 6328 6334 6336 6383 6384 6385 6386 6400 6401".split()
VSWHERE = r"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"


def main():
    vs = subprocess.run([VSWHERE, "-latest", "-products", "*", "-property", "installationPath"], capture_output=True, text=True).stdout.strip()
    out = subprocess.run('"%s\\VC\\Auxiliary\\Build\\vcvars32.bat" >nul && set' % vs, shell=True, capture_output=True, text=True, errors="replace").stdout
    env = dict(x.split("=", 1) for x in out.splitlines() if "=" in x)
    os.environ["PATH"] = next(v for k, v in env.items() if k.upper() == "PATH")
    files = sorted(os.path.join(r, f) for r, _, x in os.walk("src") for f in x if f.lower().endswith((".c", ".cpp")))
    with tempfile.TemporaryDirectory() as tmp:
        def one(i):
            p = subprocess.run(["cl", "/nologo", "/c", "/O2", "/W4", "/analyze", "/analyze:autolog-", "/Fo%s\\%d.obj" % (tmp, i), "/DWIN32",
                                "/D_CRT_SECURE_NO_WARNINGS", "/D_CRT_NONSTDC_NO_WARNINGS", "/Iinclude", "/Isrc", "/Ibuild/vcpkg/x86-windows-static/include", files[i]],
                               env=env, capture_output=True, text=True, errors="replace")
            return p.returncode, p.stdout
        with cf.ThreadPoolExecutor(4) as ex:
            done = list(ex.map(one, range(len(files))))
    found = sorted({x.strip() for _, o in done for x in o.splitlines()
                    if (m := re.search(r"warning C(\d+)", x)) and m[1] in KINDS and re.match(r"(.*\\)?(src|include)\\|[A-Z]:\\", x)})
    open("build/bugscan.txt", "w", encoding="utf-8").write("\n".join(found) + "\n")
    print("%d files, %d not analysed because they do not compile, %d candidates"
          % (len(files), sum(r != 0 for r, _ in done), len(found)))
    for k, n in collections.Counter(re.search(r"warning C(\d+)", x)[1] for x in found).most_common():
        print("  C%s %d" % (k, n))


if __name__ == "__main__":
    main()
