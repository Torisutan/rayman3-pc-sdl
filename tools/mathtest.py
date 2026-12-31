"""mathtest.py [FUNCTION] : the engine's arithmetic, SSE against the original compiler's x87 code, bit for bit

tests/mathtest.c calls the functions with the same made records in three programs:
  retail   the machine code of the retail program itself, FPU at 24 bits (docs/PLAN.md, "Arithmetic")
  x87 24   the untouched import built with VC6: where it differs from retail the decompilation is wrong
  sse      the port's sources built with the current MSVC, SSE2; its FPU at 24 bits too, because MSVC computes some
           returned values on it in 32-bit programs
With FUNCTION: the first record that differs, as words before and after the call. The exit code is 0 if sse equals retail.
Only the C files are linked: the sound library (C++) has constructors that need its missing parts. The programs are linked with /FORCE as long as the source is incomplete: only the functions of the test may be called."""
import concurrent.futures as cf
import json
import os
import re
import hashlib
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "ref")]
import link as ref  # noqa: E402
import names as port  # noqa: E402

ROOT = ref.ROOT
RETAIL = json.load(open(os.path.join(ROOT, "local.json")))["retail"]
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
    subprocess.run([os.path.join(ref.BIN, "CL.EXE")] + ref.FLAGS + ["/D%s=%s" % x for x in old_names().items()] + ["/Fo" + obj, TEST], env=ref.ENV, check=True, stdout=subprocess.DEVNULL)
    link(os.path.join(ref.BIN, "LINK.EXE"), ref.ENV, exe, [o for src, o, _ in ref.objects() if o and src.endswith(".c")] + [obj],
         ["/nodefaultlib:msvcrt"] + [n + ".lib" for n in ref.SYSLIBS])
    return exe


RETAIL_C = """/* written by tools/mathtest.py: the retail program in this process */
#define _WIN32_WINNT 0x0400
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
float *g_pInverse = (float *)0x%(MTH_g_a1024_fInverse)08x, *g_pSquareRoot = (float *)0x%(MTH_g_a2048_fSquareRootTable)08x;
float *g_pInvSquareRoot = (float *)0x%(MTH_g_a2048_fInvSquareRootTable)08x;
float *g_pCosTable = (float *)0x%(AGO2_g_pfCosTable)08x, *g_pCaps = (float *)0x%(GLI_g_stCaps)08x;

void fn_vLoadRetail(void)
{
    FILE *p = fopen("%(exe)s", "rb");
    static BYTE a_ucHead[4096];
    IMAGE_NT_HEADERS *h;
    IMAGE_SECTION_HEADER *s;
    int i;

    if (!p || !fread(a_ucHead, sizeof(a_ucHead), 1, p))
        exit(3);
    h = (IMAGE_NT_HEADERS *)(a_ucHead + ((IMAGE_DOS_HEADER *)a_ucHead)->e_lfanew);
    s = IMAGE_FIRST_SECTION(h);
    if (!getenv("MATHTEST_PLACE"))      /* again, with its place kept before anything else is loaded */
    {
        STARTUPINFO si;
        PROCESS_INFORMATION pi;
        DWORD dw = 4;

        memset(&si, 0, sizeof(si));
        si.cb = sizeof(si);
        SetEnvironmentVariable("MATHTEST_PLACE", "1");
        for (i = 0; i < 20 && dw == 4; i++)
        {
            if (!CreateProcess(NULL, GetCommandLine(), NULL, NULL, TRUE, CREATE_SUSPENDED, NULL, NULL, &si, &pi))
                exit(5);
            if (VirtualAllocEx(pi.hProcess, (void *)h->OptionalHeader.ImageBase, h->OptionalHeader.SizeOfImage, MEM_RESERVE, PAGE_EXECUTE_READWRITE))
            {
                ResumeThread(pi.hThread);
                WaitForSingleObject(pi.hProcess, INFINITE);
                GetExitCodeProcess(pi.hProcess, &dw);
            }
            else
                TerminateProcess(pi.hProcess, 4);
        }
        ExitProcess(dw);
    }
    if (!VirtualAlloc((void *)h->OptionalHeader.ImageBase, h->OptionalHeader.SizeOfImage, MEM_COMMIT, PAGE_EXECUTE_READWRITE))
        exit(6);
    for (i = 0; i < h->FileHeader.NumberOfSections; i++, s++)
    {
        fseek(p, s->PointerToRawData, SEEK_SET);
        fread((char *)h->OptionalHeader.ImageBase + s->VirtualAddress, 1, s->SizeOfRawData, p);
    }
    fclose(p);
}
"""


def old_names():
    """defines for the test in the programs that have the decompilation's names: retail (symbols.tsv) and the untouched import"""
    used = set(re.findall(r"\w+", open(TEST).read()))
    return {new: old for old, new in port.table().items() if new in used}


def build_retail():
    exe = os.path.join(OUT, "retail.exe")
    if os.path.exists(exe) and os.path.getmtime(exe) > max(os.path.getmtime(TEST), os.path.getmtime(os.path.abspath(__file__))):
        return exe
    where = {}
    for x in open(os.path.join(ref.REF, "symbols.tsv"), encoding="utf-8"):
        x = x.split("\t")
        where.setdefault(x[2][1:], int(x[0], 16))
    names = set(re.findall(r"^    X\((\w+),", open(TEST).read(), re.M)) - {"acos", "pow"} | {"MTH_fn_vInit", "fn_v_InitSinTab", "FUN_004b2990"}
    old = old_names()
    names = {old.get(n, n) for n in names}
    if names - where.keys():
        sys.exit("no address in retail: " + " ".join(sorted(names - where.keys())))
    src = os.path.join(OUT, "retail.c")
    fields = dict({k: v for k, v in where.items() if k.startswith(("MTH_g_", "AGO2_g_", "GLI_g_"))}, exe=RETAIL.replace("\\", "/"))
    open(src, "w").write(RETAIL_C % fields + "".join("__declspec(naked) void %s(void) { __asm { __asm push 0x%08x __asm ret } }\n" % (n, where[n])
                                                     for n in sorted(names)))
    objs = []
    for c, more in ((src, []), (TEST, ["/DRETAIL"] + ["/D%s=%s" % x for x in old.items()])):
        objs.append(os.path.join(OUT, "retail_" + os.path.basename(c)[:-2] + ".obj"))
        p = subprocess.run([os.path.join(ref.BIN, "CL.EXE"), "/nologo", "/c", "/O2", "/W1"] + more + ["/Fo" + objs[-1], c], env=ref.ENV, capture_output=True, text=True)
        if p.returncode:
            sys.exit(p.stdout[-1500:])
    link(os.path.join(ref.BIN, "LINK.EXE"), ref.ENV, exe, objs, ["/base:0x10000000", "/fixed", "kernel32.lib"])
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
    # an object is kept while its source, the headers it used, the compiler, the flags and the set of all headers are the same: a new
    # header could be found before an old one of the same name
    headers = sorted(os.path.join(r, f).lower() for d in ("include", "src") for r, _, fs in os.walk(os.path.join(ROOT, d))
                     for f in fs if not f.lower().endswith((".c", ".cpp")))
    digests = {}

    def digest(f):
        if f not in digests:
            digests[f] = hashlib.sha1(open(f, "rb").read()).hexdigest() if os.path.exists(f) else "none"
        return digests[f]
    common = "\n".join([cl, str(os.path.getmtime(cl)), env.get("INCLUDE", "")] + FLAGS + headers)

    def key(src, uses):
        return hashlib.sha1("\n".join([common, digest(src)] + [u + digest(u) for u in uses]).encode()).hexdigest()

    def job(src):
        obj = os.path.join(OUT, "sse", re.sub(r"[\\/]", "_", os.path.relpath(src, ROOT))[:-2] + ".obj")
        kept = obj + ".uses"
        old = open(kept, encoding="utf-8").read().split("\n") if os.path.exists(kept) and os.path.exists(obj) else [""]
        if old[0] != key(src, old[1:]):
            if os.path.exists(kept):
                os.remove(kept)
            p = subprocess.run([cl] + FLAGS + ["/showIncludes", "/Fo" + obj, src], env=env, capture_output=True, text=True, errors="replace")
            if p.returncode:
                return src, None, next((x for x in p.stdout.splitlines() if re.search(r"error [A-Z]+\d+", x)), p.stdout[-300:])
            uses = sorted({os.path.normpath(os.path.join(ROOT, m)).lower() for m in re.findall(r"(?m)^[^()\n]*:[ ]+(\S.*?)\s*$", p.stdout)})
            uses = [u for u in uses if u.startswith(ROOT.lower() + os.sep) and os.path.exists(u)]
            open(kept, "w", encoding="utf-8").write("\n".join([key(src, uses)] + uses))
            compiled.append(src)
        return src, obj, ""
    compiled = []
    os.makedirs(os.path.join(OUT, "sse"), exist_ok=True)
    sources = [os.path.join(r, f) for r, _, fs in os.walk(os.path.join(ROOT, "src")) for f in fs if f.lower().endswith(".c")]
    with cf.ThreadPoolExecutor(int(os.environ.get("R3_JOBS") or 6)) as ex:
        done = list(ex.map(job, sources + [TEST]))
    bad = [log.replace(ROOT + os.sep, "") for _, obj, log in done if not obj]
    print("sse: %d compiled again, %d of %d files not compiled\n%s" % (len(compiled), len(bad), len(done), "\n".join("  " + x[:170] for x in bad[:12])))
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
    retail, x87, sse = build_retail(), build_x87(), build_sse()
    with cf.ThreadPoolExecutor(3) as ex:
        want, source, have = ex.map(lambda a: run(a, 24, *function), (retail, x87, sse))
    if not want or not len(want) == len(have) == len(source):
        sys.exit("INCOMPLETE: retail gave %d lines, x87 %d, sse %d" % (len(want), len(source), len(have)))
    if function:
        for exe, lines in ((x87, source), (sse, have)):
            differ = [i for i, (a, b) in enumerate(zip(want, lines)) if a != b]
            print("%s: %d of %d records differ from retail" % (os.path.basename(exe), len(differ), len(want)))
            for x in (retail, exe) if differ else ():
                print("\n".join([os.path.basename(x)] + run(x, 24, *function, str(differ[0]))))
        sys.exit(have != want)
    open(os.path.join(OUT, "expected.txt"), "w", newline="\n").write("\n".join(want) + "\n")        # for lnxmath.py
    crash = [a.split()[0] for a, b, c in zip(want, source, have) if "crash" in a + b + c]
    print("not tested, crash: %d %s" % (len(crash), " ".join(crash)))
    for name, lines in (("the decompilation (x87)", source), ("sse", have)):
        differ = [a.split()[0] for a, b in zip(want, lines) if a != b]
        print("%s against retail: %d of %d functions differ" % (name, len(differ), len(want)))
        print("  " + " ".join(differ))
    sys.exit(have != want or bool(crash))


if __name__ == "__main__":
    main()
