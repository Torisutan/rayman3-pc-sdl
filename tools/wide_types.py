# wide_types.py : the types of build/ty/*.o (debug information) -> build/types.pickle, for tools/wide.py
# The objects come from the 32-bit Linux build folder: a source compiled with -g -O0 -fno-eliminate-unused-debug-types
# (pld_call, Procedu1, PC_DrawObj, Anim, AGO2, GeoObj2, CsSphElt, IPO_RLI see all headers needed). Needs pyelftools (pip install --target build/py pyelftools).
import sys,glob,pickle,collections
sys.path.insert(0,"build/py")
from elftools.elf.elffile import ELFFile
T={}; names={}; glob_={}
def at(d,a):
    x=d.attributes.get(a); return x.value if x else None
def nm(d):
    x=at(d,"DW_AT_name"); return x.decode() if x else None
for f in sorted(glob.glob("build/ty/*.o")):
    dw=ELFFile(open(f,"rb")).get_dwarf_info(relocate_dwarf_sections=True)
    for cu in dw.iter_CUs():
        def key(d): return (f,d.offset)
        def ref(d): 
            return key(d.get_DIE_from_attribute("DW_AT_type")) if "DW_AT_type" in d.attributes else None
        for d in cu.iter_DIEs():
            t=d.tag; k=key(d)
            if t in("DW_TAG_structure_type","DW_TAG_union_type"):
                if at(d,"DW_AT_declaration"): T[k]=("decl",nm(d)); continue
                T[k]=("struct" if t[7]=="s" else "union",nm(d),at(d,"DW_AT_byte_size"),[(nm(c),at(c,"DW_AT_data_member_location") or 0,ref(c),at(c,"DW_AT_data_bit_offset")) for c in d.iter_children() if c.tag=="DW_TAG_member"])
                if nm(d): names[nm(d)]=k
            elif t in("DW_TAG_pointer_type","DW_TAG_reference_type"): T[k]=("ptr",ref(d))
            elif t in("DW_TAG_typedef","DW_TAG_const_type","DW_TAG_volatile_type"):
                T[k]=("alias",ref(d),nm(d))
                if t=="DW_TAG_typedef": names.setdefault("typedef "+nm(d),k)
            elif t=="DW_TAG_array_type":
                n=[]
                for c in d.iter_children():
                    if c.tag=="DW_TAG_subrange_type":
                        u=at(c,"DW_AT_upper_bound"); n.append(u+1 if isinstance(u,int) else (at(c,"DW_AT_count") or 0))
                T[k]=("array",ref(d),n)
            elif t=="DW_TAG_subroutine_type": T[k]=("func",)
            elif t in("DW_TAG_base_type","DW_TAG_enumeration_type"): T[k]=("base",nm(d),at(d,"DW_AT_byte_size"))
            elif t=="DW_TAG_variable" and nm(d) and ref(d): glob_.setdefault(nm(d),ref(d))
pickle.dump((T,names,glob_),open("build/types.pickle","wb"))
def res(k):
    while k and T.get(k,("",))[0]=="alias": k=T[k][1]
    return k
c=collections.Counter(); decl=collections.Counter(); seen=set()
for n,k in names.items():
    k=res(k)
    if not k or T[k][0] not in("struct","union"): continue
    for m in T[k][3]:
        r=res(m[2]); 
        if r and T[r][0]=="ptr":
            q=res(T[r][1]); kind="void" if q is None else T[q][0]
            if kind=="decl" and T[q][1] in names: kind="decl, defined elsewhere"
            elif kind=="decl": decl[T[q][1]]+=1
            c[kind]+=1
print(len(T),"types",len(names),"names",len(glob_),"variables; pointer members:",dict(c)); print("never defined:",decl.most_common(40))
