"""warnings.py [analyze] [CODE ...] : the warnings of the current MSVC at /W4 /permissive- (or /analyze), counted by kind; with CODEs, their places

Takes the compile commands of build/msvc (tools/build.py first), without the libraries in build/ref/lib. Everything with its place:
build/warnings.txt. A kind of which none is left goes into ERRORS of tools/syntax.py and stays an error. Four compilers, about a minute and a half."""
import collections
import concurrent.futures
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402

PLACE = re.compile(r"(?m)^(.+?)\((\d+)(?:,\d+)?\) ?: (?:warning|error) (C\d+): (.*)$")


def main():
    env, analyze = build.environment(), "analyze" in sys.argv
    os.environ["PATH"] = next(v for k, v in env.items() if k.upper() == "PATH")
    folder = os.path.join(build.ROOT, "build", "msvc")
    jobs = json.loads(subprocess.run(["ninja", "-C", folder, "-t", "compdb"], env=env, capture_output=True, text=True, check=True).stdout)
    jobs = [j for j in jobs if j["file"].lower().endswith((".c", ".cpp")) and "build\\ref\\lib" not in j["file"].replace("/", "\\")]

    def run(job):
        command = re.sub(r"\s[/-](Fo|Fd)\S+|\s[/-]W[0-4]\b", "", job["command"])
        command += " /permissive- /W4 /Zs" if not analyze else " /permissive- /W0 /analyze:only"
        done = subprocess.run(command, cwd=job["directory"], env=env, capture_output=True, text=True, errors="replace")
        if done.returncode:
            print("failed: %s: %s" % (job["file"], (done.stdout + done.stderr).strip()[-200:]))
        return done.stdout

    found = set()
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        for text in pool.map(run, jobs):
            for m in PLACE.finditer(text):
                path = os.path.relpath(os.path.join(folder, m[1]), build.ROOT).replace("\\", "/")
                if path.startswith(("src/", "include/")):
                    found.add((m[3], path, int(m[2]), m[4]))
    with open(os.path.join(build.ROOT, "build", "warnings.txt"), "w", encoding="utf-8") as out:
        out.writelines("%s\t%s:%d\t%s\n" % x for x in sorted(found))
    print("%d files, %d places" % (len(jobs), len(found)))
    kinds = [a for a in sys.argv[1:] if a.startswith("C")]
    if kinds:
        for x in sorted(found):
            if x[0] in kinds:
                print("%s %s:%d %s" % x)
        return
    first = {}
    for x in sorted(found):
        first.setdefault(x[0], x)
    for kind, n in collections.Counter(x[0] for x in found).most_common():
        print("%5d %s %s:%d %s" % (n, kind, *first[kind][1:3], first[kind][3][:100]))


if __name__ == "__main__":
    main()
