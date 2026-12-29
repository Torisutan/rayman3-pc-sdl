"""listing.py FUNCTION .. : floating-point instructions, calls and jumps of functions in the original compiler's objects

Needs build/ref (link.py). Shows in which order a sum is added and which values are stored. TAIL=N: the last N characters."""
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link as r  # noqa: E402

M = open(os.path.join(r.REF, "probe.map")).read()
objs={}
for n in sys.argv[1:]:
    m=re.search(r'\s_%s\s+[0-9a-f]{8}.*?(\S+\.obj)'%n,M); objs.setdefault(m[1],[]).append(n)
P={o:subprocess.Popen([os.path.join(r.BIN,'LINK.EXE'),'-dump','-disasm',os.path.join(r.REF,'obj',o)],env=r.ENV,stdout=subprocess.PIPE,text=True,errors='replace') for o in objs}
for o,p in P.items():
    T=p.communicate()[0]
    for n in objs[o]:
        m=re.search(r'(?ms)^_%s:\n(.*?)(?=^_|\Z)'%n,T); print('==',n,o)
        L=[re.sub(r'\s+',' ',re.sub(r'^\s*[0-9A-F]+: (?:[0-9A-F]{2} )+\s*','',l)).strip().replace('dword ptr ','') for l in m[1].splitlines()]
        print('; '.join(l for l in L if re.match(r'f|call|ret|j|cmp',l))[-int(os.environ.get("TAIL","0")):][:1500])
