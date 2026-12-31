"""soundlag.py FIRST SECOND [MS] : folders of wine.py or lnxrun.py with sound. For every 4 s (or MS) of the first recording, how much later the same
sound comes in the second and how alike the waveforms are (1: the same). Music runs on real time: where a program loads faster, it is ahead"""
import sys, glob, os, numpy as np
R = 11025
def load(d):
    f = glob.glob(d + "/*.frames")[0]; t = [int(x.split()[-1]) for x in open(f)]; out = np.zeros(((t[-1] - t[0]) // 1000 + 8) * R)
    for n in sorted(glob.glob(d + "/*.raw")):
        a = np.fromfile(n, np.int16); a = a[:len(a) // 8 * 8].reshape(-1, 8).mean(1); b = (int(open(n[:-4] + ".time").read()) - t[0]) * R // 1000
        if b < 0: a = a[-b:]; b = 0
        a = a[:len(out) - b]; out[b:b + len(a)] += a
    return out, t
(a, ta), (b, tb) = load(sys.argv[1]), load(sys.argv[2]); W, S = R * int((sys.argv + [4000])[3]) // 1000, 5 * R
for s in range(0, min(len(a), len(b)) - W, W):
    x = a[s:s + W]; lo = max(0, s - S); y = b[lo:s + W + S]
    if x.std() < 20: print("%5.1f s silent" % (s / R)); continue
    n = 1 << (len(y) + W).bit_length(); c = np.fft.irfft(np.fft.rfft(y, n) * np.conj(np.fft.rfft(x, n)), n)[:len(y) - W + 1]
    e = np.cumsum(np.concatenate([[0], y * y])); e = np.sqrt(np.maximum(e[W:] - e[:-W], 1) * (x * x).sum()); c = c / e[:len(c)]; i = int(c.argmax())
    pic = next((k for k, v in enumerate(ta) if (v - ta[0]) * R // 1000 >= s), 0); print("%5.1f s picture %4d  later by %5d ms  alike %.3f  loudness %.1f dB" % (s / R, pic + 1, (i + lo - s) * 1000 // R, c[i], 20 * np.log10(max(y[i:i + W].std(), 1) / x.std())))
