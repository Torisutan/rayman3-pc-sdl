"""inside.py : variables whose retail address lies inside another variable -> build/ref/inside.txt

The decompilation then has the same memory twice: what is written through one name is not seen through the other. Sizes come from our
own build (build/ref/run/ours.map, the room of a variable) and from the objects of the last build for shared ones."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link as r  # noqa: E402
import names  # noqa: E402
import run  # noqa: E402
import symbols as y  # noqa: E402


def sizes():
    """{symbol: bytes}: shared variables from their objects, the others by their neighbour in the same section of the object"""
    out = {}
    for line in open(os.path.join(run.RUN, "ours.rsp")):
        path = line.strip().strip('"')
        if "lib" in os.path.basename(path)[-4:]:
            continue
        sections, symbols = y.coff(path)
        by = {}
        for name, value, sec, typ, *_ in symbols.values():
            if sec == 0 and value:
                out[name] = max(out.get(name, 0), value)
            elif sec > 0 and typ != 0x20 and not name.startswith("."):
                by.setdefault(sec, []).append((value, name))
        for sec, rows in by.items():
            rows.sort()
            end = len(sections[sec - 1][1]) or 0
            for (a, n), b in zip(rows, [x[0] for x in rows[1:]] + [end]):
                if b > a:
                    out[n] = b - a
    return out


def main():
    new = names.table()
    size = sizes()
    where = {}
    for x in open(os.path.join(r.REF, "symbols.tsv"), encoding="utf-8"):
        x = x.rstrip("\n").split("\t")
        if x[1] != ".text":
            n = x[2]
            where["_" + new.get(n[1:], n[1:]) if n[:1] == "_" else n] = int(x[0], 16)
    for n in size:        # DAT_ names carry their address
        m = re.fullmatch(r"_DAT_([0-9a-f]{8})", n)
        if m:
            where.setdefault(n, int(m[1], 16))
    rows = sorted((a, n) for n, a in where.items() if n in size and not re.match(r"\?\?_|__real@", n))
    found = []
    rows = [x for x in rows if x[1] != "_gs_a1024_cName"]      # two variables of that name, of different length
    for i, (a, n) in enumerate(rows):
        for b, m in rows[i + 1:i + 400]:
            if b >= a + size[n]:
                break
            found.append("%s+%x\t%s\t%08x\t%d" % (n, b - a, m, b, size[m]))
    open(os.path.join(r.REF, "inside.txt"), "w").write("\n".join(found))
    print("%d variables, %d lie inside another" % (len(rows), len(found)))


if __name__ == "__main__":
    main()
