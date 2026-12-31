"""Bare numbers used with a flag or type field, written with the names of the headers.

    python -I tools/flags.py           what would change, and the bits without a name
    python -I tools/flags.py --write   change it

A field has its group of names (GROUPS). A mask is split into the names of its
bits; a value with a bit that has no name is left alone and listed.
"""
import os, re, sys

SO = r'(?:_?h\w*(?:SO|Obj|Object|ObjPerso|SprObj|Perso|SPO\)?)|p_SuperObj\w*|p_stAlwaysSuperObject|\(\*hSPO\))->ulFlags'
SOURCES = {}

def text(path):
    if path not in SOURCES:
        SOURCES[path] = open(path, encoding='latin1', newline='').read()
    return SOURCES[path]

def defines(header, pattern):
    out = {}
    for m in re.finditer(r'(?m)^#define\s+(' + pattern + r')\s+(?:\(unsigned (?:short|char)\)\s*)?\(?(0x[0-9a-fA-F]+|\d+)\)?', text('include/' + header)):
        out.setdefault(int(m[2], 0), m[1])
    return out

def enum(header, pattern):
    return {int(m[2]): m[1] for m in re.finditer(r'(?m)^\s*(' + pattern + r')\s*=\s*(\d+)', text('include/' + header))}

def dynamics(field):
    names = set(re.findall(r'->' + field + r'\s*&\s*(DNM_C_\w+)', text('include/MEC/dnmdynam.h')))
    if field == 'ulEndFlags':
        names.add('DNM_C_Always')
    return {v: n for n in names for v, k in defines('MEC/dnmdynam.h', n).items()}

STDGAME = defines('GAM/Actions/StdGame.h', r'GAM_C_CustBit\w+')
SAI = defines('SAI/SAI_Enum.h', r'SAI_e(?:Init|Level|Player)\w+')
SOTYPE = defines('SPO/HieConst.h', r'HIE_C_ul(?!EDT)\w+')
ELEMENTS = {}
for header in ('GEO/Element.h',):
    ELEMENTS.update(defines(header, r'GEO_C_xElement\w+'))
# field, names, bits (or one value), directories
GROUPS = [
    (r'm_tdstDynamicsBaseBlock\.ulFlags', dynamics('ulFlags'), True, 'src'),
    (r'm_tdstDynamicsBaseBlock\.ulEndFlags', dynamics('ulEndFlags'), True, 'src'),
    (SO, defines('SPO/HieConst.h', r'HIE_C_Flag_\w+'), True, 'src'),
    (r'\bulTypeOfLinkedObject', SOTYPE, False, 'src'),
    (r'HIE_fn_ulGetSuperObjectType\(\w+\)', SOTYPE, False, 'src'),
    (r'\buwIAFlags', defines('GAM/Actions/cineinfo.h', r'C_IAFlags_\w+'), True, 'src'),
    (r'\buwDNMFlags', defines('MEC/dnmcame.h', r'DNM_CAM_C_\w+'), True, 'src'),
    (r'\bucPerIAFlags', defines('GAM/Actions/cineinfo.h', r'C_PerIAFlags_\w+'), True, 'src'),
    (r'\bucVolIAFlags', defines('GAM/Actions/cineinfo.h', r'C_VolIAFlags_\w+'), True, 'src'),
    (r'\b(?:ulCustomBits|ulAICustomBits|ulCurrentBits)', STDGAME, True, 'src'),
    (r'\bucMiscFlags', defines('GAM/Actions/StdGame.h', r'GAM_C_(?!CustBit|SavedMisc)\w+'), True, 'src'),
    (r'\b(?:m_ulCurrSurfaceState|ulSurfState)', defines('MEC/DNMSurSt.h', r'C_WOT_ul\w+'), True, 'src'),
    (r'\b(?:lDrawModeMask|ulMaterialType)', defines('GLI/GLI_Defn.h', r'GLI_C_l(?!AllIsEnable|IsSorted)\w+'), True, 'src'),
    (r'\bulAcceleratorType', enum('ago/AGO3.h', r'eAccelerator_\w+'), False, 'src/Ago'),
    (r'\beFlags', SAI, True, 'src/SAI'),
    (r'(?:\beInitFlagWhen\w+|fn_ucGetInitFlagWhen\w+\([\w>-]*\))', {0: 'OI_WhenPlayerGoOutOfActionZone', 1: 'OI_Always', 2: 'OI_WhenPlayerIsDead', 3: 'OI_WhenMapJustLoaded',
        4: 'OI_WhenSavedGameJustLoaded', 5: 'OI_NeverBackWhenTaken', 7: 'OI_WhenGeneratorIsDesactivated'}, False, 'src/GAM'),
    (r'\b(?:stParam|p_stParam1|p_stParam2|p_stValue|stValue)(?:\.|->)eType', enum('AI/AIBase/VarType.h', r'E_vt_\w+'), False, 'src/AI'),
    (r'\bp_stTree(?:Tmp)?->eType', enum('AI/AIBase/EnumType.h', r'E_ti_\w+'), False, 'src/AI'),
    (r'\bh(?:Initial|Current)?Matrix->eType', enum('MAT/matsp.h', r'MAT_eTransform_\w+'), False, 'src'),
]
# expression of a switch, names of its cases
CASES = [
    (r'(?:\(int\)\s*)?eProcedureId', enum('AI/AIGame/EnumProc.h', r'eProc_\w+')),
    (r'_?ucZoneType', defines('PCS/PCS_Cst.h', r'C_ucTypeZ\w+')),
    (r'lWhichObstacle|ulObstacleType', enum('MEC/DNMRepor.h', r'eObstacle_\w+')),
    (r'ucXYZflag', enum('AI/AIGame/AITools.h', r'eComponent_\w+')),
    (r'uwMode', enum('AI/AIGame/Procedu1.h', r'eOrientation_\w+')),
    (r'uwAction', enum('Ipt/IPT_Def.h', r'IPT_E_Mouse(?!Axis)\w+')),
    (r'lAxis', enum('Ipt/IPT_Def.h', r'IPT_E_MouseAxis\w+')),
    (r'.*ulAcceleratorType', enum('ago/AGO3.h', r'eAccelerator_\w+')),
    (r'cState', enum('GLI/watrplan.h', r'eSinusEffect_\w+')),
    (r'.*lTypeOfLight', defines('GLI/light.h', r'GLI_C_l\w+Light')),
    (r'eCondId', enum('AI/AIGame/EnumCond.h', r'eCond_\w+')),
    (r'.*d_xListOfElementsTypes.*|COL_xGetElementType\(.*\)', ELEMENTS),
]
NUMBER = r'(~?)(\(?)(0x[0-9a-fA-F]+|\d+)[uUlL]*(\)?)(?![\w.])'

def split(value, names):
    out = []
    for bit in range(32):
        if value >> bit & 1:
            if 1 << bit not in names:
                return None, 1 << bit
            out.append(names[1 << bit])
    return out, 0

def switches(t):
    """Expression, start and end of the body of every switch."""
    for m in re.finditer(r'\bswitch\s*\(', t):
        i, depth = m.end(), 1
        while depth:
            depth += {'(': 1, ')': -1}.get(t[i], 0)
            i += 1
        body = end = t.index('{', i)
        depth = 0
        while True:
            depth += {'{': 1, '}': -1}.get(t[end], 0)
            end += 1
            if not depth:
                break
        yield t[m.end():i - 1].strip(), body, end

def name_cases(t, path, unnamed):
    found, count = list(switches(t)), 0
    for m in reversed(list(re.finditer(r'\bcase\s+(0x[0-9a-fA-F]+|\d+)(?=\s*:)', t))):
        expression = max((s for s in found if s[1] < m.start() < s[2]), key=lambda s: s[1])[0]
        for pattern, names in CASES:
            if re.fullmatch(pattern, expression):
                if int(m[1], 0) in names:
                    t, count = t[:m.start(1)] + names[int(m[1], 0)] + t[m.end(1):], count + 1
                else:
                    unnamed.append((path, t.count('\n', 0, m.start()) + 1, m[0]))
                break
    return t, count

def main():
    write = '--write' in sys.argv
    unnamed, count = [], 0
    for base, _, files in os.walk('src'):
        base = base.replace('\\', '/')
        for name in files:
            if not name.lower().endswith(('.c', '.cpp')):
                continue
            path = base + '/' + name
            old = new = text(path)
            for field, names, bits, where in GROUPS:
                if not base.startswith(where):
                    continue
                def put(m):
                    nonlocal count
                    head, neg, op, number, cl, tail = m['head'], m[3], m[4], m[5], m[6], m['tail'] or ''
                    value = int(number, 0)
                    line = new.count('\n', 0, m.start()) + 1
                    if not bits:
                        if value not in names or neg:
                            unnamed.append((path, line, m[0])); return m[0]
                        count += 1
                        return head + op + names[value] + cl
                    if value == 0:
                        return m[0]
                    if not neg and value >> 31 and bin(value).count('1') > 16:
                        value ^= 0xFFFFFFFF; neg = '~'
                    parts, missing = split(value, names)
                    if parts is None:
                        unnamed.append((path, line, '%s  bit 0x%X' % (m[0], missing))); return m[0]
                    count += 1
                    word = ' | '.join(parts)
                    if len(parts) > 1 and not (op and cl):
                        word = '(' + word + ')'
                    if tail:
                        tail = re.sub(r'0x[0-9a-fA-F]+|\d+', lambda n: word if int(n[0], 0) == value else n[0], tail)
                    return head + neg + op + word + cl + tail
                op = r'(?:==|!=|=)' if not bits else r'(?:&=|\|=|&|\||=)'
                new = re.sub(r'(?P<head>(' + field + r')\)?\s*' + op + r'\s*)' + NUMBER + r'(?P<tail>\)?\s*[=!]=\s*(?:0x[0-9a-fA-F]+|\d+)\b)?', put, new)
            new, more = name_cases(new, path, unnamed)
            count += more
            if new != old and write:
                open(path, 'w', encoding='latin1', newline='').write(new)
            if new != old and not write:
                a, b = old.split('\n'), new.split('\n')
                for i, (x, y) in enumerate(zip(a, b)):
                    if x != y and '-v' in sys.argv:
                        print('%s:%d: %s' % (path, i + 1, y.strip()[:170]))
    print('no name:')
    for p, l, t in unnamed:
        print('  %s:%d: %s' % (p, l, ' '.join(t.split())))
    print(count, 'numbers', 'written' if write else 'would get a name')

main()
