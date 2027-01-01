"""make_icon.py OUT.ico | OUT.png : the port's icon, drawn here, so the repository holds no picture of it; .png: 256 pixels, for the Linux packages

A red hood with its cords over purple cloth, and a white 3. From rayman2-pc-sdl, which has the hero's ring and scarf."""
import math
import struct
import sys
import zlib

SIZES = (16, 32, 48, 256)
SUPERSAMPLE = 3
PURPLE_HI, PURPLE, PURPLE_LO = (0x8E, 0x3A, 0xC4), (0x5E, 0x22, 0x96), (0x30, 0x10, 0x58)
WHITE, WHITE_LO = (0xFF, 0xFB, 0xF2), (0xD6, 0xC8, 0xC0)
RED_HI, RED, RED_LO = (0xFF, 0x6A, 0x32), (0xE2, 0x3A, 0x1C), (0x8C, 0x16, 0x10)
SHADOW = (0x18, 0x04, 0x28)


def cover(d):
    """Coverage of a sample whose centre lies d samples inside an edge (box filter, 1 sample wide)."""
    return min(1.0, max(0.0, d + 0.5))


def mix(a, b, t):
    t = min(1.0, max(0.0, t))
    return [a[i] + (b[i] - a[i]) * t for i in range(3)]


def over(dst, src, a):
    """Paint colour src with coverage a over dst = (rgb, alpha), straight alpha."""
    rgb, da = dst
    oa = a + da * (1 - a)
    if oa <= 0:
        return [0, 0, 0], 0.0
    return [(src[i] * a + rgb[i] * da * (1 - a)) / oa for i in range(3)], oa


# signed distances: negative inside, units of the image side ---------------------------------------
def sd_tile(u, v, h=0.47, r=0.20):
    qx, qy = abs(u) - (h - r), abs(v) - (h - r)
    return math.hypot(max(qx, 0.0), max(qy, 0.0)) + min(max(qx, qy), 0.0) - r


def sd_arc(u, v, cy, r, w, inner):
    """one bow of the 3: a round band open to the left, round ends; inner: -1 or 1, the side where it meets the other bow"""
    v = (v - cy) * inner
    if u < 0 and v > -u * -0.75:        # from the middle stroke to the outer end
        return min(math.hypot(u, v - r), math.hypot(u + 0.8 * r, v + 0.6 * r)) - w
    return abs(math.hypot(u, v) - r) - w


def sd_three(u, v):
    return min(sd_arc(u, v, -0.035, 0.105, 0.042, 1), sd_arc(u, v, 0.205, 0.135, 0.046, -1))


def sd_hood(u, v):
    """the hood across the top and its two cords with their ends"""
    d = math.hypot(u, v + 0.86)
    hood = max(0.50 - d, d - 0.66)
    cords = math.inf
    for side in (-1, 1):
        x = u - side * (0.315 + 0.02 * math.sin(v * 14))
        cords = min(cords, max(abs(x) - 0.018, abs(v + 0.11) - 0.17), math.hypot(x, v - 0.08) - 0.036)
    return min(hood, cords)


# layers ------------------------------------------------------------------------------------------
def shadow(px, d, soft=0.035, strength=0.35):
    return over(px, SHADOW, max(0.0, 1 - max(d, 0.0) / soft) * strength)


def sample(u, v, n):
    """RGBA at (u, v), centre 0 and edges +-0.5, for an image n samples wide."""
    t = math.hypot(u + 0.25, v + 0.35)          # the cloth, lit from the upper left, darker towards the rim
    rgb = mix(PURPLE_HI, PURPLE, t * 1.6) if t < 0.6 else mix(PURPLE, PURPLE_LO, (t - 0.6) / 0.5)
    tile = sd_tile(u, v)
    px = (mix(PURPLE_LO, rgb, min(1.0, -tile / 0.06) * 0.5 + 0.5), cover(-tile * n))
    px = shadow(px, sd_hood(u - 0.01, v - 0.02))
    d = sd_hood(u, v)
    rgb = mix(RED_LO, RED, 0.35 + 0.65 * min(1.0, -d / 0.05))
    px = over(px, mix(rgb, RED_HI, (0.5 + 0.5 * math.sin((v - u * 0.3) * 70)) * 0.4), cover(-d * n))
    px = shadow(px, sd_three(u - 0.014, v - 0.02))
    px = over(px, mix(WHITE, WHITE_LO, (u * 0.7 + v * 0.9) * 1.6 + 0.2), cover(-sd_three(u, v) * n))
    return px[0], min(px[1], cover(-tile * n))


def pixel(x, y, n):
    """RGBA at pixel (x, y) of an n x n image, SUPERSAMPLE^2 samples per pixel."""
    ss, acc = SUPERSAMPLE, [0.0] * 4
    for j in range(ss):
        for i in range(ss):
            rgb, a = sample((x + (i + 0.5) / ss) / n - 0.5, (y + (j + 0.5) / ss) / n - 0.5, n * ss)
            for k in range(3):
                acc[k] += rgb[k] * a
            acc[3] += a
    rgb = [acc[k] / acc[3] if acc[3] else 0.0 for k in range(3)]
    return bytes([int(c + 0.5) for c in rgb] + [int(acc[3] / (ss * ss) * 255 + 0.5)])


def png(n):
    raw = b"".join(b"\0" + b"".join(pixel(x, y, n) for x in range(n)) for y in range(n))

    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", n, n, 8, 6, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


def ico():
    images = [png(n) for n in SIZES]
    out = struct.pack("<HHH", 0, 1, len(images))
    offset = 6 + 16 * len(images)
    for n, img in zip(SIZES, images):
        out += struct.pack("<BBBBHHII", n % 256, n % 256, 0, 0, 1, 32, len(img), offset)
        offset += len(img)
    return out + b"".join(images)


if __name__ == "__main__":
    with open(sys.argv[1], "wb") as f:
        f.write(png(SIZES[-1]) if sys.argv[1].lower().endswith(".png") else ico())
