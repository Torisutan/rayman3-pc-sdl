"""run.py [retail] [SECONDS] [SHOTS] : the game, built with the original's compiler, for SECONDS (20) -> build/ref/run/ours.log or Rayman3.log

Builds the working tree (or takes the retail program), puts it beside a copy of the game's data in build/ref/run (the retail folder
is only read) and starts it in a window that is never shown and never takes the focus, see run.c; R3_VISIBLE=1 shows it.
It is muted, and videos are skipped.
R3_WATCH=a variable or an address: every write to it goes to the log.
R3_MODE="0 - 1280 x 720 x 32": that screen in place of 800 x 600, the port only.
R3_LEVEL=a folder of GAMEDATABIN: a new game starts there.
R3_RENDERER=OpenGL3 or Vulkan: the port draws with that driver, the graphics card is the real one.
msvc: the port as tools/build.py made it in build/msvc; R3_PORT=NAME: in build/NAME. msvc1, msvc2, ...: the same under this name, to run several at once.
SHOTS: a picture every so many frames, as PNG. Addresses in the log get the names of the functions."""
import _winapi
import bisect
import concurrent.futures as cf
import filecmp
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link as r  # noqa: E402
import names as n  # noqa: E402
import same  # noqa: E402
sys.path.insert(0, os.path.join(r.ROOT, "tools"))
import build as b  # noqa: E402

RUN = os.path.join(r.REF, "run")
INI = """[Rayman3]
Gli_Mode=0 - 800 x 600 x 32
Adapter=0
Identifier=00000000-0000-0000-0000-000000000000
Language=English
TexturesFile=Tex32_1.cnt
VignettesFile=Vignette.cnt
TnL=1
TriLinear=1
TexturesCompressed=1
TexturesMem=Agp
SoundOnHD=1
Complete=1
[Rayman Arena]
Video_AutoAdjustQuality=0
Video_RealQuality=0
Video_BPP=32
"""


def build():
    """RUN/ours.exe and ours.map of the working tree"""
    src = sorted(p for p in n.files(r.ROOT) if "\\src\\" in p and p.lower().endswith((".c", ".cpp")))
    os.makedirs(same.CACHE, exist_ok=True)
    with cf.ThreadPoolExecutor(6) as ex:
        objs = list(ex.map(lambda p: same.object_(r.ROOT, p), src))
    bad = [(s, e) for s, (o, e) in zip(src, objs) if not o]
    for e in sorted({e for _, e in bad})[:10]:
        print(e)
    if bad:
        sys.exit("%d files do not compile" % len(bad))
    objs = [o for o, _ in objs]
    key = hashlib.sha1("\n".join(objs).encode()).hexdigest()
    exe, kept = os.path.join(RUN, "ours.exe"), os.path.join(RUN, "ours.key")
    if os.path.exists(exe) and os.path.exists(kept) and open(kept).read() == key:
        return exe
    code, log = r.link_(objs + [aliases()], exe, os.path.join(RUN, "ours.map"))
    lines = [x for x in log.splitlines() if "error" in x]
    print("\n".join(lines[:15]))
    if code or lines:
        sys.exit("%d link errors" % len(lines))
    open(kept, "w").write(key)
    return exe


def port(name="msvc", which="msvc"):
    """RUN/WHICH.exe and WHICH.map: the port that tools/build.py made in build/NAME"""
    for end in (".exe", ".map"):
        shutil.copy2(os.path.join(r.ROOT, "build", name, "Rayman3" + end), os.path.join(RUN, which + end))
    cache = open(os.path.join(r.ROOT, "build", name, "CMakeCache.txt"), encoding="utf-8").read()
    if "R3_SANITIZE:BOOL=ON" in cache:
        shutil.copy2(os.path.join(os.path.dirname(r.LOCAL["retail"]), "binkw32.dll"), RUN)
        compiler = re.search(r"(?m)^CMAKE_LINKER:\w+=(.+)$", cache)[1]
        shutil.copy2(os.path.join(os.path.dirname(compiler), "clang_rt.asan_dynamic-i386.dll"), RUN)
        # Bink's own address is the one of AddressSanitizer's table
        subprocess.run([os.path.join(os.path.dirname(compiler), "editbin.exe"), "/nologo", "/rebase:base=0x60000000", os.path.join(RUN, "binkw32.dll")],
                       env=dict(os.environ, PATH=os.path.dirname(compiler)), check=True)


def aliases():
    """object with the old names the third-party libraries were built with, each a jump to the new one"""
    c = os.path.join(RUN, "alias.c")
    text = open(os.path.join(r.ROOT, "tools", "ref", "libs.py")).read()
    names = [(old, n.table()[old]) for old in sorted(set(re.findall(r"FUN_[0-9a-f]{8}", text))) if old in n.table()]
    open(c, "w").write("".join("void %s(void);\n__declspec(naked) void %s(void) { __asm jmp %s }\n" % (new, old, new) for old, new in names))
    subprocess.run([os.path.join(r.BIN, "CL.EXE"), "/nologo", "/c", "/Fo" + c[:-1] + "obj", c], env=r.ENV, capture_output=True, check=True)
    return c[:-1] + "obj"


def is64(exe):
    """whether the program has 64 bits"""
    with open(exe, "rb") as f:
        head = f.read(4096)
    return struct.unpack_from("<H", head, struct.unpack_from("<I", head, 60)[0] + 4)[0] == 0x8664


def tools(bits=32):
    """run.exe and run.dll, for 64 bits run64.exe and run64.dll, built when run.c changed"""
    c, out, more = os.path.join(r.ROOT, "tools", "ref", "run.c"), [], "64" if bits == 64 else ""
    for name, flags in (("run%s.exe" % more, []), ("run%s.dll" % more, ["/LD", "/DRUN_DLL"])):
        path = os.path.join(RUN, name)
        out.append(path)
        if not os.path.exists(path) or os.path.getmtime(path) < os.path.getmtime(c):
            env = b.environment(64) if bits == 64 else r.ENV
            cl = shutil.which("cl.exe", path=next(v for k, v in env.items() if k.upper() == "PATH")) if bits == 64 else os.path.join(r.BIN, "CL.EXE")
            p = subprocess.run([cl, "/nologo", "/O2", *flags, "/Fo" + path + ".obj", "/Fe" + path, c, "user32.lib", "gdi32.lib"],
                               env=env, capture_output=True, text=True, errors="replace")
            if p.returncode:
                sys.exit(p.stdout)
    return out


def folder():
    os.makedirs(os.path.join(RUN, "UbiSoft"), exist_ok=True)
    retail = os.path.dirname(r.LOCAL["retail"])
    for d in ("Gamedatabin", "videos", "Drivers"):
        if not os.path.isdir(os.path.join(RUN, d)):
            shutil.copytree(os.path.join(retail, d), os.path.join(RUN, d + ".part"), dirs_exist_ok=True)
            os.rename(os.path.join(RUN, d + ".part"), os.path.join(RUN, d))
    for f in ("binkw32.dll", "Rayman3.exe"):
        if not os.path.exists(os.path.join(RUN, f)):
            shutil.copy2(os.path.join(retail, f), RUN)
    ini, wanted = os.path.join(RUN, "UbiSoft", "Ubi.ini"), INI
    renderer = os.environ.get("R3_RENDERER", "Direct3D8")       # the calls of Direct3D are compared with retail's; "default": what the port takes by itself
    if renderer != "default":
        wanted = INI.replace("[Rayman3]\n", "[Rayman3]\nRenderer=%s\n" % renderer, 1)
    if not os.path.exists(ini) or open(ini).read() != wanted:
        open(ini, "w").write(wanted)


def png(bmp):
    data = open(bmp, "rb").read()
    w, h = struct.unpack_from("<ii", data, 18)
    h = -h
    raw = bytearray()
    for y in range(h):
        line = data[54 + y * w * 4:54 + (y + 1) * w * 4]
        rgb = bytearray(w * 3)
        rgb[0::3], rgb[1::3], rgb[2::3] = line[2::4], line[1::4], line[0::4]
        raw += b"\0" + rgb

    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    open(bmp[:-3] + "png", "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
                                       + chunk(b"IDAT", zlib.compress(bytes(raw), 6)) + chunk(b"IEND", b""))
    os.remove(bmp)


def addresses(retail, name="ours"):
    """[(address, name)] in order"""
    if retail:
        rows = [x.rstrip("\n").split("\t") for x in open(os.path.join(r.REF, "symbols.tsv"), encoding="utf-8")]
        new = n.table()
        return sorted((int(x[0], 16), "_" + new.get(x[2][1:], x[2][1:]) if x[2][:1] == "_" else x[2]) for x in rows if re.fullmatch(r"(0x)?[0-9a-f]{8}", x[0]))
    text = open(os.path.join(RUN, name + ".map"), errors="replace").read()
    return sorted((int(a, 16), s) for s, a in re.findall(r"(?m)^ 000[1-5]:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}|[0-9a-f]{16}) ", text))


def video(which):
    """what run.c replaces in the port instead of Bink's functions: "ADDRESS,ADDRESS", nothing for the other programs"""
    table = {s: a for a, s in reversed(addresses(which == "Rayman3", which))}
    names = ("VID_fn_iGetNbPicturesDue", "INO_fn_bIsKeyDown", "GLI_VK_fn_p_stGetShownPicture", "GLI_fn_vFreePicture")
    found = [table.get("_" + x) or table.get(x) for x in names]         # without the line in front: 64 bits
    return ",".join("%08x" % x for x in found if x) if found[0] else ""


def home(name):
    """the folder a program runs in: links to the data, and saved games of its own, none at the start (R3_SAVES keeps them)"""
    path = os.path.join(RUN, "home-" + name)
    os.makedirs(path, exist_ok=True)
    for d in ("Gamedatabin", "videos", "Drivers"):
        if not os.path.isdir(os.path.join(path, d)):
            _winapi.CreateJunction(os.path.join(RUN, d), os.path.join(path, d))
    saves = os.path.join(path, "GAMEDATA", "SaveGame")
    if os.path.isdir(saves) and not os.environ.get("R3_SAVES"):
        for f in os.listdir(saves):
            os.remove(os.path.join(saves, f))
        os.rmdir(saves)
    user = os.path.join(path, "user")
    if os.path.isdir(user) and not os.environ.get("R3_SAVES"):
        shutil.rmtree(user)
    if os.environ.get("R3_MODE") and not os.path.exists(os.path.join(user, "Ubi.ini")):
        os.makedirs(user, exist_ok=True)
        with open(os.path.join(RUN, "UbiSoft", "Ubi.ini")) as f, open(os.path.join(user, "Ubi.ini"), "w") as to:
            text = re.sub("(?m)^Gli_Mode=.*$", "Gli_Mode=" + os.environ["R3_MODE"], f.read())
            if os.environ.get("R3_RENDERER", "default") != "default":       # another run may just have written its own
                text = re.sub("(?m)^Renderer=.*$", "Renderer=" + os.environ["R3_RENDERER"], text)
            to.write(text)
    return path


def main():
    args = sys.argv[1:]
    which = next((x for x in args if x in ("ours", "again", "Rayman3") or re.fullmatch(r"msvc\d*", x)), "Rayman3" if "retail" in args else "ours")
    retail = which == "Rayman3"
    numbers = [x for x in args if x.isdigit()] + ["20", "0"][len([x for x in args if x.isdigit()]):]
    folder()
    if which[:4] == "msvc":     # never an older copy; the same one stays, another program may be using the folder
        made, there = os.path.join(r.ROOT, "build", os.environ.get("R3_PORT", "msvc"), "Rayman3.exe"), os.path.join(RUN, which + ".exe")
        if not os.path.exists(there) or not filecmp.cmp(made, there, shallow=False):
            port(os.environ.get("R3_PORT", "msvc"), which)
    exe = build() if which == "ours" and "again" not in args and not os.environ.get("R3_FRAMES") else os.path.join(RUN, which + ".exe")
    launcher, dll = tools(64 if is64(exe) else 32)
    base = os.path.basename(exe)[:-4]
    for f in os.listdir(RUN):
        if f == base + ".log" or f.startswith(base + ".asan") or re.fullmatch(base + r"_\d+\.(bmp|png)", f):
            os.remove(os.path.join(RUN, f))
    for option in ("R3_WATCH", "R3_CALLS"):
        what = os.environ.get(option)
        if what:
            table = {s: a for a, s in reversed(addresses(retail, which))}
            os.environ[option] = ",".join(x if re.fullmatch("[0-9a-f]{8,9}", x) else "%08x" % (table.get("_" + x) or table[x]) for x in what.split(","))
    if os.environ.get("R3_LEVEL"):
        os.environ["R3_LEVEL"] = "%08x:%s" % (next(a for a, s in addresses(retail, which) if s in ("g_aMapName", "_g_aMapName")), os.environ["R3_LEVEL"])
    os.environ["R3_VIDEO"] = video(which)
    if b"clang_rt.asan" in open(exe, "rb").read():
        os.environ["R3_SANITIZER"] = "1"
    os.environ.setdefault("ASAN_OPTIONS", "continue_on_error=1")        # go on and collect
    os.environ.setdefault("COE_LOG_FILE", os.path.join(RUN, base + ".asan.txt"))
    p = subprocess.run([launcher, numbers[0], dll, exe], env=dict({"R3_SKIP": "1"}, **os.environ, R3_HOME=home(base), RAYMAN3_GAME_DIR=home(base), RAYMAN3_USER_DIR=os.path.join(home(base), "user"), R3_SHOTS=numbers[1], R3_WHERE=str(max(1, int(numbers[0]) - 1))), capture_output=True, text=True)
    log = os.path.join(RUN, base + ".log")
    text = open(log, errors="replace").read() if os.path.exists(log) else ""
    table = addresses(retail, which)
    keys = [a for a, _ in table]

    def named(m):
        a = int(m[0], 16)
        i = bisect.bisect_right(keys, a) - 1
        return m[0] if i < 0 or a - keys[i] > 0x8000 else "%s+%x" % (table[i][1], a - keys[i])
    text = "\n".join(re.sub(r"\b(?:00[4-7]|140)[0-9a-f]{5,6}\b", named, x) if re.search(r" (FAULT|WATCH|stack)\b", x) else x for x in text.splitlines())
    open(log, "w").write(text + "\n")
    if os.environ.get("R3_CALLS"):
        calls = os.path.join(RUN, base + ".calls")
        text = open(calls).read()
        open(calls, "w").write(re.sub(r"\b(?:00[4-7]|140)[0-9a-f]{5,6}\b", named, text))
    for f in sorted(os.listdir(RUN)):
        if re.fullmatch(base + r"_\d+\.bmp", f):
            png(os.path.join(RUN, f))
    print(re.sub(r"\b(?:00[4-7]|140)[0-9a-f]{5,6}\b", named, p.stdout.strip()))
    for f in sorted(os.listdir(RUN)):
        if f.startswith(base + ".asan"):
            path = os.path.join(RUN, f)
            text = open(path, errors="replace").read()
            if "RuntimeCheck" in text:
                text = lines_of(exe, text)
                text = re.sub(r"(?m)^stack.*", lambda x: re.sub(r"\b00[4-9a-f][0-9a-f]{5}\b", named, x[0]), text)
                open(path, "w").write(text)
            print("sanitizer report: build/ref/run/" + f)


def lines_of(exe, text):
    """file and line of the first address of every stack, where the build has a debug database"""
    cache = os.path.join(r.ROOT, "build", os.environ.get("R3_PORT", "msvc"), "CMakeCache.txt")
    m = re.search(r"(?m)^CMAKE_C_COMPILER:\w+=(.+)/clang-cl.exe$", open(cache, encoding="utf-8").read()) if os.path.exists(cache) else None
    found = sorted(set(re.findall(r"(?m)^stack ([0-9a-f]{8})", text)))
    if not found or not m or not os.path.exists(os.path.join(os.path.dirname(cache), "Rayman3.pdb")):
        return text
    tool = m[1] + "/llvm-symbolizer.exe"
    # the address is where the check returns to: one byte before is still the line that called it
    asked = "".join("0x%x\n" % (int(a, 16) - 1) for a in found)
    answer = subprocess.run([tool, "--obj=" + os.path.join(os.path.dirname(cache), "Rayman3.exe"), "--functions=none"], input=asked, capture_output=True, text=True).stdout
    place = {}
    for a, x in zip(found, answer.split("\n\n")):
        m = re.search(r"((?:src|include)[\\/].*?:\d+):\d+", x)
        if m:
            place[a] = m[1].replace("\\", "/")
    return re.sub(r"(?m)^stack ([0-9a-f]{8})", lambda m: "at %s\n%s" % (place[m[1]], m[0]) if m[1] in place else m[0], text)


if __name__ == "__main__":
    main()
