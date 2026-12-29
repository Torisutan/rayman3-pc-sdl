"""data.py : initial values of the import's globals against retail -> build/ref/data.txt

Addresses come from symbols.py. Each variable is compared from its start to the next symbol of its section. A pointer
counts as equal when it leads to the retail address of the symbol it names. A variable without a value in the source
(.bss, common) must be zero in retail. Retail data behind a variable that no symbol of the source covers goes to
build/ref/gaps.txt: an array the source cuts short, or a variable it does not have. Strings and constants of the compiler are left out: the ledger's check has them."""
import collections
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link as r  # noqa: E402
import symbols as y  # noqa: E402


SERIES = bytes.fromhex("d31742cefbffdf3f0000803f0000803f")


def gaps(exe, at, cover):
    sec = next(x for x in exe.sections if x[0] == ".data")
    known = sorted({a for a in at.values() if sec[1] <= a < sec[1] + sec[3]} | {sec[1] + sec[3]})
    found = []
    for va, end, name, rel in cover:
        if not sec[1] <= va < sec[1] + sec[3]:
            continue
        stop = min(a for a in known if a > va)
        rest = exe.read(end, max(0, stop - end))
        i = rest.find(SERIES)       # unused constants every file has from a header
        rest = rest[:i] if i >= 0 else rest
        if any(rest):
            n = len(rest.rstrip(b"\0"))
            found.append((va, name, rel, end - va, n, rest[:32].hex(" ", 4)))
    with open(os.path.join(r.REF, "gaps.txt"), "w") as out:
        out.write("address name file | bytes in the source, more in retail up to the next known symbol | first bytes\n")
        for x in sorted(set(found)):
            out.write("%08x %s %s | %d, %d | %s\n" % x)
    print("%5d variables with more data behind them in retail" % len(set(found)))


def main():
    exe = y.Exe(y.LOCAL["retail"])
    at = {}
    for line in open(os.path.join(r.REF, "symbols.tsv")):
        va, _, name, rel, _ = line.rstrip("\n").split("\t")
        at[rel, name] = int(va, 16)
    count, bad, seen = collections.Counter(), [], set()
    cover = []      # address, end, name, file: what the source has
    for rel, obj, _ in r.objects():
        rel = rel.replace("\\", "/")
        sections, syms = y.coff(obj)
        starts = collections.defaultdict(set)
        for name, value, sec, typ, cls in syms.values():
            if sec > 0 and not (name.startswith(".") and cls == 3):
                starts[sec].add(value)
        for name, value, sec, typ, cls in syms.values():
            common = sec == 0 and value > 0 and cls == 2
            if typ == 0x20 or cls not in (2, 3) or name.startswith((".", "??_C@", "__real", "$")) or not (sec > 0 or common):
                continue
            key = ("" if cls == 2 else rel, name)
            if sec > 0 and not sections[sec - 1][0].startswith((".data", ".bss", ".rdata")):
                continue
            if key in seen:
                continue
            seen.add(key)
            if key not in at:
                count["no address known"] += 1
                continue
            va = at[key]
            if common:
                body, rels = bytes(value), []
            else:
                whole, rels = sections[sec - 1][1:]
                end = min([s for s in starts[sec] if s > value] + [len(whole)])
                body, rels = whole[value:end], [x for x in rels if value <= x[0] < end]
            now = exe.read(va, len(body))
            cover.append((va, va + len(body), name, rel))
            a, b, note = bytearray(body), bytearray(now), []
            for o, idx, _ in rels:
                o -= value
                t = syms[idx]
                want = at.get(("" if t[4] == 2 else rel, t[0]))
                add, have = struct.unpack_from("<I", body, o)[0], struct.unpack_from("<I", now, o)[0]
                if want is not None and want + add != have:
                    note.append("+%x points to %08x, %s is %08x" % (o, have, t[0], want))
                a[o:o + 4] = b[o:o + 4] = b"\0\0\0\0"
            kind = "zero in the source" if common or not any(body) and not rels else "has a value"
            diff = [i for i in range(len(a)) if a[i] != b[i]]
            # the last bytes may be padding before the next symbol of the source, where retail has another variable
            if diff and not note and diff[0] >= len(a) - 7 and not any(a[diff[0] & ~3:]):
                count[kind + ", equal but for zeros at the end (padding)"] += 1
                bad.append((va, "padding?", name, rel, len(body), len(diff), diff[0], a[-8:].hex(), b[-8:].hex(), ""))
            elif diff or note:
                count[kind + ", differs"] += 1
                i = diff[0] & ~3 if diff else 0
                bad.append((va, kind, name, rel, len(body), len(diff), i, a[i:i + 8].hex(), b[i:i + 8].hex(), "; ".join(note[:3])))
            else:
                count[kind + ", equal"] += 1
    gaps(exe, at, cover)
    with open(os.path.join(r.REF, "data.txt"), "w") as out:
        out.write("address kind | name file size, bytes differing, first at, source, retail\n")
        for x in sorted(bad):
            out.write("%08x %s | %s %s %d, %d, +%x, %s, %s %s\n" % x)
    for k, n in sorted(count.items()):
        print("%5d %s" % (n, k))


if __name__ == "__main__":
    main()
