"""wine.py pack [NAME] : on Windows: the harness, the port of build/NAME (msvc) and retail with the addresses they need -> build/ref/wine.tar.gz
wine.py GAME [JOBS] [LEVEL ...] : on Linux, in the unpacked folder: a new game in each level, the port beside retail, JOBS games at once

The same as levels.py, but many at a time: every game gets a folder, a screen (Xvfb) and a runtime folder of its own, the sound goes into files.
GAME: a folder with the game's data, only read. Default levels: `moves` (docs/keys-moves.txt) and all of them. Every game keeps about two
cores busy, JOBS is a quarter of them unless given. One line a level: pictures, the first that differs and how many do, faults, reports.
A few pictures that differ once and not in a second run are no finding. wine.py GAME JOBS twice LEVEL ... plays retail beside retail."""
import concurrent.futures as cf
import itertools
import json
import os
import queue
import re
import shutil
import subprocess
import sys
import tarfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
WALK = "800:200:40,850:203:30,890:46:10,910:200:60"
SECONDS = 200
SCREENS = itertools.count(90)
# 60 pictures a second, and the sound goes into files: when a sound ends decides what the game does next (chance), and sounds take real time.
# R3_FAST=1: as fast as it goes, without the files; a few levels then differ from retail.
SOUND = "R3_FAST" not in os.environ


def pack(name="msvc"):
    sys.path.insert(0, HERE)
    import run
    run.folder()
    run.tools()
    run.port(name)
    keys = {k: open(os.path.join(run.r.ROOT, "docs", "keys-%s.txt" % k)).read().strip().split("=", 1)[1] for k in ("intro", "moves")}
    where = {w: "%08x" % next(a for a, s in run.addresses(w == "Rayman3", w) if s in ("g_aMapName", "_g_aMapName")) for w in ("msvc", "Rayman3")}
    config = os.path.join(run.RUN, "wine.json")
    json.dump({"keys": keys, "level": where, "video": {w: run.video(w) for w in where}}, open(config, "w"))
    with tarfile.open(os.path.join(run.r.REF, "wine.tar.gz"), "w:gz") as t:
        t.add(os.path.abspath(__file__), "wine.py")
        t.add(os.path.join(HERE, "paced.c"), "bin/paced.c")
        for f in ("run.exe", "run.dll", "msvc.exe", "msvc.map", "Rayman3.exe", "binkw32.dll", "wine.json", "UbiSoft/Ubi.ini"):
            t.add(os.path.join(run.RUN, f), "bin/" + f)


def environment():
    prefix = os.path.join(HERE, "prefix")
    sound = os.path.join(HERE, "asound.conf")
    open(sound, "w").write("pcm.!default { type null }\nctl.!default { type null }\n")
    env = {k: v for k, v in os.environ.items() if k not in ("DISPLAY", "WAYLAND_DISPLAY", "DBUS_SESSION_BUS_ADDRESS")}
    env["PULSE_SERVER"] = "none"         # WSL names the one of Windows: the games would be heard
    env.update(WINEPREFIX=prefix, WINEDEBUG="-all", WINEDLLOVERRIDES="mscoree,mshtml=;winemenubuilder.exe=d", ALSA_CONFIG_PATH=sound, LIBGL_ALWAYS_SOFTWARE="1", LP_NUM_THREADS="1")
    if "microsoft" in os.uname().release:       # WSL
        env["GALLIUM_NOOP"] = "1"       # Mesa draws nothing: the calls of the games are compared, not the pixels. Mesa 26 crashes with it
    if not os.path.isdir(prefix):
        subprocess.run(["wineboot", "-i"], env=dict(env, XDG_RUNTIME_DIR=HERE), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        subprocess.run(["wineserver", "-w"], env=env)
    return env


def prefixes(env, jobs):
    """a Wine of its own for each game that runs at the same time: in a common one they share the desktop, and it goes with the game that made it"""
    free = queue.Queue()
    for i in range(jobs):
        path = "%s-%d" % (env["WINEPREFIX"], i)
        if not os.path.isdir(path):
            shutil.copytree(env["WINEPREFIX"], path, symlinks=True)
        free.put(path)
    return free


def play(game, env, config, label, program, level):
    """({picture: what it drew}, trouble)"""
    folder = os.path.join(HERE, "runs", label)
    shutil.rmtree(folder, ignore_errors=True)       # links in it are only unlinked
    for d in ("home", "xdg", "UbiSoft"):
        os.makedirs(os.path.join(folder, d), mode=0o700)
    for f in ("run.exe", "run.dll", "binkw32.dll", program + ".exe", "UbiSoft/Ubi.ini"):
        shutil.copy2(os.path.join(HERE, "bin", f), os.path.join(folder, f))
    for d in ("Gamedatabin", "videos", "Drivers"):
        os.symlink(os.path.join(game, d), os.path.join(folder, "home", d))
        os.symlink(os.path.join(game, d), os.path.join(folder, d))
    for number in SCREENS:          # a number that is taken gives no answer; chosen by Xvfb itself, WSL never gets one
        r, w = os.pipe()
        screen = subprocess.Popen(["Xvfb", ":%d" % number, "-displayfd", str(w), "-screen", "0", "1024x768x24", "-nolisten", "tcp"], pass_fds=[w], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        os.close(w)
        with os.fdopen(r) as f:
            display = f.readline().strip()
        if display:
            break
        screen.wait()

    def windows(path):
        return "Z:" + path.replace("/", "\\")
    moves = level == "moves"
    env = dict(env, DISPLAY=":" + display, XDG_RUNTIME_DIR=os.path.join(folder, "xdg"), R3_SKIP="1", R3_FRAMES="1910" if moves else "1000", R3_SHOTS="0", R3_WHERE=str(SECONDS - 1),
               R3_LEVEL=config["level"][program] + ":" + ("Intro_20" if moves else level), R3_VIDEO=config["video"][program], R3_KEYS=config["keys"]["moves"] if moves else config["keys"]["intro"] + "," + WALK,
               R3_HOME=windows(folder + "/home"), RAYMAN3_GAME_DIR=windows(folder + "/home"), RAYMAN3_USER_DIR=windows(folder + "/user"), COE_LOG_FILE=windows(folder + "/report.txt"), ASAN_OPTIONS="continue_on_error=1")
    if SOUND:       # what the game plays goes into files, see paced.c
        conf = os.path.join(folder, "asound.conf")
        open(conf, "w").write("""pcm_type.paced { lib "%s/paced.so" }
pcm.!default { type plug slave.pcm { type paced folder "%s" } }
ctl.!default { type null }
""" % (HERE, folder))
        env.update(ALSA_CONFIG_PATH=conf, R3_SOUND="1")
    said = os.path.join(folder, "out.txt")          # not a pipe: the services of Wine that the first game starts keep it open
    try:
        with open(said, "w") as out:
            subprocess.run(["nice", "wine", "run.exe", str(SECONDS), windows(folder + "/run.dll"), windows(folder + "/%s.exe" % program)], cwd=folder, env=env,
                           stdout=out, stderr=subprocess.DEVNULL, timeout=SECONDS + 30)
        end = ([x for x in open(said, errors="replace").read().splitlines() if x.strip()] or ["no start"])[-1].strip()
    except subprocess.TimeoutExpired:
        end = "hangs"
    screen.terminate()
    screen.wait()

    def text(f):
        path = os.path.join(folder, f)
        return open(path, errors="replace").read() if os.path.exists(path) else ""
    trouble = ([] if end.endswith("code 00000000") else [end]) + re.findall(r"FAULT.*", text(program + ".log"))[:1] + ["REPORT"] * bool(text("report.txt"))
    return {x.split()[0]: x.split(" clock")[0] for x in text(program + ".frames").splitlines() if " hash " in x}, trouble


def main():
    if sys.argv[1] == "pack":
        return pack(*sys.argv[2:3])
    game, args = os.path.abspath(sys.argv[1]), sys.argv[2:]
    jobs = int(args.pop(0)) if args and args[0].isdigit() else max(1, os.cpu_count() // 4)
    first = "msvc"
    if args and args[0] == "twice":
        first = args.pop(0) and "Rayman3"
    if SOUND:
        subprocess.run("gcc -m32 -shared -fPIC -O2 -DPIC bin/paced.c -lasound -o paced.so", shell=True, cwd=HERE, check=True)
    config, env = json.load(open(os.path.join(HERE, "bin", "wine.json"))), environment()
    data = os.path.join(game, "Gamedatabin")
    levels = args or ["moves"] + sorted(d for d in os.listdir(data) if os.path.isdir(os.path.join(data, d)) and any(f.lower() == d.lower() + ".lvl" for f in os.listdir(os.path.join(data, d))))

    free = prefixes(env, jobs)

    def one(level, i, program):
        prefix = free.get()
        try:
            return play(game, dict(env, WINEPREFIX=prefix), config, "%s_%d" % (level, i), program, level)
        finally:
            free.put(prefix)

    def line(level, x, a, y, b):
        off = [i for i in x if x[i] != y.get(i)]
        s, t = [open(os.path.join(HERE, "runs", "%s_%d" % (level, i), p + ".textures")).read().splitlines() for i, p in enumerate((first, "Rayman3"))]
        other = [p for p, q in zip(s, t) if p.split(":", 1)[-1] != q.split(":", 1)[-1]]     # what was in each texture at its first use; the number depends on what came before
        return "%-10s %4d %4d pictures, %d differ%s; %d %d textures, %d differ%s, after %ds %s" % (level, len(x), len(y), len(off), " from " + off[0] if off else "", len(s), len(t), len(other), " from " + other[0] if other else "", time.time() - start,
                                                                    " ".join("%s: %s" % (n, "; ".join(t)) for n, t in ((first, a), ("Rayman3", b)) if t))

    start, incomplete = time.time(), []
    with cf.ThreadPoolExecutor(jobs) as pool:       # every game a job of its own: the two of a level do not wait for each other
        pairs = {level: [pool.submit(one, level, i, p) for i, p in enumerate((first, "Rayman3"))] for level in levels}
        for job in cf.as_completed([x for two in pairs.values() for x in two]):
            for level in [k for k, two in pairs.items() if job in two and all(x.done() for x in two)]:
                x, y = pairs.pop(level)
                print(line(level, *x.result(), *y.result()), flush=True)
                if min(len(x.result()[0]), len(y.result()[0])) < (1910 if level == "moves" else 1000):
                    incomplete.append(level)
    if incomplete:
        sys.exit("NOT COMPARED, pictures are missing: " + " ".join(incomplete))


if __name__ == "__main__":
    main()
