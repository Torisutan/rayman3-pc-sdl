"""link.py : what the untouched import lacks for a whole program -> build/ref/undefined.txt

The import is commit IMPORT, kept in build/ref/import. Compiles every source file with the original's compiler (VC6 SP5 + Processor Pack, as the decompilation does) into
build/ref/obj and links the objects with /FORCE. The decompilation keeps only functions that are byte-exact and has never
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

IMPORT = "60fc6ec"
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REF = os.path.join(ROOT, "build", "ref")
TREE = os.path.join(REF, "import")
VC6 = json.load(open(os.path.join(ROOT, "local.json")))["vc6"]
BIN = os.path.join(VC6, "VC98", "Bin")
SHIM = os.path.join(ROOT, "tools", "ref", "shim")
FLAGS = ["/nologo", "/c", "/O2", "/Gy", "/W1", "/Dinline=__inline", "/DWIN32"]
SYSLIBS = "libcmt kernel32 user32 gdi32 shell32 winmm advapi32 ole32 uuid".split()

ENV = dict(os.environ)
ENV["PATH"] = os.pathsep.join([BIN, os.path.join(VC6, "Common", "MSDev98", "Bin"), ENV["PATH"]])
ENV["INCLUDE"] = os.pathsep.join([os.path.join(TREE, "include"), os.path.join(TREE, "src"), SHIM,
                                  os.path.join(VC6, "VC98", "Include")])
ENV["LIB"] = os.path.join(VC6, "VC98", "Lib")


def compile_(src):
    rel = os.path.relpath(src, os.path.join(TREE, "src"))
    obj = os.path.join(REF, "obj", re.sub(r"[\\/]", "_", os.path.splitext(rel)[0]) + ".obj")
    if os.path.exists(obj):
        return rel, obj, ""
    p = subprocess.run([os.path.join(BIN, "CL.EXE")] + FLAGS + ["/Fo" + obj, src], env=ENV, capture_output=True,
                       text=True, errors="replace")
    return rel, obj if p.returncode == 0 else None, p.stdout + p.stderr


def objects():
    """the import's objects: (source, object or None, compiler's output)"""
    os.makedirs(os.path.join(REF, "obj"), exist_ok=True)
    if not os.path.isdir(TREE):
        tar = subprocess.run(["git", "-C", ROOT, "archive", IMPORT, "src", "include"], capture_output=True, check=True)
        tarfile.open(fileobj=io.BytesIO(tar.stdout)).extractall(TREE, filter="data")
    sources = [os.path.join(r, f) for r, _, fs in os.walk(os.path.join(TREE, "src")) for f in fs
               if f.lower().endswith((".c", ".cpp"))]
    with cf.ThreadPoolExecutor(6) as ex:
        return list(ex.map(compile_, sorted(sources)))


def main():
    done = objects()
    bad = [(rel, log) for rel, obj, log in done if not obj]
    print("%d files, %d do not compile" % (len(done), len(bad)))
    for rel, log in bad:
        print("  %s: %s" % (rel, next((x for x in log.splitlines() if "error" in x), log[-200:])))
    rsp = os.path.join(REF, "objs.txt")
    open(rsp, "w").write("\n".join('"%s"' % obj for _, obj, _ in done if obj))
    p = subprocess.run([os.path.join(BIN, "LINK.EXE"), "/nologo", "/out:probe.exe", "/map:probe.map", "/subsystem:windows",
                        "/base:0x400000", "/machine:ix86", "/incremental:no", "/opt:noref", "/force", "@" + rsp]
                       + [n + ".lib" for n in SYSLIBS], env=ENV, capture_output=True, text=True, errors="replace", cwd=REF)
    log = p.stdout + p.stderr
    open(os.path.join(REF, "link.txt"), "w").write(log)
    users = collections.defaultdict(set)
    for obj, sym in re.findall(r"(?m)^(\S+)\s*: error LNK2001: unresolved external symbol (.+)$", log):
        users[sym.strip()].add(os.path.basename(obj))
    double = sorted(set(re.findall(r"(?m)LNK2005: (.+?) already defined in", log)))
    with open(os.path.join(REF, "undefined.txt"), "w") as f:
        for sym in sorted(users):
            f.write("%s\t%s\n" % (sym, " ".join(sorted(users[sym]))))
    open(os.path.join(REF, "double.txt"), "w").write("\n".join(double))
    print("link exit %d: %d symbols undefined, %d defined twice" % (p.returncode, len(users), len(double)))


if __name__ == "__main__":
    main()
