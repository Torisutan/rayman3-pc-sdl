"""warnings.py [analyze] [CODE ...] : the warnings of the current MSVC at /W4 /permissive- (or /analyze), counted by kind; with CODEs, their places

Takes the compile commands of build/msvc (tools/build.py first), without the libraries in build/ref/lib. Everything with its place:
build/warnings.txt. A kind of which none is left goes into ERRORS of tools/syntax.py and stays an error. Six compilers at the lowest
priority. A file is checked again only when it, one of its headers or its command changed (build/warnings/): all of them take 2 minutes, with analyze 7."""
import collections
import concurrent.futures
import hashlib
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import lowprio  # noqa: E402,F401

PLACE = re.compile(r"(?m)^(.+?)\((\d+)(?:,\d+)?\) ?: (?:warning|error) (C\d+): (.*)$")



def headers(folder, env):
    """{source: the files of this tree it includes}, as the last build saw them: a file with another list of includes has other contents, too"""
    out, files = {}, []
    for x in subprocess.run(["ninja", "-C", folder, "-t", "deps"], env=env, capture_output=True, text=True, check=True).stdout.splitlines():
        if x[:1] == " ":
            path = os.path.normpath(os.path.join(folder, x.strip()))
            if path.lower().startswith(build.ROOT.lower() + os.sep):
                files.append(path)
        elif "#deps" in x:
            files = out[x.split(": #deps")[0].replace("\\", "/")] = []
    return out


def main():
    env, analyze = build.environment(), "analyze" in sys.argv
    os.environ["PATH"] = next(v for k, v in env.items() if k.upper() == "PATH")
    folder = os.path.join(build.ROOT, "build", "msvc")
    jobs = json.loads(subprocess.run(["ninja", "-C", folder, "-t", "compdb"], env=env, capture_output=True, text=True, check=True).stdout)
    jobs = [j for j in jobs if j["file"].lower().endswith((".c", ".cpp")) and "build\\ref\\lib" not in j["file"].replace("/", "\\")]

    includes, contents = headers(folder, env), {}
    kept = os.path.join(build.ROOT, "build", "warnings")
    os.makedirs(kept, exist_ok=True)

    def content(path):
        if path not in contents:
            contents[path] = hashlib.sha1(open(path, "rb").read()).hexdigest() if os.path.exists(path) else "gone"
        return contents[path]

    def run(job):
        command = re.sub(r"\s[/-](Fo|Fd)\S+|\s[/-]W[0-4]\b", "", job["command"])
        command += " /permissive- /W4 /Zs" if not analyze else " /permissive- /W0 /analyze:only"
        source = os.path.normpath(os.path.join(job["directory"], job["file"]))
        files = includes.get(job["output"].replace("\\", "/"))
        key = None
        if files is not None:
            key = os.path.join(kept, hashlib.sha1("\n".join([command, content(source)] + sorted(f + content(f) for f in files)).encode()).hexdigest())
            if os.path.exists(key):
                return open(key, encoding="utf-8").read()
        done = subprocess.run(command, cwd=job["directory"], env=env, capture_output=True, text=True, errors="replace")
        if done.returncode:
            print("failed: %s: %s" % (job["file"], (done.stdout + done.stderr).strip()[-200:]))
        elif key:
            open(key, "w", encoding="utf-8").write(done.stdout)
        return done.stdout

    found = set()
    with concurrent.futures.ThreadPoolExecutor(6) as pool:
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
