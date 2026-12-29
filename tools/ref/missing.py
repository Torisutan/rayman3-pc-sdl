"""missing.py DECOMP [SIBLING] : sorts build/ref/undefined.txt (link.py) by what has to be done -> build/ref/missing.txt

DECOMP: checkout of rayman3-pc-decomp (its ledger and report); SIBLING: a port of a sister game (raymanm-pc-sdl), to look for
bodies of the same name. A body found there is a lead, not a proof: the two games differ."""
import collections
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REF = os.path.join(ROOT, "build", "ref")
SYSTEM = re.compile(r"^_?(D3DX|Direct3D|DirectInput|DirectSound|DS3DALG|GUID_|IID_|CLSID_|DXTrace|Bink|Mss|c_df)|@\d+$")
MAPLAY = re.compile(r"\b(Header|Ibitstream|Obuffer|LayerIII_Decoder|Subband\w*|SynthesisFilter|Crc16)\b::")


def tree(d):
    out = {}
    for sub in ("src", "include"):
        for r, _, fs in os.walk(os.path.join(d, sub)):
            for f in fs:
                p = os.path.join(r, f)
                text = open(p, encoding="latin1").read()
                out[os.path.relpath(p, d).replace("\\", "/")] = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
    return out


def bodies(files):
    """name -> files with a definition (a parameter list followed by a brace) or a macro"""
    found = collections.defaultdict(set)
    for f, text in files.items():
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\([^;{}()]*(?:\([^;{}()]*\)[^;{}()]*)*\)\s*(?:const\s*)?(?::[^;{}]*)?\{", text):
            found[m[1]].add(f)
        for m in re.finditer(r"(?m)^\s*#\s*define\s+(\w+)", text):
            found[m[1]].add(f + " (macro)")
    return found


def main():
    decomp = sys.argv[1]
    ledger = json.load(open(os.path.join(decomp, "docs", "ledger.json")))
    absent = {}
    for u in json.load(open(os.path.join(decomp, "docs", "progress", "report.json")))["units"]:
        for f in u.get("functions", []):
            if float(f.get("fuzzyMatchPercent", 0)) < 100:
                absent["%08x" % int(f["address"])] = int(f["size"])
    own = bodies(tree(ROOT))
    sib = bodies(tree(sys.argv[2])) if len(sys.argv) > 2 else {}
    kinds = collections.defaultdict(list)
    for line in open(os.path.join(REF, "undefined.txt")):
        sym, users = line.rstrip("\n").split("\t")
        cpp = "(?" in sym
        name = re.search(r"([~\w]+)\(", sym)[1] if cpp and "(" in sym.split("(?")[0] else re.sub(r"^_|@\d+$", "", sym)
        a = re.match(r"FUN_([0-9a-f]{8})$", name)
        if MAPLAY.search(sym):
            kind, note = "1 maplay (MPEG audio, third party)", ""
        elif SYSTEM.search(sym) and not a and name not in own and not name.startswith("GAM_"):
            kind, note = "2 system library", ""
        elif a and a[1] in ledger:
            kind, note = "3 known under another name", ledger[a[1]]["name"] + " " + ledger[a[1]]["src"]
        elif a and a[1] in absent:
            kind, note = "4 no body in the decompilation", "%d bytes" % absent[a[1]]
        elif name in own:
            kind, note = "5 defined here, but not visible to the user (static, inline, macro, C against C++)", " ".join(sorted(own[name])[:3])
        elif name in sib:
            kind, note = "6 body in the sister game", " ".join(sorted(sib[name])[:3])
        else:
            kind, note = "7 nowhere", ""
        kinds[kind].append("%s | %s | %s" % (sym if cpp else name, note, users))
    with open(os.path.join(REF, "missing.txt"), "w") as f:
        for k in sorted(kinds):
            f.write("\n## %s: %d\n%s\n" % (k, len(kinds[k]), "\n".join(kinds[k])))
            print("%4d  %s" % (len(kinds[k]), k))


if __name__ == "__main__":
    main()
