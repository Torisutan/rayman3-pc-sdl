"""gcc.py [clang] [linux] [-fanalyzer] [-W...] : every C and C++ file through gcc or clang on Linux, 32 bits, with the Windows headers of Wine; warnings counted by kind

linux: as a program for Linux, without the headers of Wine; LNX_NAME.c is compiled in place of PC_NAME.c, and not the driver for Direct3D.
`char` is unsigned here as on ARM: a number that may be negative is a `signed char`.
Until the platform code is replaced by SDL. Needs gcc with 32-bit support and Wine's headers (WINE_INCLUDE: /usr/include/wine).
All warnings with their places: build/gcc.txt, build/clang.txt. Errors are shown, exit code 1. Any option for gcc can be given.
R3_JOBS: how many at once (all threads), for a run beside others.
A file is compiled again when it, a header it read, the options or the compiler changed, else its kept messages count; --all compiles every file."""
import collections
import concurrent.futures
import hashlib
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WINE = os.environ.get("WINE_INCLUDE", "/usr/include/wine")
# the wine headers do not know these words for gcc in C
WORDS = ["-D__%s=__attribute__((%s))" % (w, w) for w in ("cdecl", "stdcall", "fastcall")]
OPTIONS = ["-m32", "-std=gnu11", "-fms-extensions", "-fshort-wchar", "-fno-strict-aliasing", "-funsigned-char", "-DWIN32", "-D_WIN32", *WORDS, "-Iinclude", "-Isrc", "-IGliShared/include", "-IGliGL3vf.dll/include", "-IGliVKvf.dll/include", "-DGLI_VULKAN", "-Ibuild/shaders",
           "-I%s/msvcrt" % WINE, "-I%s/windows" % WINE, "-c", "-o", "/dev/null"]
LINUX = "linux" in sys.argv[1:]
if LINUX:
    OPTIONS = [o for o in OPTIONS if "WIN32" not in o and WINE not in o and o != "-fshort-wchar"] + ["-D_GNU_SOURCE", "-D_FILE_OFFSET_BITS=64"]
if os.environ.get("SDL_INCLUDE"):       # where the system has no SDL3 of its own
    OPTIONS.append("-I" + os.environ["SDL_INCLUDE"])
CLANG = "clang" in sys.argv[1:]
ALL = "--all" in sys.argv[1:]
KEPT = os.path.join(ROOT, "build", "gcc-kept")
CONTENT = {}        # hash of each file read in this run
# what clang knows and gcc does not; the headers of Wine are not ours
CLANG_OPTIONS = ["-O1", "-Wall", "-Wextra", "-Wundef", "-Wvla", "-Wshadow", "-Wunreachable-code", "-Wconditional-uninitialized", "-Wcomma",
                 "-Wloop-analysis", "-Wno-switch", "-ferror-limit=0", "-fno-caret-diagnostics"]
C_ONLY = ("-Wpointer-sign",)
MESSAGE = re.compile(r"(?m)^(\S+?):(\d+):\d+: (warning|(?:fatal )?error): (.*?)(?: \[CWE-\d+\])?(?: \[(-W[^\]]+)\])?$")


def content(path):
    if path not in CONTENT:
        try:
            with open(os.path.join(ROOT, path), "rb") as f:
                CONTENT[path] = hashlib.sha1(f.read()).hexdigest()
        except OSError:
            CONTENT[path] = None
    return CONTENT[path]


def compile_one(path, options, version):
    """(exit code, messages, whether it was compiled)"""
    base = [o.replace("-I/", "-isystem/", 1) if o.startswith("-I/") else o for o in OPTIONS] if CLANG else OPTIONS
    if path.endswith(".cpp"):
        base, options = [o.replace("gnu11", "gnu++14") for o in base], [o for o in options if o not in C_ONLY]
        if CLANG:       # winnt.h defines what clang has built in for C++ with the extensions of Microsoft
            base = [o for o in base if o != "-fms-extensions"] + ["-fno-ms-extensions", "-fdeclspec"]
    command = ["clang" if CLANG else "gcc", *base, *options, path]
    kept = os.path.join(KEPT, hashlib.sha1("\0".join([version, *command]).encode()).hexdigest())
    if not ALL and os.path.exists(kept + ".json"):
        with open(kept + ".json", encoding="utf-8") as f:
            old = json.load(f)
        if all(content(name) == h for name, h in old["read"].items()):
            return old["code"], old["text"], False
    p = subprocess.run([*command, "-MD", "-MF", kept + ".d"], cwd=ROOT, capture_output=True, text=True, errors="replace")
    if p.returncode == 0:       # one with errors is compiled every time
        with open(kept + ".d", encoding="utf-8") as f:
            read = f.read().replace("\\\n", " ").split(":", 1)[1].split()
        with open(kept + ".new", "w", encoding="utf-8") as f:
            json.dump({"code": 0, "text": p.stderr, "read": {name: content(name) for name in read}}, f)
        os.replace(kept + ".new", kept + ".json")
    return p.returncode, p.stderr, True


def main():
    # the analyzer at -O2 follows inlined code into every caller and takes minutes
    options = ["-O1", "-fdiagnostics-path-format=none"] if "-fanalyzer" in sys.argv else ["-O2", "-Wall", "-Wextra", "-Wno-switch"]        # each interpreter of the scripts handles its own few of 875 names
    if CLANG:
        options = CLANG_OPTIONS
    options = options + [a for a in sys.argv[1:] if a not in ("clang", "linux", "--all")]
    files = sorted(os.path.relpath(os.path.join(r, f), ROOT) for top in ("src", "GliShared/src", "GliGL3vf.dll/src", "GliVKvf.dll/src") for r, _, names in os.walk(os.path.join(ROOT, top)) for f in names if f.endswith((".c", ".cpp")))
    own = {f for f in files if os.path.basename(f).startswith("LNX_")}
    files = [f for f in files if f not in own] if not LINUX else [f for f in files if f.replace("PC_", "LNX_") not in own - {f} and not f.endswith("PC_DriverD3D8.c")]
    os.makedirs(KEPT, exist_ok=True)
    # CMake makes the real ones
    stubs = {"GliGL3vf/GLI_Shaders.h": 'static const char gs_szSharedShader[] = "";\nstatic const char gs_szVertexShader[] = "";\nstatic const char gs_szPixelShader[] = "";\n',
             "GliVKvf/GLI_FixedFunction.vert.h": "0\n", "GliVKvf/GLI_FixedFunction.frag.h": "0\n"}
    for name, text in stubs.items():
        stub = os.path.join(ROOT, "build", "shaders", name)
        if not os.path.exists(stub) or open(stub).read() != text:
            os.makedirs(os.path.dirname(stub), exist_ok=True)
            with open(stub, "w") as file:
                file.write(text)
    version = subprocess.run(["clang" if CLANG else "gcc", "--version"], capture_output=True, text=True, check=True).stdout
    with concurrent.futures.ThreadPoolExecutor(int(os.environ.get("R3_JOBS") or os.cpu_count())) as pool:
        results = list(pool.map(lambda f: compile_one(f, options, version), files))
    found = {(m[5] or m[3], m[1], int(m[2]), m[4]) for _, text, _ in results for m in MESSAGE.finditer(text)}
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    with open(os.path.join(ROOT, "build", ("clang" if CLANG else "gcc") + ("-linux.txt" if LINUX else ".txt")), "w", encoding="utf-8") as out:
        out.writelines("%s\t%s:%d\t%s\n" % f for f in sorted(found))
    failed = sum(code != 0 for code, _, _ in results)
    print("%d files, %d compiled again, %d with errors" % (len(files), sum(again for _, _, again in results), failed))
    for name, (code, text, _) in zip(files, results):
        if code:
            print("%s: %s" % (name, next((line for line in text.splitlines() if "error" in line), "exit code %d" % code)))
    for kind, n in collections.Counter(f[0] for f in found).most_common():
        print("%6d  %s" % (n, kind))
    for f in sorted(found):
        if "error" in f[0]:
            print("%s:%d: %s" % f[1:])
    return failed != 0


if __name__ == "__main__":
    sys.exit(main())
