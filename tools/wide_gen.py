"""wide_gen.py : writes src/MNC/load/WideTab.c and include/MNC/load/WideTab.h, the structures of the level files that hold pointers, for the loader of 64-bit builds

From build/types.pickle (tools/wide_types.py) and the rules of tools/wide.py. Only the offsets in the files stand there as numbers; those of the
program come from the compiler (offsetof). Every 32-bit build checks the numbers against its own structures. Why: docs/WIDE.md"""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
exec(open("tools/wide.py").read().split("if __name__")[0])
MORE = {("COL_tdstOctreeNode_", "p_pstChildList"): (8, 0), ("GEO_tdstGeometricObject_", "d_dfVertexTransparency"): (8, 0),
        ("stLanguage_", "d_pTextsArray"): (6, 2), ("IPO_tdstInstanciatedPhysicalObject_", "a_hRadiosity"): (0, 255)}
WIDE = {"ptrdiff_t", "size_t", "SND_tdxObjectId", "SND_tdxSampleChannel", "intptr_t", "uintptr_t"}


def base(k):
    """(number of pointers, type below them)"""
    n, k = 0, res(k)
    while k and T[k][0] == "ptr":
        n, k = n + 1, res(T[k][1])
    return n, k


def start():
    s = set(NODE.values()) | set(LINK.values()) | set(VAR.values()) | set(VOID.values()) | {p + "_tdstElement" + v for v in GEOEL.values() for p in ("GEO", "COL")}
    s |= {"stMusicMarkerSlot", "tdstLanguageStructure_", "tdstViewportManagement_", "CINE_Manager_", "MOR_stMorphObject_", "GEO_tdstGeometricObject_"}
    eng = {m[0]: m[2] for m in T[res(G["g_stEngineStructure"])][3]}
    for k in [G[g] for g in """FON_g_stGeneral IPT_g_hInputStructure g_st_3DOS_EntryActions RND_g_stRandomStructure VID_g_stGeneralVideos g_ListOfFonts g_aBinDataForMenu
              gs_hFirstSubMapPosition g_stAlways g_stObjectTypes g_hDemoSOList SAI_g_stInternalStructure GLI_gs_aDEFTableOfTextureAlreadyRead IPT_gd_hKeyAndPadDefine g_ax_pEvents
              g_ax_pA3dGENERAL g_ax_pMorphData g_ax_pChannels""".split()] + [eng[e] for e in ("hFamilyList", "hMainCharacterList", "hAlwaysActiveCharactersList")]:
        k = res(k)
        while T[k][0] in ("array", "ptr"):
            k = res(T[k][1])
        if T[k][0] == "struct":
            s.add(T[k][1])
    return s


def below(k):
    k = res(k)
    while k and T[k][0] in ("ptr", "array"):
        k = res(T[k][1])
    return T[k][1] if k and T[k][0] in ("struct", "union") else None


todo, types = [n for n in start() if n in N], set()
NOT = {"_SND_tdstBlockEvent"}         # the levels name sounds by their number, the banks hold them
while todo:
    n = todo.pop()
    k = res(N.get(n)) if n else None
    if not k or n in types or n in NOT or T[k][0] not in ("struct", "union") or not flat(k):
        continue
    for m in T[k][3]:
        todo.append(below(m[2]))
    if T[k][0] == "struct":
        types.add(n)
ALL = sorted(types, key=lambda n: re.sub(r"_$", "", n))


def target(k, where):
    """C text of the type a pointer leads to"""
    n, b = base(k)
    n -= 1
    if b is None and n == 0:
        q = VOID.get(where)
        return "MNC_E_Wide_" + q if q else "0"
    if b is None and where + "[]" in VOID:
        return "MNC_M_PointerTo(MNC_E_Wide_%s, %d)" % (VOID[where + "[]"], n)
    t = "MNC_E_Wide_" + name(b) if b and T[b][0] == "struct" and name(b) in types else "0"
    if b and T[b][0] == "union" and flat(b):       # an array of unions of pointers: what they hold says a rule
        n, t = n + 1, "0"
    return "MNC_M_PointerTo(%s, %d)" % (t, n) if n else t


def wide(k):
    while k and T.get(k, ("",))[0] == "alias":
        if T[k][2] in WIDE:
            return True
        k = T[k][1]
    return False


def fields(n):
    t = T[res(N[n])]
    out, run = [], None

    def end():
        nonlocal run
        if run:
            out.append("    D(%s, %s, %d, %s, %d)" % (n, run[0], run[1], run[2], run[3] - run[1]))
        run = None
    for m, off, k, bit in t[3]:
        if not m:
            sys.exit("%s has a member without a name" % n)
        r, s = res(k), size(k)
        c = 1
        while r and T[r][0] == "array" and flat(r):
            c *= size(r) // size(T[r][1]); r = res(T[r][1])
        if wide(k):
            end(); out.append("    P(%s, %s, %d, 1, 0, 0, 0)" % (n, m, off))
        elif not r or T[r][0] not in ("ptr", "func") and not flat(r):
            if bit is not None:
                off = bit // 8
                if not run:
                    sys.exit("%s.%s: a bit field begins a run" % (n, m))
                run[3] = max(run[3], off + 1); continue
            if not s:
                continue
            if run:
                run[2], run[3] = m, max(run[3], off + s)
            else:
                run = [m, off, m, off + s]
        elif T[r][0] in ("ptr", "func"):
            end()
            cnt = MORE.get((n, m)) or CNT.get((n, off)) or (0, 0)
            if (n, off) not in CNT and (n, m) not in MORE:
                cnt = (1, 0)
            out.append("    P(%s, %s, %d, %d, %s, %d, %d)" % (n, m, off, c, target(r, "%s.%s" % (n, m)) if T[r][0] == "ptr" and "%s.%s" % (n, m) != "tdstObjectsTableElement_.h_Target" else "0", cnt[0], cnt[1]))
        elif T[r][0] == "union":
            end()
            p = {target(q[2], "") for q in T[r][3] if res(q[2]) and T[res(q[2])][0] == "ptr"}
            p = p.pop() if len(p) == 1 and T[r][1] not in RULED else "0"
            out += ["    %s(%s, %s, %s%d, %d, %s)" % ("UN" if c > 1 else "U", n, m, "%d, " % i if c > 1 else "", off + i * size(r), size(r), p) for i in range(c)]
        else:
            end(); out.append("    E(%s, %s, %d, %d, MNC_E_Wide_%s)" % (n, m, off, c, T[r][1]))
    end()
    return out


HEAD = "/* written by tools/wide_gen.py: do not change by hand */\n"
# members the rules of WideArea.c look at in the files
AT = """AI_tdstMind_.p_stIntelligence AI_tdstMind_.p_stReflex AI_tdstMind_.p_stDsgMem HIE_tdstSuperObject_.ulTypeOfLinkedObject HIE_tdstSuperObject_.hLinkedObject tdstNodeInterpret_.uDummy tdstNodeInterpret_.eType GEO_tdstGeometricObject_.d_xListOfElementsTypes
GEO_tdstGeometricObject_.d_stListOfElements GEO_tdstGeometricObject_.xNbElements COL_tdstCollideObject_.d_xListOfElementsTypes COL_tdstCollideObject_.d_stListOfElements
COL_tdstCollideObject_.xNbElements tdstDsgMem_.p_p_stDsgVar tdstDsgMem_.p_cDsgMemBufferInit tdstDsgMem_.p_cDsgMemBuffer tdstDsgVar_.p_cDsgMemDefaultInit tdstDsgVar_.p_stDsgVarInfo
tdstDsgVar_.ulSize tdstDsgVar_.ucNbDsgVar GEO_tdstVisualSet_.xNbLodDefinitions GEO_tdstVisualSet_.xType GEO_tdstVisualSet_.d_p_stLodDefinitions tdstObjectsTableElement_.h_Target
tdstObjectsTableElement_.wTypeOfTarget IPT_tdstKeyAndPadDefine_.uwBasedKey tdstList_.ucMaxSize tdstList_.p_hTabElt DNM_stDynamics.m_tdstDynamicsBaseBlock.ulEndFlags
DNM_stDynamics.m_tdstDynamicsAdvancedBlock DNM_stDynamics.m_tdstDynamicsComplexBlock""".split()


def at(path):
    n, *ms = path.split(".")
    o, k = 0, N[n]
    for m in ms:
        x = next(x for x in T[res(k)][3] if x[0] == m)
        o, k = o + x[1], x[2]
    return o


h = HEAD + """#ifndef __MNC_LOAD_WIDETAB_H__
#define __MNC_LOAD_WIDETAB_H__

/* the structures of the level files that hold pointers */
enum MNC_tdeWide_ {
    MNC_E_Wide_None = 0,            /* no pointers inside: it stays where it is */
""" + "".join("    MNC_E_Wide_%s,\n" % n for n in ALL) + "    MNC_E_Wide_NbTypes\n};\n\n/* where members stand in the files */\nenum MNC_tdeAt_ {\n" + ",\n".join("    MNC_E_At_%s = %d" % (a.replace("_.", ".").replace(".", "_"), at(a)) for a in AT) + "\n};\n\n#endif\n"
# the headers that define them
where = {}
for b in ("include", "src"):
    for r, _, fs in os.walk(b):
        for f in fs:
            if f.lower().endswith(".h"):
                p = os.path.join(r, f).replace("\\", "/")
                for m in re.finditer(r"^(?:typedef )?struct (\w+)\s*\{", open(p, encoding="latin1").read(), re.M):
                    where.setdefault(m[1], p.split("/", 1)[1])
LISTS = [n for n in ALL if n not in where]
c = HEAD + "#include <stddef.h>\n" + "".join('#include "%s"\n' % x for x in ["AI.h", "COL.h", "GAM.h", "GEO.h", "GLI.h", "IPO.h", "IPT.h", "MNC.h", "SCT.h", "SND.h"]) + "".join(
    '#include "%s"\n' % p for p in sorted({where[n] for n in ALL if n in where})) + """
/* a 32-bit program has the structures of the files: there the compiler compares every offset */
#define CHECK(Type, Member, Offset)     (sizeof(char[sizeof(void *) != 4 || offsetof(struct Type, Member) == (Offset) ? 1 : -1]) * 0)
/* members without pointers between First and Last are as far apart as in the files */
#define RUN(Type, First, Last, Size)    (sizeof(char[offsetof(struct Type, Last) + sizeof(((struct Type *)0)->Last) - offsetof(struct Type, First) <= (Size) + 3 \\
                                            && offsetof(struct Type, Last) + sizeof(((struct Type *)0)->Last) - offsetof(struct Type, First) + 3 >= (Size) ? 1 : -1]) * 0)
#define D(Type, First, Offset, Last, Size)              { MNC_E_WideData, 0, 0, Offset, Size, 0, offsetof(struct Type, First) + CHECK(Type, First, Offset) + RUN(Type, First, Last, Size) },
#define P(Type, Member, Offset, Nb, To, Count, Width)   { MNC_E_WidePointer, Width, Count, Offset, Nb, To, offsetof(struct Type, Member) + CHECK(Type, Member, Offset) },
#define U(Type, Member, Offset, Size, To)               { MNC_E_WideUnion, 0, 1, Offset, Size, To, offsetof(struct Type, Member) + CHECK(Type, Member, Offset) },
/* element n of an array of them */
#define UN(Type, Member, n, Offset, Size, To)           { MNC_E_WideUnion, 0, 1, Offset, Size, To, offsetof(struct Type, Member) + (n) * sizeof(((struct Type *)0)->Member[0]) + CHECK(Type, Member, (Offset) - (n) * (Size)) },
#define E(Type, Member, Offset, Nb, Of)                 { MNC_E_WideStruct, 0, 0, Offset, Nb, Of, offsetof(struct Type, Member) + CHECK(Type, Member, Offset) },

"""
for n in ALL:
    c += "static const struct MNC_tdstWideField_ gs_a_st_%s[] = {\n%s\n};\n" % (n, "\n".join(fields(n)))
c += "\n/* SAI_tdstListEntry_ has a long long, which Visual C++ puts at multiples of 8: a few bytes more at the end */\n#define T(Type, Size)    { Size, sizeof(struct Type) + sizeof(char[sizeof(void *) != 4 || sizeof(struct Type) == (Size) || sizeof(struct Type) == ((Size) + 7) / 8 * 8 ? 1 : -1]) * 0, sizeof(gs_a_st_##Type) / sizeof(gs_a_st_##Type[0]), gs_a_st_##Type },\n"
c += "const struct MNC_tdstWideType_ MNC_g_a_stWideTypes[MNC_E_Wide_NbTypes] = {\n    { 0, 0, 0, NULL },\n" + "".join("    T(%s, %d)\n" % (n, size(N[n])) for n in ALL) + "};\n"
for p, t in (("include/MNC/load/WideTab.h", h), ("src/MNC/load/WideTab.c", c)):
    open(p, "w", encoding="latin1", newline="\r\n" if b"\r\n" in open("src/MNC/load/loadarea.c", "rb").read() else "\n").write(t)
print(len(ALL), "structures; defined by macros:", LISTS[:99])
