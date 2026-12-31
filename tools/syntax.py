"""syntax.py [clang] [PART ...] : every source file through the current MSVC, or the clang-cl that comes with it (32-bit), errors counted by kind; all of them
in build/syntax.txt, build/syntax-clang.txt. With PARTs only the files whose path contains one; the others keep their last result.

A call without a declaration, or against it, counts as an error."""
import sys,os,re,subprocess,collections,hashlib,json,concurrent.futures as cf

HERE=os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0,HERE); import lowprio
os.chdir(os.path.dirname(HERE))
VSW=r"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"
vs=subprocess.run([VSW,"-latest","-products","*","-property","installationPath"],capture_output=True,text=True).stdout.strip()
out=subprocess.run('"%s\\VC\\Auxiliary\\Build\\vcvars32.bat" >nul && set'%vs,shell=True,capture_output=True,text=True,errors='replace').stdout
env=dict(l.split('=',1) for l in out.splitlines() if '=' in l); os.environ['PATH']=next(v for k,v in env.items() if k.upper()=='PATH')
fs=[os.path.join(r,f) for r,_,x in os.walk('src') for f in x if f.lower().endswith(('.c','.cpp')) and not f.startswith('LNX_')]
CLANG='clang' in sys.argv; KEPT='build/syntax-clang.json' if CLANG else 'build/syntax.json'; old=json.load(open(KEPT)) if os.path.exists(KEPT) else {}; new={}
HERE_=os.getcwd().lower()+os.sep; tool=hashlib.sha1(open(__file__,'rb').read()).hexdigest(); seen={}
ROOT_=env['VSINSTALLDIR']+r'\VC\Tools\Llvm\x64\bin\clang-cl.exe'
def digest(f):
    if f not in seen: seen[f]=hashlib.sha1(open(f,'rb').read()).hexdigest() if os.path.exists(f) else ''
    return seen[f]
# a new header could be found before an old one of the same file name: for each file the names count that it or its headers include, and
# those the system has as well (its own headers include each other)
SYSTEM={x.lower() for d in env['INCLUDE'].split(';') if os.path.isdir(d) for x in os.listdir(d)}
HEADERS=sorted(os.path.join(r,f).lower() for b in ('include','src') for r,_,x in os.walk(b) for f in x if not f.lower().endswith(('.c','.cpp')))
asked={}
def includes(f):
    if f not in asked: asked[f]={re.split(r'[\\/]',m)[-1].lower() for m in re.findall(r'(?m)^[ \t]*#[ \t]*include[ \t]*[<"]([^>"\n]+)',open(f,encoding='latin1').read())} if os.path.exists(f) else set()
    return asked[f]
def key(f,uses):
    near=SYSTEM.union(*(includes(x) for x in [f,*uses]))
    return hashlib.sha1('\n'.join([tool,*(h for h in HEADERS if os.path.basename(h) in near),digest(f)]+[u+digest(u) for u in uses]).encode()).hexdigest()
def used(l):
    """the header of ours that a line of /showIncludes names; None for other lines, '' for the system's"""
    m=re.match(r'[^()]*:\s+((?:[A-Za-z]:|include|src)[\\/].*)$',l)
    if not m: return None
    u=os.path.normpath(m[1]).lower(); u=u[len(HERE_):] if u.startswith(HERE_) else u
    return u if u.startswith(('include\\','src\\')) else ''
def check_clang(f):
    p=subprocess.run([ROOT_,'--target=i686-pc-windows-msvc','/nologo','/Zs','/showIncludes:user','/W0','/arch:SSE2','-ferror-limit=0','-fno-caret-diagnostics','/DWIN32','/D_CRT_SECURE_NO_WARNINGS','/D_CRT_NONSTDC_NO_WARNINGS','/Iinclude','/Isrc','/external:I','build/vcpkg/x86-windows-static/include','/external:W0',f],env=env,capture_output=True,text=True,errors='replace')
    x=(p.stdout+p.stderr).splitlines(); uses=sorted({u for l in x for u in [used(l)] if u})
    return [(f,uses,int(any(re.search(r'error:',l) for l in x)),'\n'.join(l for l in x if used(l) is None)+'\n')]
# warnings that count as errors: calls against the declaration, and every kind of /W4 of which none is left
ERRORS=[4013,4020,4024,4028,4029,4047,4133, 4005,4018,4057,4101,4115,4146,4152,4189,4210,4245,4267,4305,4310,4389,4456,4459,4474,4477,4565,4706,5287]
def check(group):
    """one compiler for several files: it prints each file's name before its messages"""
    p=subprocess.run(['cl','/nologo','/Zs','/showIncludes','/W0','/DWIN32','/D_CRT_SECURE_NO_WARNINGS','/D_CRT_NONSTDC_NO_WARNINGS','/permissive-',*('/we%d'%w for w in ERRORS),'/Iinclude','/Isrc','/external:I','build/vcpkg/x86-windows-static/include','/external:W0',*group],env=env,capture_output=True,text=True,errors='replace')
    parts=[]
    for l in p.stdout.splitlines():
        if len(parts)<len(group) and l.strip()==os.path.basename(group[len(parts)]): parts.append([])
        if parts: parts[-1].append(l)
    if len(parts)!=len(group): sys.exit('compiler output not understood: '+p.stdout[-300:]+p.stderr)
    uses=[sorted({u for l in x for u in [used(l)] if u}) for x in parts]; parts=[[l for l in x if used(l) is None] for x in parts]
    return [(f,u,int(any(re.search(r'error C\d+',l) for l in x)),'\n'.join(x)+'\n') for f,u,x in zip(group,uses,parts)]
fs.sort(); PARTS=[a.replace('/',os.sep) for a in sys.argv[1:] if a!='clang']; todo=[f for f in fs if not(PARTS and f in old and not any(p in f for p in PARTS)) and (len(old.get(f,[]))!=4 or old[f][0]!=key(f,old[f][3]))]; print(len(todo),'files to check')
groups=[g for e in ('.c','.cpp') for x in [[f for f in todo if f.lower().endswith(e)]] for g in (x[i:i+12] for i in range(0,len(x),12))]
new={f:old[f] for f in fs if f not in set(todo)}
with cf.ThreadPoolExecutor(int(os.environ.get("R3_JOBS") or os.cpu_count())) as ex:
    for done in ex.map(check_clang,todo) if CLANG else ex.map(check,groups):
        for f,u,c,o in done: new[f]=[key(f,u),c,o,u]
R=[(f,*new[f][1:3]) for f in fs]
json.dump(new,open(KEPT,'w'))
open('build/syntax-clang.txt' if CLANG else 'build/syntax.txt','w',encoding='utf8').write('\n'.join(o for _,_,o in R))
for e in ('.c','.cpp'):
    s=[r for r in R if r[0].endswith(e)]; print(e,len(s),'files, clean',sum(r[1]==0 for r in s))
E=sorted({l.strip() for _,_,o in R for l in o.splitlines() if re.search(r'error:' if CLANG else r'error C\d+',l)})
print(len(E),'distinct errors')
if CLANG:
    for m,n in collections.Counter(re.sub(r"'[^']*'","'x'",l.split('error: ',1)[1])[:110] for l in E).most_common(25): print(n,m)
    sys.exit()
for (c,m),n in collections.Counter((re.search(r'error (C\d+)',l)[1],re.sub(r"'[^']*'","'x'",l.split('error ',1)[1])[:100]) for l in E).most_common(25): print(n,m)
