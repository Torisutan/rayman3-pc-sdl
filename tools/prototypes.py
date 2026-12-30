"""prototypes.py [--write] : prototypes in headers that say something else than the definition -> build/prototypes.txt

The definition is right: its code was compared with retail. Result and parameters are carried over as they stand there. Not for
functions whose parameters need Windows, or a type that is defined in a .c file: those are listed."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import headers as h  # noqa: E402
import names  # noqa: E402

PROTOTYPE = re.compile(r"(?m)^((?!typedef|return|else|static)(?:extern )?[A-Za-z_][^\n;{}=#()]*?)\b([A-Za-z_]\w*)[ \t]*\(([^;{}()]*(?:\([^;{}]*?\)[^;{}()]*)*)\)[ \t]*;")
DEFINED = re.compile(r"(?m)^((?!typedef|return|else|static|extern)[A-Za-z_][^\n;{}=#()]*?)\b([A-Za-z_]\w*)[ \t]*\(([^;{}]*?)\)\s*(?:/\*[^\n]*\*/\s*)?\{")


ALIAS = {}


def read(path):
    return open(path, encoding="latin1", newline="").read()


def tree(top, ends):
    for d, _, fs in os.walk(os.path.join(names.ROOT, top)):
        for f in fs:
            if f.lower().endswith(ends):
                yield os.path.join(d, f)


def key(result, parameters):
    """what the compiler compares, without names and spaces"""
    result = re.sub(r"\b(extern|__cdecl|struct|enum|union|const)\b", " ", result)
    out = []
    for p in parameters.replace("\n", " ").replace("\r", " ").split(","):
        p = re.sub(r"\b(struct|enum|union|const|register)\b", " ", p).strip()
        if p in ("", "void"):
            continue
        p = re.sub(r"\[[^\]]*\]", "*", p)
        words = re.findall(r"\w+|\*|\.\.\.", p)
        stars = words.count("*")
        words = [w for w in words if w != "*"]
        if len(words) > 1 and not (words[-1] in h.BUILTIN):
            words = words[:-1]
        out.append(" ".join(words) + "*" * stars)
    return " ".join(re.findall(r"\w+|\*", result)), tuple(out)


def main():
    write = "--write" in sys.argv
    defined = {}
    for path in tree("src", (".c",)):
        for m in DEFINED.finditer(read(path)):
            defined.setdefault(m[2], []).append((m[1], m[3], path))
    known = set()
    for path in tree("include", (".h",)):
        s = read(path)
        known |= set(re.findall(r"\b(?:struct|enum|union)\s+(\w+)\s*\{", s)) | set(re.findall(r"\}\s*(\w+)\s*;", s))
        known |= set(re.findall(r"(?m)^typedef\b[^;{]*?(\w+)\s*;", s))
    for path in tree("include", (".h",)):
        ALIAS.update((m[2], m[1].strip()) for m in re.finditer(r"(?m)^typedef ([\w \t]+?[ \t*]*)\b(\w+)[ \t]*;", read(path)))
    rows, count = [], {}
    for path in list(tree("include", (".h",))) + list(tree("src", (".h",))):
        s = read(path)

        def one(m):
            have = defined.get(m[2], [])
            if len(have) != 1:
                return m[0]
            result, parameters, home = have[0]
            if "inline" in result:
                return m[0]
            if "__cdecl" not in m[1]:       # the default
                result = result.replace("__cdecl ", "")
            if key(m[1], m[3]) == key(result, parameters):
                return m[0]
            text = " ".join(re.sub(r"/\*.*?\*/|//[^\n]*", " ", parameters, flags=re.S).split())
            here = set(re.findall(r"\w+", s))       # short names of types this header does not know: what they stand for
            text, result = (re.sub(r"\w+", lambda w: ALIAS[w[0]] if w[0] in ALIAS and w[0] not in here else w[0], x) for x in (text, result))
            if key(m[1], m[3]) == key(result, text):
                return m[0]
            kind = "written"
            if re.search(h.PLATFORM, result + text):
                kind = "platform"
            elif set(re.findall(r"\b(\w+)\s*\*", re.sub(r"\b(struct|enum|union) (\w+)", " ", text))) - known - h.BUILTIN:
                kind = "type"
            count[kind] = count.get(kind, 0) + 1
            rows.append("%s\t%s\t%s\n\t%s\n\t%s%s(%s)" % (kind, m[2], os.path.relpath(path, names.ROOT), " ".join(m[0].split()), result, m[2], text))
            if kind != "written":
                return m[0]
            extern = "extern " if m[1].startswith("extern ") else ""
            return "%s%s%s(%s);" % (extern, result, m[2], text or "void")
        new = PROTOTYPE.sub(one, s)
        if write and new != s:
            tags = [t for t in dict.fromkeys(re.findall(r"\bstruct (\w+)", new)) if t not in re.findall(r"\bstruct (\w+)", s)]
            if tags:        # named before the first prototype: else each prototype has a type of its own
                at = PROTOTYPE.search(new).start()
                eol = "\r\n" if "\r\n" in s else "\n"
                new = new[:at] + "".join("struct %s;%s" % (t, eol) for t in tags) + eol + new[at:]
            open(path, "w", encoding="latin1", newline="").write(new)
    open(os.path.join(names.ROOT, "build", "prototypes.txt"), "w", encoding="utf-8").write("\n".join(rows))
    print(count)


if __name__ == "__main__":
    main()
