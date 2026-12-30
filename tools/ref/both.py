"""both.py FRAMES [SHOTS] [NAME=VALUE ...] : our build and retail side by side for FRAMES pictures, and where they part

Both have the same virtual clock, chance and keys (run.c), so every call to Direct3D should be equal. Names go to the environment
of both: KEYS=FRAME:DIK:FRAMES,... TRACE=FIRST-LAST. `twice` instead of retail: our build against itself, for what is not settled by
the clock; CALLS=FUNCTION,FUNCTION,FUNCTION: who calls them with what (PORT=order plays the port of build/order, which inlines less), and the first picture with another number of calls; `noise`: against itself rounded otherwise (/Op), how far rounding alone carries. Prints the first picture that differs, and of traced pictures the first calls that differ.

VC6 orders the sums of our portable C in its own way, so the last bits of a matrix drift apart in this build; the SSE build has retail's
(tools/mathtest.py). In traced pictures numbers within 1/5000 of the largest of the call are therefore taken for equal, and counted."""
import concurrent.futures as cf
import difflib
import itertools
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import run  # noqa: E402


def frames(name):
    rows = {}
    for x in open(os.path.join(run.RUN, name + ".frames")):
        m = re.match(r"(\d+) (.* hash \w+)", x)
        if m:
            rows[int(m[1])] = m[2]
    return rows


def rounding(p, q):
    """two calls that differ in nothing but the last digits of their numbers"""
    p, q = p.split(), q.split()
    if len(p) != len(q):
        return False
    off = [(a, b) for a, b in zip(p, q) if a != b]
    try:
        most = max([abs(float(a)) for a in p[3:] if "." in a] + [1e-6])
        return all(("." in a or "." in b) and abs(float(a) - float(b)) <= most / 5000 for a, b in off)
    except ValueError:
        return False


def pictures(name):
    out = {}
    for line in open(os.path.join(run.RUN, name + ".trace"), errors="replace"):
        out.setdefault(int(line.split(" ", 1)[0]), []).append(line.rstrip("\n"))
    return out


def far(names):
    """how far the cameras of the traced pictures are apart, at ten places: whether two programs drift or jump"""
    cameras = [{}, {}]
    for c, name in zip(cameras, names):
        for line in open(os.path.join(run.RUN, name + ".trace"), errors="replace"):
            p = line.split()
            if len(p) == 19 and p[1:3] == ["SetTransform", "2"]:
                c.setdefault(int(p[0]), [float(x) for x in p[3:]])
    both = sorted(cameras[0].keys() & cameras[1].keys())
    return [(i, max(abs(x - y) for x, y in zip(cameras[0][i], cameras[1][i]))) for i in both]


def distance(names):
    rows = far(names)
    print("camera apart: " + "  ".join("%d %.2g" % x for x in rows[::max(1, len(rows) // 10)]))


def compare(names):
    """the traced pictures: which are equal but for rounding, and the calls of the first that is not"""
    a, b = (pictures(n) for n in names)
    near, real = 0, []
    for i in sorted(a.keys() & b.keys()):
        x, y = a[i], b[i]
        if len(x) == len(y):
            same = [p == q or rounding(p, q) for p, q in zip(x, y)]
            near += sum(p != q for p, q in zip(x, y)) if all(same) else 0
            if all(same):
                continue
            x = [q if s else p for p, q, s in zip(x, y, same)]
        if not real:
            diff = list(difflib.unified_diff(y, x, names[1], names[0], n=4, lineterm=""))
            open(os.path.join(run.RUN, "trace.diff"), "w").write("\n".join(diff))
        real.append(i)
    print("%d traced pictures, %d calls differ in rounding only, %d pictures differ: %s" % (len(a.keys() & b.keys()), near, len(real), " ".join(map(str, real[:12]))))
    if real:
        print("build/ref/run/trace.diff, picture %d:" % real[0])
        print("\n".join(z[:200] for z in diff[:60]))


def keep():
    """our build once more, as `again`"""
    for end in (".exe", ".map"):
        run.shutil.copy2(os.path.join(run.RUN, "ours" + end), os.path.join(run.RUN, "again" + end))


def other_rounding():
    """`again`: our source with /Op, which stores and rounds in other places"""
    os.environ["R3_FLAGS"] = "/Op"
    run.build()
    keep()
    del os.environ["R3_FLAGS"]
    run.build()


def callers(names):
    """R3_CALLS: the first picture in which the functions are called another number of times, and by whom"""
    rows = []
    for n in names:
        d = {}
        for x in open(os.path.join(run.RUN, n + ".calls")):
            picture, _, who = x.split()[:3]
            d.setdefault(int(picture), []).append(who.rsplit("+", 1)[0])
        rows.append(d)
    a, b = rows
    off = [i for i in sorted(set(a) | set(b)) if len(a.get(i, [])) != len(b.get(i, []))]
    print("calls: %d and %d, another number in %d pictures%s" % (*(sum(map(len, x.values())) for x in rows), len(off), ": " + " ".join(map(str, off[:12])) if off else ""))
    if off:
        for n, x in zip(names, rows):
            print("  %s, picture %d:" % (n, off[0]), " ".join("%s*%d" % (k, len(list(g))) for k, g in itertools.groupby(x.get(off[0], []))))


def main():
    args = [a for a in sys.argv[1:] if "=" not in a and a not in ("twice", "noise", "msvc")]
    env = dict(os.environ, R3_FRAMES=args[0], **{"R3_" + k: v for k, v in (a.split("=", 1) for a in sys.argv[1:] if "=" in a)})
    if args[0] == "0":      # the traces that are there
        return compare(("ours", "Rayman3"))
    run.folder()
    run.tools()
    if "msvc" not in sys.argv:
        run.build()
    if "noise" in sys.argv:
        other_rounding()
    if "twice" in sys.argv:
        keep()
    names = ("ours", "again" if "twice" in sys.argv or "noise" in sys.argv else "Rayman3")
    if "msvc" in sys.argv:      # the port in place of the build with the original's compiler
        run.port(env.get("R3_PORT", "msvc"))
        names = ("msvc", names[1])
    me = os.path.join(os.path.dirname(os.path.abspath(__file__)), "run.py")
    with cf.ThreadPoolExecutor(2) as ex:
        for n, p in zip(names, ex.map(lambda n: subprocess.run([sys.executable, me, n, "250", *args[1:2]], env=env, capture_output=True, text=True), names)):
            print(n + ":", (p.stdout + p.stderr[-600:]).strip())
    a, b = (frames(n) for n in names)
    common = sorted(set(a) & set(b))
    off = [i for i in common if a[i] != b[i]]
    print("%d and %d pictures, %d of %d differ%s" % (len(a), len(b), len(off), len(common), ", first %d: %s | %s" % (off[0], a[off[0]], b[off[0]]) if off else ""))
    calls = [i for i in off if a[i].split(" hash ")[0] != b[i].split(" hash ")[0]]
    if off:
        print("another number of calls in %d%s" % (len(calls), ", first %d: %s | %s" % (calls[0], a[calls[0]], b[calls[0]]) if calls else ""))
    if env.get("R3_CALLS"):
        callers(names)
    if env.get("R3_TRACE"):
        compare(names)
        distance(names)


if __name__ == "__main__":
    main()
