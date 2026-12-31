"""names.py [DIR] : gives the generic names of the decompilation (FUN_, DAT_, ...) the names of docs/NAMES.tsv

Whole words in src, include and tests (of DIR, by default this tree). Refuses a new name the tree already uses, two old names for one
new one and names that break the engine's form. Prints what is still generic. take_over.py applies the same table to
every import, so that a merge sees the port's names. Check a run with tools/ref/same.py: no function's code may change."""
import collections
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GENERIC = re.compile(r"\b(?:FUN|DAT|PTR|LAB)_[0-9a-fA-F]{8}\b|\b(?!(?:C_ucUnknownChannel|IUnknown|Unknown|E_ti_Unknown|eSOL_UnknownPersistence|E_uw(?:AIFatal|Game|IPT_)\w*Unknown[A-Z]\w*)\b)(?:\w*[Uu]nk(?:nown)?[0-9A-F]\w*|\w*Unknown\w*)\b")      # those in front are Ubisoft's own (they stand in Rayman 2 or M, too) and Microsoft's
WORD = re.compile(r"\b[A-Za-z_]\w*\b")


def table(root=ROOT):
    names = {}
    for n, x in enumerate(open(os.path.join(root, "docs", "NAMES.tsv"), encoding="utf-8"), 1):
        if x[:1] == "#" or not x.strip():
            continue
        old, new, source = x.rstrip("\n").split("\t")[:3]
        if old in names or new in names.values() or source not in ("cpa", "use") or not re.fullmatch(r"[A-Za-z_]\w*", new):
            sys.exit("NAMES.tsv line %d: %s" % (n, x))
        names[old] = new
    return names


def rename(text, names):
    return WORD.sub(lambda m: names.get(m[0], m[0]), text)


def files(root):
    for base in ("src", "include"):
        for r, _, fs in os.walk(os.path.join(root, base)):
            yield from (os.path.join(r, f) for f in fs)


def main():
    root = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else ROOT
    names = table()
    texts = {p: open(p, encoding="latin1", newline="").read() for p in files(root)}
    words = collections.Counter(w for t in texts.values() for w in WORD.findall(t))
    clash = [n for o, n in names.items() if o in words and n in words]
    if clash:
        sys.exit("already used in the tree: " + ", ".join(clash))
    changed = 0
    for p, t in texts.items():
        new = rename(t, names)
        if new != t:
            open(p, "w", encoding="latin1", newline="").write(new)
            changed += 1
        texts[p] = new
    tests = os.path.join(root, "tests")
    for f in os.listdir(tests) if os.path.isdir(tests) else ():
        p = os.path.join(tests, f)
        t = open(p, encoding="latin1", newline="").read()
        if f.endswith((".c", ".cpp", ".h")) and rename(t, names) != t:
            open(p, "w", encoding="latin1", newline="").write(rename(t, names))
    left = {w for t in texts.values() for w in GENERIC.findall(t)}
    print("%d names, %d files changed; %d generic names left" % (sum(o in words for o in names), changed, len(left)))


if __name__ == "__main__":
    main()
