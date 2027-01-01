"""sanitize.py [LEVEL ...] : a new game in each level (default: all) with the build of build/NAME (R3_PORT: `asan`, or `rtc`)

Keys and length as levels.py. One line a level; every error once, by its place in the source, with the first level it came up in:
build/ref/NAME.txt, the full reports in build/ref/NAME/LEVEL.txt."""
import os
import re
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import levels as v  # noqa: E402
import run  # noqa: E402


def places(text):
    """{(kind, the innermost three places of ours): how often}"""
    out = {}
    for x in text.split("ERROR: RuntimeCheck: ")[1:]:
        what, stack = x.split("\nstack", 1)
        what, _, line = what.partition("\nat ")
        key = (" ".join(what.split()), line.strip() or " < ".join(re.findall(r"_?([\w?@$]+)\+[0-9a-f]+", stack.split("\n")[0])[:3]))
        out[key] = out.get(key, 0) + 1
    for x in text.split("ERROR: AddressSanitizer: ")[1:]:
        at = re.findall(r"in \S+ [A-Z]:\\\S*?\\((?:src|include)\\\S+?:\d+)", x.split("\n\n")[0])
        key = (x.split()[0], " < ".join(at[:3]))
        out[key] = out.get(key, 0) + 1
    return out


def main():
    name = os.environ.get("R3_PORT", "asan")
    keep, seen = os.path.join(run.r.REF, name), {}
    os.makedirs(keep, exist_ok=True)
    data = os.path.join(run.RUN, "Gamedatabin")
    levels = sys.argv[1:] or sorted(x for x in os.listdir(data) if os.path.exists(os.path.join(data, x, x + ".lvl")))
    keys = open(os.path.join(run.r.ROOT, "docs", "keys-intro.txt")).read().strip().split("=", 1)[1]
    env = dict(os.environ, R3_PORT=name, R3_KEYS=keys + "," + v.WALK)
    env.setdefault("R3_FRAMES", "1000")
    run.port(name)
    with open(os.path.join(run.r.REF, name + ".txt"), "w") as out:
        for level in levels:
            end, faults = v.play("msvc", level, env)
            report = os.path.join(run.RUN, "msvc.asan.txt")
            text = open(report, errors="replace").read() if os.path.exists(report) else ""
            if text:
                shutil.copy2(report, os.path.join(keep, level + ".txt"))
            found = places(text)
            pictures = sum(1 for _ in open(os.path.join(run.RUN, "msvc.frames")))
            lines = ["%-10s %4d pictures, %d places %s%s" % (level, pictures, len(found), end, " ".join(faults))]
            lines += ["    %s %s" % k for k in found if k not in seen]
            seen.update(found)
            for f in (out, sys.stdout):
                print("\n".join(lines), file=f, flush=True)


if __name__ == "__main__":
    main()
