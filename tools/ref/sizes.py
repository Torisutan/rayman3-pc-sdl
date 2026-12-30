"""sizes.py : variables that have less room in our build than in the retail program -> build/ref/sizes.txt

Room is the distance to the next variable. An array the decompilation declares too short overwrites its neighbours, which nothing
but a run shows. A line is a suspicion: in retail an unknown variable may follow. Columns: room here, room in retail, name, file."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link as r  # noqa: E402
import names  # noqa: E402

RUN = os.path.join(r.REF, "run")


def rooms(rows):
    rows = sorted(rows)
    return {n: b - a for (a, n), (b, _) in zip(rows, rows[1:] + [(rows[-1][0], "")])}


def main():
    new = names.table()

    def current(s):
        return re.sub(r"\w+", lambda m: "_" + new[m[0][1:]] if m[0][:1] == "_" and m[0][1:] in new else new.get(m[0], m[0]), s)
    rows = [x.rstrip("\n").split("\t") for x in open(os.path.join(r.REF, "symbols.tsv"), encoding="utf-8")]
    retail = {}
    for x in rows:
        if x[1] != ".text":
            retail.setdefault(int(x[0], 16), current(x[2]))
    text = open(os.path.join(RUN, "ours.map"), errors="replace").read()
    ours = [(int(a, 16), s) for s, a in re.findall(r"(?m)^ 000[2-5]:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) ", text)]
    here, there = rooms(ours), rooms(retail.items())
    out = [(there[n], here[n], n) for n in there if n in here and not re.match(r"\?\?_|__real@|__imp__|_(GUID|IID)_|_DS3DALG", n) and here[n] < there[n] - 15 and here[n] < there[n] * 0.75]
    out.sort(reverse=True)
    with open(os.path.join(r.REF, "sizes.txt"), "w") as f:
        for b, a, n in out:
            f.write("%d\t%d\t%s\n" % (a, b, n))
    print("%d variables compared, %d have less room than in retail" % (len(set(here) & set(there)), len(out)))


if __name__ == "__main__":
    main()
