"""build.py [NAME] [-DOPTION=VALUE ...] : the port with the current MSVC and CMake -> build/NAME/Rayman3.exe (NAME: msvc)

A NAME that starts with "clang" is built with the clang-cl that comes with Visual Studio.

Paths of the DirectX 8 libraries from local.json. Low priority, six compilers (R3_JOBS: another number)."""
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import lowprio  # noqa: E402,F401

ROOT = os.path.dirname(HERE)
LOCAL = json.load(open(os.path.join(ROOT, "local.json")))
VSWHERE = "C:/Program Files (x86)/Microsoft Visual Studio/Installer/vswhere.exe"


def environment():
    """what an x86 prompt of the newest Visual Studio has"""
    vs = subprocess.run([VSWHERE, "-latest", "-products", "*", "-property", "installationPath"], capture_output=True, text=True, check=True).stdout.strip()
    out = subprocess.run('"%s\\VC\\Auxiliary\\Build\\vcvars32.bat" >nul 2>nul && set' % vs, shell=True, capture_output=True, text=True, errors="replace").stdout
    return dict(line.split("=", 1) for line in out.splitlines() if "=" in line)


def libraries(env):
    """what vcpkg.json asks for -> build/vcpkg/x86-windows-static; again when that file changes"""
    done, wanted = os.path.join(ROOT, "build", "vcpkg", "done.json"), open(os.path.join(ROOT, "vcpkg.json")).read()
    if not os.path.exists(done) or open(done).read() != wanted:
        p = subprocess.run([os.path.join(env["VSINSTALLDIR"], "VC", "vcpkg", "vcpkg.exe"), "install", "--triplet", "x86-windows-static", "--x-install-root=build/vcpkg"],
                           cwd=ROOT, env=env, capture_output=True, text=True, errors="replace")
        if p.returncode:
            sys.exit(p.stdout[-3000:] + p.stderr)
        open(done, "w").write(wanted)
    return os.path.join(ROOT, "build", "vcpkg", "x86-windows-static").replace("\\", "/")


def build(name="msvc", options=()):
    """(exit code, output)"""
    env, folder = environment(), os.path.join(ROOT, "build", name)
    os.environ["PATH"] = next(v for k, v in env.items() if k.upper() == "PATH")
    if name.startswith("clang"):
        clang = os.path.join(env["VSINSTALLDIR"], "VC", "Tools", "Llvm", "x64", "bin", "clang-cl.exe").replace("\\", "/")
        options = ["-DCMAKE_%s_COMPILER%s" % (x, y) for x in ("C", "CXX") for y in ("=" + clang, "_TARGET=i686-pc-windows-msvc")] + list(options)
    text = ""
    for command in (["cmake", "-G", "Ninja", "-S", ROOT, "-B", folder, "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_PREFIX_PATH=" + libraries(env), "-DR3_DX8=" + LOCAL["dx8"], "-DR3_D3DX81=" + LOCAL["d3dx81"], *options],
                    ["cmake", "--build", folder, "-j", os.environ.get("R3_JOBS", "6"), "--", "-k", "0"]):
        p = subprocess.run(command, env=env, capture_output=True, text=True, errors="replace")
        text += p.stdout + p.stderr
        if p.returncode:
            break
    open(os.path.join(folder, "build.log"), "w", encoding="utf8").write(text)
    return p.returncode, text


def main():
    code, text = build(*[x for x in sys.argv[1:] if x[:2] != "-D"][:1], options=[x for x in sys.argv[1:] if x[:2] == "-D"])
    bad, missing = [], {}
    for x in text.splitlines():
        m = re.search(r"(\S+)\.obj : error LNK20(?:01|19): unresolved external symbol (.+?)(?: referenced in .*)?$", x)
        if m:
            missing.setdefault(m[2], []).append(m[1])
        elif re.search(r"\berror\b", x) and "Building" not in x:
            bad.append(x.replace(ROOT + os.sep, "")[:220])
    print("\n".join(list(dict.fromkeys(bad)) + ["missing %s: %d files, %s" % (k[:150], len(v), v[0]) for k, v in missing.items()]) or text.splitlines()[-1])
    sys.exit(code)


if __name__ == "__main__":
    main()
