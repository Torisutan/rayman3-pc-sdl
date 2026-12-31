"""screenshots.py [NAME ...] : the pictures of README.md -> docs/screenshots/NAME.jpg, and their table there

Plays each level hidden with build/msvc/Rayman3.exe, Vulkan and the keys of the test sessions (tools/ref/run.py) and keeps one picture.
Without names all of them; `table` only writes the table. Needs Pillow (python -m pip install pillow)."""
import os
import subprocess  # noqa: F401  (before tools/types.py is in the way)
import sys

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RUN = os.path.join(ROOT, "build", "ref", "run")
FOLDER = os.path.join(ROOT, "docs", "screenshots")
WALK = "800:200:40,850:203:30,890:46:10,910:200:60"
# file, level, picture (a multiple of 20), what it shows
PICTURES = (("fairy-council", "Intro_20", 1220, "The Fairy Council"), ("clearleaf-forest", "wood_50", 1000, "Clearleaf Forest"), ("knaaren-desert", "knaar_70", 1000, "The Desert of the Knaaren"),
            ("bog-of-murk", "swamp_60", 1000, "The Bog of Murk"), ("hoodlum-headquarters", "fact_40", 1000, "Hoodlum Headquarters"), ("tower", "tower_20", 900, "The Tower of the Leptys"))
COLUMNS = 3


def keys(name):
    with open(os.path.join(ROOT, "docs", "keys-%s.txt" % name)) as f:
        return f.read().strip().split("=", 1)[1]


def play(name, level, picture):
    env = dict(os.environ, R3_RENDERER="Vulkan", R3_LEVEL=level, R3_FRAMES=str(picture), R3_KEYS=keys("moves") if level == "Intro_20" else keys("intro") + "," + WALK)
    subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "ref", "run.py"), "msvc", "110", str(picture)], cwd=ROOT, env=env, stdout=subprocess.DEVNULL, check=False)
    shot = os.path.join(RUN, "msvc_%05d.png" % picture)
    if not os.path.exists(shot):
        sys.exit("%s: no picture %d, see %s" % (level, picture, os.path.join(RUN, "msvc.log")))
    os.makedirs(FOLDER, exist_ok=True)
    Image.open(shot).convert("RGB").save(os.path.join(FOLDER, name + ".jpg"), quality=88, optimize=True)
    print(name)


def table():
    path = os.path.join(ROOT, "README.md")
    with open(path, encoding="utf-8", newline="") as f:
        text = f.read()
    cells = ['<img src="docs/screenshots/%s.jpg" width="270" alt="%s">' % (n, what) for n, _, _, what in PICTURES]
    rows = ["|" + " |" * COLUMNS, "|" + "---|" * COLUMNS] + ["| " + " | ".join(cells[i:i + COLUMNS]) + " |" for i in range(0, len(cells), COLUMNS)]
    begin, end = "<!-- screenshots: tools/screenshots.py -->\n", "<!-- /screenshots -->"
    new = text[:text.index(begin) + len(begin)] + "\n".join(rows) + "\n" + text[text.index(end):]
    with open(path, "w", encoding="utf-8", newline="") as f:
        f.write(new)


if __name__ == "__main__":
    wanted = sys.argv[1:]
    for name, level, picture, _ in PICTURES:
        if not wanted or name in wanted:
            play(name, level, picture)
    table()
