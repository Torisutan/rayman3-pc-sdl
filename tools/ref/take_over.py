"""take_over.py [DECOMP] : a newer state of the decompilation as one commit on the branch `decomp`

The decompilation's drafts/src (functions that are not byte-exact, with the rest of their file) lies over its src.

The branch holds nothing but untouched imports (its first commit is the root of main), so `git merge decomp` brings the
changes to main and leaves the port's own as they are. The working tree and the current branch are not touched.
Prints which files changed. After the merge: IMPORT in link.py to the new commit, link.py, symbols.py, data.py again."""
import json
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FIRST = "60fc6ec"


def git(*a, cwd=ROOT, env=None, data=None):
    return subprocess.run(["git", "-C", cwd, *a], capture_output=True, check=True, input=data, env=dict(os.environ, **(env or {}))).stdout


def main():
    local = json.load(open(os.path.join(ROOT, "local.json")))
    decomp = sys.argv[1] if len(sys.argv) > 1 else local["decomp"]
    if git("status", "--porcelain", cwd=decomp).strip():
        sys.exit("%s has changes of its own" % decomp)
    new = git("rev-parse", "--short", "HEAD", cwd=decomp).decode().strip()
    if not git("branch", "--list", "decomp").strip():
        git("branch", "decomp", FIRST)
    index = {"GIT_INDEX_FILE": os.path.join(ROOT, ".git", "take_over.index")}
    git("read-tree", "--empty", env=index)
    # what the import commit has beside the sources stays
    lines = [x for x in git("ls-tree", "-r", "decomp").decode("utf-8").splitlines() if not x.split("\t")[1].startswith(("src/", "include/"))]
    have = {x.split()[2] for x in git("ls-tree", "-r", "decomp").decode("utf-8").splitlines()}
    files = {}
    for x in sorted(git("ls-tree", "-r", "HEAD", "Rayman3.exe/src", "Rayman3.exe/include", "drafts/src", cwd=decomp).decode("utf-8").splitlines(), key=lambda x: "\tdrafts/" in x):
        head, path = x.split("\t")
        mode, _, blob = head.split()
        path = path.split("/", 1)[1]
        if blob not in have:
            git("hash-object", "-w", "--stdin", data=git("cat-file", "blob", blob, cwd=decomp))
        files[path] = "%s blob %s\t%s" % (mode, blob, path)    # drafts/ comes last and replaces
    lines += files.values()
    git("update-index", "--index-info", env=index, data=("\n".join(lines) + "\n").encode("utf-8"))
    tree = git("write-tree", env=index).decode().strip()
    os.remove(index["GIT_INDEX_FILE"])
    if tree == git("rev-parse", "decomp^{tree}").decode().strip():
        print("nothing new: decomp is at %s already" % new)
        return
    commit = git("commit-tree", tree, "-p", "decomp", "-m", "Import of rayman3-pc-decomp %s, untouched" % new).decode().strip()
    print(git("diff", "--stat", "decomp", commit).decode("utf-8", "replace"))
    git("update-ref", "refs/heads/decomp", commit)
    print("decomp is now %s; next: git merge decomp" % commit[:7])


if __name__ == "__main__":
    main()
