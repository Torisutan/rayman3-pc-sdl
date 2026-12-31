"""mixtest.py : tests/mixtest.cpp, the mixer of the sounds, built with MSVC and run; exit code 1 when something is wrong"""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402

SYSTEM = "winmm imm32 ole32 oleaut32 version uuid advapi32 setupapi shell32 user32 gdi32 cfgmgr32"


def main():
    env = build.environment()
    lib = build.libraries(env)
    out = os.path.join(build.ROOT, "build", "mixtest")
    os.makedirs(out, exist_ok=True)
    p = subprocess.run('cl /nologo /W3 /O2 /EHsc /MT /D_CRT_SECURE_NO_WARNINGS /Iinclude /I"%s/include" tests\\mixtest.cpp src\\SND\\Specif\\sdl_sndbuffer.cpp '
                       '/Fo:build\\mixtest\\ /Fe:build\\mixtest\\mixtest.exe /link "%s/lib/SDL3-static.lib" %s' % (lib, lib, " ".join(x + ".lib" for x in SYSTEM.split())),
                       shell=True, cwd=build.ROOT, env=env, capture_output=True, text=True, errors="replace")
    if p.returncode:
        sys.exit(p.stdout[-3000:])
    return subprocess.run([os.path.join(out, "mixtest.exe")]).returncode


if __name__ == "__main__":
    sys.exit(main())
