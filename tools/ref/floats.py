"""floats.py : functions whose floating-point instructions differ from retail's in kind or number -> build/ref/floats.txt

Rounding depends on the order of the operations. Counts the x87 instructions of every function of the build (build/ref/run), without
loads, stores and exchanges, which the compiler moves about freely. build/ref/angles.txt: functions of retail that compute a sine,
an arc or the like, whose results the FPU does not round, and that tests/mathtest.c does not call yet."""
import collections
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import asm  # noqa: E402
import capstone  # noqa: E402
import link as r  # noqa: E402
import run  # noqa: E402

FREE = {"fxch", "fstp", "fst", "fld", "ffree", "wait", "fnstsw", "fnstcw", "fldcw"}


def functions(retail):
    rows = asm.table(retail)
    exe = open(os.path.join(run.RUN, "Rayman3.exe" if retail else "ours.exe"), "rb").read()
    end = struct.unpack_from("<I", exe, struct.unpack_from("<I", exe, 0x3C)[0] + 28)[0] + 0x401000      # code
    names = collections.Counter(n for _, n in rows)
    return {n: (exe[a - 0x400000:b - 0x400000], a) for (a, n), (b, _) in zip(rows, rows[1:]) if a < end and names[n] == 1 and b - a < 0x8000}


def main():
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

    def counts(body, at):
        c = collections.Counter()
        todo, seen = [at], set()
        while todo:         # along the branches: tables lie between functions
            start = todo.pop()
            for a, size, name, op in md.disasm_lite(body[start - at:], start):
                if a in seen:
                    break
                seen.add(a)
                if name[0] == "f" and name not in FREE:
                    c[re.sub(r"p+$|(?<=[a-z]{3})rp?$", "", name)] += 1
                if name[0] == "j" and op[:2] == "0x" and at <= int(op, 16) < at + len(body):
                    todo.append(int(op, 16))
                if name == "jmp" and "*4" in op:
                    table = int(re.search(r"\+ (0x\w+)\]", op)[1], 16) - at
                    while 0 <= table <= len(body) - 4:
                        to = struct.unpack_from("<I", body, table)[0]
                        if not at <= to < at + len(body):
                            break
                        todo.append(to)
                        table += 4
                if name in ("ret", "jmp", "int3"):
                    break
        return c
    a, b = functions(True), functions(False)
    rows = []
    for n in a.keys() & b.keys():
        if a[n][0] == b[n][0]:
            continue
        x, y = counts(*a[n]), counts(*b[n])
        if x != y:
            rows.append((n, " ".join("%s %+d" % (k, y[k] - x[k]) for k in sorted(x.keys() | y.keys()) if x[k] != y[k])))
    rows.sort()
    open(os.path.join(r.REF, "floats.txt"), "w").write("\n".join("\t".join(x) for x in rows))
    library = {hex(at) for at, n in asm.table(True) if re.match(r"_?CI(a?cos|a?sin|a?tan2?|pow|exp|log10|log|fmod)$", n)}
    tested = set(re.findall(r"(?m)^    X\((\w+),", open(os.path.join(r.ROOT, "tests", "mathtest.c")).read()))
    angles = [n for n, (body, at) in sorted(a.items()) if n not in tested and any(
        name in ("fsin", "fcos", "fptan", "fpatan", "fsincos") or name == "call" and op in library for _, _, name, op in md.disasm_lite(body, at))]
    open(os.path.join(r.REF, "angles.txt"), "w").write("\n".join(angles))
    print("%d functions with angles are not in the maths test" % len(angles))
    print("%d functions in both, %d differ" % (len(a.keys() & b.keys()), len(rows)))


if __name__ == "__main__":
    main()
