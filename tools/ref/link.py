"""link.py : what the untouched import lacks for a whole program -> build/ref/undefined.txt

The import is commit IMPORT, kept in build/ref/import-IMPORT. Compiles every source file with the original's compiler (VC6 SP5 + Processor Pack, as the decompilation does) into
build/ref/obj-IMPORT and links the objects with /FORCE. The decompilation keeps only functions that are byte-exact and has never
been linked, so the linker's list of undefined and doubly defined symbols is the list of what is missing.
Objects are kept: the import never changes."""
import collections
import concurrent.futures as cf
import io
import json
import os
import re
import subprocess
import sys
import tarfile

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import lowprio  # noqa: E402,F401

IMPORT = "d4cb30f"
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REF = os.path.join(ROOT, "build", "ref")
TREE = os.path.join(REF, "import-" + IMPORT)
OBJ = os.path.join(REF, "obj-" + IMPORT)
LOCAL = json.load(open(os.path.join(ROOT, "local.json")))
VC6 = LOCAL["vc6"]
BIN = os.path.join(VC6, "VC98", "Bin")
SHIM = os.path.join(ROOT, "tools", "ref", "shim")
FLAGS = ["/nologo", "/c", "/O2", "/Gy", "/W1", "/Dinline=__inline", "/DWIN32", "/FIintrin.h"]
SYSLIBS = "libcmt oldnames kernel32 user32 gdi32 shell32 winmm advapi32 ole32 uuid shlwapi".split()
OWN = "jpeg-6b libpng-1.0.9 zlib-1.1.3 maplay-1.90 binkw32".split()     # libs.py makes them

ENV = dict(os.environ)
ENV["PATH"] = os.pathsep.join([BIN, os.path.join(VC6, "Common", "MSDev98", "Bin"), ENV["PATH"]])
ENV["INCLUDE"] = os.pathsep.join([os.path.join(TREE, "include"), os.path.join(TREE, "src"), SHIM,
                                  os.path.join(VC6, "VC98", "Include")])
ENV["LIB"] = os.path.join(VC6, "VC98", "Lib")


def compile_(src):
    rel = os.path.relpath(src, os.path.join(TREE, "src"))
    obj = os.path.join(OBJ, re.sub(r"[\\/]", "_", os.path.splitext(rel)[0]) + ".obj")
    if os.path.exists(obj):
        return rel, obj, ""
    p = subprocess.run([os.path.join(BIN, "CL.EXE")] + FLAGS + ["/Fo" + obj, src], env=ENV, capture_output=True,
                       text=True, errors="replace")
    return rel, obj if p.returncode == 0 else None, p.stdout + p.stderr


def objects():
    """the import's objects: (source, object or None, compiler's output)"""
    os.makedirs(OBJ, exist_ok=True)
    if not os.path.isdir(TREE):
        tar = subprocess.run(["git", "-C", ROOT, "archive", IMPORT, "src", "include"], capture_output=True, check=True)
        tarfile.open(fileobj=io.BytesIO(tar.stdout)).extractall(TREE, filter="data")
    sources = [os.path.join(r, f) for r, _, fs in os.walk(os.path.join(TREE, "src")) for f in fs
               if f.lower().endswith((".c", ".cpp"))]
    with cf.ThreadPoolExecutor(6) as ex:
        return list(ex.map(compile_, sorted(sources)))


def link_(objs, exe, map_, more=()):
    """(exit code, the linker's output) of a program from these objects"""
    rsp = os.path.splitext(exe)[0] + ".rsp"
    open(rsp, "w").write("\n".join('"%s"' % x for x in objs))
    p = subprocess.run([os.path.join(BIN, "LINK.EXE"), "/nologo", "/out:" + exe, "/map:" + map_, "/subsystem:windows",
                        "/base:0x400000", "/machine:ix86", "/incremental:no", "/opt:noref", "/nodefaultlib:libc", *more, "@" + rsp]
                       + [os.path.join(REF, "lib", x + ".lib") for x in OWN if os.path.exists(os.path.join(REF, "lib", x + ".lib"))]
                       + [os.path.join(d, x + ".lib") for d, ns in ((LOCAL.get("dx8"), "d3d8 dinput8 dsound dxguid"), (LOCAL.get("d3dx81"), "d3dx8"))
                          if d for x in ns.split()]
                       + [x + ".lib" for x in SYSLIBS], env=ENV, capture_output=True, text=True, errors="replace", cwd=REF)
    return p.returncode, p.stdout + p.stderr


def main():
    done = objects()
    bad = [(rel, log) for rel, obj, log in done if not obj]
    print("%d files, %d do not compile" % (len(done), len(bad)))
    for rel, log in bad:
        print("  %s: %s" % (rel, next((x for x in log.splitlines() if "error" in x), log[-200:])))
    code, log = link_([obj for _, obj, _ in done if obj], os.path.join(REF, "probe.exe"), os.path.join(REF, "probe.map"), ["/force"])
    open(os.path.join(REF, "link.txt"), "w").write(log)
    users = collections.defaultdict(set)
    for obj, sym in re.findall(r"(?m)^(\S+)\s*: error LNK2001: unresolved external symbol (.+)$", log):
        users[sym.strip()].add(os.path.basename(obj))
    double = sorted(set(re.findall(r"(?m)LNK2005: (.+?) already defined in", log)))
    with open(os.path.join(REF, "undefined.txt"), "w") as f:
        for sym in sorted(users):
            f.write("%s\t%s\n" % (sym, " ".join(sorted(users[sym]))))
    open(os.path.join(REF, "double.txt"), "w").write("\n".join(double))
    print("link exit %d: %d symbols undefined, %d defined twice" % (code, len(users), len(double)))


if __name__ == "__main__":
    main()
