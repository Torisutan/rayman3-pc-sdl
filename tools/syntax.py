"""syntax.py : every source file through the current MSVC (32-bit), errors counted by kind; all of them in build/syntax.txt

A call without a declaration, or against it, counts as an error."""
import sys,os,re,subprocess,collections,concurrent.futures as cf

HERE=os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0,HERE); import lowprio
os.chdir(os.path.dirname(HERE))
VSW=r"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"
vs=subprocess.run([VSW,"-latest","-products","*","-property","installationPath"],capture_output=True,text=True).stdout.strip()
out=subprocess.run('"%s\\VC\\Auxiliary\\Build\\vcvars32.bat" >nul && set'%vs,shell=True,capture_output=True,text=True,errors='replace').stdout
env=dict(l.split('=',1) for l in out.splitlines() if '=' in l); os.environ['PATH']=next(v for k,v in env.items() if k.upper()=='PATH')
fs=[os.path.join(r,f) for r,_,x in os.walk('src') for f in x if f.lower().endswith(('.c','.cpp'))]
def one(f):
    p=subprocess.run(['cl','/nologo','/Zs','/W0','/DWIN32','/D_CRT_SECURE_NO_WARNINGS','/D_CRT_NONSTDC_NO_WARNINGS','/we4013','/we4020','/we4024','/we4028','/we4029','/we4047','/we4133','/Iinclude','/Isrc',f],env=env,capture_output=True,text=True,errors='replace')
    return f,p.returncode,p.stdout
with cf.ThreadPoolExecutor(6) as ex: R=list(ex.map(one,sorted(fs)))
open('build/syntax.txt','w',encoding='utf8').write('\n'.join(o for _,_,o in R))
for e in ('.c','.cpp'):
    s=[r for r in R if r[0].endswith(e)]; print(e,len(s),'files, clean',sum(r[1]==0 for r in s))
E=sorted({l.strip() for _,_,o in R for l in o.splitlines() if re.search(r'error C\d+',l)})
print(len(E),'distinct errors')
for (c,m),n in collections.Counter((re.search(r'error (C\d+)',l)[1],re.sub(r"'[^']*'","'x'",l.split('error ',1)[1])[:100]) for l in E).most_common(25): print(n,m)
