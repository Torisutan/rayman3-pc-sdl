"""libs.py : the libraries retail is linked with -> build/ref/lib/*.lib, compared with retail

Fetches the sources (fixed SHA-256), builds them with the original's compiler and compares every function that
docs/library.json of the decompilation names with retail, relocations left out. local.json: dx8 (lib folder of the
DirectX 8 SDK), d3dx81 (lib folder with the d3dx8.lib of 8.1). Bink's import library is made from the game's dll.
maplay is GPL: it is for the reference build only and does not go into the port."""
import collections
import concurrent.futures as cf
import glob
import hashlib
import io
import json
import os
import re
import struct
import subprocess
import tarfile
import urllib.request
import zipfile

import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link as r  # noqa: E402
import symbols as y  # noqa: E402

DL, OUT = os.path.join(r.REF, "dl"), os.path.join(r.REF, "lib")
FETCH = {
    "jpeg-6b": ("https://www.ijg.org/files/jpegsrc.v6b.tar.gz", "75c3ec241e9996504fe02a9ed4d12f16b74ade713972f3db9e65ce95cd27e35d"),
    "libpng-1.0.9": ("https://github.com/pnggroup/libpng/archive/refs/tags/v1.0.9.tar.gz",
                     "667d8c955f9bfa0f988b217cea3a828898103c6cb7f302cfd1c5908f1e8f478f"),
    "zlib-1.1.3": ("https://zlib.net/fossils/zlib-1.1.3.tar.gz", "cae5847bc0e1cf113d3f70d037400da3e47c2e2b7b1c96b0b08447a5fbb906f4"),
    "maplay": ("https://archive.org/download/maplay-1A/maplay-1A.zip", "8e73e3ffbef9e1ffd16bc7a9f95363d64dfbc785540a1c4bf47c3727454c2e6d"),
}
LIBS = {        # name in library.json: folder, flags
    "jpeg-6b": ("jpeg-6b", ["/O2"]),
    "libpng-1.0.9": ("libpng-1.0.9", ["/O2", "/DPNG_USER_MEM_SUPPORTED", "/DPNG_NO_STDIO", "/I../zlib-1.1.3"]),
    "zlib-1.1.3": ("zlib-1.1.3", ["/O2"]),
    "maplay-1.90": ("maplay", ["/O2", "/DDAMN_INTEL_BYTE_ORDER", "/DINTEL386"]),
}
DATA = {"maplay-1.90": ["l3table.obj", "scalfact.obj"]}      # members with nothing but tables


def fetch(name):
    if os.path.isdir(os.path.join(OUT, name)):
        return
    url, sha = FETCH[name]
    path = os.path.join(DL, name + "-" + os.path.basename(url))
    if not os.path.exists(path):
        open(path, "wb").write(urllib.request.urlopen(url, timeout=60).read())
    data = open(path, "rb").read()
    have = hashlib.sha256(data).hexdigest()
    if have != sha:
        sys.exit("%s: SHA-256 is %s" % (path, have))
    if name == "maplay":
        inner = zipfile.ZipFile(io.BytesIO(data)).open("mp1A_src.zip")
        zipfile.ZipFile(io.BytesIO(inner.read())).extractall(os.path.join(OUT, name))
    else:
        tarfile.open(fileobj=io.BytesIO(data)).extractall(OUT, filter="data")


def edit(folder, name, *changes):
    """from the untouched file (kept as NAME.orig) every time"""
    path = os.path.join(folder, name)
    if not os.path.exists(path + ".orig"):
        os.rename(path, path + ".orig")
    s = open(path + ".orig", encoding="latin1").read()
    for a, b in changes:
        if a not in s:
            sys.exit("%s: not found: %s" % (name, a))
        s = s.replace(a, b)
    open(path, "w", encoding="latin1").write(s)


def prepare():
    for d in (DL, OUT):
        os.makedirs(d, exist_ok=True)
    with cf.ThreadPoolExecutor(4) as ex:
        list(ex.map(fetch, FETCH))
    jpeg, maplay = os.path.join(OUT, "jpeg-6b"), os.path.join(OUT, "maplay")
    open(os.path.join(jpeg, "jconfig.h"), "w").write(open(os.path.join(jpeg, "jconfig.vc")).read())
    # retail: structures of the public headers packed to 4, files and memory from the engine (0x00566608, 0x00575d20)
    edit(jpeg, "jpeglib.h", ('#include "jmorecfg.h"', '#include "jmorecfg.h"\n#pragma pack(push, 4)'),
         ("#ifdef JPEG_INTERNALS\n#include", "#pragma pack(pop)\n#ifdef JPEG_INTERNALS\n#include"))
    io_ = "#undef %s\n#define %s %s\nextern size_t %s(void *, size_t, size_t, void *);\n"
    edit(jpeg, "jdatadst.c", ('#include "jerror.h"\n', '#include "jerror.h"\n' + io_ % (("JFWRITE", "JFWRITE(file, buf, size) FUN_0055e270((void *)(buf), 1, size, file)", "", "FUN_0055e270"))),
         ("  fflush(dest->outfile);", ""), ("  if (ferror(dest->outfile))\n    ERREXIT(cinfo, JERR_FILE_WRITE);", ""))
    edit(jpeg, "jdatasrc.c", ('#include "jerror.h"\n', '#include "jerror.h"\n' + io_ % (("JFREAD", "JFREAD(file, buf, size) FUN_0055e220((void *)(buf), 1, size, file)", "", "FUN_0055e220"))))
    edit(jpeg, "jmemnobs.c", ('#include "jmemsys.h"', '#include "jmemsys.h"\nextern void *HMU_fn_p_vMalloc(unsigned long, int);\nextern void HMU_fn_vFree(void **, int);'),
         ("malloc(sizeofobject)", "HMU_fn_p_vMalloc(sizeofobject, 1)"), ("free(object)", "HMU_fn_vFree(&object, 1)"))
    # the game's Ibitstream and Obuffer in place of the library's
    game = open(os.path.join(r.TREE, "include", "SND", "maplay.hpp")).read()

    def cls(name):
        return re.search(r"(?ms)^class %s\n\{.*?^\};\n" % name, game).group(0)
    head = '#include "all.h"\nnamespace usnd { class CUnknownMpeg0; }\n'
    open(os.path.join(maplay, "ibitstr.h"), "w").write(
        "#ifndef BITSTREAM_H\n#define BITSTREAM_H\n" + head + "enum e_syncmode { INITIAL_SYNC, STRICT_SYNC };\n"
        + cls("Ibitstream").replace("    ~Ibitstream();", "    ~Ibitstream();\n    uint32 file_size() const { return 0; }  // nothing asks") + "#endif\n")
    # append: from retail's compute_pcm_samples (0x0043b540): positions in bytes, samples stay float and are not clipped
    open(os.path.join(maplay, "obuffer.h"), "w").write(
        "#ifndef OBUFFER_H\n#define OBUFFER_H\n#include <stdio.h>\n" + head + "class MPEG_Args;\n"
        + cls("Obuffer").replace("    ~Obuffer();", """    ~Obuffer();
    void append(uint32 channel, real value)
    {
        *(real *)((char *)m_p_fBuffer + m_a2_uiPos[channel]) = value;
        m_a2_uiPos[channel] += m_uiNbChannels * sizeof(real);
    }""") + "#endif\n")
    # three functions of its Ibitstream are the library's, the rest is the game's; it reads through the game's reader
    p = os.path.join(maplay, "ibitstr.cpp")
    if not os.path.exists(p + ".orig"):
        os.rename(p, p + ".orig")
    s = open(p + ".orig", encoding="latin1").read()
    own = [s[s.rindex("\n", 0, s.index("Ibitstream::" + f)) + 1:s.index("\n}", s.index("Ibitstream::" + f)) + 2]
           for f in ("read_frame", "get_bits", "set_syncword")]
    own[0] = own[0].replace("(bool) ((numread=read(fd,buffer,bytesize)) != -1)", "((numread=m_poReader->fv_uiRead(buffer,bytesize)) != -1)")
    open(p, "w", encoding="latin1").write(
        '#include "ibitstr.h"\n' + s[s.index("#define swap_int32"):s.index("#endif  // DAMN")]
        + "class usnd::CUnknownMpeg0 { public: virtual void f() = 0; virtual uint32 fv_uiRead(void *, uint32) = 0; };\n" + "\n".join(own))
    p = os.path.join(maplay, "synfilt.cpp")
    s = open(p, encoding="latin1").read()
    open(p, "w", encoding="latin1").write(s.replace("clip(pcm_sample)", "pcm_sample").replace(") * scalefactor);", "));      // retail does not scale: 0x0043b5f9"))
    # the game's decoder holds its bit reserve instead of a pointer to one (as its header has it)
    for name in ("layer3.h", "layer3.cpp"):
        p = os.path.join(maplay, name)
        s = open(p, encoding="latin1").read()
        s = re.sub(r"\bbr\s*=\s*new Bit_Reserve(\(\))?;|delete br;", "", s.replace("Bit_Reserve *br;", "Bit_Reserve br;").replace("br->", "br."))
        s = re.sub(r",(\s*)br\)", r",\1&br)", s)
        open(p, "w", encoding="latin1").write(s)


def members():
    d = collections.defaultdict(list)
    for va, f in json.load(open(os.path.join(y.LOCAL["decomp"], "docs", "library.json"))).items():
        if f["lib"] in LIBS:
            d[f["lib"], f["member"]].append((int(va, 16), f["name"], f["len"]))
    return d


def build(lib, member, flags=None):
    folder, own = LIBS[lib]
    cwd = os.path.join(OUT, folder)
    src = glob.glob(os.path.join(cwd, member[:-4] + ".c*"))[0]
    p = subprocess.run([os.path.join(r.BIN, "CL.EXE"), "/nologo", "/c", "/W1", "/MT", "/DWIN32", *(flags or own), *[x for x in own if x[:2] == "/I"],
                        "/Fo" + os.path.join(cwd, member), src], env=r.ENV, capture_output=True, text=True, errors="replace", cwd=cwd)
    if p.returncode:
        sys.exit("%s: %s" % (src, p.stdout[-800:]))
    return os.path.join(cwd, member)


def compare(exe, obj, functions):
    """names of the functions that differ from retail"""
    sections, symbols = y.coff(obj)
    place = {s[0]: s for s in symbols.values() if 0 < s[2] <= len(sections)}
    bad = []
    for va, name, n in functions:
        s = place.get(name)
        if not s:
            bad.append(name + " (absent)")
            continue
        _, body, rels = sections[s[2] - 1]
        mine, there = bytearray(body[s[1]:s[1] + n]), exe.read(va, n)
        for o, _, _ in rels:
            o -= s[1]
            if 0 <= o <= len(mine) - 4:
                mine[o:o + 4] = there[o:o + 4]
        if bytes(mine) != there:
            bad.append(name)
    return bad


def bink():
    """import library from the dll's exports; its symbols carry the decoration in the dll's table too"""
    dll = os.path.join(os.path.dirname(y.LOCAL["retail"]), "binkw32.dll")
    e = y.Exe(dll)
    pe = struct.unpack_from("<I", e.data, 60)[0]
    t = e.base + struct.unpack_from("<I", e.data, pe + 120)[0]
    count, table = struct.unpack("<I", e.read(t + 24, 4))[0], e.base + struct.unpack("<I", e.read(t + 32, 4))[0]
    names = [e.read(e.base + struct.unpack("<I", e.read(table + 4 * i, 4))[0], 80).split(b"\0")[0].decode() for i in range(count)]
    path = os.path.join(OUT, "binkw32")
    open(path + ".def", "w").write("LIBRARY binkw32.dll\nEXPORTS\n" + "\n".join(n[1:] for n in names if re.match(r"_\w+@\d+$", n)))
    subprocess.run([os.path.join(r.BIN, "LINK.EXE"), "/lib", "/nologo", "/machine:ix86", "/def:" + path + ".def", "/out:" + path + ".lib"],
                   env=r.ENV, check=True, capture_output=True)
    d = bytearray(open(path + ".lib", "rb").read())
    for m in re.finditer(rb"\0\0\xff\xff\0\0\x4c\x01", bytes(d)):    # short import: name as in the symbol, not without its first _
        o = m.start() + 18
        d[o] = d[o] & 3 | 1 << 2
    open(path + ".lib", "wb").write(d)


def main():
    r.objects()
    prepare()
    exe, todo = y.Exe(y.LOCAL["retail"]), members()
    with cf.ThreadPoolExecutor(6) as ex:
        objs = dict(zip(todo, ex.map(lambda k: build(*k), todo)))
    for lib in LIBS:
        mine = [k for k in todo if k[0] == lib]
        bad = [x for k in mine for x in compare(exe, objs[k], todo[k])]
        n = sum(len(todo[k]) for k in mine)
        print("%s: %d of %d functions as in retail%s" % (lib, n - len(bad), n, "; not: " + ", ".join(bad[:12]) if bad else ""))
        rsp = os.path.join(OUT, lib + ".rsp")
        open(rsp, "w").write("\n".join('"%s"' % o for o in [objs[k] for k in mine] + [build(lib, m) for m in DATA.get(lib, [])]))
        subprocess.run([os.path.join(r.BIN, "LINK.EXE"), "/lib", "/nologo", "/out:" + os.path.join(OUT, lib + ".lib"), "@" + rsp],
                       env=r.ENV, check=True, capture_output=True)
    bink()


if __name__ == "__main__":
    main()
