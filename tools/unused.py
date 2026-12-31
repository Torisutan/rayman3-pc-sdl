"""unused.py [--write] : prototypes and extern variables in headers that no source file defines or uses

A name counts as unused if it stands nowhere in src, include and tests but in declarations of headers. What the library of a
platform declares (Direct3D, DirectInput, Bink) is left alone. --write deletes them; a macro that names one keeps it."""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import names  # noqa: E402

LIBRARY = re.compile(r"/(d3d8|d3dx\w*|dinput|bink|zlib|png\w*|jpeglib|jconfig|zconf)\.h$", re.I)
SKIP = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"", re.S)
# at the start of a line, so nothing inside a class or a struct
DECLARED = re.compile(r"(?m)^(?!typedef|return|else|struct \w+;|class|enum|union|using|template|#)(?:extern[ \t]+)?[A-Za-z_][^;{}=#()\n]*?\b([A-Za-z_]\w*)[ \t]*"
                      r"(?:\([^;{}#]*\)|(?:\[[^\]\n]*\])+|(?=;))[ \t]*;[ \t]*(?:\r?\n)?")
WORD = re.compile(r"[A-Za-z_]\w*")


def main():
    text = {p: open(p, encoding="latin1", newline="").read() for p in names.files(names.ROOT)}
    for r, _, fs in os.walk(os.path.join(names.ROOT, "tests")):
        text.update({os.path.join(r, f): open(os.path.join(r, f), encoding="latin1", newline="").read() for f in fs})
    count = collections.Counter(w for t in text.values() for w in WORD.findall(SKIP.sub(" ", t)))
    found = collections.defaultdict(list)
    for p, t in text.items():
        if p.lower().endswith((".h", ".hpp")) and not LIBRARY.search(p.replace("\\", "/")):
            bare = SKIP.sub(lambda m: re.sub(r"[^\n\r]", " ", m[0]), t)
            for m in DECLARED.finditer(bare):
                if "(" in m[0] or m[0].startswith("extern"):
                    found[m[1]].append((p, m.start(), m.end()))
    unused = {n: x for n, x in found.items() if count[n] == len(x)}
    per = collections.Counter(os.path.relpath(p, names.ROOT).replace("\\", "/") for x in unused.values() for p, _, _ in x)
    for p, k in per.most_common():
        print("%4d %s: %s" % (k, p, " ".join(sorted(n for n, x in unused.items() if any(os.path.relpath(q, names.ROOT).replace("\\", "/") == p for q, _, _ in x))[:4])))
    print("%d names nobody defines or uses, in %d headers" % (len(unused), len(per)))
    if "--write" in sys.argv:
        for p in {p for x in unused.values() for p, _, _ in x}:
            t = text[p]
            for a, b in sorted(((a, b) for x in unused.values() for q, a, b in x if q == p), reverse=True):
                t = t[:a] + t[b:]
            t = re.sub(r"(\r?\n)(?:[ \t]*\r?\n){2,}", r"\1\1", t)
            open(p, "w", encoding="latin1", newline="").write(t)


if __name__ == "__main__":
    main()
