"""case.py [fix] : #include names whose upper and lower case differ from the file's (Windows does not care, Linux does)

Also lists folders and files that git and the disk spell differently. `fix` writes the file's own spelling into the includes."""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INCLUDE = re.compile(r'(?m)^([ \t]*#[ \t]*include[ \t]*")([^"\n]+)(")')


def main():
    os.chdir(ROOT)
    git = subprocess.run(["git", "ls-files", "src", "include"], capture_output=True, text=True, check=True).stdout.splitlines()
    disk = [os.path.join(r, f).replace("\\", "/") for top in ("src", "include") for r, _, x in os.walk(top) for f in x]
    real, low = {}, {x.lower(): x for x in disk}
    for x in git:
        if x not in disk and x.lower() in low:
            print("git has %s, the disk %s" % (x, low[x.lower()]))
    for x in git or disk:
        real[x.lower()] = x
    bad = 0
    for path in disk:
        if not path.lower().endswith((".c", ".cpp", ".h", ".hpp", ".inc")):
            continue
        text = open(path, encoding="utf-8", errors="surrogateescape", newline="").read()

        def right(m):
            nonlocal bad
            for base in (os.path.dirname(path), "include", "src"):
                want = os.path.normpath(os.path.join(base, m[2])).replace("\\", "/")
                if want.lower() in real:
                    file = real[want.lower()]
                    name = file[len(file) - len(m[2]):] if not m[2].startswith(".") and "\\" not in m[2] else m[2].replace("\\", "/")
                    if name != m[2]:
                        bad += 1
                        if "fix" not in sys.argv:
                            print("%s: %s is %s" % (path, m[2], name))
                    return m[1] + name + m[3]
            return m[0]
        new = INCLUDE.sub(right, text)
        if new != text and "fix" in sys.argv:
            open(path, "w", encoding="utf-8", errors="surrogateescape", newline="").write(new)
    print("%d includes %s" % (bad, "corrected" if "fix" in sys.argv else "spelled unlike the file"))


if __name__ == "__main__":
    main()
