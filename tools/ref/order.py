"""order.py [FUNCTION] [NAME] : sums and products that our SSE code calculates in another order than retail -> build/ref/order.txt

(a * b) * c and (a * c) * b differ in the last bit. VC6 changes the order of factors and terms, so a source that matches retail with VC6
may say another order than the one retail calculates in; a modern compiler keeps to the source. This reads the machine code of both,
follows every value along the branches (FPU stack, xmm, stack slots) and compares formulas made of the same parts. Needs a build
for reading, small and not vectorised (NAME, default `order`):
    python -I tools/build.py order "-DR3_OPTIMIZE=-O1 -Ob1 -Oi"
With FUNCTION: all formulas of both. Parts: +9c field of a structure, m any field, arg4 parameter, call() result of one, int a whole number,
? unknown or one of several."""
import bisect
import collections
import functools
import math
import multiprocessing
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import asm  # noqa: E402
import capstone  # noqa: E402
import link as r  # noqa: E402
import run  # noqa: E402

REGS = ("eax", "ebx", "ecx", "edx", "esi", "edi", "ebp")
ARITH = {"add": "+", "sub": "-", "mul": "*", "div": "/"}
UNKNOWN = ("leaf", "?")
SIZE = {"byte": 1, "word": 2, "dword": 4, "qword": 8}


class Program:
    def __init__(self, exe, rows):
        self.exe = exe
        self.rows = rows
        self.keys = [a for a, _ in rows]
        pe = struct.unpack_from("<I", self.exe, 0x3C)[0]
        self.end = struct.unpack_from("<I", self.exe, pe + 28)[0] + 0x401000
        n, at = struct.unpack_from("<H", self.exe, pe + 6)[0], pe + 24 + struct.unpack_from("<H", self.exe, pe + 20)[0]
        self.sections = [(self.exe[at + 40 * i:at + 40 * i + 8].rstrip(b"\0"),) + struct.unpack_from("<IIII", self.exe, at + 40 * i + 8) for i in range(n)]
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.pops = {}

    def read(self, a, n):
        for name, size, rva, raw, start in self.sections:
            if rva <= a - 0x400000 < rva + raw:
                at = a - 0x400000 - rva + start
                return self.exe[at:at + n], name
        return b"", b""

    def name(self, a):
        i = bisect.bisect_right(self.keys, a) - 1
        return self.rows[i][1] + ("+%x" % (a - self.keys[i]) if a != self.keys[i] else "") if i >= 0 else hex(a)

    def constant(self, a, size):
        data, section = self.read(a, size)
        if section == b".rdata" and len(data) == size and size in (4, 8):
            return struct.unpack("<f" if size == 4 else "<d", data)[0]

    def popped(self, a):
        """bytes a function takes off the stack itself"""
        if a not in self.pops:
            self.pops[a] = 0
            at, before = a, None
            while at != before and at < a + 0x4000:     # in pieces: capstone decodes all it is given
                before = at
                for x, n, name, op in self.md.disasm_lite(self.read(at, 0x100)[0], at):
                    if name in ("ret", "int3"):
                        self.pops[a] = int(op, 16) if name == "ret" and op else 0
                        return self.pops[a]
                    at = x + n
        return self.pops[a]


class State:
    def __init__(self, other=None):
        self.depth = other.depth if other else 0
        self.regs = dict(other.regs) if other else {}
        self.slots = dict(other.slots) if other else {}
        self.fpu = list(other.fpu) if other else []
        self.xmm = dict(other.xmm) if other else {}
        self.last = other.last if other else None
        self.taken = set(other.taken) if other else set()

    def merge(self, o):
        for k in [k for k, v in self.regs.items() if o.regs.get(k) != v]:
            del self.regs[k]
        for d, e in ((self.slots, o.slots), (self.xmm, o.xmm)):
            for k in d.keys() | e.keys():
                if e.get(k) != d.get(k):
                    d[k] = UNKNOWN
        if len(o.fpu) != len(self.fpu):
            self.fpu = self.fpu[:min(len(o.fpu), len(self.fpu))]
        self.fpu = [a if a == b else UNKNOWN for a, b in zip(self.fpu, o.fpu)]
        self.taken |= o.taken
        if self.last != o.last:
            self.last = None


@functools.lru_cache(None)
def size(x):
    return 1 if x[0] in ("leaf", "const") else 1 + sum(size(y) for y in x[1:] if isinstance(y, tuple))


def node(op, *parts):
    if op == "+" and any(y[0] == "int" for y in parts) and any(re.match(r"\+5[0-9a-f]{5}$", str(y[1])) for y in parts if y[0] == "leaf"):
        return next(y for y in parts if y[0] == "int")      # unsigned: MSVC adds 0 or 2^32 from a table
    x = (op,) + parts
    return x if size(x) < 60 else UNKNOWN


def values(p, start, end):
    """(address, what, tree) for all values that are stored outside the stack, compared, passed or returned"""
    out, pending, s = [], {}, State()
    body = p.read(start, end - start)[0]

    def leaf(x):
        return ("leaf", x)

    def address(op):
        """('slot', offset) | ('at', address) | ('field', displacement), size"""
        m = re.search(r"(?:(\w+) ptr )?(?:\w\w:)?\[(.*)\]", op)
        n = SIZE.get(m[1], 16)
        base, disp, index = None, 0, False
        for sign, part in re.findall(r"([+-]?) ?([^ +-]+)", m[2]):
            if re.fullmatch(r"0x[0-9a-f]+|\d+", part):
                disp += int(part, 0) * (-1 if sign == "-" else 1)
            elif "*" in part or base:
                index = True
            else:
                base = part
        if base == "esp":
            return ("slot", disp - s.depth) if not index else ("field", 0), n
        v = s.regs.get(base)
        if v and v[0] == "frame":
            return ("slot", v[1] + disp) if not index else ("field", 0), n
        if base is None and not index:
            return ("at", disp), n
        if v and v[0] == "moved":
            disp += v[1]
        return ("field", disp), n

    def load(op, pointer=False):
        (kind, a), n = address(op)
        if kind == "slot":
            v = s.slots.get(a) or (leaf("arg%x" % a) if a > 0 else UNKNOWN)
            return UNKNOWN if v[0] in ("frame", "moved") and not pointer else v
        if kind == "at":
            c = p.constant(a, n)
            return ("const", c) if c is not None and not pointer else leaf(p.name(a))
        return leaf("+%x" % a if a >= 0 else "-%x" % -a)

    def store(op, x, a):
        (kind, to), n = address(op)
        if kind == "slot":
            s.slots[to] = x
            if to <= -s.depth + 32:
                out.append((a, "pass", x))
        else:
            out.append((a, "%s =" % (p.name(to) if kind == "at" else "[+%x]" % to), x))

    def top(i=0):
        while len(s.fpu) <= i:
            s.fpu.append(leaf("call()") if s.last and i == len(s.fpu) else UNKNOWN)
            s.last = None
        return s.fpu[i]

    live = True
    for a, n, name, op in p.md.disasm_lite(body, start):
        if a in pending:
            o = pending.pop(a)
            if live:
                s.merge(o)
            else:
                s = o
            live = True
        elif not live:
            depth, regs = s.depth, {k: v for k, v in s.regs.items() if k == "ebp" and v[0] == "frame"}
            s = State()
            s.depth, s.regs, live = depth, regs, True
        ops = [x.strip() for x in op.split(",")] if op else []
        regs = [int(x) for x in re.findall(r"st\((\d)\)", op)]
        if name[0] == "j":
            if op[:2] == "0x":
                to = int(op, 16)
                if to > a:
                    if to in pending:
                        pending[to].merge(s)
                    else:
                        pending[to] = State(s)
            live = name != "jmp"
        elif name == "ret":
            if s.fpu:
                out.append((a, "return", s.fpu[0]))
            live = False
        elif name == "call":
            s.last = None
            v = s.regs.get("ecx")
            if v and v[0] == "frame" and (op[:2] != "0x" or p.name(int(op, 16))[:1] == "?"):      # `this`
                s.taken.add(v[1])
            for slot in list(s.slots):
                if any(t <= slot < t + 64 for t in s.taken):
                    del s.slots[slot]
            s.taken = set()
            for k in ("eax", "ecx", "edx"):
                s.regs.pop(k, None)
            called = p.name(int(op, 16)) if op[:2] == "0x" else ""
            m = re.search(r"libm_sse2_(\w+)_precise", called)
            if m:
                parts = [s.xmm.get("xmm%d" % i, UNKNOWN) for i in range(2 if m[1] in ("atan2", "pow") else 1)]
                s.xmm = {"xmm0": node(m[1].replace("atan2", "atan"), *parts)}
                continue
            s.xmm = {}
            if called == "sqrt" and not s.last:
                s.fpu.insert(0, node("sqrt", s.slots.get(-s.depth, UNKNOWN)))
                continue
            if called:
                s.last = called
                s.depth -= p.popped(int(op, 16))
        elif name == "push":
            s.depth += 4
            v = load(op, True) if "[" in op else s.regs.get(op)
            if v and v[0] == "frame":
                s.taken.add(v[1])
            if v:
                s.slots[-s.depth] = v
            else:
                s.slots.pop(-s.depth, None)
        elif name == "pop":
            s.depth -= 4
            s.regs.pop(op, None)
        elif name in ("add", "sub") and ops[0] in REGS + ("esp",):
            k = int(ops[1], 0) if re.fullmatch(r"-?(0x[0-9a-f]+|\d+)", ops[1]) else None
            if k is not None and k >= 1 << 31:
                k -= 1 << 32
            if ops[0] == "esp":
                s.depth += 0 if k is None else k if name == "sub" else -k
            else:
                v = s.regs.get(ops[0])
                if k is not None and (not v or v[0] in ("frame", "moved")):
                    k = -k if name == "sub" else k
                    s.regs[ops[0]] = (v[0], v[1] + k) if v else ("moved", k)
                else:
                    s.regs.pop(ops[0], None)
        elif name == "lea":
            if "[" in op and ops[0] in REGS:
                (kind, to), _ = address(op)
                if kind == "slot":
                    s.regs[ops[0]] = ("frame", to)
                elif kind == "field" and "*" not in op:
                    s.regs[ops[0]] = ("moved", to)
                else:
                    s.regs.pop(ops[0], None)
        elif name == "mov":
            if ops[0] in REGS:
                if ops[1] == "esp":
                    s.regs[ops[0]] = ("frame", -s.depth)
                elif "[" in ops[1] and "dword" in ops[1]:
                    s.regs[ops[0]] = load(ops[1], True)
                elif ops[1] in s.regs and ops[1] in REGS:
                    s.regs[ops[0]] = s.regs[ops[1]]
                else:
                    s.regs.pop(ops[0], None)
            elif "[" in ops[0]:
                (kind, to), size_ = address(ops[0])
                if kind == "slot":
                    v = s.regs.get(ops[1])
                    if size_ == 4 and v:
                        s.slots[to] = v
                    elif size_ == 4 and re.fullmatch(r"0x[0-9a-f]+|\d+", ops[1]):
                        s.slots[to] = ("const", struct.unpack("<f", struct.pack("<I", int(ops[1], 0)))[0])
                    else:
                        s.slots.pop(to, None)
        elif name in ("fld", "fild"):
            v = top(regs[0]) if regs else load(op)
            s.fpu.insert(0, node("int", v) if name == "fild" else v)
        elif name in ("fld1", "fldz", "fldpi"):
            s.fpu.insert(0, ("const", {"fld1": 1.0, "fldz": 0.0, "fldpi": math.pi}[name]))
        elif name in ("fst", "fstp", "fist", "fistp"):
            x = top()
            if regs:
                top(regs[-1])
                s.fpu[regs[-1]] = x
            elif name[1] == "i":
                out.append((a, "integer", x))
            else:
                store(op, x, a)
            if name[-1] == "p":
                s.fpu.pop(0)
        elif name == "fxch":
            k = regs[-1] if regs else 1
            top(k)
            s.fpu[0], s.fpu[k] = s.fpu[k], s.fpu[0]
        elif name == "fchs":
            s.fpu[:1] = [node("neg", top())]
        elif name in ("fsin", "fcos", "fsqrt", "fabs", "frndint"):
            s.fpu[:1] = [node(name[1:], top())]
        elif name == "fpatan":
            top(1)
            s.fpu[:2] = [node("atan", s.fpu[1], s.fpu[0])]
        elif name.startswith(("fcom", "fucom", "ftst")):
            out.append((a, "compare", top()))
            if name != "ftst":
                out.append((a, "compare", load(op) if "[" in op else top(regs[-1] if regs else 1)))
            for _ in range(name.count("p", 4)):
                s.fpu.pop(0)
        elif re.fullmatch(r"fi?(add|mul|subr?|divr?)p?", name):
            m = re.fullmatch(r"f(i?)(add|mul|sub|div)(r?)(p?)", name)
            if "[" in op:
                to, x, y = 0, top(), load(op)
                y = node("int", y) if m[1] else y
            elif m[4] or len(regs) == 2 and regs[0]:
                to = regs[0] if regs else 1
                x, y = top(to), top()
            else:
                to, x, y = 0, top(), top(regs[-1])
            s.fpu[to] = node(ARITH[m[2]], *((y, x) if m[3] else (x, y)))
            out.append((a, "", s.fpu[to]))
            if m[4]:
                s.fpu.pop(0)
        elif "xmm" in op:
            def value(o):
                if o in REGS:
                    v = s.regs.get(o)
                    return v if v and v[0] not in ("frame", "moved") else leaf("i")
                return load(o) if "[" in o else s.xmm.get(o, UNKNOWN)
            to = ops[0]
            m = re.fullmatch(r"(add|sub|mul|div)s[sd]", name)
            if m and "xmm" in to:
                s.xmm[to] = node(ARITH[m[1]], value(to), value(ops[1]))
                out.append((a, "", s.xmm[to]))
            elif name in ("comiss", "ucomiss", "comisd", "ucomisd"):
                out += [(a, "compare", value(to)), (a, "compare", value(ops[1]))]
            elif name in ("movss", "movsd", "movaps", "movups", "movd", "movapd", "movq", "movupd", "movdqa", "movlpd"):
                if "[" in to:
                    if name in ("movss", "movsd", "movd", "movq"):
                        store(to, value(ops[1]), a)
                    else:
                        (kind, at), _ = address(to)
                        for k in range(0, 16, 4):
                            s.slots.pop(at + k, None)
                elif "xmm" in to:
                    s.xmm[to] = value(ops[1])
                else:
                    s.regs[to] = value(ops[1])
            elif name in ("cvtsi2ss", "cvtsi2sd"):
                s.xmm[to] = node("int", value(ops[1]))
            elif name in ("cvtdq2ps", "cvtdq2pd"):
                s.xmm[to] = node("int", value(ops[1]))
            elif name in ("cvtss2sd", "cvtsd2ss", "cvtps2pd", "cvtpd2ps"):
                s.xmm[to] = value(ops[1])
            elif name in ("cvttss2si", "cvttsd2si"):
                out.append((a, "integer", value(ops[1])))
                s.regs.pop(to, None)
            elif name in ("sqrtss", "sqrtsd"):
                s.xmm[to] = node("sqrt", value(ops[1]))
            elif name in ("xorps", "xorpd", "pxor") and to == ops[1]:
                s.xmm[to] = ("const", 0.0)
            elif name in ("xorps", "xorpd") and "xmm" in to:
                s.xmm[to] = node("neg", value(to))
            elif name in ("andps", "andpd") and "xmm" in to:
                s.xmm[to] = node("abs", value(to))
            elif name in ("unpcklps", "unpcklpd"):
                pass
            elif "xmm" in to:
                s.xmm.pop(to, None)
        elif ops and ops[0] in REGS and name not in ("cmp", "test"):
            s.regs.pop(ops[0], None)
            if name == "cdq":
                s.regs.pop("edx", None)
    return out


@functools.lru_cache(None)
def canon(x):
    """(order of calculation, parts of the chain, factor that rounds nothing): exact steps, signs and powers of two, are left out"""
    k = x[0]
    if k == "leaf":
        return x[1], ((x[1], 1),), 1.0
    if k == "int":
        return "int", (("int", 1),), 1.0
    if k == "const":
        c = x[1]
        if c and math.isfinite(c):
            f, _ = math.frexp(c)
            if abs(f) == 0.5:
                return "1", (), c
            t = "%.7g" % abs(f)
            return t, ((t, 1),), c / abs(f)
        return "%g" % c, (("%g" % c, 1),), 1.0
    if k == "neg":
        t, f, c = canon(x[1])
        return t, f, -c
    if k in "*/" and len(k) == 1:
        (t, f, c), (u, g, d) = canon(x[1]), canon(x[2])
        if k == "*":
            if u == "1" or t == "1":
                return (t, f, c * d) if u == "1" else (u, g, c * d)
            return "(%s * %s)" % tuple(sorted((t, u))), tuple(sorted(f + g)), c * d
        if u == "1":
            return t, f, c / d
        return "(%s / %s)" % (t, u), tuple(sorted(f + tuple((n, -e) for n, e in g))), c / d if d else 1.0
    if k in "+-" and len(k) == 1:
        (t, f, c), (u, g, d) = canon(x[1]), canon(x[2])
        if k == "-":
            d = -d
        one = sorted([(t, c), (u, d)], key=lambda v: (v[0], -v[1]))
        scale = one[0][1] or 1.0
        text = "(%s)" % " + ".join(n if e == scale else "%g %s" % (e / scale, n) for n, e in one)
        terms = []
        for y, e in ((x[1], 1.0), (x[2], -1.0 if k == "-" else 1.0)):
            terms += [(n, e * v) for n, v in sums(y)]
        terms.sort(key=lambda v: (v[0], -v[1]))
        first = terms[0][1] or 1.0
        flat = "{%s}" % " + ".join(n if v == first else "%g %s" % (v / first, n) for n, v in terms)
        return text, ((flat, 1),), scale
    parts = [canon(y) for y in x[1:]]
    return "%s(%s)" % (k, ", ".join("%g %s" % (c, t) if c != 1 else t for t, _, c in parts)), \
        (("%s(%s)" % (k, ", ".join("%g %s" % (c, product(f)) if c != 1 else product(f) for _, f, c in parts)), 1),), 1.0


def product(f):
    return " * ".join(n if e == 1 else n + "^-1" for n, e in f) or "1"


@functools.lru_cache(None)
def sums(x):
    """the terms of a sum: (parts, factor)"""
    if x[0] == "neg":
        return tuple((n, -v) for n, v in sums(x[1]))
    if x[0] in ("+", "-"):
        return sums(x[1]) + tuple((n, -v if x[0] == "-" else v) for n, v in sums(x[2]))
    _, f, c = canon(x)
    return ((product(f), c),)


def formulas(found):
    """parts -> {order: address}, of all formulas and what they are made of"""
    d, seen = collections.defaultdict(dict), set()

    def walk(x, a):
        if x in seen or x[0] in ("leaf", "const"):
            return
        seen.add(x)
        for y in x[1:]:
            if isinstance(y, tuple):
                walk(y, a)
        if x[0] in ("+", "-", "*", "/"):
            t, f, _ = canon(x)
            d[product(f)].setdefault(t, a)
    for a, _, x in found:
        walk(x, a)
    return d


@functools.lru_cache(None)
def loose(x):
    """without the names of fields: both sides may reach them through other pointers"""
    if x[0] == "leaf":
        return ("leaf", "m") if x[1][0] in "+-" else x
    return x if x[0] in ("const", "int") else (x[0],) + tuple(loose(y) for y in x[1:])


def bounds(p):
    count = collections.Counter(n for _, n in p.rows)
    return {n: (a, b) for (a, n), (b, _) in zip(p.rows, p.rows[1:]) if a < p.end and count[n] == 1 and b - a < 0x8000}


def compare(exe_a, rows_a, exe_b, rows_b, functions):
    """([(function, address, our order, [retail's])], number of formulas in the same order)"""
    a, b, out, same = Program(exe_a, rows_a), Program(exe_b, rows_b), [], 0
    for n, at_a, at_b in functions:
        va, vb = values(a, *at_a), values(b, *at_b)
        x, y = formulas(va), formulas(vb)
        bad = []
        for key in x.keys() & y.keys():
            new = y[key].keys() - x[key].keys()
            same += not new
            bad += [(n, at, t, list(x[key])[:2]) for t, at in y[key].items() if t in new]
        known = {t for key in x.keys() & y.keys() for t in y[key]}
        rest = [(at, w, loose(t)) for at, w, t in vb if t[0] in ("+", "-", "*", "/") and canon(t)[0] not in known]
        x, y = formulas([(at, w, loose(t)) for at, w, t in va]), formulas(rest)
        for key in x.keys() & y.keys():
            new = y[key].keys() - x[key].keys()
            same += not new
            bad += [(n, at, t, list(x[key])[:2]) for t, at in y[key].items() if t in new]
        # only where it starts: not the formulas that contain another one of the list
        out += [q for q in bad if not any(o is not q and o[2] in q[2] for o in bad)]
    return out, same


def main():
    args = sys.argv[1:]
    name = next((x for x in args if os.path.exists(os.path.join(r.ROOT, "build", x, "Rayman3.map"))), "order")
    want = next((asm.current(x) for x in args if x != name), None)
    folder = os.path.join(r.ROOT, "build", name)
    text = open(os.path.join(folder, "Rayman3.map"), errors="replace").read()
    rows = sorted({int(a, 16): asm.current(s) for s, a in re.findall(r"(?m)^ 000[1-5]:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) ", text) if not s.startswith("$$")}.items())
    a, b = Program(open(os.path.join(run.RUN, "Rayman3.exe"), "rb").read(), asm.table(True)), Program(open(os.path.join(folder, "Rayman3.exe"), "rb").read(), rows)
    fa, fb = bounds(a), bounds(b)
    if want:
        for who, p, f in (("retail", a, fa), ("ours", b, fb)):
            print("##", who)
            for at, what, x in values(p, *f[want]):
                if not what:
                    continue
                t, _, c = canon(x)
                print("%x  %-12s %s%s" % (at, what, "%g " % c if c != 1 else "", t[:400]))
        return
    both = sorted(fa.keys() & fb.keys())
    with multiprocessing.Pool(4) as pool:
        found = pool.starmap(compare, [(a.exe, a.rows, b.exe, b.rows, [(n, fa[n], fb[n]) for n in both[i::4]]) for i in range(4)])
    out = sorted(x for one, _ in found for x in one)
    same, functions = sum(k for _, k in found), len({x[0] for x in out})
    out = ["%s\n    ours   %x %s\n%s" % (n, at, t, "\n".join("    retail %s" % q for q in retail)) for n, at, t, retail in out]
    open(os.path.join(r.REF, "order.txt"), "w").write("\n".join(out) + "\n")
    print("%d formulas in the same order, %d in another one, in %d functions: build/ref/order.txt" % (same, len(out), functions))


if __name__ == "__main__":
    main()
