"""lnxrun.py PROGRAM GAME FOLDER LEVEL [Renderer [PICTURES [EVERY]]] : on Linux, a level of the Linux program on an invisible screen with lnxrun.c -> FOLDER/lnx_FRAME.bmp, lnx.frames, out.txt
Clock, keys and pictures are those of wine.py. R3_CLOCK=start of the clock, 10 MHz; R3_GDB=1: a fault is shown with its calls; R3_SECONDS;
R3_PAD=FRAME:BUTTON:FRAMES,...: a pad, SDL's numbers of the buttons, 100 + 2 * axis for a stick (+ 1: left, up); R3_WATCH=VARIABLE[+BYTES],...: their values in lnx.frames;
R3_RATE=N[/M]: a monitor with N pictures a second (the game makes only M); keys keep their time, PICTURES and EVERY count its pictures;
R3_SOUND=1: 60 pictures a second, what the game plays goes into files (paced.c), for tools/soundcmp.py;
R3_SOUND=FILE.frames: every picture at the time it had in that recording"""
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SYMBOLS = ("g_aMapName", "gs_a_eScancode", "VID_fn_iGetNbPicturesDue", "INO_fn_bIsKeyDown", "GLI_GL3_fn_p_stGetShownPicture", "GLI_VK_fn_p_stGetShownPicture", "GLI_fn_vFreePicture")
WALK = "800:200:40,850:203:30,890:46:10,910:200:60"         # wine.py


def play(program, game, folder, level, renderer="OpenGL3", pictures="1000", every="20"):
    keys = open(os.path.join(HERE, "..", "..", "docs", "keys-%s.txt" % ("moves" if level == "moves" else "intro"))).read().strip().split("=", 1)[1]
    shutil.rmtree(folder, ignore_errors=True)
    for d in ("home", "user", "xdg"):
        os.makedirs(os.path.join(folder, d), mode=0o700)
    library = os.path.join(folder, "lnxrun.so")
    with open(program, "rb") as f:
        bits = ["-m32"] if f.read(5)[4] == 1 else []
    subprocess.run(["gcc", *bits, "-shared", "-fPIC", "-O1", "-Wall", os.path.join(HERE, "lnxrun.c"), "-o", library], check=True)
    where = {x.split()[2]: x.split()[0] for x in subprocess.run(["nm", program], capture_output=True, text=True).stdout.splitlines() if len(x.split()) == 3}
    with open(os.path.join(folder, "user", "Ubi.ini"), "w", newline="\r\n") as f:
        f.write("[Rayman3]\nGli_Mode=0 - 800 x 600 x 32\nLanguage=English\nTexturesFile=Tex32_1.cnt\nVignettesFile=Vignette.cnt\nTnL=1\nTriLinear=1\nTexturesCompressed=0\nTexturesMem=Agp\nSoundOnHD=1\nComplete=1\nRenderer=%s\n" % renderer)
    for number in range(1200, 1300):        # as wine.py: in WSL Xvfb never finds a number by itself, a taken one gives no answer
        r, w = os.pipe()
        screen = subprocess.Popen(["Xvfb", ":%d" % number, "-displayfd", str(w), "-screen", "0", "1024x768x24", "-nolisten", "tcp"], pass_fds=[w], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        os.close(w)
        with os.fdopen(r) as f:
            display = f.readline().strip()
        if display:
            break
        screen.wait()
    env = {k: v for k, v in os.environ.items() if k not in ("WAYLAND_DISPLAY", "DBUS_SESSION_BUS_ADDRESS", "PULSE_SERVER")}
    env.update(DISPLAY=":" + display, HOME=os.path.join(folder, "home"), XDG_RUNTIME_DIR=os.path.join(folder, "xdg"), SDL_AUDIO_DRIVER="dummy", SDL_VIDEO_DRIVER="x11", SDL_VIDEO_FORCE_EGL="1",
               LIBGL_ALWAYS_SOFTWARE="1", RAYMAN3_GAME_DIR=game, RAYMAN3_USER_DIR=os.path.join(folder, "user"),
               R3_SYMBOLS=",".join(where[s] for s in SYMBOLS), R3_LEVEL="Intro_20" if level == "moves" else level, R3_KEYS=keys if level == "moves" else keys + "," + WALK, R3_FRAMES=pictures, R3_SHOTS=every)
    env.setdefault("LP_NUM_THREADS", "2")
    if "R3_WATCH" in env:
        env["R3_WATCH"] = ",".join("%x" % (int(where[s.split("+")[0]], 16) + int((s + "+0").split("+")[1])) for s in env["R3_WATCH"].split(","))
    if "R3_SOUND" in os.environ:
        paced, conf = os.path.join(folder, "paced.so"), os.path.join(folder, "asound.conf")
        subprocess.run(["gcc", *bits, "-shared", "-fPIC", "-O2", "-DPIC", os.path.join(HERE, "paced.c"), "-lasound", "-o", paced], check=True)
        with open(conf, "w") as f:
            f.write('pcm_type.paced { lib "%s" }\npcm.!default { type plug slave.pcm { type paced folder "%s" } }\nctl.!default { type null }\n' % (paced, folder))
        env.update(ALSA_CONFIG_PATH=conf, SDL_AUDIO_DRIVER="alsa")
    if b"__asan_init" in open(program, "rb").read():        # AddressSanitizer must come first; it goes on after an error, its reports are in out.txt
        library = subprocess.run(["gcc", "-print-file-name=libasan.so"], capture_output=True, text=True).stdout.strip() + ":" + library
        env.setdefault("ASAN_OPTIONS", "halt_on_error=0:detect_leaks=0")
    command = ["env", "LD_PRELOAD=" + library, program]
    if os.environ.get("R3_GDB"):
        command = ["gdb", "-batch", "-ex", "set print thread-events off", "-ex", "set env LD_PRELOAD " + library, "-ex", "set startup-with-shell off", "-ex", "run", "-ex", "bt 16", "-ex", "info registers", "-ex", "x/6i $pc", program]
    try:
        with open(os.path.join(folder, "out.txt"), "w") as out:
            code = subprocess.run(["nice"] + command, cwd=folder, env=env, stdout=out, stderr=subprocess.STDOUT, timeout=int(os.environ.get("R3_SECONDS", "300"))).returncode
    except subprocess.TimeoutExpired:
        code = "hangs"
    screen.terminate()
    screen.wait()
    frames = open(os.path.join(folder, "lnx.frames")).read().splitlines() if os.path.exists(os.path.join(folder, "lnx.frames")) else []
    return len(frames), code


if __name__ == "__main__":
    n, code = play(*[os.path.abspath(x) for x in sys.argv[1:4]], *sys.argv[4:])
    print("%d pictures, code %s" % (n, code))
    sys.exit(code != 0)
