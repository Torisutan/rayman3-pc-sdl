"""types.py [TYPE] : struct, union and enum tags that are defined in more than one file, or in a .c file and named in a header

For each definition its file, line and members with the comments and spaces taken out: `=` the same as the first one, `!` another.
With a TYPE its definitions in full. Read docs/LOOP.md first: one definition in the module's header is the aim."""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TAG = re.compile(r"\b(struct|union|enum|class)\s+(\w+)\s*(?:\n\s*)?\{")


def files():
    for top in ("include", "src"):
        for r, _, fs in os.walk(os.path.join(ROOT, top)):
            for f in fs:
                if f.lower().endswith((".c", ".cpp", ".h", ".hpp")):
                    p = os.path.join(r, f)
                    yield os.path.relpath(p, ROOT).replace(os.sep, "/"), open(p, encoding="latin-1", newline="").read().replace("\r\n", "\n")


def bare(text):
    """without comments, every character still at its place"""
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S)


def definitions():
    """{tag: [(file, line, start, end, members)]}; start at `struct`, end behind `}`"""
    out = {}
    for p, t in files():
        b = bare(t)
        for m in TAG.finditer(b):
            n, i = 1, m.end()
            while n and i < len(b):
                n += {"{": 1, "}": -1}.get(b[i], 0)
                i += 1
            out.setdefault(m[2], []).append((p, b.count("\n", 0, m.start()) + 1, m.start(), i, re.sub(r"\s+", " ", b[m.end():i - 1]).strip(), b[:m.start()].count("{") > b[:m.start()].count("}") + b[:m.start()].count('extern "C" {')))
    return out


def main():
    d = definitions()
    if sys.argv[1:]:
        texts = dict(files())
        for p, line, a, e, *_ in d.get(sys.argv[1], ()):
            print("%s:%d\n%s\n" % (p, line, texts[p][a:e]))
        return
    headers = "\n".join(bare(t) for p, t in files() if p.endswith((".h", ".hpp")))
    n = 0
    for tag, where in sorted(d.items()):
        where = [w for w in where if not w[5]]       # inside a class every class has its own
        if not where:
            continue
        # a header may announce a type that stays private: `struct X;`
        named = where[0][0].endswith((".c", ".cpp")) and re.search(r"\b%s\b" % tag, headers) and not re.search(r"(?m)^(?:struct|union) %s;" % tag, headers)
        if len(where) > 1 or named:
            n += 1
            print("%-40s %s" % (tag, "  ".join("%s%s:%d" % ("" if i == 0 else "= " if w[4] == where[0][4] else "! ", w[0], w[1]) for i, w in enumerate(where))))
    print("%d types" % n)


if __name__ == "__main__":
    main()
