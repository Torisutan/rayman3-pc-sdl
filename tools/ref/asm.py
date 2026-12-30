"""asm.py FUNCTION [retail|ours|diff] : machine code of a function in the retail program and in our build (build/ref/run, see run.py)

Addresses get the names of our symbols, jumps the offset in the function. diff leaves registers and stack offsets out, so that what
remains is another order or other work. Needs capstone."""
import bisect
import difflib
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link as r  # noqa: E402
import names  # noqa: E402
import run  # noqa: E402

try:
    import capstone
except ImportError:
    sys.exit("pip install capstone")

NEW = names.table()


def current(s):
    s = s[1:] if s[:1] == "_" else s
    return NEW.get(s, s)


def table(retail):
    if retail:
        rows = [x.rstrip("\n").split("\t") for x in open(os.path.join(r.REF, "symbols.tsv"), encoding="utf-8")]
        return sorted({int(x[0], 16): current(x[2]) for x in reversed(rows)}.items())
    text = open(os.path.join(run.RUN, "ours.map"), errors="replace").read()
    return sorted({int(a, 16): current(s) for s, a in re.findall(r"(?m)^ 000[1-5]:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) ", text)}.items())


def code(name, retail):
    rows = table(retail)
    keys = [a for a, _ in rows]
    i = next(i for i, (_, n) in enumerate(rows) if n == name)
    start, end = rows[i][0], rows[i + 1][0]
    exe = open(os.path.join(run.RUN, "Rayman3.exe" if retail else "ours.exe"), "rb").read()

    def word(a):
        return struct.unpack_from("<I", exe, a - 0x400000)[0] if a - 0x400000 + 4 <= len(exe) else 0

    def named(m):
        a = int(m[0], 16)
        if start <= a < end:
            return "+%x" % (a - start)
        if not 0x401000 <= a < 0x900000:
            return m[0]
        j = bisect.bisect_right(keys, a) - 1
        text = rows[j][1] + ("+%x" % (a - keys[j]) if a != keys[j] else "")
        if text.startswith("_real@"):
            return "%g" % (struct.unpack("<f", bytes.fromhex(text[6:14])[::-1])[0] if len(text) == 14 else struct.unpack("<d", bytes.fromhex(text[6:22])[::-1])[0])
        return text if j >= 0 and a - keys[j] < 0x10000 else m[0]
    out = []
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    for x in md.disasm(exe[start - 0x400000:end - 0x400000], start):
        if x.mnemonic == "nop" and x.address + x.size >= end - 16:
            continue
        out.append((x.address - start, x.mnemonic + " " + re.sub(r"0x[0-9a-f]{6,8}\b", named, x.op_str)))
    return out


def plain(s):
    s = re.sub(r"\[esp[^\]]*\]", "[stack]", s)
    s = re.sub(r"\b(e?[abcd]x|[abcd][lh]|e?[sd]i|ebp)\b", "R", s)
    return re.sub(r"^(j\w+|call) \+\w+", r"\1", s)


def main():
    name, how = current(sys.argv[1]), sys.argv[2] if len(sys.argv) > 2 else "diff"
    if how != "diff":
        for a, s in code(name, how == "retail"):
            print("%4x %s" % (a, s))
        return
    a, b = code(name, True), code(name, False)
    pa, pb = [plain(s) for _, s in a], [plain(s) for _, s in b]
    m = difflib.SequenceMatcher(None, pa, pb, autojunk=False)
    print("%d and %d instructions, %.0f %% alike" % (len(a), len(b), 100 * m.ratio()))
    for tag, i, j, k, l in m.get_opcodes():
        if tag != "equal":
            print("--")
            print("\n".join("retail %4x %s" % x for x in a[i:j]))
            print("\n".join("ours   %4x %s" % x for x in b[k:l]))


if __name__ == "__main__":
    main()
