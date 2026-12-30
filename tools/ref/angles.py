"""angles.py [FUNCTION ...] : what retail does with the result of each sine, cosine, tangent and arc -> build/ref/rounds.txt

The FPU rounds the results of sums and products to 24 bits, but not those of these functions. `float` where the original compiler
stored the result at once (the source says `(float)sin(x)`), otherwise the first operation that takes it unrounded (the source must
keep it in a `double`, or not give it to a `float`). Follows the place of the result on the FPU stack along the straight code.
Then the lines of our source with such calls. `*` : the two do not have the same number of rounded results. Look, it may be right: a
value that is stored and compared, a `float` parameter, a variable of that name in another block."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import asm  # noqa: E402
import capstone  # noqa: E402
import floats  # noqa: E402
import link as r  # noqa: E402

CALL = r"(?:atan2?|acosf?|asin|tan|sin|cos|MTH_fn_dACos|MTH_M_x(?:ATan|ACos|Tan|Cos|Sin))\s*\("
KEEPS = re.compile(r"(?<!\w)" + CALL)
ROUNDS = re.compile(r"\(float\)\s*" + CALL)
TAKES = re.compile(r"(\w+) = (?:MTH_M_xNeg\s*\()?" + CALL + r"[^;=]*?\)+;")
POPS = {"faddp", "fmulp", "fsubp", "fsubrp", "fdivp", "fdivrp", "fcomp", "fucomp"}


def fate(code, i, p):
    """what becomes of st(p) after instruction i"""
    more = ""
    place = {a: k for k, (a, _, _) in enumerate(code)}
    for _ in range(120):
        i += 1
        if i >= len(code):
            break
        _, name, op = code[i]
        regs = [int(x) for x in re.findall(r"st\((\d)\)", op)]
        memory = "ptr" in op
        if name[0] != "f":
            if name == "ret":
                return more + "returned"
            if name == "jmp" and op[:2] == "0x" and int(op, 16) in place:
                i = place[int(op, 16)] - 1
            continue
        if name == "fxch":
            k = max(regs or [1])
            p = k if p == 0 else 0 if p == k else p
        elif name in ("fst", "fstp") and memory:
            if p == 0:
                if name == "fstp":
                    return more + ("float" if op.startswith("dword") else "double")
                more += "float and "
            p -= name == "fstp"
        elif name == "fstp":
            if p == 0 and regs[-1:] == [0]:
                return more + "dropped"
            p = regs[-1] - 1 if p == 0 else p - 1
        elif name in ("fld", "fild", "fld1", "fldz", "fldpi"):
            p += 1
        elif name in ("fnstsw", "fnstcw", "fldcw", "wait", "ffree"):
            pass
        elif name in ("fsin", "fcos", "fsqrt", "fabs", "fchs", "ftst", "frndint", "fsincos", "fptan", "fpatan"):
            if p == 0 and name != "ftst":
                if name in ("fchs", "fabs"):
                    more += name + " "
                    continue
                return more + name
            p += name in ("fsincos", "fptan")
            p -= name == "fpatan"
        else:
            taken = {0} | set(regs) if not memory else {0}
            if name in ("faddp", "fmulp", "fsubp", "fsubrp", "fdivp", "fdivrp") and not regs or name in ("fcompp", "fucompp"):
                taken = {0, 1}
            if p in taken:
                return more + name
            p -= 2 if name in ("fcompp", "fucompp") else name in POPS
    return more + "?"


def main():
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    table = floats.functions(True)
    library = {hex(at): n for at, n in asm.table(True) if re.match(r"_?CI(a?cos|a?sin|a?tan2?)$", n)}
    source = {}
    for folder, _, files in os.walk(os.path.join(r.ROOT, "src")):
        for f in files:
            if f.lower().endswith((".c", ".cpp")):
                text = open(os.path.join(folder, f), encoding="latin1").read().replace("\r", "")
                for m in re.finditer(r"(?ms)^[A-Za-z_][^\n;={}#]*?([\w~]+)\s*\([^;{}]*\)[^;{}]*?\n\{\n.*?^\}", text):
                    source.setdefault(m[1], (f, text[:m.start()].count("\n") + 1, m[0]))
    out, wrong = [], 0
    for n, (body, at) in sorted(table.items()):
        code = [(a, name, op) for a, _, name, op in md.disasm_lite(body, at)]
        rows = []
        for i, (a, name, op) in enumerate(code):
            if name in ("fsin", "fcos", "fpatan"):
                rows.append((name, fate(code, i, 0)))
            elif name == "fsincos":
                rows += [("cos", fate(code, i, 0)), ("sin", fate(code, i, 1))]
            elif name == "fptan":
                rows.append(("tan", fate(code, i, 1)))
            elif name == "call" and op in library:
                rows.append((library[op], fate(code, i, 0)))
        short = re.match(r"\?(\w+)", n)
        short = short[1] if short else n
        if not rows or sys.argv[1:] and short not in sys.argv[1:]:
            continue
        f, line, text = source.get(short, ("?", 0, ""))
        lines = [(line + i, x.strip()) for i, x in enumerate(text.split("\n")) if ROUNDS.search(x) or KEEPS.search(x)]
        have = 0
        for _, x in lines:
            have += len(ROUNDS.findall(x))
            for m in TAKES.finditer(x):         # `x = cos(a);`: rounded if x is a float
                have += bool(re.search(r"(?m)^\s*(?:static )?(?:float|MTH_tdxReal)\b[^;(]*\b%s\b" % m[1], text)) and m[0].count("(") - m[0].count(")") == 0 and not re.search(r"\) [-+*/] ", m[0])
        want = sum(fate_ == "float" for _, fate_ in rows)
        wrong += have != want
        out.append("%s %s %s:%d  retail rounds %d of %d, source %d" % ("*" if have != want else " ", n, f, line, want, len(rows), have))
        out.append("      " + "  ".join("%s:%s" % x for x in rows))
        out += ["      %d: %s" % x for x in lines]
    text = "\n".join(out)
    if sys.argv[1:]:
        print(text)
    else:
        open(os.path.join(r.REF, "rounds.txt"), "w").write(text + "\n")
        print("%d functions, %d with another number of rounded results (build/ref/rounds.txt)" % (sum("  retail rounds " in x for x in out), wrong))


if __name__ == "__main__":
    main()
