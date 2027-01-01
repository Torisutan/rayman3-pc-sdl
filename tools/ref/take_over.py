"""take_over.py [DECOMP] : a newer state of the decompilation as one commit on the branch `decomp`

The decompilation's drafts/src (functions that are not byte-exact, with the rest of their file) lies over its src.

The branch holds nothing but untouched imports (its first commit is the root of main), so `git merge decomp` brings the
changes to main and leaves the port's own as they are. The working tree and the current branch are not touched.
main has the names of docs/NAMES.tsv, so it merges the branch `decomp-named`: the same imports with that table applied. It
gets the last import with the table as it is now (main has these changes: merge it with -s ours), then the new import.
Prints which files changed and the commands. After the merge: IMPORT in link.py to the new commit of `decomp`, link.py,
symbols.py, data.py again, names.py for names the import brings back."""
import json
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FIRST = "60fc6ec"
sys.path.insert(0, os.path.join(ROOT, "tools"))
import names  # noqa: E402
import nolong  # noqa: E402


def git(*a, cwd=ROOT, env=None, data=None):
    return subprocess.run(["git", "-C", cwd, *a], capture_output=True, check=True, input=data, env=dict(os.environ, **(env or {}))).stdout


def write_tree(lines):
    index = {"GIT_INDEX_FILE": os.path.join(ROOT, ".git", "take_over.index")}
    git("read-tree", "--empty", env=index)
    git("update-index", "--index-info", env=index, data=("\n".join(lines) + "\n").encode("utf-8"))
    tree = git("write-tree", env=index).decode().strip()
    os.remove(index["GIT_INDEX_FILE"])
    return tree


def named(commit):
    """tree of a commit with the port's names and without `long`"""
    table = names.table()
    lines = git("ls-tree", "-r", commit).decode("utf-8").splitlines()
    blobs = [x.split()[2] for x in lines]
    data = git("cat-file", "--batch", data=("\n".join(blobs) + "\n").encode())
    out, at = [], 0
    for x in lines:
        end = data.index(b"\n", at)
        size = int(data[at:end].split()[2])
        body = data[end + 1:end + 1 + size]
        at = end + 2 + size
        head, path = x.split("\t")
        if path.startswith(("src/", "include/")):
            new = names.rename(body.decode("latin1"), table)
            new = (new if path in nolong.KEEP else nolong.convert(new)).encode("latin1")
            if new != body:
                head = head[:-40] + git("hash-object", "-w", "--stdin", data=new).decode().strip()
        out.append(head + "\t" + path)
    return write_tree(out)


def commit_named(of, text):
    """the branch decomp-named gets the import `of` with today's names; returns whether that was a change"""
    has = git("branch", "--list", "decomp-named").strip()
    parent = git("rev-parse", "decomp-named" if has else of).decode().strip()
    tree = named(of)
    if tree == git("rev-parse", parent + "^{tree}").decode().strip():
        return False
    new = git("commit-tree", tree, "-p", parent, "-m", text).decode().strip()
    git("update-ref", "refs/heads/decomp-named", new)
    return new[:7]


def main():
    local = json.load(open(os.path.join(ROOT, "local.json")))
    decomp = sys.argv[1] if len(sys.argv) > 1 else local["decomp"]
    if git("status", "--porcelain", cwd=decomp).strip():
        sys.exit("%s has changes of its own" % decomp)
    new = git("rev-parse", "--short", "HEAD", cwd=decomp).decode().strip()
    if not git("branch", "--list", "decomp").strip():
        git("branch", "decomp", FIRST)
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
    tree = write_tree(lines)
    first = commit_named("decomp", "Names of the port on the last import")
    if first:
        print("git merge -s ours %s" % first)
    if tree == git("rev-parse", "decomp^{tree}").decode().strip():
        print("nothing new: decomp is at %s already" % new)
        return
    commit = git("commit-tree", tree, "-p", "decomp", "-m", "Import of rayman3-pc-decomp %s, untouched" % new).decode().strip()
    print(git("diff", "--stat", "decomp", commit).decode("utf-8", "replace"))
    git("update-ref", "refs/heads/decomp", commit)
    commit_named("decomp", "Import of rayman3-pc-decomp %s with the names of the port" % new)
    print("decomp is now %s\ngit merge decomp-named" % commit[:7])


if __name__ == "__main__":
    main()
