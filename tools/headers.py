"""headers.py [--write] : declarations of other files' functions and variables that stand in .c files

same      an included header says the same: the line goes
include   a header says the same but is not included: the line goes, the header is included
owner     no header has it, the file that defines it has a header: the declaration goes there
platform type   its declaration needs Windows or DirectX types: waits for the move to Specif
undeclared  called without any declaration (from build/syntax.txt, so tools/syntax.py first): declared and included the same way
homeless  no header has it and the defining file has none: one is made
contradiction   it differs from the header or the definition: to be read by hand
Without --write only the counts and build/headers.txt. --write [KIND ...] does the kinds named (default: same)."""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import names  # noqa: E402
import trim  # noqa: E402

BASE = r"(?m)^(?:extern )?((?!typedef|return|else)[A-Za-z_][^\n;{}=#()]*?)\b([A-Za-z_]\w*)[ \t]*\(([^;{}]*?)\)[ \t]*;"
DEFINITION = re.compile(r"(?m)^((?!typedef|return|else|static|extern)[A-Za-z_][^\n;{}=#()]*?)\b([A-Za-z_]\w*)[ \t]*\(([^;{}]*?)\)\s*\{")
VARIABLE = re.compile(r"(?m)^extern (?!\"C\")([^\n;(){}=]*?)\b([A-Za-z_]\w*)[ \t]*((?:\[[^\n;]*\])*)[ \t]*;")
BUILTIN = set("void char short int long float double unsigned signed const struct union enum volatile".split())


PLATFORM = r"\b(?:H[A-Z]{3,}|LP\w+|D3D\w+|IDirect3D\w+|RECT|DWORD|BOOL|HDC)\b"
ALIAS = {}


def resolve(words):
    """typedefs replaced by what they stand for"""
    for _ in range(6):
        new = [y for x in words for y in ALIAS.get(x, [x])]
        if new == words:
            break
        words = new
    return words


def parameter(p):
    """type of a parameter without its name"""
    p = re.sub(r"\s+", " ", p.replace("*", " * ")).strip()
    array = "[" in p
    p = re.sub(r"\[[^]]*\]", "", p).strip()
    w = p.split()
    if len(w) > 1 and re.fullmatch(r"\w+", w[-1]) and w[-1] not in BUILTIN and w[-2] not in ("struct", "union", "enum", "const"):
        w = w[:-1]
    return " ".join(resolve(w)) + (" *" if array else "")


def kind(result, parameters):
    result = " ".join(resolve([x for x in result.replace("*", " * ").split() if x not in ("extern", "__cdecl")]))
    if "(" in parameters:
        return result, re.sub(r"\s+", "", parameters)
    return result, tuple(x for x in map(parameter, parameters.split(",")) if x not in ("", "void"))


def line_of(text, match):
    """line of a match found in the text without comments"""
    return trim.bare(text)[:match.start()].count("\n") if match else text.count("\n") + 1


FOLDED = (("PCS_", "PCS/PCS_Prt.h"), ("PO_", "PO/POProto.h"), ("IPO_fn", "IPO/IPO_RLI.h"), ("fn_xMSSound", "GAM/Actions/MSSound.h"),
          ("fn_vMSSound", "GAM/Actions/MSSound.h"), ("fn_vDynam", "GAM/Actions/Dynam.h"), ("GLI_fn_xFog", "GLI/light.h"), ("fn_vLight", "GAM/Actions/MSlight.h"),
          ("GLI_xGetLight", "GLI/light.h"), ("GLI_xSetMaterial", "GLI/material.h"), ("COL_fn_pGetCenter", "COL/CollObj.h"),
          ("COL_fn_xGetRadius", "COL/CollObj.h"), ("ISI_", "ISI/ISI.h"), ("GEO_x", "GEO/GeoObj.h"), ("GEO_v", "GEO/Element.h"),
          ("HIE_fn_vCompute", "SPO/HieSpObj.h"), ("HIE_fn_vPop", "SPO/HieMtStk.h"), ("INT_", "COL/IntersGO.h"), ("POS_", "POS/PosProto.h"),
          ("fn_vFreeMorph", "GAM/ChanList.h"), ("fn_vInsertDsgvar", "AI/AIBase/DsgMem.h"), ("FUN_0055ac80", "DPT/DPT.h"),
          ("GLI_fn_", "GLI/Specif/DispMode.h"), ("GLI_lIsDisplay", "GLI/Specif/DispMode.h"))


OTHER_NAME = {"src/GLI/Tex.c": "GLI/texture.h", "src/GLI/VisuaSet.c": "GLI/VisuSet.h", "src/ISI/ISI_Func.c": "ISI/ISI.h"}


def home_of(path, name):
    """header a function's declaration belongs into; functions the linker folded into one go by their module"""
    if "/folded/" in path:
        return next(("include/" + h for start, h in FOLDED if name.startswith(start)), None)
    if path.endswith(".cpp"):
        return None
    return "include/" + (OTHER_NAME.get(path) or os.path.splitext(path[4:])[0] + ".h")


def undeclared(lower):
    """(file, function) of every call the current MSVC found no declaration for"""
    out = set()
    for x in open(os.path.join(names.ROOT, "build", "syntax.txt"), encoding="utf-8"):
        m = re.search(r"^(.*?)\(\d+\).*C4013: '(\w+)'", x)
        if m and m[1].replace("\\", "/").lower() in lower:
            out.add((lower[m[1].replace("\\", "/").lower()], m[2]))
    return sorted(out)


def main():
    root = names.ROOT
    texts = {os.path.relpath(p, root).replace("\\", "/"): open(p, encoding="latin1", newline="").read() for p in names.files(root)}
    plain = {p: trim.bare(t) for p, t in texts.items()}
    lower = {p.lower(): p for p in texts}
    for p, t in plain.items():
        if p.endswith((".h", ".hpp")):
            for m in re.finditer(r"(?m)^typedef ([\w \t*]+?)[ \t]*\b(\w+)[ \t]*;", t):
                ALIAS[m[2]] = m[1].replace("*", " * ").split()
            for m in re.finditer(r"(?m)^#define (\w+)[ \t]+(__stdcall)[ \t]*$", t):
                ALIAS[m[1]] = [m[2]]
    written = {}
    header, defined = collections.defaultdict(list), collections.defaultdict(list)
    for p, t in plain.items():
        if p.endswith((".h", ".hpp")):
            for m in re.finditer(BASE, t):
                header[m[2]].append((p, kind(m[1], m[3])))
            for m in VARIABLE.finditer(t):
                header[m[2]].append((p, (resolve(m[1].replace("*", " * ").split()), m[3].replace(" ", ""))))
        else:
            for m in DEFINITION.finditer(t):
                defined[m[2]].append((p, kind(m[1], m[3])))
                written[m[2]] = " ".join((m[1] + m[2] + "(" + m[3] + ");").split())

    def includes(p, seen):
        for x in re.findall(r'(?m)^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', texts[p]):
            for q in (os.path.normpath(os.path.join(os.path.dirname(p), x)).replace("\\", "/"), "include/" + x, "src/" + x):
                q = lower.get(q.lower())
                if q:
                    if q not in seen:
                        seen.add(q)
                        includes(q, seen)
                    break
        return seen

    def visible(home, line):
        """typedefs the header cannot see, replaced by what they stand for"""
        near = plain[home] + "".join(plain[q] for q in includes(home, set()))
        return re.sub(r"\w+", lambda m: " ".join(ALIAS[m[0]]) if m[0] in ALIAS and m[0][:4] not in ("ACP_", "MTH_")
                      and not re.search(r"\b%s\b" % m[0], near) else m[0], line)

    folders = {os.path.dirname(p).lower(): os.path.dirname(p) for p in texts}

    def place(home):
        """path of a header as it is written on disk; made when there is none"""
        if home.lower() not in lower:
            d, f = os.path.split(home)
            home = folders.get(d.lower(), d) + "/" + f
            guard = "__%s__" % re.sub(r"\W", "_", home[8:]).upper()
            lower[home.lower()] = home
            texts[home] = plain[home] = '#ifndef %s\n#define %s\n\n#include "acp_base.h"\n#endif\n' % (guard, guard)
        return lower[home.lower()]
    write = "--write" in sys.argv
    wanted = [a for a in sys.argv[1:] if a[:1] != "-"] or ["same"]
    tally, log, gone = collections.Counter(), [], collections.defaultdict(list)
    needed, added = collections.defaultdict(set), collections.defaultdict(dict)
    for p, t in sorted(plain.items()):
        if not p.endswith((".c", ".cpp")) or p.endswith(".cpp"):
            continue
        seen = includes(p, set())
        found = [(m, kind(m[1], m[3])) for m in re.finditer(BASE, t) if not m[0].startswith("static")]
        found += [(m, (resolve(m[1].replace("*", " * ").split()), m[3].replace(" ", ""))) for m in VARIABLE.finditer(t)]
        for m, mine in found:
            n = m[2]
            if any(q == p for q, _ in defined[n]):
                continue
            here = [k for q, k in header[n] if q in seen]
            other = [(q, k) for q, k in header[n] if q not in seen and q.endswith(".h")]
            truth = [k for _, k in defined[n]]
            if any(k != mine for k in here + truth):
                what = "contradiction"
            elif here:
                what = "same"
            elif any(k == mine for _, k in other):
                what = "include"
            elif not truth:
                what = "undefined or variable"
            else:
                q = defined[n][0][0]
                own = home_of(q, n)
                what = "no module" if not own else "owner" if own.lower() in lower else "homeless"
                if re.search(PLATFORM, written[n]):
                    what = "platform type"
            tally[what] += 1
            log.append("%s\t%s\t%s\t%s" % (what, p, " ".join(m[0].split()), (here + truth)[:1] if what == "contradiction" else ""))
            if what in wanted:
                gone[p].append(m[0])
                home = other[0][0] if what == "include" else own if what in ("owner", "homeless") else None
                if home:
                    home = place(home)
                    if home not in seen:
                        needed[p].add(home)
                    if what != "include":
                        added[home].setdefault(n, visible(home, written[n]))
    for p, n in undeclared(lower):
        seen = includes(p, set())
        homes = [q for q, _ in header[n] if q.endswith(".h")]
        at = [q for q, _ in defined[n] if q.endswith(".c")]
        what, home, line = "undeclared", None, None
        if homes:
            home = homes[0]
        elif at and home_of(at[0], n):
            home, line = home_of(at[0], n), written[n]
            if re.search(PLATFORM, line) and not re.search(PLATFORM, plain.get(lower.get(home.lower()), "")):
                what, home = "undeclared, platform type", None
        else:
            what = "undeclared, by hand"
        tally[what] += 1
        log.append("%s\t%s\t%s\t%s" % (what, p, n, at))
        if home and what in wanted:
            home = place(home)
            if home not in seen:
                needed[p].add(home)
            if line:
                added[home].setdefault(n, visible(home, line))
            gone[p] += []
    open(os.path.join(root, "build", "headers.txt"), "w", encoding="utf-8").write("\n".join(sorted(log)))
    print(", ".join("%s %d" % x for x in tally.most_common()))
    if not write:
        return
    n = 0
    for p in set(gone) | set(added):
        t = texts[p]
        crlf = "\r\n" in t
        t = t.replace("\r\n", "\n")
        for x in gone.get(p, ()):
            new = re.sub(r"(?m)^" + re.escape(x) + r"[ \t]*(?:/\*[^\n]*\*/|//[^\n]*)?\n", "", t, count=1)
            n += new != t
            t = new
        if needed.get(p):
            # the block of includes at the top: some files include again further down
            code = re.search(r"(?m)^[A-Za-z_{]", trim.bare(t))
            last = [m for m in re.finditer(r'(?m)^#include [^\n]*\n', t) if t[:m.start()].count("\n") < line_of(t, code)][-1].end()
            t = t[:last] + "".join('#include "%s"\n' % h.split("/", 1)[1] for h in sorted(needed[p])) + t[last:]
        if p in added:
            at = t.rindex("#endif")
            tags = sorted({x for line in added[p].values() for x in re.findall(r"\bstruct (\w+)", line)})
            t = t[:at] + "".join("struct %s;\n" % x for x in tags if not re.search(r"\bstruct %s\b" % x, t)) + "".join(x + "\n" for x in added[p].values()) + "\n" + t[at:]
        t = re.sub(r"\n{4,}", "\n\n\n", t)
        os.makedirs(os.path.dirname(os.path.join(root, p)), exist_ok=True)
        open(os.path.join(root, p), "w", encoding="latin1", newline="").write(t.replace("\n", "\r\n") if crlf else t)
    print("%d lines moved out of %d files, %d headers extended" % (n, len(gone), len(added)))


if __name__ == "__main__":
    main()
