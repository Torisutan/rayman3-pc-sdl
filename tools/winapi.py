"""winapi.py [PART] : what the port still takes from Windows, read from the objects of the last build (tools/build.py)

One line a source file: the functions it imports. What the C library uses inside itself is not in it. PART: only files whose path contains it.
At the end the same by function group. Phase 2 of docs/PLAN.md brings this to nothing."""
import collections
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# the C library as a DLL is imported, too
CRT = re.compile(r"^_?(?:_|std|str|mem|f?printf|malloc|free|calloc|realloc|f(?:open|close|read|write|seek|tell|eof|gets|puts|flush)$|rand|srand|qsort|exit|abort|ato|to(?:upper|lower)|is\w+$|sin|cos|tan|acos|atan|sqrt|floor|ceil|pow|log|exp|"
                 r"time$|clock$|terminate|rename|remove|\?)")


def imports(path):
    data = open(path, "rb").read()
    machine, sections, _, table, number, _, _ = struct.unpack_from("<HHIIIHH", data)
    big = machine == 0 and sections == 0xFFFF
    if big:                                     # /bigobj
        table, number = struct.unpack_from("<II", data, 48)
    size = 20 if big else 18
    names, at = table + number * size, 0
    while at < number:
        o = table + at * size
        raw = data[o:o + 8]
        if raw[:4] == b"\0\0\0\0":
            p = names + struct.unpack("<I", raw[4:])[0]
            name = data[p:data.index(b"\0", p)]
        else:
            name = raw.rstrip(b"\0")
        name = name.decode("latin1")
        if name.startswith("__imp_"):
            yield re.sub(r"@\d+$", "", name[6:]).lstrip("_")
        at += 1 + data[o + size - 1]


def main():
    part = sys.argv[1].lower() if len(sys.argv) > 1 else ""
    files, uses = collections.defaultdict(set), collections.Counter()
    for r, _, fs in os.walk(os.path.join(ROOT, "build", "msvc")):
        for f in fs:
            m = re.search(r"[\\/]src[\\/](.*)\.obj$", os.path.join(r, f), re.I)
            if m and part in m[1].lower() and os.path.exists(os.path.join(ROOT, "src", m[1])):      # not the object of a file that is gone
                names = {x for x in imports(os.path.join(r, f)) if not CRT.match(x)}
                if names:
                    files[m[1].replace("\\", "/")] |= names
                    uses.update(names)
    for f, names in sorted(files.items()):
        print("%-46s %3d  %s" % (f, len(names), " ".join(sorted(names))))
    print("%d files, %d functions" % (len(files), len(uses)))
    print("outside Specif: " + (" ".join(f for f in sorted(files) if "/specif/" not in f.lower()) or "none"))


if __name__ == "__main__":
    main()
