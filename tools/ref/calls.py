"""calls.py FUNCTION|ADDRESS [BYTES] : every call of a function in the retail program: address, calling function, the bytes around it

For questions like: is this argument passed, is this result a float. BYTES before and after the call (default 14)."""
import bisect
import json
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def main():
    local = json.load(open(os.path.join(ROOT, "local.json")))
    ledger = json.load(open(os.path.join(local["decomp"], "docs", "ledger.json")))
    data = open(local["retail"], "rb").read()
    names = {int(k, 16): v["name"] for k, v in ledger.items()}
    order, want = sorted(names), sys.argv[1]
    around = int(sys.argv[2]) if len(sys.argv) > 2 else 14
    to = {a for a, n in names.items() if n == want}
    if not to:
        to = {int(want.replace("FUN_", ""), 16)}
    pe = struct.unpack_from("<I", data, 60)[0]
    section = pe + 24 + struct.unpack_from("<H", data, pe + 20)[0]
    _, rva, size, start = struct.unpack_from("<IIII", data, section + 8)
    for i in range(start, start + size - 5):
        if data[i] in (0xE8, 0xE9):
            a = 0x400000 + rva + i - start
            if a + 5 + struct.unpack_from("<i", data, i + 1)[0] in to:
                print("%08x %-4s in %s: %s [%s] %s" % (a, "call" if data[i] == 0xE8 else "jump", names[order[bisect.bisect(order, a) - 1]],
                      data[i - around:i].hex(" "), data[i:i + 5].hex(" "), data[i + 5:i + 5 + around].hex(" ")))


if __name__ == "__main__":
    main()
