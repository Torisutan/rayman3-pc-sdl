"""gcc.py [clang] [-fanalyzer] [-W...] : every C and C++ file through gcc or clang on Linux, 32 bits, with the Windows headers of Wine; warnings counted by kind

`char` is unsigned here as on ARM: a number that may be negative is a `signed char`.
Until the platform code is replaced by SDL. Needs gcc with 32-bit support and Wine's headers (WINE_INCLUDE: /usr/include/wine).
All warnings with their places: build/gcc.txt, build/clang.txt. Errors are shown, exit code 1. Any option for gcc can be given."""
import collections
import concurrent.futures
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WINE = os.environ.get("WINE_INCLUDE", "/usr/include/wine")
# the wine headers do not know these words for gcc in C
WORDS = ["-D__%s=__attribute__((%s))" % (w, w) for w in ("cdecl", "stdcall", "fastcall")]
OPTIONS = ["-m32", "-std=gnu11", "-fms-extensions", "-fshort-wchar", "-fno-strict-aliasing", "-funsigned-char", "-DWIN32", "-D_WIN32", *WORDS, "-Iinclude", "-Isrc",
           "-I%s/msvcrt" % WINE, "-I%s/windows" % WINE, "-c", "-o", "/dev/null"]
CLANG = "clang" in sys.argv[1:]
# what clang knows and gcc does not; the headers of Wine are not ours
CLANG_OPTIONS = ["-O1", "-Wall", "-Wextra", "-Wundef", "-Wvla", "-Wshadow", "-Wunreachable-code", "-Wconditional-uninitialized", "-Wcomma",
                 "-Wloop-analysis", "-Wno-switch", "-ferror-limit=0", "-fno-caret-diagnostics"]
C_ONLY = ("-Wpointer-sign",)
MESSAGE = re.compile(r"(?m)^(\S+?):(\d+):\d+: (warning|(?:fatal )?error): (.*?)(?: \[CWE-\d+\])?(?: \[(-W[^\]]+)\])?$")


def compile_one(path, options):
    base = [o.replace("-I/", "-isystem/", 1) if o.startswith("-I/") else o for o in OPTIONS] if CLANG else OPTIONS
    if path.endswith(".cpp"):
        base, options = [o.replace("gnu11", "gnu++14") for o in base], [o for o in options if o not in C_ONLY]
        if CLANG:       # winnt.h defines what clang has built in for C++ with the extensions of Microsoft
            base = [o for o in base if o != "-fms-extensions"] + ["-fno-ms-extensions", "-fdeclspec"]
    p = subprocess.run(["clang" if CLANG else "gcc", *base, *options, path], cwd=ROOT, capture_output=True, text=True, errors="replace")
    return p.returncode, p.stderr


def main():
    # the analyzer at -O2 follows inlined code into every caller and takes minutes
    options = ["-O1", "-fdiagnostics-path-format=none"] if "-fanalyzer" in sys.argv else ["-O2", "-Wall", "-Wextra", "-Wno-switch"]        # each interpreter of the scripts handles its own few of 875 names
    if CLANG:
        options = CLANG_OPTIONS
    options = options + [a for a in sys.argv[1:] if a != "clang"]
    files = sorted(os.path.relpath(os.path.join(r, f), ROOT) for r, _, names in os.walk(os.path.join(ROOT, "src")) for f in names if f.endswith((".c", ".cpp")))
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        results = list(pool.map(lambda f: compile_one(f, options), files))
    found = {(m[5] or m[3], m[1], int(m[2]), m[4]) for _, text in results for m in MESSAGE.finditer(text)}
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    with open(os.path.join(ROOT, "build", "clang.txt" if CLANG else "gcc.txt"), "w", encoding="utf-8") as out:
        out.writelines("%s\t%s:%d\t%s\n" % f for f in sorted(found))
    failed = sum(code != 0 for code, _ in results)
    print("%d files, %d with errors" % (len(files), failed))
    for kind, n in collections.Counter(f[0] for f in found).most_common():
        print("%6d  %s" % (n, kind))
    for f in sorted(found):
        if "error" in f[0]:
            print("%s:%d: %s" % f[1:])
    return failed != 0


if __name__ == "__main__":
    sys.exit(main())
