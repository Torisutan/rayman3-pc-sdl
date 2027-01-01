# wide.py LEVEL... : walks a level along the types of the sources; how many of the pointers that .ptr lists are met, and where the two contradict.
# No LEVEL: all levels, four at a time, with a summary. Types: tools/wide_types.py. Why: docs/WIDE.md

import sys,struct,pickle,re,collections,bisect,os
T,N,G=pickle.load(open("build/types.pickle","rb")); DIR=os.environ.get("RAYMAN3_GAME_DIR","C:/Games/Rayman3")+"/Gamedatabin/"
import functools
@functools.cache
def res(k):
    while k and T.get(k,("",))[0]=="alias": k=T[k][1]
    if k and T[k][0]=="decl" and T[k][1] in N: k=N[T[k][1]]
    return k
@functools.cache
def size(k):
    k=res(k); t=T[k] if k else ("void",)
    if t[0] in("struct","union"): return t[2]
    if t[0] in("ptr","func"): return 4
    if t[0]=="base": return t[2]
    if t[0]=="array":
        n=size(t[1]); 
        for x in t[2]: n*=x
        return n
    return 0
FL={}
def flat(k):
    "pointer slots of a type: (offset, target type, where, in a union)"
    k=res(k)
    if k in FL: return FL[k]
    o=[]
    if k:
        t=T[k]
        if t[0]=="ptr": o=[(0,t[1],"*",False)]
        elif t[0] in("struct","union"):
            for m in t[3]:
                for s in flat(m[2]): o.append((m[1]+s[0],s[1],"%s.%s"%(t[1],m[0]) if s[2]=="*" else s[2],s[3] or t[0]=="union"))
        elif t[0]=="array":
            e=size(t[1]); n=size(k)//e if e else 0; f=flat(t[1])
            if f: o=[(i*e+s[0],)+s[1:] for i in range(n) for s in f]
    FL[k]=o; return o
@functools.cache
def name(k):
    k=res(k)
    if not k: return "void"
    t=T[k]; return t[1] or "?" if t[0] in("struct","union","base","decl") else t[0]
h=open("include/PLD/pld_call.h",encoding="latin-1").read(); E={}; v=-1
for m in re.finditer(r"^\s*(e\w+)\s*(?:=\s*(\w+))?\s*,?",h[h.rindex("{",0,h.index("eStructChar"))+1:],re.M):
    if m[1]=="eAnimStackGeneral": break
    v=int(m[2],0) if m[2] else v+1; E[m[1]]=v
c=open("src/PLD/pld_call.c",encoding="latin-1").read(); a=c.index("g_stStructArray[eNbStruct]"); SZ=[int(x) for x in re.findall(r"\d+",c[c.index("{",a):c.index("}",a)])]
LINK={1:"HIE_tdstSuperObject_",2:"tdstEngineObject_",4:"SECT_tdstSector_",8:"PO_tdstPhysicalObject_",0x10:"PO_tdstPhysicalObject_",0x20:"IPO_tdstInstanciatedPhysicalObject_",0x40:"IPO_tdstInstanciatedPhysicalObject_",0x400:"GEO_tdstGeometricObject_",0x80000:"HIE_tdstModifierObject_"}
NODE={21:"tdstLipsSynchroTable_",22:"tdstFamilyList_",23:"tdstEngineObject_",24:"tdstState_",25:"HIE_tdstSuperObject_",26:"tdstSuperObjectLinks_",27:"WP_tdstWayPoint_",29:"tdstComport_",31:"_SND_tdstBlockEvent",32:"tdstObjectsTablesList_",33:"GMT_tdstGameMaterial_",34:"GLI_tdstMaterial_",35:"tdstParticleGenerator_",37:"AI_tdstAIModel_",38:"GLI_tdstLight_",40:"WP_tdstGraph_",41:"tdstMacro_",43:"CINE_tdstCine_",14:"IPT_tdstEntryElement_",15:"MTH3D_tdstVector_"}
VAR={10:"tdstComport_",11:"tdstState_",13:"IPT_tdstEntryElement_",14:"_SND_tdstBlockEvent",15:"GLI_tdstLight_",16:"GMT_tdstGameMaterial_",17:"GLI_tdstMaterial_",18:"tdstEngineObject_",19:"WP_tdstWayPoint_",20:"WP_tdstGraph_",22:"HIE_tdstSuperObject_",23:"tdstSuperObjectLinks_"}
ARR={27:18,28:19,29:20,31:22,32:23,33:14,34:17}
GEOEL={1:"IndexedTriangles_",2:"FaceMapDescriptors_",3:"Sprite_",4:"TMeshes_",5:"Points_",6:"Lines_",7:"Spheres_",8:"AlignedBoxes_",9:"Cones_",13:"DeformationSetInfo_"}
RULED={"GEO_tduVSObject_","HIE_tduLinkedObject_","tduGetSetParamForNode_","tduGetSetParam_","tduIdInterpret_"}
def offs(n): return {m[0]:m[1] for m in T[res(N[n])][3]}
VOID={"IPO_tdstInstanciatedPhysicalObject_._hCurrentRadiosity":"ISI_tdstISI_","GLI_g_d_hRLIsOfObjectsWithBuffers[]":"ISI_tdstISI_","GLI_g_d_hRLIsOfObjectsWithBuffers":"ISI_tdstISI_","IPO_tdstInstanciatedPhysicalObject_.a_hRadiosity[]":"ISI_tdstISI_","g_hCollisionGeoObj":"COL_tdstCollideObject_","g_hStaticCollisionGeoObj":"COL_tdstCollideObject_","gp_stLight":"GLI_tdstLight_"}
CNT={}   # (struct, field) -> (offset of the count, its width)
for a in """GLI_tdstMaterial_.-
tdstObjectsTablesList_.d_stObjectsTable=wNumberOfElement:2
tdstObjectsTablesList_.d_stInitObjectsTable=wNumberOfElement:2
tdstScriptAI_.p_stComport=ulNbComport:4
tdstComport_.p_stRules=ucNbRules:1
tdstAnim3d_.d_stAnimEvent=ucNumberOfEvents:1
FON_tdstGeneral_.d_sLanguageArray=uwNumberOfLanguages:2
tdst3dData_.hArrayOfChannels=ulNumberOfChannels:4
tdstSuperObjectLinks_.LinkedObj=ulNbLinkedObjects:4
GEO_tdstElementLines_.d_hListOfLinesVisualMaterial=xNbLines:2
GEO_tdstElementSprite_.d_stListOfSprites=xNbSprites:2
GEO_tdstElementSpheres_.d_stListOfSpheres=xNbSpheres:2
GEO_tdstElementCones_.d_stListOfCones=xNbCones:2
GEO_tdstElementAlignedBoxes_.d_stListOfAlignedBoxes=xNbAlignedBoxes:2
COL_tdstElementSpheres_.d_stListOfSpheres=xNbSpheres:2
COL_tdstElementAlignedBoxes_.d_stListOfAlignedBoxes=xNbAlignedBoxes:2
GEO_tdstVisualSet_.d_p_stLodDefinitions=xNbLodDefinitions:2
GEO_tdstElementDeformationSetInfo_.p_stDeformationVertexTable=xNumberOfDeformationVertex:2
GEO_tdstElementDeformationSetInfo_.p_stBorderTable=ucNumberOfLinks:1
IPT_tdstInput_.d_stEntryElementArray=ulNumberOfEntryElement:4
IPT_tdstInput_.d_stCommandElementArray=ulNumberOfCommandElement:4
IPT_tdstEntryElement_.d_stKeyWordElementArray=ulNumberOfKeyWordElement:4
tdstAlways_.d_stAlwaysSuperObject=ulMaxNumberOfAlways:4
tdstAlways_.d_stAlwaysEngineObjectInit=ulMaxNumberOfAlways:4
tdstAlways_.d_hAlwaysGenerator=ulMaxNumberOfAlways:4
tdstListOfMacro_.p_stMacro=ucNbMacro:1
ISI_tdstISI_.d_stISILOD=xNbISILOD:2
MOR_stMorphObject_.d_stMorphVector=ulNbVectors:4
tdstActionTable_.p_stEntry=ucNbEntries:1
VID_tdstGeneral_.p_stVideos=ulNumberOfVideos:4
VID_tdstGeneral_.a_stVideoLanguages=ulNumberOfLanguages:4""".split():
    if "=" in a:
        k,v=a.split("="); st,fd=k.split("."); cf,w=v.split(":"); CNT[st,offs(st)[fd]]=(offs(st)[cf],int(w))
class Mem: pass
N["HIE_tdstSuperObject_*"]=("ptrSO",); T[("ptrSO",)]=("ptr",N["HIE_tdstSuperObject_"])
N["NotUsed*"]=("NU*",); T[("NU*",)]=("ptr",("NU",)); S_=N["HIE_tdstSuperObject_*"]; T[("NU",)]=("struct","NotUsed",16,[("hSuperObject",0,S_),("hNext",4,("NU*",)),("hPrev",8,("NU*",)),("hFather",12,("NUL*",))])
T[("NUL*",)]=("ptr",("NUL",)); T[("NUL",)]=("struct","NotUsedList",12,[("hFirst",0,("NU*",)),("hLast",4,("NU*",))])
CHAR=[k for k,t in T.items() if t[0]=='base' and t[1]=='char'][0]
ADV=2; CPX=4
GROW='grow' in sys.argv
def SZLIM(M,t,x):
    if name(t)=="DNM_stDynamics": e=M.rd(x+12); return 999 if e&CPX else 468 if e&ADV else 332
    if name(t)=="tdst_EntryActions_": return SZ[E["eStructEntryActions"]]
    return 1<<30
@functools.cache
def unruled(t): return [q for q in flat(t) if q[2].split(".")[0] not in RULED and q[2]!="tdstObjectsTableElement_.h_Target"]
@functools.cache
def sure(t): return [(q[0],q[2]) for q in flat(t) if not q[3] and q[2]!="tdstObjectsTableElement_.h_Target"]
@functools.cache
def slots(t): return {q[0] for q in flat(t)}
def load(files):
    M=Mem(); M.b={}; M.P={}; raw={}
    base={0:0x10000000,2:0x20000000,1:0x30000000}
    for i,f in files.items():
        l=open(DIR+f+".lvl","rb").read(); d=open(DIR+f+".ptr","rb").read(); raw[i]=(struct.unpack_from("<I",l)[0],d); M.b[i]=(base[i],l[4:])
    def rd(x):
        for B,d in M.b.values():
            if B<=x<=B+len(d)-4: return struct.unpack_from("<I",d,x-B)[0]
    M.rd=rd
    for i,(nl,d) in raw.items():
        k=struct.unpack_from("<I",d)[0]; w=struct.unpack_from("<%dI"%(2*k),d,4)
        for j in range(k): x=base[i]+w[2*j+1]; M.P[x]=base[w[2*j]]+rd(x)
        w=struct.unpack_from("<%dI"%(4*nl),d,4+8*k)
        for j in range(nl): M.P[base[w[4*j+1]]+w[4*j]]=base[w[4*j+3]]+w[4*j+2]
    return M
def walk(files,hooks=None):
    M=load(files); P=M.P; met={}; ruled=collections.Counter(); walk.ruled=ruled; outside=collections.Counter(); number=collections.Counter(); walk.number=number; RLI=[0]; SOUND=set(); met_sound=set(); walk.sound=(SOUND,met_sound); BUF=[0]; edge={}; origin=collections.Counter(); where={}; walk.origin=origin; walk.where=where; walk.edge=edge; walk.outside=outside; seen={}; todo=[]; bad=collections.Counter(); hidden=collections.Counter(); objs={}
    def slot(x,t,w,u):
        if x in SOUND: met_sound.add(x); return
        if x in P:
            if t is None or res(t) is None: t=N.get(VOID.get(w),t)
            met.setdefault(x,w); todo.append((P[x],t,w)); edge.setdefault((P[x],name(t)),(x,w))
        elif M.rd(x) and not u: bad[w]+=1
    def obj(x,t,w):
        t=res(t)
        if t is None: hidden["-> "+w]+=1; return
        if (x,name(t)) in seen: return
        seen[x,name(t)]=w
        if M.rd(x) is None or M.rd(x+max(size(t)-4,0)&~3) is None: outside[name(t)+' <- '+w]+=1; return
        f=flat(t); lim=SZLIM(M,t,x)
        wrong=[k for o,k in sure(t) if x+o not in P and o<lim and x+o not in SOUND and M.rd(x+o) not in(0,0xcdcdcdcd,0xffffffff)]
        if name(t)=="tdstEventInTable_" and b(x+4)>=2 and x not in P: seen[x,name(t)]=w; return   # a number, not a pointer
        if wrong:
            origin[w,name(t),tuple(wrong[:3])]+=1; where.setdefault((w,name(t),tuple(wrong[:3])),x)
            return
        if f or T[t][0] in("struct","union"): objs[x,t]=w
        n=name(t)
        for o,tt,ww,u in unruled(t):
            if o>=lim: continue
            c=CNT.get((n,o)); q=1
            if c: q=M.rd(x+c[0]&~3)>>8*(x+c[0]&3)&(1<<8*c[1])-1
            if q>20000: ruled['count %s.%d = %x via %s'%(n,o,q,w)]+=1; q=1
            slot(x+o,tt,ww if ww!="*" else w+"[]",u)
            if c and x+o in P:
                e=size(tt)
                for i in range(1,q): todo.append((P[x+o]+i*e,tt,ww))
        for o in range(0,min(size(t),900),4):
            if x+o in P and x+o not in met and o not in slots(t): met[x+o]="number"; number[n,o]+=1
        rule(x,n,w)
    def b(x,w=1): return M.rd(x&~3)>>8*(x&3)&(1<<8*w)-1
    def ty(x,n,w):
        if n in N: slot(x,N[n],w,False)
        else: slot(x,None,w,False)
    def var(x,v,w):
        if v==18 and x in P and M.rd(P[x])==2: v=22
        if v in VAR: ty(x,VAR[v],"%s var %d"%(w,v))
        elif v==9:
            ty(x+4,"HIE_tdstSuperObject_*","list")
            if x+4 in P:
                for i in range(1,b(x+1)): ty(P[x+4]+4*i,"HIE_tdstSuperObject_","list element")
        elif v>=24:
            if M.rd(x)!={24:5,25:7,26:8,30:21}.get(v,ARR.get(v)): ruled["array type differs %d %d"%(v,M.rd(x))]+=1; return
            if v in ARR:
                for i in range(b(x+4)): ty(x+8+4*i,VAR[22 if v==27 and M.rd(P.get(x+8+4*i,x))==2 else ARR[v]],"%s array %d"%(w,v))
    def rule(x,n,w):
        if n=="HIE_tdstSuperObject_":
            k=M.rd(x)
            if k in LINK: ty(x+4,LINK[k],"linked %x"%k)
            elif x+4 in P: ruled["linked object of type %x via %s"%(k if k<99 else 0xbad,w)]+=1
        elif n=="tdstNodeInterpret_":
            k=b(x+7)
            if k in NODE: ty(x,NODE[k],"node %d"%k)
            elif k!=20 and x in P: ruled["node %d has a pointer"%k]+=1
            elif k==20: slot(x,N["tdstDsgVarInfo_"] if 0 else CHAR,"node string",False)
            if k!=8: todo.append((x+8,N[n],w))
        elif n in("GEO_tdstGeometricObject_","COL_tdstCollideObject_"):
            g=n[0]=="G"; c=b(x+(38 if g else 2),2); ts=P.get(x+(16 if g else 12)); el=P.get(x+(20 if g else 16))
            if ts and el:
                if g and x+8 in P:   # a table for every texture function, always eight
                    for i in range(1,8): slot(P[x+8]+4*i,T[res(T[res(T[res(N[n])][3][2][2])][1])][1],"transparency",False)
                for i in range(c):
                    k=b(ts+2*i,2); m=("GEO" if g else "COL")+"_tdstElement"+GEOEL.get(k,"?")
                    if m in N: ty(el+4*i,m,"element %s"%m)
                    else: ruled["%s element %d"%(n[:3],k)]+=1
        elif n=="tdstDsgMem_":
            d=P.get(P.get(x))
            if d:
                info=P.get(d+4)
                for i in range(b(d+12)):
                    o=M.rd(info+16*i); v=M.rd(info+16*i+4)
                    for q,z in((x+4,"init"),(x+8,"memory")):
                        if q in P: var(P[q]+o,v,z)
        elif n=="GEO_tdstVisualSet_":
            if x+12 in P:
                for i in range(b(x+4,2)): ty(P[x+12]+4*i,"MOR_stMorphObject_" if b(x+6,2) else "GEO_tdstGeometricObject_","visual set %d"%b(x+6,2))
        elif n=="tdstObjectsTableElement_":
            k=b(x+12,2)
            if k!=0xffff: ty(x+4,"PO_tdstPhysicalObject_" if k in(0,4) else "tdstEventInTable_","object table target %d"%k)
        elif n=="COL_tdstOctreeNode_":
            if x+24 in P:
                for i in range(1,8): ty(P[x+24]+4*i,n,w)
        elif n=="stLanguage_":
            for i in range(b(x+6,2)) if x in P else (): slot(P[x]+4*i,CHAR,"text",True)
        elif n=="IPT_tdstKeyAndPadDefine_":
            if b(x,2)!=0xffff: todo.append((x+12,N[n],w))
        elif n=="IPO_tdstInstanciatedPhysicalObject_":
            if x+8 in P:
                for i in range(RLI[0]): slot(P[x+8]+4*i,N.get("ISI_tdstISI_"),"radiosity",False)
        elif n=="tdstDsgVar_":
            info=P.get(x+4)
            if info and x in P:
                for i in range(b(x+12)): var(P[x]+M.rd(info+16*i),M.rd(info+16*i+4),"model")
    class R: pass
    r=R(); r.x=0
    def rp(v): slot(r.x,T[res(G[v])][1] if T[res(G[v])][0]=="ptr" else T[res(T[res(G[v])][1])][1],v,False); r.x+=4
    def rt(n): slot(r.x,N[n],n,False); r.x+=4
    def ru(): y=M.rd(r.x); r.x+=4; return y
    def rs(e,t,n=1):
        for i in range(n):
            if t: obj(r.x,t,"root "+e)
            r.x+=SZ[E[e]]
    eng={m[0]:m[2] for m in T[res(G["g_stEngineStructure"])][3]}
    def anims(x,n):
        if not x: return
        tab="g_ax_pA3dGENERAL g_ax_pVectors g_ax_pQuaternions g_ax_pHierarchies g_ax_pNTTO g_ax_pOnlyFrames g_ax_pChannels g_ax_pFramesNumOfNTTO g_ax_pFramesKFIndex g_ax_pKeyFrames g_ax_pEvents g_ax_pMorphData g_ax_pDeformations".split()
        mx=[M.rd(x+20*i+8) for i in range(13*n)]; r.x=x+20*13*n
        for i in range(n):
            for j in range(13):
                if mx[13*i+j]>0: slot(r.x,T[res(T[res(G[tab[j]])][1])][1],tab[j],False); r.x+=4
    def sounds(a,i,n,base):
        for j in range(i,n): SOUND.add(base+M.rd(a+4*j))
    def views():
        slot(r.x,N["tdstViewportManagement_"],"viewports",False)
        for i in range(1,5): todo.append((P[r.x]+16*i,N["tdstViewportManagement_"],"viewports"))
    def fix():
        r.x=0x10000000+12+4+40+12; rp("g_p_stIdentityMatrixOfFix"); rs("eStructFontGeneral",G["FON_g_stGeneral"]); nl=ru()&255; nd=ru()&255
        al=lambda f: size(T[res(eng[f])][1]) if 0 else T[res(eng[f])][2][-1]
        r.x+=nd*al("a_szDemoName")+nd*al("a_szDemoLevelName")+nl*al("a_szLevelName")+30+size(eng["szNextLevelName"])+size(eng["szFirstLevelName"]); r.x+=4-(r.x&3)
        ru(); slot(r.x,T[res(eng["p_stLanguageTable"])][1],"p_stLanguageTable",False); r.x+=4; n=ru(); print("fix: levels",nl,"demos",nd,"textures",n)
        for i in range(n): rp("GLI_gs_aDEFTableOfTextureAlreadyRead")
        r.x+=4*n; rs("eStructInputStructure",G["IPT_g_hInputStructure"]); rp("IPT_gd_hKeyAndPadDefine"); rs("eStructEntryActions",G["g_st_3DOS_EntryActions"])
        n=ru(); 
        for i in range(n): rt("tdstEngineObject_")
        rs("eStructRandomStructure",G["RND_g_stRandomStructure"]); n=ru(); sounds(P.get(r.x),0,n,0x10000000); rp("g_d_ulSoundEventsOfFix"); w=M.rd(r.x); nb=w&255; nf=w>>8&255; r.x+=2
        rs("eStructFont",T[res(G["g_ListOfFonts"])][1],nf); r.x=(r.x+3)&~3
        for i in range(nb): rt("GLI_tdstTexture_")
        rs("eStructGeneralVideos",G["VID_g_stGeneralVideos"]); n=ru()
        for i in range(n): obj(r.x,N.get("stMusicMarkerSlot"),"root markers"); r.x+=40
        q=G["g_aBinDataForMenu"]; rs("eStructDataForMenu",T[res(q)][1],size(q)//size(T[res(q)][1]))
        for i in range(4+35): rt("GLI_tdstMaterial_")
        print("fix header ends at %x, fonts %d %d, markers %d; last word a pointer: %s"%(r.x,nb,nf,n,r.x in P)); met[r.x]="animations"; anims(P.get(r.x),1); return
    def level():
        t=2 in files; texf=M.rd(texcount[0])
        if t:
            r.x=0x20000000; views(); r.x+=4; rs("eStructMainCharacterList",eng["hMainCharacterList"]); rt("GLI_tdstTexture_"); rt("GLI_tdstTexture_")
            for i in range(4): rt("HIE_tdstSuperObject_")
            BUF[0]=ru()
            for v in "GLI_g_d_ucObjectIsInTransition GLI_g_d_hObjectsWithBuffers GLI_g_d_hRLIsOfObjectsWithBuffers".split():
                if r.x in P and v!="GLI_g_d_ucObjectIsInTransition":
                    for i in range(1,BUF[0]): slot(P[r.x]+4*i,T[res(T[res(G[v])][1])][1],v+"[]",False)
                rp(v)
        r.x=0x30000000+4+12+4+40+8+4+0x104+4; n=ru()
        for i in range(n,1024): rp("GLI_gs_aDEFTableOfTextureAlreadyRead")
        r.x+=4*(1024-n)
        if not t:
            rt("GLI_tdstTexture_"); rt("GLI_tdstTexture_"); rt("HIE_tdstSuperObject_"); rt("HIE_tdstSuperObject_"); ru(); rt("HIE_tdstSuperObject_"); rt("HIE_tdstSuperObject_")
        else: r.x+=16; rt("HIE_tdstSuperObject_")
        rp("gs_hFirstSubMapPosition"); rs("eStructAlways",G["g_stAlways"]); rs("eStructObjectTypes",G["g_stObjectTypes"])
        slot(r.x,None,"gp_stLight",False); r.x+=4; rt("HIE_tdstSuperObject_"); slot(r.x,None,"g_hCollisionGeoObj",False); r.x+=4; slot(r.x,None,"g_hStaticCollisionGeoObj",False); r.x+=4
        if not t: views(); r.x+=4
        rs("eStructNotUsedList",("NUL",)); rs("eStructFamilyList",eng["hFamilyList"]); rs("eStructAlwaysActiveCharactersList",eng["hAlwaysActiveCharactersList"])
        if not t: rs("eStructMainCharacterList",eng["hMainCharacterList"])
        rt("HIE_tdstSuperObject_"); ru(); ru(); slot(r.x,T[res(eng["p_hSOL"])][1],"p_hSOL",False); r.x+=4; rt("CINE_Manager_"); RLI[0]=M.rd(r.x)>>8&255; print("radiosity tables",RLI[0]); r.x+=4
        rp("COL_g_d_lTaggedFacesTable"); ru(); slot(r.x,None,"g_hCollisionGeoObj",False); r.x+=4; slot(r.x,None,"g_hStaticCollisionGeoObj",False); r.x+=4; ru(); n=ru(); q=ru(); sounds(P.get(r.x),0,q,0x20000000); sounds(P.get(r.x),q,n+q,0x30000000); rp("g_d_ulSoundEventsOfFix"); rs("eStructSaiStructure",G["SAI_g_stInternalStructure"])
        if not t:
            BUF[0]=ru()
            for v in "GLI_g_d_hObjectsWithBuffers GLI_g_d_hRLIsOfObjectsWithBuffers GLI_g_d_ucObjectIsInTransition".split():
                if r.x in P and v!="GLI_g_d_ucObjectIsInTransition":
                    for i in range(1,BUF[0]): slot(P[r.x]+4*i,T[res(T[res(G[v])][1])][1],v+"[]",False)
                rp(v)
        n=ru()
        if r.x in P:
            for i in range(1,n): ty(P[r.x]+4*i,"GLI_tdstMaterial_","visual material")
        rp("GLI_g_pArrayOfVisualMaterial"); rp("g_hDemoSOList"); n=ru()
        for i in range(n): rt("HIE_tdstSuperObject_"); r.x+=SZ[E["eStructMatrix"]]+8
        print("level header ends at %x, persos %d; last word a pointer: %s"%(r.x,n,r.x in P)); met[r.x]="animations"; anims(P.get(r.x),4)
    texcount=[0x10000000]
    def run():
        while todo: x,t,w=todo.pop(); obj(x,t,w)
    fix(); level(); run(); one=len(met)
    # arrays: behind an object the next one of the same type, up to the next address something points to
    tg=sorted(set(P.values())); grown=collections.Counter(); stop=collections.Counter(); done=set()
    while GROW:
        L=[o for o in objs if o not in done and flat(o[1])]
        if not L: break
        for x,t in L:
            done.add((x,t)); s=size(t); w=objs[x,t]
            if (x+s,t) in objs: continue
            j=bisect.bisect_right(tg,x); e=tg[j] if j<len(tg) else x
            if x+2*s>e: continue
            f=flat(t); g=[x+s+o for o,_,_,u in f]; 
            if any(y not in P and M.rd(y) for y,q in zip(g,f) if not q[3]): stop[name(t)+" <- "+w]+=1; continue
            if not any(y in P for y in g): continue
            obj(x+s,t,w); grown[name(t)+" <- "+w]+=1
        run()
    return M,met,one,bad,hidden,grown,objs,seen
def every():
    import subprocess; from concurrent.futures import ThreadPoolExecutor
    L=sorted(l for l in os.listdir(DIR) if os.path.exists(DIR+l+"/"+l+".lvl"))
    with ThreadPoolExecutor(4) as x: R=list(x.map(lambda l: subprocess.run([sys.executable,"-I",__file__,l],capture_output=True,text=True).stdout,L))
    r=[]; m=collections.Counter(); n=collections.Counter()
    for l,t in zip(L,R):
        a=re.search(r": (\d+) pointers, met (\d+)",t)
        if not a: print("no result:",l); continue
        r.append((int(a[2])/int(a[1]),l,int(a[1]),int(a[2])))
        for x in re.findall(r"^   (\d+) (\('(?:after|in)'.*)$",t,re.M): m[x[1]]+=int(x[0])
        for x in re.findall(r"^   (\d+) \('([^']*)', '([^']*)', \(",t,re.M): n[x[1],x[2]]+=int(x[0])
    print("%d of %d levels, %.2f%% met; lowest %s %.2f%%"%(len(r),len(L),100*sum(x[3] for x in r)/sum(x[2] for x in r),min(r)[1],100*min(r)[0]))
    print("not met:"); [print("  ",v,k) for k,v in m.most_common(20)]; print("contradictions:"); [print("  ",v,k) for k,v in n.most_common(20)]
if __name__=="__main__":
    if len(sys.argv)<2: every()
    for lv in [a for a in sys.argv[1:] if a!='grow']:
        f={0:"fix",1:lv+"/"+lv}
        if os.path.getsize(DIR+lv+"/transit.lvl")>4: f[2]=lv+"/transit"
        M,met,one,bad,hidden,grown,objs,seen=walk(f); P=M.P
        print("%s: %d pointers, met %d (%.1f%%) as single objects, %d (%.1f%%) with arrays"%(lv,len(P),one,100*one/len(P),len(met),100*len(met)/len(P)))
        print("type says pointer, .ptr does not:",sum(bad.values()),bad.most_common(12)); print("void *:",hidden.most_common(25)); print("rules:",walk.ruled.most_common(30)); print("outside the area:",walk.outside.most_common(12)); print("pointer, but the type says number:",walk.number.most_common(20)); print("sound numbers:",len(walk.sound[0]),"met",len(walk.sound[1])); print("contradictions, not followed:",sum(walk.origin.values())); [print("  ",n,k,hex(walk.where[k]),[hex(M.rd(walk.where[k]+4*i) or 0) for i in range(8)]) for k,n in walk.origin.most_common(30)]; print("arrays:",grown.most_common(25))
        # unexplained ones by the nearest object before
        K=sorted((x,size(t) or 1,name(t),w) for (x,t),w in objs.items()); xs=[k[0] for k in K]; near=collections.Counter()
        for x in P:
            if x not in met:
                j=bisect.bisect_right(xs,x)-1; k=K[j]; d=x-k[0]; near[("in" if d<k[1] else "after",k[2],k[3],d if d<k[1] else "")]+=1
        print("not met:"); [print("  ",n,k) for k,n in near.most_common(30)]
