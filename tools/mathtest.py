"""mathtest.py [FUNCTION] : the engine's arithmetic, SSE against the original compiler's x87 code, bit for bit

tests/mathtest.c calls the functions with the same made records in three programs:
  x87 24   the untouched import built with VC6, FPU at 24 bits: how retail runs (docs/PLAN.md, "Arithmetic")
  x87 53   the same program with the FPU at 53 bits, for comparison only
  sse      the port's sources built with the current MSVC, SSE2; its FPU at 24 bits too, because MSVC computes some
           returned values on it in 32-bit programs
With FUNCTION: the first record that differs, as words before and after the call. The exit code is 0 if sse equals x87 24.
Only the C files are linked: the sound library (C++) has constructors that need its missing parts. The programs are linked with /FORCE as long as the source is incomplete: only the functions of the test may be called."""
import concurrent.futures as cf
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "ref")]
import link as ref  # noqa: E402

ROOT = ref.ROOT
TEST = os.path.join(ROOT, "tests", "mathtest.c")
OUT = os.path.join(ROOT, "build", "mathtest")
VSWHERE = "C:/Program Files (x86)/Microsoft Visual Studio/Installer/vswhere.exe"
FLAGS = ["/nologo", "/c", "/O2", "/Gy", "/W0", "/MT", "/arch:SSE2", "/fp:precise", "/DWIN32", "/D_CRT_SECURE_NO_WARNINGS",
         "/D_CRT_NONSTDC_NO_WARNINGS", "/I" + os.path.join(ROOT, "include"), "/I" + os.path.join(ROOT, "src")]
LIBS = "kernel32 user32 gdi32 shell32 winmm advapi32 ole32 uuid legacy_stdio_definitions".split()


def msvc():
    vs = subprocess.run([VSWHERE, "-latest", "-products", "*", "-property", "installationPath"], capture_output=True, text=True,
                        check=True).stdout.strip()
    out = subprocess.run('"%s\\VC\\Auxiliary\\Build\\vcvars32.bat" >nul 2>nul && set' % vs, shell=True, capture_output=True,
                         text=True, errors="replace").stdout
    env = dict(line.split("=", 1) for line in out.splitlines() if "=" in line)
    return env, next(v for k, v in env.items() if k.upper() == "PATH")


def tool(name, path):
    return next(os.path.join(d, name) for d in path.split(";") if os.path.exists(os.path.join(d, name)))


def build_x87():
    exe = os.path.join(OUT, "x87-%s.exe" % ref.IMPORT)
    if os.path.exists(exe) and os.path.getmtime(exe) > os.path.getmtime(TEST):
        return exe
    obj = os.path.join(OUT, "x87_test.obj")
    subprocess.run([os.path.join(ref.BIN, "CL.EXE")] + ref.FLAGS + ["/Fo" + obj, TEST], env=ref.ENV, check=True, stdout=subprocess.DEVNULL)
    link(os.path.join(ref.BIN, "LINK.EXE"), ref.ENV, exe, [o for src, o, _ in ref.objects() if o and src.endswith(".c")] + [obj],
         ["/nodefaultlib:msvcrt"] + [n + ".lib" for n in ref.SYSLIBS])
    return exe


def link(linker, env, exe, objs, libs):
    rsp = exe[:-4] + ".txt"
    open(rsp, "w").write("\n".join('"%s"' % o for o in objs))
    p = subprocess.run([linker, "/nologo", "/out:" + exe, "/subsystem:console", "/machine:ix86", "/force", "/incremental:no",
                        "/map:" + exe[:-4] + ".map", "@" + rsp] + libs, env=env, capture_output=True, text=True, errors="replace", cwd=OUT)
    open(exe[:-4] + ".log", "w").write(p.stdout + p.stderr)
    if not os.path.exists(exe):
        sys.exit(p.stdout[-1500:])


def build_sse():
    exe = os.path.join(OUT, "sse.exe")
    env, path = msvc()
    cl = tool("cl.exe", path)
    headers = max(os.path.getmtime(os.path.join(r, f)) for d in ("include", "src") for r, _, fs in os.walk(os.path.join(ROOT, d))
                  for f in fs if f.lower().endswith((".h", ".hpp")))

    def job(src):
        obj = os.path.join(OUT, "sse", re.sub(r"[\\/]", "_", os.path.relpath(src, ROOT))[:-2] + ".obj")
        if not os.path.exists(obj) or os.path.getmtime(obj) < max(headers, os.path.getmtime(src)):
            p = subprocess.run([cl] + FLAGS + ["/Fo" + obj, src], env=env, capture_output=True, text=True, errors="replace")
            if p.returncode:
                return src, None, next((x for x in p.stdout.splitlines() if "error" in x), p.stdout[-300:])
        return src, obj, ""
    os.makedirs(os.path.join(OUT, "sse"), exist_ok=True)
    sources = [os.path.join(r, f) for r, _, fs in os.walk(os.path.join(ROOT, "src")) for f in fs if f.lower().endswith(".c")]
    with cf.ThreadPoolExecutor(6) as ex:
        done = list(ex.map(job, sources + [TEST]))
    bad = [log.replace(ROOT + os.sep, "") for _, obj, log in done if not obj]
    print("sse: %d of %d files not compiled\n%s" % (len(bad), len(done), "\n".join("  " + x[:170] for x in bad[:12])))
    link(tool("link.exe", path), env, exe, [o for _, o, _ in done if o],
         [n + ".lib" for n in LIBS] + ["/safeseh:no"])
    return exe


def run(exe, fpu, *args):
    p = subprocess.run([exe, *args], capture_output=True, text=True, timeout=100, env=dict(os.environ, MATHTEST_FPU=str(fpu)))
    if p.returncode:
        print("%s: exit %#x after %s" % (os.path.basename(exe), p.returncode & 0xFFFFFFFF, p.stdout.split("\n")[-2:]))
    return p.stdout.splitlines()


def main():
    os.makedirs(OUT, exist_ok=True)
    function = sys.argv[1:2]
    x87, sse = build_x87(), build_sse()
    with cf.ThreadPoolExecutor(3) as ex:
        want, wide, have = ex.map(lambda a: run(*a, *function), [(x87, 24), (x87, 53), (sse, 24)])
    if not want or len(want) != len(have):
        sys.exit("INCOMPLETE: x87 gave %d lines, sse %d" % (len(want), len(have)))
    if function:
        differ = [i for i, (a, b) in enumerate(zip(want, have)) if a != b]
        print("%d of %d records differ" % (len(differ), len(want)))
        for exe, fpu in ((x87, 24), (sse, 24)) if differ else ():
            print("\n".join([os.path.basename(exe)] + run(exe, fpu, *function, str(differ[0]))))
        sys.exit(bool(differ))
    crash = [a.split()[0] for a, b, c in zip(want, wide, have) if "crash" in a + b + c]
    print("not tested, crash: %d %s" % (len(crash), " ".join(crash)))
    for name, lines in (("x87 53", wide), ("sse", have)):
        differ = [a.split()[0] for a, b in zip(want, lines) if a != b]
        print("%s against x87 24: %d of %d functions differ" % (name, len(differ), len(want)))
        print("  " + " ".join(differ))
    sys.exit(have != want or bool(crash))


if __name__ == "__main__":
    main()
