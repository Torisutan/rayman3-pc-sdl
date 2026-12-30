"""syntax.py : every source file through the current MSVC (32-bit), errors counted by kind; all of them in build/syntax.txt

A call without a declaration, or against it, counts as an error."""
import sys,os,re,subprocess,collections,hashlib,json,concurrent.futures as cf

HERE=os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0,HERE); import lowprio
os.chdir(os.path.dirname(HERE))
VSW=r"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"
vs=subprocess.run([VSW,"-latest","-products","*","-property","installationPath"],capture_output=True,text=True).stdout.strip()
out=subprocess.run('"%s\\VC\\Auxiliary\\Build\\vcvars32.bat" >nul && set'%vs,shell=True,capture_output=True,text=True,errors='replace').stdout
env=dict(l.split('=',1) for l in out.splitlines() if '=' in l); os.environ['PATH']=next(v for k,v in env.items() if k.upper()=='PATH')
fs=[os.path.join(r,f) for r,_,x in os.walk('src') for f in x if f.lower().endswith(('.c','.cpp'))]
KEPT='build/syntax.json'; old=json.load(open(KEPT)) if os.path.exists(KEPT) else {}; new={}
HERE_=os.getcwd().lower()+os.sep; tool=hashlib.sha1(open(__file__,'rb').read()).hexdigest(); seen={}
def digest(f):
    if f not in seen: seen[f]=hashlib.sha1(open(f,'rb').read()).hexdigest() if os.path.exists(f) else ''
    return seen[f]
# a new header could be found before an old one, so the names of all headers count too
names=hashlib.sha1('\n'.join(sorted(os.path.join(r,f) for b in ('include','src') for r,_,x in os.walk(b) for f in x if not f.lower().endswith(('.c','.cpp')))).encode()).hexdigest()
def key(f,uses): return hashlib.sha1('\n'.join([tool,names,digest(f)]+[u+digest(u) for u in uses]).encode()).hexdigest()
def used(l):
    """the header of ours that a line of /showIncludes names; None for other lines, '' for the system's"""
    m=re.match(r'[^()]*:\s+((?:[A-Za-z]:|include|src)[\\/].*)$',l)
    if not m: return None
    u=os.path.normpath(m[1]).lower(); u=u[len(HERE_):] if u.startswith(HERE_) else u
    return u if u.startswith(('include\\','src\\')) else ''
def check(group):
    """one compiler for several files: it prints each file's name before its messages"""
    p=subprocess.run(['cl','/nologo','/Zs','/showIncludes','/W0','/DWIN32','/D_CRT_SECURE_NO_WARNINGS','/D_CRT_NONSTDC_NO_WARNINGS','/we4013','/we4020','/we4024','/we4028','/we4029','/we4047','/we4133','/Iinclude','/Isrc',*group],env=env,capture_output=True,text=True,errors='replace')
    parts=[]
    for l in p.stdout.splitlines():
        if len(parts)<len(group) and l.strip()==os.path.basename(group[len(parts)]): parts.append([])
        if parts: parts[-1].append(l)
    if len(parts)!=len(group): sys.exit('compiler output not understood: '+p.stdout[-300:]+p.stderr)
    uses=[sorted({u for l in x for u in [used(l)] if u}) for x in parts]; parts=[[l for l in x if used(l) is None] for x in parts]
    return [(f,u,int(any(re.search(r'error C\d+',l) for l in x)),'\n'.join(x)+'\n') for f,u,x in zip(group,uses,parts)]
fs.sort(); todo=[f for f in fs if len(old.get(f,[]))!=4 or old[f][0]!=key(f,old[f][3])]; print(len(todo),'files to check')
groups=[g for e in ('.c','.cpp') for x in [[f for f in todo if f.lower().endswith(e)]] for g in (x[i:i+12] for i in range(0,len(x),12))]
new={f:old[f] for f in fs if f not in set(todo)}
with cf.ThreadPoolExecutor(6) as ex:
    for done in ex.map(check,groups):
        for f,u,c,o in done: new[f]=[key(f,u),c,o,u]
R=[(f,*new[f][1:3]) for f in fs]
json.dump(new,open(KEPT,'w'))
open('build/syntax.txt','w',encoding='utf8').write('\n'.join(o for _,_,o in R))
for e in ('.c','.cpp'):
    s=[r for r in R if r[0].endswith(e)]; print(e,len(s),'files, clean',sum(r[1]==0 for r in s))
E=sorted({l.strip() for _,_,o in R for l in o.splitlines() if re.search(r'error C\d+',l)})
print(len(E),'distinct errors')
for (c,m),n in collections.Counter((re.search(r'error (C\d+)',l)[1],re.sub(r"'[^']*'","'x'",l.split('error ',1)[1])[:100]) for l in E).most_common(25): print(n,m)
