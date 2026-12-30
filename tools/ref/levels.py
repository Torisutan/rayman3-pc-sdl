"""levels.py [LEVEL ...] [noise] : a new game in each level (default: all folders of the game's data), ours beside retail

One line a level: how both ended, the first picture that differs and how many do, the same for the number of Direct3D calls, how far the cameras
are apart in between, faults. Keys: docs/keys-intro.txt, then a walk. R3_FRAMES pictures (1000; the level starts at about 670).
`noise`: a second line, ours beside itself rounded otherwise (both.py); what that differs in as well is rounding, not an error."""
import concurrent.futures as cf
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import both  # noqa: E402
import run  # noqa: E402

WALK = "800:200:40,850:203:30,890:46:10,910:200:60"


def play(name, level, env):
    me = os.path.join(os.path.dirname(os.path.abspath(__file__)), "run.py")
    p = subprocess.run([sys.executable, me, name, env.get("R3_SECONDS", "60"), "0"], env=dict(env, R3_LEVEL=level), capture_output=True, text=True)
    log = open(os.path.join(run.RUN, name + ".log"), errors="replace").read()
    end = p.stdout.strip().splitlines()[-1:] or [p.stderr[-80:]]
    return ("" if end[0].endswith("code 00000000") else end[0] + " "), re.findall(r"FAULT.*", log)[:1]


def line(level, names, ends):
    x, y = (both.frames(n) for n in names)
    off = [i for i in x if i in y and x[i].split(" hash ")[0] != y[i].split(" hash ")[0]]
    other = [i for i in x if i in y and x[i] != y[i]]
    far = both.far(names)
    trouble = " ".join("%s: %s%s" % (n, a, " ".join(b)) for n, (a, b) in zip(names, ends) if a or b)
    print("%-10s %-7s %4d %4d pictures, %d differ%s, other number of calls %d%s, camera %.2g to %.2g  %s" % (
        level, names[1], len(x), len(y), len(other), " from %d" % other[0] if other else "", len(off), " from %d" % off[0] if off else "", far[0][1] if far else -1,
        max((d for _, d in far), default=-1), trouble), flush=True)


def main():
    keys = open(os.path.join(run.r.ROOT, "docs", "keys-intro.txt")).read().strip().split("=", 1)[1]
    env = dict(os.environ, R3_KEYS=keys + "," + WALK)
    env.setdefault("R3_FRAMES", "1000")
    if "msvc" not in sys.argv:      # the port draws the same pictures: no need to know how far the cameras are apart
        env["R3_TRACE"] = "700-" + env["R3_FRAMES"]
    run.folder()
    run.tools()
    if "msvc" not in sys.argv:
        run.build()
    data = os.path.join(os.path.dirname(run.r.LOCAL["retail"]), "GAMEDATABIN")
    levels = [x for x in sys.argv[1:] if x not in ("noise", "msvc")] or sorted(x for x in os.listdir(data) if os.path.exists(os.path.join(data, x, x + ".lvl")))
    names = ["ours", "Rayman3"]
    if "noise" in sys.argv:
        both.other_rounding()
        names.append("again")
    if "msvc" in sys.argv:
        run.port()
        names[0] = "msvc"
    for level in levels:
        with cf.ThreadPoolExecutor(3) as ex:
            ends = dict(zip(names, ex.map(lambda n: play(n, level, env), names)))
        for n in names[1:]:
            line(level, (names[0], n), (ends[names[0]], ends[n]))


if __name__ == "__main__":
    main()
