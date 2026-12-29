"""symbols.py : retail address of every symbol of the import -> build/ref/symbols.tsv, conflicts.txt

At each relocation of a byte-exact function retail holds the final address: that names the address of the symbol the
source uses there. A symbol with two addresses, or an address with two names, is a mistake of the source and is listed.
The bytes outside the relocations are compared again here; a function that differs is left out.
Needs the retail exe and the decompilation's ledger (local.json: retail, decomp)."""
import collections
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link as r  # noqa: E402

LOCAL = json.load(open(os.path.join(r.ROOT, "local.json")))
DIR32, REL32 = 6, 20


class Exe:
    def __init__(self, path):
        d = self.data = open(path, "rb").read()
        pe = struct.unpack_from("<I", d, 60)[0]
        self.base = struct.unpack_from("<I", d, pe + 52)[0]
        first = pe + 24 + struct.unpack_from("<H", d, pe + 20)[0]
        self.sections = []      # name, start, virtual size, size in the file, place in the file
        for i in range(struct.unpack_from("<H", d, pe + 6)[0]):
            name, vsize, va, size, place = struct.unpack_from("<8sIIII", d, first + 40 * i)
            self.sections.append((name.strip(b"\0").decode(), self.base + va, vsize, size, place))

    def section(self, va):
        return next((s for s in self.sections if s[1] <= va < s[1] + max(s[2], s[3])), None)

    def read(self, va, n):
        """n bytes at an address; what the file does not hold is zero"""
        s = self.section(va)
        if not s:
            return b""
        o = va - s[1]
        return self.data[s[4] + o:s[4] + max(o, min(o + n, s[3]))].ljust(n, b"\0")


def coff(path):
    """sections [(name, bytes, relocations [(offset, symbol index, type)])], symbols {index: (name, value, section, type, class)}"""
    d = open(path, "rb").read()
    _, nsec, _, psym, nsym, opt, _ = struct.unpack_from("<HHIIIHH", d, 0)
    strings = psym + 18 * nsym

    def text(raw):
        if raw[:4] == b"\0\0\0\0":
            o = strings + struct.unpack_from("<I", raw, 4)[0]
            return d[o:d.index(b"\0", o)].decode("latin1")
        return raw.split(b"\0", 1)[0].decode("latin1")
    sections = []
    for i in range(nsec):
        name, _, _, size, raw, rel, _, nrel, _, flags = struct.unpack_from("<8sIIIIIIHHI", d, 20 + opt + 40 * i)
        body = bytes(size) if flags & 0x80 else d[raw:raw + size]
        sections.append((name.strip(b"\0").decode(), body, [struct.unpack_from("<IIH", d, rel + 10 * k) for k in range(nrel)]))
    symbols, i = {}, 0
    while i < nsym:
        value, sec, typ, cls, aux = struct.unpack_from("<ihHBB", d, psym + 18 * i + 8)
        symbols[i] = (text(d[psym + 18 * i:psym + 18 * i + 8]), value, sec, typ, cls)
        i += 1 + aux
    return sections, symbols


def plain(sym):
    """the ledger's name of a function symbol"""
    if sym.startswith("?"):
        m = re.match(r"\?\?([0-9A-Z]|_[A-Z])((?:[^@]+@)+)@|\?([^@?]+)@((?:[^@]+@)*)@", sym)
        if m and m.group(3):
            return "::".join([x for x in m.group(4).split("@") if x][::-1] + [m.group(3)])
        return sym
    return re.sub(r"@\d+$", "", sym[1:] if sym[:1] in "_@" else sym)


def main():
    exe = Exe(LOCAL["retail"])
    ledger = json.load(open(os.path.join(LOCAL["decomp"], "docs", "ledger.json")))
    todo = collections.defaultdict(list)
    for va, f in ledger.items():
        todo[f["src"].split("/src/", 1)[-1].replace("\\", "/").lower()].append((int(va, 16), f))
    found = collections.defaultdict(collections.Counter)    # (object or "", symbol) -> addresses
    where = collections.defaultdict(set)
    lost, differ, exact = [], [], 0
    for rel, obj, _ in r.objects():
        rel = rel.replace("\\", "/")
        todo_here = todo.pop(rel.lower(), [])
        if not obj or not todo_here:
            continue
        sections, symbols = coff(obj)
        by_name = collections.defaultdict(list)
        for s in symbols.values():
            if 0 < s[2] <= len(sections) and s[3] == 0x20:
                by_name[plain(s[0])].append(s)
                by_name[s[0]].append(s)
        for va, f in todo_here:
            hits = []
            cands = by_name.get(f["name"]) or []
            for s in {c[0]: c for c in cands}.values():
                body, rels = sections[s[2] - 1][1:]
                body = body[s[1]:s[1] + f["len"]]
                rels = [x for x in rels if s[1] <= x[0] < s[1] + f["len"]]
                masked = bytearray(body)
                there = bytearray(exe.read(va, len(body)))
                for o, _, _ in rels:
                    masked[o - s[1]:o - s[1] + 4] = there[o - s[1]:o - s[1] + 4]
                if len(body) >= f["len"] - 3 and masked == there:
                    hits.append((s, body, rels, there))
            if not cands:
                lost.append((va, f["name"], rel))
            if not hits:
                if cands:
                    differ.append((va, f["name"], rel))
                continue
            exact += 1
            s, body, rels, there = hits[0]
            found["" if s[4] == 2 else rel, s[0]][va] += 1000
            for o, idx, typ in rels:
                name, value, sec, _, cls = symbols[idx]
                o -= s[1]
                add, now = (struct.unpack_from("<i", x, o)[0] for x in (body, there))
                if typ == DIR32:
                    at = now - add & 0xFFFFFFFF
                elif typ == REL32:
                    at = va + o + 4 + now - add & 0xFFFFFFFF
                else:
                    continue
                # a jump table's label or a section's own symbol is no name
                if cls == 3 and (name.startswith(".") or name.startswith("$L")) or cls == 6:
                    continue
                key = ("" if cls == 2 else rel, name)
                found[key][at] += 1
                where[key, at].add(f["name"])
    names = collections.defaultdict(set)
    with open(os.path.join(r.REF, "symbols.tsv"), "w") as out:
        for (rel, name), at in sorted(found.items(), key=lambda x: x[1].most_common(1)[0][0]):
            a, n = at.most_common(1)[0]
            sec = exe.section(a)
            kind = "?" if not sec else "zero" if sec[0] == ".data" and a >= sec[1] + sec[3] else sec[0]
            out.write("%08x\t%s\t%s\t%s\t%d\n" % (a, kind, name, rel, n))
            for a in at:
                names[a].add((name, rel))
    split = {k: v for k, v in found.items() if len(v) > 1}
    merge = {a: n for a, n in names.items() if len({x[0] for x in n}) > 1 and not any("??_C@" in x[0] or "__real" in x[0] for x in n)}
    with open(os.path.join(r.REF, "conflicts.txt"), "w") as out:
        out.write("one name, several addresses\n")
        for (rel, name), at in sorted(split.items()):
            out.write("%s %s\n" % (name, rel))
            for a, n in at.most_common():
                out.write("    %08x %5d  %s\n" % (a, n, " ".join(sorted(where[(rel, name), a])[:4])))
        out.write("\none address, several names\n")
        for a, n in sorted(merge.items()):
            out.write("%08x %s\n" % (a, " | ".join(sorted("%s%s" % (x, " (%s)" % y if y else "") for x, y in n))))
        out.write("\nin the ledger, not in the object\n" + "".join("%08x %s %s\n" % x for x in lost))
        out.write("\nnot exact here\n" + "".join("%08x %s %s\n" % x for x in differ))
        out.write("\nledger files without an object\n" + "".join("%s\n" % x for x in todo))
    print("%d functions in the ledger: %d exact, %d not found in the object, %d differ, %d in files not compiled"
          % (len(ledger), exact, len(lost), len(differ), sum(map(len, todo.values()))))
    print("%d symbols with an address; %d names with several addresses, %d addresses with several names"
          % (len(found), len(split), len(merge)))
    missing = [x.split("\t")[0] for x in open(os.path.join(r.REF, "undefined.txt"))]
    known = {n for (_, n) in found}
    bare = [re.sub(r"^.*\((\S+)\)$", r"\1", m) for m in missing]
    print("undefined in the probe link: %d, now with an address %d" % (len(bare), sum(b in known for b in bare)))


if __name__ == "__main__":
    main()
