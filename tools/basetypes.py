"""basetypes.py [--write] [MODULE ...] : CPA's basic types in place of the decompiler's, by the prefix of the name

struct X_ *h... -> the handle of X_ (typedefs in include/HDL.h); float x..., and x, y, z, w -> MTH_tdxReal, unsigned char b... -> ACP_tdxBool, short x...Index, xNb... -> ACP_tdxIndex; functions the same way (..._fn_x...).
Only where the C type is the same already, so the code does not change (tools/ref/same.py proves it); an `int b...` is only counted. The sound
library, the effects (ago), videos and pictures have types of their own. A file that does not see the type gets the include. Without --write it lists."""
import collections
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NOT = {"snd", "ago", "vid", "pic", "folded"}
HOME = {"MTH_tdxReal": "MTH/MTH_Real.h", "ACP_tdxBool": "acp_base.h", "ACP_tdxIndex": "acp_base.h", "handle": "HDL.h"}
BEFORE = r"(?:\w+_)?(?:[a-z]+\d*_)*_?a?"        # g_, p_, d_, a3_, _, a, MTH_g_, MOR_fn_
# one star is the handle's own; behind the name no second one of the same declaration (`*hA, *hB`), it would lose its star
HANDLE = re.compile(r"(?<!const )(?<!typedef )\bstruct (\w+)\s*\*((?:\s*\*)*)\s*(?=((?:__cdecl |__stdcall |\w+\s*::\s*)?%sh_?[A-Z]\w*)\b(?!\s*(?:\[[^]]*\]\s*)?(?:=[^,;()]*)?,\s*(?:\*|\w+\s*[,;=\[])))" % BEFORE)
ONE = r"\*\s*_?h_?[A-Z]\w*\s*(?:=[^,;()*]*)?"
LIST = re.compile(r"(?<!const )(?<!typedef )\bstruct (\w+)\s*(%s(?:,\s*%s)+);" % (ONE, ONE))      # struct X_ *hA, *hB;
NUMBER = r"x(?:[A-Z]\w*)?(?:Index|Nb|Number)\w*"
RULES = [(re.compile(r"\bfloat(\s+\**\s*|\s*\*+\s*)(?=(?:\w+\s*::\s*)?(?:%s[xyz][A-Z]\w*|_?[xyzw]\d?\b))" % BEFORE), "MTH_tdxReal"),
         (re.compile(r"\bunsigned char(\s+\**\s*|\s*\*+\s*)(?=(?:\w+\s*::\s*)?%sb[A-Z]\w*)" % BEFORE), "ACP_tdxBool"),
         (re.compile(r"(?<!unsigned )(?:\bsigned )?\bshort(\s+\**\s*|\s*\*+\s*)(?=%s%s)" % (BEFORE, NUMBER)), "ACP_tdxIndex")]
OTHER = re.compile(r"\b(?:int|long)\s+%sb[A-Z]\w*" % BEFORE)
SKIP = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"", re.S)
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', re.M)


def main():
    write = "--write" in sys.argv
    only = {a.lower() for a in sys.argv[1:] if a != "--write"}
    text = {}
    for base in ("include", "src"):
        for r, _, fs in os.walk(os.path.join(ROOT, base)):
            for f in fs:
                p = os.path.relpath(os.path.join(r, f), ROOT).replace("\\", "/")
                text[p] = open(os.path.join(ROOT, p), encoding="latin1", newline="").read()
    handles = dict(re.findall(r"typedef struct (\w+)\* (\w+);", text["include/HDL.h"]))
    lower = {p.lower(): p for p in text}

    def includes(p):
        for i in INCLUDE.findall(text[p]):
            i = i.replace("\\", "/")
            for at in ("include/" + i, os.path.normpath(os.path.join(os.path.dirname(p), i)).replace("\\", "/"), "src/" + i):
                if at.lower() in lower:
                    yield lower[at.lower()]
                    break
    direct = {p: list(includes(p)) for p in text}
    sees = {}
    for p in text:
        seen, todo = set(), [p]
        while todo:
            q = todo.pop()
            if q not in seen:
                seen.add(q)
                todo += direct[q]
        sees[p] = seen
    count, left = collections.defaultdict(collections.Counter), collections.Counter()
    for p, t in sorted(text.items()):
        module = re.sub(r"\.h$", "", p.split("/")[1], flags=re.I).lower()
        if module in NOT or only and module not in only or p in ("include/HDL.h", "include/MTH/MTH_Real.h", "include/acp_base.h"):
            continue
        used, out, at = collections.Counter(), [], 0

        def change(code):
            for rule, new in RULES:
                code, n = rule.subn(lambda m: new + (m[1] if m[1][0].isspace() else " " + m[1].lstrip()), code)
                used[new] += n

            def handle(m):
                if m[1] not in handles or not m[2] and re.search(r"(^|_)(p|d|pp|gd|pd)_", re.sub(r"^\w+_fn_", "", m[3])):
                    return m[0]
                used["handle"] += 1
                return handles[m[1]] + " " + re.sub(r"\s", "", m[2])

            def several(m):
                if m[1] not in handles:
                    return m[0]
                used["handle"] += 1
                return handles[m[1]] + " " + re.sub(r"\*\s*", "", m[2]) + ";"
            code = HANDLE.sub(handle, LIST.sub(several, code))
            left[module] += len(OTHER.findall(code))
            return code
        for m in SKIP.finditer(t):
            out += [change(t[at:m.start()]), m[0]]
            at = m.end()
        t = "".join(out + [change(t[at:])])
        count[module] += used
        nl = "\r\n" if "\r\n" in t else "\n"
        for home in sorted({HOME[n] for n in used if used[n]}):
            if "include/" + home not in sees[p]:
                count[module]["include"] += 1
                line = '#include "%s"%s' % (home, nl)
                first = re.search(r"^[ \t]*#[ \t]*include\b", t, re.M)
                guard = re.search(r"^#define \w+[ \t]*\r?\n|^#pragma once[ \t]*\r?\n", t, re.M)
                i = first.start() if first else guard.end() if guard and p.lower().endswith((".h", ".hpp")) else 0
                t = t[:i] + line + t[i:]
        if write and used.total():
            open(os.path.join(ROOT, p), "w", encoding="latin1", newline="").write(t)
    kinds = ["MTH_tdxReal", "ACP_tdxBool", "ACP_tdxIndex", "handle", "include"]
    print("%-8s" % "module", *kinds, "int b...")
    for m, c in sorted(count.items()):
        if c.total() or left[m]:
            print("%-8s" % m, *("%*d" % (len(k), c[k]) for k in kinds), "%8d" % left[m])
    print("%-8s" % "all", *("%*d" % (len(k), sum(c[k] for c in count.values())) for k in kinds), "%8d" % left.total())


if __name__ == "__main__":
    main()
