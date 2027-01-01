"""trim.py [--check] [--full] : counts what still makes this tree look like a decompilation and rewrites the tables in docs/LOOP.md

Every count may only fall: a count above the one in LOOP.md is an error and nothing is written. The next files follow from
the counts, so the list is always today's. --check writes nothing. --full also runs the slow checks, side by side: maths,
the current MSVC over all files (their counts are kept in the table too)."""
import collections
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import names  # noqa: E402
import nolong  # noqa: E402

DOC = os.path.join(names.ROOT, "docs", "LOOP.md")
PROTOTYPE = re.compile(r"(?m)^(?!typedef|return|else)(?:extern )?[A-Za-z_][^\n;{}=#()]*?(?<!::)\b([A-Za-z_]\w*)[ \t]*\([^\n;{}]*\)[ \t]*;")   # Class::ms_oObject(...) is no prototype
EXTERN = re.compile(r"(?m)^extern (?!\"C\")[^\n;(){}]*?\b([A-Za-z_]\w*)[ \t]*(?:\[[^\n;]*\])*[ \t]*;")
STRUCT = re.compile(r"(?m)^(?:typedef )?(?:struct|union|enum|class)\b(?: \w+)?[^\n;(),=]*\n?\{")
WINDOWS = re.compile(r"\b(?:CreateFile|GetPrivateProfile\w+|CreateThread|MessageBox|RegOpenKey\w*|GetWindowsDirectory|CreateSemaphore|"
                     r"WaitForSingleObject|(?:Enter|Leave|Initialize)CriticalSection|GetLogicalDrives|SystemParametersInfo|CreateWindow|"
                     r"lpVtbl|SetWindowText|CreateMutex|GetLocalTime|GetDiskFreeSpace\w*|ShellExecute|ClipCursor|PeekMessage|"
                     r"GetTempPath|FindFirstFile|GetModuleHandle|SetThreadPriority|GetSystemTimeAsFileTime|GetCurrentThreadId|ReleaseSemaphore|GlobalAlloc|GlobalFree|ReadFile|CloseHandle|OutputDebugString|GetFileSize|Sleep(?= *\())A?\b|#include <(?:windows|mmsystem)\.h>")
INNER = re.compile(r"(?m)^[ \t]+(?!return\b)(?:extern [^\n;]*|(?:unsigned |struct )?\w+[ \t*]+(?:__stdcall |__cdecl )?(?:FUN_\w+|\w*_fn_\w+)[ \t]*\([^\n;()]*(?:\b(?:void|int|long|char|float|short)\b|\*)[^\n;()]*\));")

# a case that is a number; a mask in hexadecimal; a field compared with or set to more than 0 and 1
# whole bytes and colours (0xff, 0xffffff, 0xff000000) stand for themselves: a name would only repeat them;
# so do percentages and the sizes, shifts and masks in the fields of a pixel format
RAW = re.compile(r"\bcase\s+(?:0x[0-9a-fA-F]+|\d+)(?=\s*:)|\w\)?\s*(?:&|\|=|&=)\s*~?\(?0x(?!(?:0*(?:ff){1,4}|ff0{2,6})\b)[0-9a-fA-F]+|(?:->|\.)(?!\w*(?:InPercent|InPerMille|NbBits|BitsPerPixel|BitCount|BitDepth|NbBytes|BytesPerPixel|Shift|(?:Red|Green|Blue|Alpha)Mask|MapEntrySize)\b)\w+\s*[=!]?=\s*(?:0x(?!(?:0*(?:ff){1,4}|ff0{2,6})\b)[0-9a-fA-F]+|[2-9]|\d\d+)\b(?!\.)", re.I)


def bare(text):
    """without comments; line ends kept"""
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: "\n" * m[0].count("\n"), text.replace("\r\n", "\n"), flags=re.S)


def measure():
    texts = {os.path.relpath(p, names.ROOT).replace("\\", "/"): bare(open(p, encoding="latin1", newline="").read()) for p in names.files(names.ROOT)}
    total, per = collections.OrderedDict(), collections.defaultdict(collections.Counter)

    def count(key, path, n):
        if n:
            per[path][key] += n
        total[key] = total.get(key, 0) + n
    seen = set()
    for p, t in sorted(texts.items()):
        source = p.endswith((".c", ".cpp"))
        own = set(re.findall(r"(?m)^[A-Za-z_][^\n;{}=#]*?\b(\w+)[ \t]*\([^;{}]*\)\s*\{", t)) if source else ()
        generic = set(names.GENERIC.findall(t))
        per[p]["generic"] = len(generic)
        seen |= generic
        count("prototypes of other files' functions in .c files", p, sum(m[1] not in own for m in PROTOTYPE.finditer(t)) if source else 0)
        count("variables of other files declared in .c files", p, len(EXTERN.findall(t)) if source else 0)
        count("types defined in .c files", p, len(STRUCT.findall(t)) if source else 0)
        count("declarations inside functions", p, len(INNER.findall(t)) if source else 0)
        count("calls of the folded empty function", p, len(re.findall(r"\bFUN_00401100\b", t)))
        count("inline assembly", p, len(re.findall(r"\b__?asm\b", t)))
        count("volatile, register", p, len(re.findall(r"\b(?:volatile|register)\b", t)))
        count("`long`, 64 bits wide on Linux x86_64 (tools/nolong.py)", p, 0 if p in nolong.KEEP else len(re.findall(r"\blong\b", re.sub(r"\blong\s+long\b", "", t))))
        # the levels' scripts give effects these numbers, the code itself knows them by nothing else (AGO_pub.h)
        effects = p in ("src/Ago/AGO.c", "src/Ago/AGO3.cpp")
        count("raw values", p, sum(not (effects and m[0].startswith("case")) for m in RAW.finditer(t)) if source else 0)
        count("files outside Specif that use Windows", p, int(source and "/specif/" not in p.lower() and bool(WINDOWS.search(t))))
    result = collections.OrderedDict([("generic names", len(seen))])
    result.update(total)
    return result, per


def table(doc, name):
    m = re.search(r"(?s)(<!-- %s -->\n)(.*?)(<!-- end -->)" % name, doc)
    if not m:
        sys.exit("LOOP.md has no table " + name)
    return m


def slow():
    tools = os.path.dirname(os.path.abspath(__file__))
    a, b = [subprocess.Popen([sys.executable, "-I", os.path.join(tools, x)], stdout=subprocess.PIPE, text=True, cwd=names.ROOT)
            for x in ("syntax.py", "mathtest.py")]
    syntax, maths = a.communicate()[0], b.communicate()[0]
    clean = sum(int(x) for x in re.findall(r"files, clean (\d+)", syntax))
    files = sum(int(x) for x in re.findall(r"(\d+) files, clean", syntax))
    calls = set(re.findall(r"C4013: '(\w+)'", open(os.path.join(names.ROOT, "build", "syntax.txt"), encoding="utf-8").read()))
    differ = re.search(r"sse against retail: (\d+) of", maths)
    crash = re.search(r"crash: (\d+)", maths)
    return {"functions called without a declaration": len(calls), "files the current MSVC refuses": files - clean, "distinct errors of the current MSVC": int(re.search(r"(\d+) distinct", syntax)[1]),
            "maths functions that differ from the original": int(differ[1]) + int(crash[1]) if differ and crash else 999}


def main():
    now, per = measure()
    if "--full" in sys.argv:
        now.update(slow())
    doc = open(DOC, encoding="utf-8").read()
    rows = [x.strip("| ").split(" | ") for x in table(doc, "counts")[2].splitlines()[2:]]
    kept = collections.OrderedDict((r[0], (int(r[1]), int(r[2]))) for r in rows)
    risen = ["%s: %d, was %d" % (k, n, kept[k][1]) for k, n in now.items() if k in kept and n > kept[k][1]]
    for k, n in now.items():
        old = kept.get(k, (n, n))
        print("%-58s %5d  %+d" % (k, n, n - old[1]))
        kept[k] = (old[0], n)
    if risen:
        sys.exit("RISEN, nothing written:\n  " + "\n  ".join(risen))
    if "--check" in sys.argv:
        return
    counts = "| What | Start | Now |\n|---|---|---|\n" + "".join("| %s | %d | %d |\n" % (k, a, b) for k, (a, b) in kept.items())
    work = sorted(((sum(c.values()), p, c) for p, c in per.items() if p.endswith((".c", ".cpp"))), key=lambda x: (-x[0], x[1]))[:12]
    files = "| File | Left | Most of it |\n|---|---|---|\n" + "".join(
        "| `%s` | %d | %s |\n" % (p, n, ", ".join("%d %s" % (v, k) for k, v in c.most_common(2))) for n, p, c in work)
    for name, text in (("counts", counts), ("files", files)):
        m = table(doc, name)
        doc = doc[:m.start(2)] + text + doc[m.end(2):]
    open(DOC, "w", encoding="utf-8", newline="\n").write(doc)


if __name__ == "__main__":
    main()
