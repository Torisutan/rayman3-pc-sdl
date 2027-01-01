"""nolong.py [--write] : `int` in place of `long`, which is 32 bits wide on Windows but 64 in a 64-bit program for Linux

The level files and the saved games hold 32 bits for it. On 32 bits both types are the same, so the code does not change
(tools/ref/same.py proves it). `long long` stays, and so do the interfaces of Direct3D and Bink. Comments and texts are left alone, except for the
formats of printf: %ld becomes %d. Without --write it lists what is left. take_over.py does the same to a new state of the decompilation."""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
KEEP = {"include/GLI/Specif/d3d8.h", "tests/bink.h"}        # interfaces of Windows libraries
BASES = ("include", "src", "GliShared", "GliGL3vf.dll", "GliVKvf.dll", "tests")
TOKEN = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])+'"
                   r"|\b(?:unsigned\s+)?long\s+long\b(?:\s+int\b)?|\blong\s+double\b|\blong\s+int\b|\blong\b|\bU?LONG_M(?:AX|IN)\b"
                   r"|(?<![\w.])(?:0[xX][0-9a-fA-F]+|\d+)(?:[uU][lL]|[lL][uU]?)(?![\w.])", re.S)
FORMAT = re.compile(r"(%[-+ #0]*[\d*]*(?:\.[\d*]+)?)l(?=[diuxXo])")


def change(m):
    s = m[0]
    if s[0] == '"':
        return FORMAT.sub(r"\1", s)
    if s[0] in "/'" or re.search(r"long\s+(?:long|double)", s):
        return s
    if s[0].isdigit():
        return re.sub(r"[uUlL]+$", "", s) + ("U" if "u" in s[-2:].lower() else "")
    return {"ULONG_MAX": "UINT_MAX", "LONG_MAX": "INT_MAX", "LONG_MIN": "INT_MIN"}.get(s, "int")


def convert(text):
    return TOKEN.sub(change, text)


def main():
    left = 0
    for base in BASES:
        for r, _, fs in os.walk(os.path.join(ROOT, base)):
            for f in fs:
                p = os.path.join(r, f)
                name = os.path.relpath(p, ROOT).replace("\\", "/")
                if name in KEEP or not f.lower().endswith((".c", ".cpp", ".h", ".hpp", ".inl", ".glsl")):
                    continue
                old = open(p, encoding="latin1", newline="").read()
                new = convert(old)
                if new != old:
                    n = sum(a != b for a, b in zip(old.split("\n"), new.split("\n")))
                    left += n
                    print("%5d %s" % (n, name))
                    if "--write" in sys.argv:
                        open(p, "w", encoding="latin1", newline="").write(new)
    print("%d lines %s" % (left, "changed" if "--write" in sys.argv else "to change"))
    return bool(left and "--write" not in sys.argv)


if __name__ == "__main__":
    sys.exit(main())
