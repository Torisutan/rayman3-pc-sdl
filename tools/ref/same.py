"""same.py [COMMIT] [OLD=NEW ...] : functions whose machine code differs between COMMIT (default HEAD) and the working tree

Both are compiled with the original's compiler. For changes that must not change the program: names, headers, order of
declarations. Names go through docs/NAMES.tsv; OLD=NEW is for one that is no name of its own (`i` elsewhere) and cannot stand there. Also lists files that stop compiling and functions that come or go."""
import collections
import concurrent.futures as cf
import hashlib
import io
import os
import pickle
import re
import subprocess
import sys
import tarfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link as r  # noqa: E402
import symbols as y  # noqa: E402
import names as n  # noqa: E402  (link.py puts tools/ on the path)

CACHE = os.path.join(r.REF, "same")


def object_(tree, src):
    """(object of a source file, None) or (None, the compiler's error); kept under the hash of its preprocessed text"""
    env = dict(r.ENV, INCLUDE=os.pathsep.join([os.path.join(tree, "include"), os.path.join(tree, "src"), r.SHIM, os.path.join(r.VC6, "VC98", "Include")]))
    cl = os.path.join(r.BIN, "CL.EXE")
    more = os.environ.get("R3_FLAGS", "").split()
    flags = [x for x in r.FLAGS if x != "/c"] + more
    pre = subprocess.run([cl, *flags, "/EP", src], env=env, capture_output=True).stdout
    changed = re.sub(rb"\blong long\b", b"__int64", pre)          # VC6 knows the type by this name only
    obj = os.path.join(CACHE, hashlib.sha1((src.rsplit("\\src\\", 1)[-1] + "".join(more)).encode() + re.sub(rb"\s*\n\s*", b"\n", changed)).hexdigest() + ".obj")
    if not os.path.exists(obj):
        if changed != pre:
            src = obj[:-4] + os.path.splitext(src)[1]
            with open(src, "wb") as f:
                f.write(changed)
            flags = [x for x in flags if not x.startswith("/FI")]        # already in the text
        p = subprocess.run([cl, *flags, "/c", "/Fo" + obj, src], env=env, capture_output=True, text=True, errors="replace")
        if p.returncode:
            return None, next((x for x in p.stdout.splitlines() if "error" in x), p.stdout[-200:])
    return obj, None


def compile_(tree, src):
    obj, error = object_(tree, src)
    return functions(obj) if obj else error


def same_type(name):
    """a C++ name with `int` for `long`, one and the same on 32 bits (tools/nolong.py); what comes before @@ is the name itself"""
    if not name.startswith("?") or "@@" not in name:
        return name
    own, types = name.split("@@", 1)
    return own + "@@" + types.replace("J", "H").replace("K", "I")


def functions(obj):
    sections, symbols = y.coff(obj)
    out, starts = {}, collections.defaultdict(list)
    for s in symbols.values():
        if 0 < s[2] <= len(sections) and s[3] == 0x20:
            starts[s[2]].append((s[1], s[0]))
    for sec, fs in starts.items():
        fs.sort()
        _, body, rels = sections[sec - 1]
        for (a, name), b in zip(fs, [x[0] for x in fs[1:]] + [len(body)]):
            own = []
            for o, i, t in rels:
                if a <= o < b:
                    to = re.sub(r"\$[A-Z]*\d+", "$", same_type(symbols[i][0]))
                    own.append((o - a, t, to))
            out[same_type(name)] = (body[a:b].rstrip(b"\x90"), own)
    return out


def tree(root):
    """{file: functions or the compiler's error}, kept under the hash of all sources and of this program"""
    h = hashlib.sha1(open(__file__, "rb").read())
    for p in sorted(n.files(root)):
        h.update(os.path.relpath(p, root).encode() + open(p, "rb").read().replace(b"\r\n", b"\n"))
    kept = os.path.join(CACHE, h.hexdigest() + ".pickle")
    if not os.path.exists(kept):
        result = compile_tree(root)
        pickle.dump(result, open(kept, "wb"))
    return pickle.load(open(kept, "rb"))


def compile_tree(root):
    src = sorted(p for p in n.files(root) if "\\src\\" in p and p.lower().endswith((".c", ".cpp")) and not os.path.basename(p).startswith(("sdl_", "LNX_")))     # VC6 cannot read SDL's headers
    with cf.ThreadPoolExecutor(int(os.environ.get("R3_JOBS") or max(4, os.cpu_count() - 2))) as ex:
        return {os.path.relpath(p, root): f for p, f in zip(src, ex.map(lambda p: compile_(root, p), src))}


def main():
    os.makedirs(CACHE, exist_ok=True)
    commit = subprocess.run(["git", "-C", r.ROOT, "rev-parse", "--short", next((a for a in sys.argv[1:] if "=" not in a), "HEAD")],
                            capture_output=True, text=True, check=True).stdout.strip()
    old_root = os.path.join(r.REF, "tree-" + commit)
    if not os.path.isdir(old_root):
        tar = subprocess.run(["git", "-C", r.ROOT, "archive", commit, "src", "include"], capture_output=True, check=True)
        tarfile.open(fileobj=io.BytesIO(tar.stdout)).extractall(old_root, filter="data")
    names = dict(n.table(), **dict(a.split("=") for a in sys.argv[1:] if "=" in a))

    def new_name(s):
        for w in re.findall(r"(?:FUN|DAT)_[0-9a-f]{8}|\w+", s):
            # a class in a C++ name follows the letter of its kind: PAVCUnknownWater
            at = next((i for i in range(len(w)) if w[i:] in names and (i < 2 or i == 2 and w[0] == "_" or w[i - 1] in "TUV")), None)
            s = s if at is None else s.replace(w[at:], names[w[at:]])
        return s
    old, new = tree(old_root), tree(r.ROOT)
    total = bad = 0
    broken = collections.defaultdict(list)
    gone, come = collections.defaultdict(list), collections.defaultdict(list)
    for path in sorted(set(old) | set(new)):
        a, b = old.get(path, {}), new.get(path, {})
        if isinstance(a, str) or isinstance(b, str):
            broken["before: %s; now: %s" % tuple(x if isinstance(x, str) else "compiles" for x in (a, b))].append(path)
            bad += 1
            continue
        a = {new_name(k): (c, [(o, t, new_name(s)) for o, t, s in rel]) for k, (c, rel) in a.items()}
        total += len(b)
        for k in set(a) - set(b):
            gone[k].append((path, a[k]))
        for k in set(b) - set(a):
            come[k].append((path, b[k]))
        lines = ["%s differs" % k for k in sorted(set(a) & set(b)) if a[k] != b[k]]
        bad += len(lines)
        for x in lines:
            print("%s: %s" % (path, x))
    moved = 0
    for k in sorted(set(gone) | set(come)):
        if len(gone[k]) == len(come[k]) == 1:     # in another file now
            moved += 1
            lines = [] if gone[k][0][1] == come[k][0][1] else ["%s: %s differs, was in %s" % (come[k][0][0], k, gone[k][0][0])]
        else:
            lines = ["%s: %s only %s" % (x[0], k, w) for w, xs in (("before", gone[k]), ("now", come[k])) for x in xs]
        bad += len(lines)
        for x in lines:
            print(x)
    if moved:
        print("%d functions in another file now" % moved)
    for cause, paths in broken.items():
        print("%d files, %s ...: %s" % (len(paths), ", ".join(paths[:3]), cause))
    print("%d functions, %d differences to %s" % (total, bad, commit))
    sys.exit(bool(bad))


if __name__ == "__main__":
    main()
