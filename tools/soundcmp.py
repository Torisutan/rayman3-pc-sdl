"""soundcmp.py RETAIL OTHER ... : how loud the games are, left and right, in decibels, for every 30 pictures (half a second)

The folders are what wine.py leaves with R3_SOUND=1: sound-*.raw (44100 Hz, 16 bits, stereo) with the time each begins, and the time of every
picture in *.frames. All games show the same pictures, so the same picture should sound the same. The outputs may be late by different
times: every folder is moved to where it follows the first one best. Two runs of retail say how much is normal."""
import array
import glob
import math
import os
import re
import sys

RATE, PICTURES, FINE = 44100, 30, 100        # FINE: squares are summed up in steps of 1/100 s


def folder(path):
    """(times of the pictures in ms, {step: [left, right]}, highest sample, files)"""
    with open(glob.glob(os.path.join(path, "*.frames"))[0]) as f:
        times = [int(x) for x in re.findall(r" at (\d+)", f.read())]
    squares, high, used = {}, 0, 0
    for name in sorted(glob.glob(os.path.join(path, "*.raw"))):
        with open(name, "rb") as f:
            data = f.read()
        if not any(data):
            continue
        used += 1
        with open(name[:-4] + ".time") as f:
            begin = int(f.read()) * FINE // 1000
        a = array.array("h", data[:len(data) // 4 * 4])
        high = max(high, max(a), -min(a))
        n = RATE // FINE * 2
        for i in range(0, len(a) - n + 1, n):
            s = squares.setdefault(begin + i // n, [0.0, 0.0])
            for c in (0, 1):
                part = a[i + c:i + n:2]
                s[c] += sum(map(int.__mul__, part, part)) / len(part)
    return times, squares, high, used


def decibels(x):
    return 10 * math.log10(x / 32768 ** 2 + 1e-7)


def table(times, squares, shift):
    out = []
    for i in range(0, len(times) - PICTURES, PICTURES):
        steps = [squares.get(s, (0, 0)) for s in range(times[i] * FINE // 1000 + shift, max(times[i] * FINE // 1000 + 1, times[i + PICTURES] * FINE // 1000) + shift)]
        out.append([decibels(sum(s[c] for s in steps) / len(steps)) for c in (0, 1)])
    return out


def off(a, b):
    return sorted(abs(x[c] - y[c]) for x, y in zip(a, b) for c in (0, 1))


def main():
    games = [folder(p) for p in sys.argv[1:]]
    first = table(*games[0][:2], 0)
    tables = [first]
    for times, squares, _, _ in games[1:]:
        shift = min(range(-30, 31), key=lambda s: sum(off(first, table(times, squares, s))))
        tables.append(table(times, squares, shift))
        print("moved by %d ms" % (shift * 1000 // FINE), end="; ")
    print("highest sample", [g[2] for g in games], "outputs", [g[3] for g in games])
    if "-v" in os.environ.get("SOUNDCMP", ""):
        for i, row in enumerate(zip(*tables)):
            print("%5d " % (i * PICTURES + 1) + "   ".join("%6.1f %6.1f" % tuple(x) for x in row))
    for name, t in zip(sys.argv[2:], tables[1:]):
        d = off(first, t)
        whole = [decibels(sum(10 ** (x[c] / 10) for x in y for c in (0, 1)) / 2 / len(y) * 32768 ** 2) for y in (first, t)]
        print("%s: whole %.1f beside %.1f dB; half seconds differ by %.1f dB (middle), %.1f (nine of ten), %.1f (most)"
              % (name, whole[1], whole[0], d[len(d) // 2], d[len(d) * 9 // 10], d[-1]))


if __name__ == "__main__":
    main()
