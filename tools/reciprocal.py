"""reciprocal.py [--write] : divisions by a constant -> a product with its reciprocal

The original compiler (VC6) multiplies by the reciprocal wherever a source divides by a constant, retail has no such division left; the
last bit differs (docs/PLAN.md, "Arithmetic"). A modern compiler divides. x / 1000.0f becomes x * (1.0f / 1000.0f); powers of two
are exact either way and stay, as do quotients of two constants. Without --write: only lists them."""
import math
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SKIP = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*', re.S)
NUMBER = r"(?:\d+\.\d*|\.\d+)(?:[eE][-+]?\d+)?[fF]?"
DIVISION = re.compile(r"(\S)([ \t]*)/([ \t]*)(%s|(?<=[ (])RAND_MAX\b)(?![\w.])" % NUMBER)


def constant(before):
    """is the numerator a constant: 1.0f / 3.0f, 180.0f / 3.14f"""
    m = re.search(r"(?:^|[^\w.])(%s|\d+)\s*$" % NUMBER, before)
    if not m:
        return False
    left = before[:m.start(1)].rstrip()
    return not left.endswith(("*", "/")) or left.endswith(")") or left == ""


def change(text):
    """(new text, [(line, old, new)])"""
    blank = SKIP.sub(lambda m: re.sub(r"[^\n]", " ", m[0]) if m[0][0] == "/" else '"' + "_" * (len(m[0]) - 2) + '"', text)
    out, last, found = [], 0, []
    for m in DIVISION.finditer(blank):
        lit, start = m[4], m.start(2)
        line = blank.rfind("\n", 0, start) + 1
        if lit != "RAND_MAX":
            v = float(lit.rstrip("fF"))
            if v == 0 or abs(math.frexp(v)[0]) == 0.5:
                continue
        elif not re.search(r"\(float\)\s*rand\(\)\s*$|\d\.\d*f?\)?\s*$|\)\s*$", blank[line:start]) or re.search(r"rand\(\) \* \d+\s*$", blank[line:start]):
            continue
        if constant(blank[line:start]) or re.search(r"\bMTH_C_\w+\s*$|^static const ", blank[line:start]):
            continue
        one = "1.0f" if lit == "RAND_MAX" or lit[-1] in "fF" else "1.0"
        new = "%s*%s(%s / %s)" % (m[2], m[3] or " ", one, lit)
        out += [text[last:start], new]
        last = m.end(4)
        found.append((text.count("\n", 0, start) + 1, text[line:text.find("\n", start)].strip()))
    return "".join(out) + text[last:], found


def main():
    total = 0
    for top in ("src", "include"):
        for folder, _, names in os.walk(os.path.join(ROOT, top)):
            for name in names:
                if not name.endswith((".c", ".cpp", ".h", ".hpp")):
                    continue
                path = os.path.join(folder, name)
                text = open(path, encoding="latin1", newline="").read()
                new, found = change(text)
                total += len(found)
                if "--write" in sys.argv and found:
                    open(path, "w", encoding="latin1", newline="").write(new)
                elif found:
                    print("\n".join("%s:%d: %s" % (os.path.relpath(path, ROOT), n, x[:170]) for n, x in found))
    print("%d divisions by a constant" % total)


if __name__ == "__main__":
    main()
