#!/usr/bin/env python3
"""Enforce the rules of the project on src/ and include/. Exit 1 on any violation. There is no baseline: zero is the only passing count.

  python tools/check_rules.py [--unknowns]   check; --unknowns also lists open m_unk/m_pad members
  python tools/check_rules.py --selftest     every rule must catch its bad sample and pass the good one

It catches the mechanical part. Odd code written only to steer the compiler, or a wrong name with a plausible tag, still needs review.
"""
import csv, json, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXT = ('.c', '.cpp', '.h', '.hpp', '.inl', '.cxx', '.cc')
PRIM = r'(?:const\s+)?(?:unsigned\s+|signed\s+)?(?:char|short|int|long|float|double|void|BYTE|WORD|DWORD|bool)'
CODE = {   # applied with comments and string contents blanked
    'ASM': r'\b_{1,2}asm\b|\b_{1,2}emit\b|\bnaked\b',
    'ADDR': r'(?<![\w.])0x0{0,2}[4-6][0-9A-Fa-f]{5}\b',
    'OFFSET': r'\(\s*' + PRIM + r'\s*\*+\s*\)\s*\(?\s*[&*]*\s*\w+(?:(?:->|\.)\w+)*\s*\)?\s*[+-]\s*(?:0x[0-9A-Fa-f]+|\d+)\b'
              r'|\(\s*(?:unsigned\s+)?(?:int|long|DWORD|unsigned)\s*\)\s*(?:this|\w*[pP]tr\w*|p[A-Z]\w*)\s*[+-]\s*(?:0x[0-9A-Fa-f]+|\d+)'
              r'|reinterpret_cast\s*<\s*' + PRIM + r'\s*\*+\s*>\s*\([^)]*\)\s*[+\[-]',
    'THISCAST': r'\(\s*' + PRIM + r'\s*\*+\s*\)\s*this\b|reinterpret_cast\s*<\s*' + PRIM + r'\s*\*+\s*>\s*\(\s*this\s*\)',
    'STEER': r'#\s*pragma\s+(?:optimize|auto_inline|inline_depth|inline_recursion|code_seg|function|intrinsic|comment)\b'
             r'|__declspec\s*\(\s*(?:noinline|allocate)|\bregister\b|\b_ReadWriteBarrier\b',
    'DECOMPILER': r'\b(?:FUN|DAT|LAB|PTR|sub|loc|unk|byte|dword|off|flt)_[0-9A-Fa-f]{5,8}\b|\b[a-z]{1,3}Var\d+\b|\bparam_\d+\b'
                  r'|\bundefined\d?\b|\bfield_?0x\w+|\blocal_[0-9a-f]{1,3}\b|\bin_(?:EAX|ECX|EDX|ESI|EDI|EBX)\b|\b__usercall\b',
    'MODERN': r'\b(?:nullptr|constexpr|static_assert|decltype|noexcept|override|u?int(?:8|16|32|64)_t)\b|\bauto\s*[&*]?\s*\w+\s*='
              r'|#\s*include\s*<c?stdint(?:\.h)?>|\bfor\s*\([^;()]*[^:]:[^:;][^;()]*\)',
    'BLOB': r'(?:0x[0-9A-Fa-f]{1,2}\s*,\s*){15}',
    'VPTR': r'\b(?:vptr|vftable|vtbl|lpVtbl)\b\s*=(?!=)|\bScalarDeletingDtor\b',
}
NEEDS_EVIDENCE = r'\bvolatile\b|\bgoto\b|\b__fastcall\b|\b__assume\b|\b__debugbreak\b'
COMMENT = {   # applied to the raw line
    'EXCUSE': r'(?://|/\*).*\b(?:to match|for matching|match(?:es)? (?:the )?(?:bytes|codegen)|force(?:s)? (?:the )?(?:compiler|register)|codegen hack|HACK)\b',
    'BANNER': r'Bugbear Entertainment|@bugbear\.fi|All Rights Reserved',
}
# No asm or other cheating. No ruling can excuse these kinds. __asm only in the functions of ASSEMBLY, where the exe proves that the original had it.
ABSOLUTE = ('ASM', 'BLOB', 'ADDR', 'OFFSET', 'THISCAST', 'VPTR')
# Address: file. Each needs a comment "// evidence: inline assembly - <what in the exe proves it>" between its FUNCTION line and its body. _emit and naked stay forbidden everywhere.
ASSEMBLY = {0x501cd0: 'src/VectorMath.cpp', 0x502470: 'src/VectorMath.cpp', 0x502580: 'src/VectorMath.cpp', 0x502680: 'src/VectorMath.cpp',
            0x502320: 'src/VectorMath.cpp', 0x5023e0: 'src/VectorMath.cpp', 0x502510: 'src/VectorMath.cpp', 0x502600: 'src/VectorMath.cpp',
            0x4d96c0: 'src/CopyMemory.cpp', 0x4d9e30: 'src/CopyMemory.cpp', 0x45ff50: 'src/GUI.cpp',
            0x501b90: 'src/VectorMath.cpp', 0x4a7340: 'src/Startup.cpp', 0x502f00: 'include/LinearSolver.h', 0x4b7100: 'src/LcpSolver.cpp',
            0x4a80c0: 'src/CollisionQuery.cpp', 0x4a87d0: 'src/CollisionQuery.cpp',
            # 2026-12-28: the 25 functions of the copy protection that store esp or ebp
            0x41f6e0: 'src/Car.cpp', 0x50c910: 'src/DeviceTexture.cpp', 0x432220: 'src/Engine.cpp', 0x432440: 'src/Engine.cpp', 0x432890: 'src/Engine.cpp',
            0x442f00: 'src/GameScript.cpp', 0x443550: 'src/GameScript.cpp', 0x446c10: 'src/HighScores.cpp', 0x446e70: 'src/HighScores.cpp', 0x447380: 'src/HighScores.cpp',
            0x43b770: 'src/Phrases.cpp', 0x43b8f0: 'src/Phrases.cpp', 0x44a750: 'src/Player.cpp', 0x44d2d0: 'src/Race.cpp', 0x44d550: 'src/Race.cpp',
            0x4be000: 'src/Scene.cpp', 0x4c5f50: 'src/TrackObject.cpp', 0x4cdec0: 'src/TrackObject.cpp', 0x4ce160: 'src/TrackObject.cpp', 0x435ec0: 'src/Wheel.cpp',
            0x436510: 'src/Wheel.cpp', 0x436690: 'src/Wheel.cpp', 0x436830: 'src/Wheel.cpp', 0x436a40: 'src/Wheel.cpp', 0x436bc0: 'src/Wheel.cpp'}
# Helpers that the exe only expands, with the same instructions in the same registers at every place. The evidence comment stands directly above.
ASSEMBLY_HELPERS = {('include/VectorTools.h', n) for n in ('SetCross', 'AddCross', 'SubtractCross', 'TransformPoint', 'Rotate', 'RotateInverse', 'GetLargest')} | {('include/LcpSolver.h', 'GetDotProduct'), ('include/TrackCollision.h', 'GetBox')}
TAGS = ('script', 'string', 'sdk', 'community', 'inferred')
MARK = re.compile(r'^\s*//\s*FUNCTION:\s*FLATOUT\s+0x([0-9A-Fa-f]{8})\s*$')
# The only helpers that may be __forceinline (2026-12-23, operator= 2026-12-24): the exe expands them above every limit the compiler has. Each needs a comment with two such places.
FORCED = {('include/Random.h', 'GetRandom'), ('include/Random.h', 'GetRandomInt'), ('include/Random.h', 'GetRandomFloat'), ('include/Array.h', 'Resize'), ('include/Array.h', 'operator='),
          ('include/LinkedList.h', 'AddBlock'), ('include/LinkedList.h', 'TakeNode'), ('include/LinkedList.h', 'Add'),
          ('include/CommandLine.h', 'ToLowerCase'), ('include/RingBuffer.h', 'Add'), ('include/RingBuffer.h', 'AddFirst'), ('include/Array.h', 'Array'), ('include/StringStream.h', 'FromString'),
          ('include/DynamicObject.h', 'TestBox'), ('include/DynamicObject.h', 'TestSphere'), ('include/Race.h', 'Load'),
          ('include/Curve.h', 'CatmullRom'), ('include/Spline.h', 'CatmullRom'), ('include/Spline.h', 'Interpolate'),
          ('include/DynamicObject.h', 'LimitTurn'), ('include/DynamicObject.h', 'Advance'), ('include/DynamicObject.h', 'SlowDown'), ('include/Car.h', 'AddForceAt'), ('include/Car.h', 'GetSpeedAt'), ('include/Car.h', 'GetRelSpeedAt'), ('include/CollisionQuery.h', 'AddSphere'),
          ('include/Sound.h', 'PlaySample'), ('include/FloatToInt.h', 'FloatToInt'), ('include/Game.h', 'GetPrize'), ('include/Race.h', 'PlacePlayer'),
          # 2026-12-28
          ('include/TrackCollision.h', 'Intersect'), ('include/TrackCollision.h', 'IsSolid'), ('include/VectorTools.h', 'GetLength'), ('include/Array.h', 'Add'), ('include/Array.h', 'operator[]')} | ASSEMBLY_HELPERS
# 2026-12-24: the exe uses these only once, so the comment names one function
ONE_PLACE = {('include/CommandLine.h', 'ToLowerCase'), ('include/RingBuffer.h', 'AddFirst'), ('include/DynamicObject.h', 'TestSphere'), ('include/Race.h', 'Load'),
             ('include/FloatToInt.h', 'FloatToInt'), ('include/Game.h', 'GetPrize'), ('include/Race.h', 'PlacePlayer')}
EXPANDED = re.compile(r'^\s*//\s*EXPANDED:\s*FLATOUT((?:\s+0x[0-9A-Fa-f]{8}){2,})\s*$')      # a helper that the exe only expands; match.py wants one of the functions MATCHED
FOLDED = re.compile(r'^\s*//\s*FOLDED:\s*FLATOUT\s+0x([0-9A-Fa-f]{8})\s+\?\S+\s*$')      # a second function that the original's linker joined with the one at that address; match.py compares it
NAME = re.compile(r'^\s*//\s*name:\s*(\w+)\s*(?:-\s*(.+))?$')
DEFN = re.compile(r'^(?!\s|#|//|/\*|typedef|struct|class|enum|union|namespace|extern|using|template|static\s+const|return|else)[\w:<>,&*~\s]*?([\w~]+(?:::[\w~=+\-*/<>!\[\]]+)*)\s*\([^;{}]*\)\s*(?:const)?\s*(?::[^;{}]*)?\{?\s*$')
DECL = re.compile(r'(?!(?:return|else|delete|case)\b)\w[^=()+.]*$')      # text before a member name when the line declares it, not uses it
KW = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'catch'}

def blank(text, strings=True):
    """Blank comments (and string contents), keeping line structure."""
    def f(m):
        s = m.group(0)
        if s[0] == '/': return re.sub(r'[^\n]', ' ', s)
        return s[0] + ' ' * (len(s) - 2) + s[-1] if strings else s
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', f, text, flags=re.S)

def expanded(raw, n, facts):
    """Line n defines a helper with an EXPANDED line that names two or more functions of the exe, and a name line directly above."""
    m = EXPANDED.match(raw[n - 2]) if n > 1 else None; t = NAME.match(raw[n - 1]) if m else None
    A = {int(a, 16) for a in m.group(1).split()} if m else (); return bool(t and t.group(1) == 'inferred' and t.group(2) and len(A) > 1 and (not facts['functions'] or A <= facts['functions']))

def folded(raw, n, facts):
    """Line n defines a function with a FOLDED line at a function of the exe, and an inferred name line directly above that gives the reason."""
    m = FOLDED.match(raw[n - 2]) if n > 1 else None; t = NAME.match(raw[n - 1]) if m else None
    return bool(t and t.group(1) == 'inferred' and t.group(2) and (not facts['functions'] or int(m.group(1), 16) in facts['functions']))

def struct_of(code, n):
    """Name of the struct or class that starts last in front of line n."""
    return next((m.group(1) for m in (re.match(r'(?:struct|class)\s+(\w+)\s*(?::|$)', l) for l in reversed(code[:n])) if m), None)

def vector(rel, raw, code, n):
    """Since 2026-12-26: the constructors, operator= and Set of Vector4 and the empty constructor of Vector3, below a comment that names the loader."""
    s = struct_of(code, n); c = code[n].strip()
    ok = s == 'Vector4' and re.match(r'__forceinline (?:Vector4\(|Vector4 &operator=\(|void Set\()', c) or s == 'Vector3' and c == '__forceinline Vector3() {}'
    # 2026-12-28: these members of Vector3 and Matrix, which the loader writes out as well
    ok = ok or s == 'Vector3' and re.match(r'__forceinline (?:Vector3 &operator=\(const Vector3 &v\)|void SetDifference\(|void SetSum\(|(?:const )?float &?operator\[\]\()', c) or s == 'Matrix' and c.startswith('__forceinline void SetIdentity()')
    return bool(rel == 'include/VectorMath.h' and ok and any(re.match(r'\s*// evidence: .*0x4ca150', l) for l in raw[max(0, n - 12):n]))

def loader(rel, raw, n):
    """Since 2026-12-26: optimization is off for 0x4ca150 alone, the line stands directly in front of its marker and the other one directly behind it."""
    if rel != 'src/TrackLoader.cpp': return False
    if raw[n].strip() == '#pragma optimize("", off)': return n > 0 and raw[n - 1].startswith('// evidence: ') and raw[n + 1:n + 2] == ['// FUNCTION: FLATOUT 0x004ca150']
    m = [x.group(1) for x in (MARK.match(l) for l in raw[:n]) if x]
    return raw[n].strip() == '#pragma optimize("", on)' and raw[n - 1] == '}' and bool(m) and m[-1].lower() == '004ca150' and sum(l == '}' for l in raw[max(i for i, l in enumerate(raw[:n]) if MARK.match(l)):n]) == 1

def forced(rel, raw, code, n, facts):
    """Line n uses __forceinline for one of the FORCED helpers, and an evidence comment on it or up to three lines above names two functions of the exe (one for ONE_PLACE)."""
    m = re.fullmatch(r'\s*(?:inline\s+)?__forceinline\s+(?:\w+<\w+>)?[\w\s*&]*?(?:Race::)?(\w+|\boperator=|\boperator\[\])\s*\([^()]*\)\s*(?:const)?\s*(?::[^;{}]*)?(?:\{.*)?', code[n].rstrip()); t = '\n'.join(raw[max(0, n - 3):n + 1])
    e = re.search(r'//\s*evidence:(.*)', t, re.S); A = {int(a, 16) for a in re.findall(r'0x[0-9A-Fa-f]{6,8}', e.group(1))} if e else set()
    if m and m.group(1) == 'Array' and 'Array(const Array &' not in code[n]: return False       # of the constructors only the one that copies
    if m and rel == 'include/Race.h' and m.group(1) == 'Load' and 'Load(const LuaValue &' not in code[n]: return False       # HandicapSettings::Load only, not the members of Race
    return bool(m and (rel, m.group(1)) in FORCED and len(A & facts['functions'] if facts['functions'] else A) >= (1 if (rel, m.group(1)) in ONE_PLACE else 2))

def assembly(rel, raw, code, n):
    """Line n opens an __asm block inside a function of ASSEMBLY that has its evidence comment."""
    if not re.fullmatch(r'\s*__asm\s*\{?\s*', code[n]): return False
    for i in range(n - 1, -1, -1):
        if code[i].startswith('}'): return False
        h = re.match(r'__forceinline (?:void|float) (\w+)\(', code[i])
        if h: return (rel, h.group(1)) in ASSEMBLY_HELPERS and i > 0 and bool(re.match(r'// evidence: inline assembly - \S.{20}', raw[i - 1]))
        m = MARK.match(raw[i])
        if m: return ASSEMBLY.get(int(m.group(1), 16)) == rel and any(re.match(r'// evidence: inline assembly - \S.{20}', l) for l in raw[i + 1:i + 4])
    return False

def check(rel, text, facts, seen, unknowns=None):
    out = []; raw = text.split('\n'); code = blank(text).split('\n')
    add = lambda n, k, why='': out.append((rel, n + 1, k, (why or raw[n].strip())[:140]))
    for n, (r, c) in enumerate(zip(raw, code)):
        for k, p in CODE.items():
            for m in re.finditer(p, c):
                if k == 'ADDR':
                    v = int(m.group(0), 16)
                    if v & (v - 1) == 0 or v % 0x100000 == 0: continue      # flag bit or whole-MB size
                if k == 'ASM' and assembly(rel, raw, code, n): continue
                if k == 'STEER' and loader(rel, raw, n): continue
                add(n, k); break
        for k, p in COMMENT.items():
            if re.search(p, r, re.I if k == 'EXCUSE' else 0): add(n, k)
        if re.search(r'\b__forceinline\b', c) and not forced(rel, raw, code, n, facts) and not vector(rel, raw, code, n): add(n, 'STEER')
        if re.search(NEEDS_EVIDENCE, c) and not re.search(r'//\s*evidence:\s*\S{3}', r + '\n' + (raw[n - 1] if n else '')): add(n, 'EVIDENCE')
        if rel.endswith(('.cpp', '.c')) and re.match(r'\s*extern\b(?!\s*"C")', c): add(n, 'EXTERN')
        if any(DECL.match(re.split(r'[;{}]', c[:m.start()].replace('->', '.'))[-1].strip()) for m in re.finditer(r'\bm_(?:unk|pad)\w*\s*(?:\[[^\]]*\])?\s*;', c)):
            if not re.search(r'//.*\+0x[0-9A-Fa-f]+', r): add(n, 'UNKNOWN', 'unknown member without its +0x offset: ' + r.strip())
            elif unknowns is not None: unknowns.append((rel, n + 1, r.strip()))
        # filler arrays under another name: hex-sized or computed-size byte arrays, or p0/pad/_1C style names
        if re.search(r'\b(?:char|BYTE|unsigned char)\s+(?!m_unk|m_pad)(?:\w+\s*\[\s*(?:0x[0-9A-Fa-f]+|[^\]]*-[^\]]*)\]|(?:p\d*|_?pad\w*|_[0-9A-Fa-f]+|gap\w*|filler\w*)\s*\[[^\]]*\])\s*;', c): add(n, 'PADDING')
        m = MARK.match(r)
        if m:
            a = int(m.group(1), 16); t = NAME.match(raw[n + 1]) if n + 1 < len(raw) else None
            if facts['functions'] and a not in facts['functions']: add(n, 'NOFUNC', '0x%08x is not a function start in functions.tsv' % a)
            if a in seen: add(n, 'DUP', '0x%08x already claimed in %s' % (a, seen[a]))
            seen[a] = '%s:%d' % (rel, n + 1)
            if not t or t.group(1) not in TAGS or (t.group(1) != 'script' and not t.group(2)): add(n, 'NAMETAG', 'needs "// name: <%s> - <evidence>" on the next line' % '|'.join(TAGS))
            else:
                d = next((x for x in (DEFN.match(l) for l in code[n + 2:n + 8]) if x), None); fn = d.group(1).split('::')[-1] if d else None
                if not fn: add(n, 'NODEF', 'no function definition follows the marker')
                elif t.group(1) == 'script' and fn not in facts['script'].get(a, ()): add(n, 'FALSETAG', '%s is not registered at 0x%08x; exe says %s' % (fn, a, sorted(facts['script'].get(a, ())) or 'nothing'))
                elif t.group(1) == 'string' and not any(fn in s for s in facts['strings']): add(n, 'FALSETAG', '%s is in no string of the exe' % fn)
        elif rel.endswith('.cpp') and re.match(r'^\w', c):
            c = re.sub(r'\{.*$', '{', c); d = DEFN.match(c)      # one-line bodies count as definitions too
            if d and d.group(1) not in KW and (c.rstrip().endswith('{') or (n + 1 < len(code) and code[n + 1].startswith('{'))) \
               and not any(MARK.match(l) for l in raw[max(0, n - 5):n]) and not expanded(raw, n, facts) and not folded(raw, n, facts): add(n, 'UNMARKED', 'function without a FUNCTION marker: ' + r.strip())
    return out

def excused(x, rulings, line):
    return x[2] not in ABSOLUTE and any(r['kind'] == x[2] and r['file'] == x[0] and r['text'] in line for r in rulings)

def load():
    f = {'functions': set(), 'script': {}, 'strings': []}; d = os.path.join(ROOT, 'docs', 'evidence', 'v11')
    rows = lambda n: csv.DictReader(open(os.path.join(d, n), encoding='utf-8'), delimiter='\t', quoting=csv.QUOTE_NONE)
    f['functions'] = {int(r['addr'], 16) for r in rows('functions.tsv') if re.fullmatch('[0-9a-f]{8}', r['addr'])}
    f['functions'] |= {int(x, 16) for x in open(os.path.join(d, 'split_starts.txt'), encoding='utf-8').read().split()}      # as common.functions()
    for r in rows('lua_names.tsv'): f['script'].setdefault(int(r['func'], 16), set()).add(r['name'])
    f['strings'] = [r['text'] for r in rows('strings.tsv')]
    return f

def selftest(facts):
    ok = '// FUNCTION: FLATOUT 0x00411a80\n// name: script\nvoid StopMusic()\n{\n%s\n}\n'
    bad = {'ASM': '\t__asm nop', 'ADDR': '\tx = *(int*)0x6C5230;', 'OFFSET': '\tx = *(int*)((char*)car + 0x1C);', 'THISCAST': '\tx = ((int*)this)[7];',
           'STEER': '#pragma optimize("s", on)', 'DECOMPILER': '\tFUN_00411a80();', 'MODERN': '\tp = nullptr;', 'BLOB': '\tstatic char b[] = {' + '0x90, ' * 16 + '};',
           'VPTR': '\tthis->vptr = x;', 'EVIDENCE': '\tvolatile int x;', 'EXCUSE': '\tint dummy; // to match retail', 'BANNER': '// Copyright (c) 2004 Bugbear Entertainment ltd.',
           'EXTERN': 'extern int g_x;', 'UNKNOWN': '\tint m_unk1C;'}
    FOLD = '// FOLDED: FLATOUT 0x00411a80 ?Foo@@YAXXZ\n// name: inferred - x\nvoid Foo()\n{\n}\n'
    EXP = '// EXPANDED: FLATOUT 0x00411900 0x00490be0\n// name: inferred - x\nvoid Foo()\n{\n}\n'
    cases = [(k, ok % v) for k, v in bad.items()]
    cases += [('NAMETAG', '// FUNCTION: FLATOUT 0x00411a80\nvoid StopMusic()\n{\n}\n'), ('FALSETAG', (ok % '').replace('StopMusic', 'HaltMusic')),
              ('FALSETAG', (ok % '').replace('name: script', 'name: string - seen').replace('StopMusic', 'ZzInvented')), ('NOFUNC', (ok % '').replace('411a80', '411a83')),
              ('DUP', (ok % '') * 2), ('UNMARKED', 'void Foo()\n{\n}\n'), ('UNMARKED', FOLD.replace('411a80', '411a81')), ('UNMARKED', FOLD.replace('inferred', 'sdk')), ('UNMARKED', FOLD.replace('// name: inferred - x\n', '')), ('UNMARKED', FOLD.replace(' ?Foo@@YAXXZ', '')), ('UNMARKED', EXP.replace(' 0x00490be0', '')), ('UNMARKED', EXP.replace('490be0', '490be1')), ('UNMARKED', EXP.replace('// name: inferred - x\n', '')),
              ('EVIDENCE', ok % '\t__debugbreak();'), ('EVIDENCE', ok % '\t__assume(0);'),
              ('UNMARKED', 'void Foo::Bar(int a){ m_x = a; }\n'), ('UNMARKED', '__declspec(dllexport) void Foo(){ g_x = 1; }\n'),
              ('PADDING', 'struct A { char p0[0x3c]; int m_a; };\n'), ('PADDING', 'struct A {\n\tchar q[0x2c88-0x2934];\n};\n'), ('PADDING', '\tchar pad[12];\n'), ('NODEF', '// FUNCTION: FLATOUT 0x00411a80\n// name: script\nint x;\n')]
    good = ok % ('\tint m_unk1C; // +0x1C\n\tflags |= 0x400000;\n\tchar m_name[32];\n\tx = m_wheels[2].m_radius * 0.5f; /* 0x6C5230 */\n\tprintf("goto 0x431d10");\n\t// evidence: shared with the update thread\n\tvolatile int run;\n\tfor (int i = 0; i < 4; i++) y = a ? b : c;')
    cases += [('UNKNOWN', 'struct A { float m_unk1C; };\n'), ('UNKNOWN', '\tfloat m_a, m_unk1C;\n'), ('UNKNOWN', '\tCar *m_unk1C[2];\n')]
    goods = [good, EXP, FOLD, ok % '\tm_unk268 = m_unk264 * m_unk260;\n\tm_unk38 += m_children[i]->m_unk38;\n\treturn m_unk38;',
             '// FUNCTION: FLATOUT 0x00431e80\n// name: inferred - a start listed only in split_starts.txt\nvoid Foo()\n{\n}\n']
    fail = 0
    for k, t in cases:
        got = {x[2] for x in check('src/t.cpp', t, facts, {})}
        if k not in got: fail += 1; print('MISSED', k, got)
    for t in goods:
        g = check('src/t.cpp', t, facts, {})
        if g: fail += 1; print('FALSE ALARM', g)
    F = '// evidence: expanded in 0x00403940 and 0x00405e80\n__forceinline unsigned long GetRandom()\n{\n}\n'
    for rel, t, want in (('include/Random.h', F, 0), ('include/Array.h', F, 1), ('include/Random.h', F.replace('GetRandom', 'GetOther'), 1), ('include/Random.h', F.replace(' and 0x00405e80', ''), 1), ('include/Random.h', F.replace('evidence:', ''), 1),
                         ('include/Random.h', F.replace('00405e80', '00405e81'), 1), ('include/Array.h', F.replace('unsigned long GetRandom()', 'void Resize(unsigned int count)'), 0), ('src/t.cpp', F, 1),
                         ('include/Array.h', F.replace('unsigned long GetRandom()', 'Array &operator=(const Array &array)'), 0), ('include/Array.h', F.replace('unsigned long GetRandom()', 'bool operator==(const Array &array)'), 1),
                         ('include/Memory.h', F.replace('unsigned long GetRandom()', 'Array &operator=(const Array &array)'), 1), ('include/Array.h', F.replace('unsigned long GetRandom()', 'Array &operator+=(const Array &array)'), 1), ('include/Random.h', '#define INLINE __forceinline\n', 1),
                         ('include/LinkedList.h', F.replace('unsigned long GetRandom()', 'void AddBlock()'), 0), ('include/LinkedList.h', F.replace('unsigned long GetRandom()', 'ListNode<T> *TakeNode()'), 0),
                         ('include/LinkedList.h', F.replace('unsigned long GetRandom()', 'void Add(const T &item)'), 0), ('include/LinkedList.h', F.replace('unsigned long GetRandom()', 'void Remove(const T &item)'), 1),
                         ('include/Array.h', F.replace('unsigned long GetRandom()', 'void Reserve(unsigned int count)'), 1),
                         ('include/CommandLine.h', F.replace('unsigned long GetRandom()', 'String ToLowerCase(const String &text)').replace(' and 0x00405e80', ''), 0), ('include/CommandLine.h', F.replace('unsigned long GetRandom()', 'String ToLowerCase(const String &text)').replace('evidence:', ''), 1), ('include/GameString.h', F.replace('unsigned long GetRandom()', 'String ToLowerCase(const String &text)'), 1),
                         ('include/CommandLine.h', F.replace(' and 0x00405e80', ''), 1),
                         ('include/RingBuffer.h', F.replace('unsigned long GetRandom()', 'void Add(const T &value)'), 0), ('include/RingBuffer.h', F.replace('unsigned long GetRandom()', 'void Add(const T &value)').replace(' and 0x00405e80', ''), 1),
                         ('include/RingBuffer.h', F.replace('unsigned long GetRandom()', 'void AddFirst(const T &value)').replace(' and 0x00405e80', ''), 0), ('include/RingBuffer.h', F.replace('unsigned long GetRandom()', 'void Push(const T &value)'), 1),
                         ('include/DynamicObject.h', F.replace('unsigned long GetRandom()', 'bool TestBox(const Vector3 &center) const'), 0), ('include/DynamicObject.h', F.replace('unsigned long GetRandom()', 'bool TestBox(const Vector3 &center) const').replace(' and 0x00405e80', ''), 1),
                         ('include/DynamicObject.h', F.replace('unsigned long GetRandom()', 'bool TestSphere(const Vector3 &center) const').replace(' and 0x00405e80', ''), 0), ('include/DynamicObject.h', F.replace('unsigned long GetRandom()', 'bool IsVisible(const Vector3 &center) const'), 1),
                         ('include/Race.h', F.replace('unsigned long GetRandom()', 'void Load(const LuaValue &table)').replace(' and 0x00405e80', ''), 0), ('include/Race.h', F.replace('unsigned long GetRandom()', 'void Load(LoadingScreen *screen, int a)'), 1),
                         ('include/Curve.h', F.replace('unsigned long GetRandom()', 'float CatmullRom(float a, float b)'), 0), ('include/Curve.h', F.replace('unsigned long GetRandom()', 'float CatmullRom(float a, float b)').replace(' and 0x00405e80', ''), 1),
                         ('include/Spline.h', F.replace('unsigned long GetRandom()', 'float CatmullRom(float a, float b)'), 0), ('include/Spline.h', F.replace('unsigned long GetRandom()', 'float CatmullRom(float a, float b)').replace(' and 0x00405e80', ''), 1),
                         ('include/Spline.h', F.replace('unsigned long GetRandom()', 'T Interpolate(float t)'), 0), ('include/Spline.h', F.replace('unsigned long GetRandom()', 'T Interpolate(float t)').replace(' and 0x00405e80', ''), 1),
                         ('include/Spline.h', F.replace('unsigned long GetRandom()', 'float GetLength()'), 1),
                         ('include/StringStream.h', F.replace('unsigned long GetRandom()', 'T FromString(const String &text)'), 0), ('include/StringStream.h', F.replace('unsigned long GetRandom()', 'String ToString(const T &value)'), 1),
                         ('include/StringStream.h', F.replace('unsigned long GetRandom()', 'T FromString(const String &text)').replace(' and 0x00405e80', ''), 1),
                         ('include/Array.h', F.replace('unsigned long GetRandom()', 'Array(const Array &array) : m_begin(NULL)'), 0), ('include/Array.h', F.replace('unsigned long GetRandom()', 'Array(const Array &array) : m_begin(NULL)').replace(' and 0x00405e80', ''), 1),
                         ('include/Array.h', F.replace('unsigned long GetRandom()', 'Array(const Array &array) : m_begin(NULL)').replace('evidence:', ''), 1),
                         ('include/Array.h', F.replace('unsigned long GetRandom()', 'Array(unsigned int capacity) : m_begin(NULL)'), 1),
                         ('include/DynamicObject.h', F.replace('unsigned long GetRandom()', 'void LimitTurn()'), 0),
                         ('include/DynamicObject.h', F.replace('unsigned long GetRandom()', 'void LimitTurn()').replace(' and 0x00405e80', ''), 1),
                         ('include/DynamicObject.h', F.replace('unsigned long GetRandom()', 'void Advance(float time)'), 0),
                         ('include/DynamicObject.h', F.replace('unsigned long GetRandom()', 'void Advance(float time)').replace(' and 0x00405e80', ''), 1),
                         ('include/DynamicObject.h', F.replace('unsigned long GetRandom()', 'void SlowDown(float time)'), 0),
                         ('include/DynamicObject.h', F.replace('unsigned long GetRandom()', 'void SlowDown(float time)').replace(' and 0x00405e80', ''), 1),
                         ('include/Car.h', F.replace('unsigned long GetRandom()', 'void AddForceAt(RigidBody &body)'), 0),
                         ('include/Car.h', F.replace('unsigned long GetRandom()', 'void AddForceAt(RigidBody &body)').replace(' and 0x00405e80', ''), 1),
                         ('include/Car.h', F.replace('unsigned long GetRandom()', 'void GetSpeedAt(RigidBody &body)'), 0),
                         ('include/Car.h', F.replace('unsigned long GetRandom()', 'void GetSpeedAt(RigidBody &body)').replace(' and 0x00405e80', ''), 1),
                         ('include/Car.h', F.replace('unsigned long GetRandom()', 'void GetRelSpeedAt(RigidBody &body)'), 0),
                         ('include/Car.h', F.replace('unsigned long GetRandom()', 'void GetRelSpeedAt(RigidBody &body)').replace(' and 0x00405e80', ''), 1),
                         ('include/CollisionQuery.h', F.replace('unsigned long GetRandom()', 'void AddSphere(Vector3 &low)'), 0),
                         ('include/CollisionQuery.h', F.replace('unsigned long GetRandom()', 'void AddSphere(Vector3 &low)').replace(' and 0x00405e80', ''), 1),
                         ('include/Sound.h', F.replace('unsigned long GetRandom()', 'int PlaySample(unsigned int sample, int volume)'), 0),
                         ('include/Sound.h', F.replace('unsigned long GetRandom()', 'int PlaySample(unsigned int sample, int volume)').replace(' and 0x00405e80', ''), 1),
                         ('include/FloatToInt.h', F.replace('unsigned long GetRandom()', 'int FloatToInt(const float &value)').replace(' and 0x00405e80', ''), 0),
                         ('include/Game.h', F.replace('unsigned long GetRandom()', 'int GetPrize(int result) const').replace(' and 0x00405e80', ''), 0),
                         ('include/Race.h', F.replace('unsigned long GetRandom()', 'void Race::PlacePlayer(Player *player, int a)').replace(' and 0x00405e80', ''), 0),
                         ('include/FloatToInt.h', F.replace('unsigned long GetRandom()', 'float FastPower(float base)'), 1),
                         ('include/Game.h', F.replace('unsigned long GetRandom()', 'int GetTimePrize(int time) const'), 1),
                         ('include/Race.h', F.replace('unsigned long GetRandom()', 'void Race::LoadPlayers(RaceTrack *track)'), 1),
                         ('include/CollisionQuery.h', F.replace('unsigned long GetRandom()', 'void SetLimits(CenterBox &box)'), 1),
                         ('include/DynamicObject.h', F.replace('unsigned long GetRandom()', 'void SetMass(float mass)'), 1),
                         ('include/Array.h', F.replace('unsigned long GetRandom()', 'void Remove(T *element)'), 1),
                         ('include/TrackCollision.h', F.replace('unsigned long GetRandom()', 'bool Intersect(const TrackTriangle *triangle, float *u) const'), 0),
                         ('include/TrackCollision.h', F.replace('unsigned long GetRandom()', 'bool Intersect(const TrackTriangle *triangle, float *u) const').replace(' and 0x00405e80', ''), 1),
                         ('include/TrackCollision.h', F.replace('unsigned long GetRandom()', 'bool IsSolid(const TrackTriangle *triangle) const'), 0),
                         ('include/TrackCollision.h', F.replace('unsigned long GetRandom()', 'bool IsSolid(const TrackTriangle *triangle) const').replace(' and 0x00405e80', ''), 1),
                         ('include/VectorTools.h', F.replace('unsigned long GetRandom()', 'float GetLength(const Vector3 &v)'), 0),
                         ('include/VectorTools.h', F.replace('unsigned long GetRandom()', 'float GetLength(const Vector3 &v)').replace(' and 0x00405e80', ''), 1),
                         ('include/Array.h', F.replace('unsigned long GetRandom()', 'void Add(const T &element)'), 0),
                         ('include/Array.h', F.replace('unsigned long GetRandom()', 'void Add(const T &element)').replace(' and 0x00405e80', ''), 1),
                         ('include/Array.h', F.replace('unsigned long GetRandom()', 'T &operator[](unsigned int index)'), 0),
                         ('include/Array.h', F.replace('unsigned long GetRandom()', 'T &operator[](unsigned int index)').replace(' and 0x00405e80', ''), 1),
                         ('include/TrackCollision.h', F.replace('unsigned long GetRandom()', 'bool Test(const TrackTriangle *triangle) const'), 1)):
        g = [x for x in check(rel, t, facts, {}) if x[2] == 'STEER']
        if bool(g) != bool(want): fail += 1; print('FORCED', rel, t, g)
    A = '// FUNCTION: FLATOUT 0x00502580\n// name: inferred - x\n// evidence: inline assembly - this is stored in the frame and read back\nvoid Foo()\n{\n\t__asm\n\t{\n\t\tmov eax, 1\n\t}\n}\n'
    for rel, t, want in (('src/VectorMath.cpp', A, 0), ('src/Other.cpp', A, 1), ('src/VectorMath.cpp', A.replace('502580', '502700'), 1), ('src/VectorMath.cpp', A.replace('// evidence: inline assembly - this is stored in the frame and read back\n', ''), 1),
                         ('src/VectorMath.cpp', A.replace('inline assembly - this is stored in the frame and read back', 'inline assembly - yes'), 1), ('src/VectorMath.cpp', A.replace('mov eax, 1', '_emit 0x90'), 1), ('src/VectorMath.cpp', A.replace('\t__asm\n', '\t__asm _emit 0x90\n'), 1),
                         ('src/VectorMath.cpp', A.replace('void Foo', '__declspec(naked) void Foo'), 1), ('src/VectorMath.cpp', A + 'static void Bar()\n{\n\t__asm\n\t{\n\t}\n}\n', 1)):
        g = [x for x in check(rel, t, facts, {}) if x[2] == 'ASM']
        if bool(g) != bool(want): fail += 1; print('ASSEMBLY', rel, t, g)
    H = '// evidence: inline assembly - the same instructions in the same registers: 0x00411a80 and 0x00411900\n__forceinline void SetCross(Vector3 &r)\n{\n\t__asm\n\t{\n\t}\n}\n'
    for rel, t, want in (('include/VectorTools.h', H, 0), ('include/Other.h', H, 1), ('include/VectorTools.h', H.replace('SetCross', 'Scale'), 1), ('include/VectorTools.h', H.replace('void SetCross', 'float GetLargest'), 0), ('include/VectorTools.h', H.replace('void SetCross', 'float Scale'), 1), ('include/VectorTools.h', H.split('\n', 1)[1], 1)):
        g = [x for x in check(rel, t, facts, {}) if x[2] == 'ASM']
        if bool(g) != bool(want): fail += 1; print('ASSEMBLY HELPER', rel, t, g)
    P = '// evidence: x\n#pragma optimize("", off)\n// FUNCTION: FLATOUT 0x004ca150\n// name: inferred - x\nvoid Foo()\n{\n}\n#pragma optimize("", on)\n'
    W = 'struct Vector4\n{\n\t// evidence: 0x4ca150\n\t__forceinline Vector4() {}\n};\n'
    for rel, t, want in (('src/TrackLoader.cpp', P, 0), ('src/Car.cpp', P, 1), ('src/TrackLoader.cpp', P.replace('4ca150', '4ca110'), 1), ('src/TrackLoader.cpp', P.replace('// evidence: x\n', ''), 1),
                         ('src/TrackLoader.cpp', P.replace('"", off', '"g", off'), 1), ('src/TrackLoader.cpp', P.replace('}\n#', '}\nvoid Bar()\n{\n}\n#'), 1),
                         ('include/VectorMath.h', W, 0), ('include/Other.h', W, 1), ('include/VectorMath.h', W.replace('// evidence: 0x4ca150', ''), 1), ('include/VectorMath.h', W.replace('Vector4() {}', 'void Clear() {}'), 1),
                         ('include/VectorMath.h', W.replace('Vector4', 'Vector3'), 0), ('include/VectorMath.h', W.replace('Vector4() {}', 'Vector3(float x) {}').replace('Vector4', 'Vector3'), 1),
                         ('include/VectorMath.h', W.replace('Vector4() {}', 'Vector3 &operator=(const Vector3 &v)').replace('Vector4', 'Vector3'), 0),
                         ('include/VectorMath.h', W.replace('Vector4() {}', 'void SetSum(const Vector3 &a, const Vector3 &b) {}').replace('Vector4', 'Vector3'), 0),
                         ('include/VectorMath.h', W.replace('Vector4() {}', 'void SetDifference(const Vector3 &a, const Vector3 &b) {}').replace('Vector4', 'Vector3'), 0),
                         ('include/VectorMath.h', W.replace('Vector4() {}', 'void SetScaled(const Vector3 &a, float f) {}').replace('Vector4', 'Vector3'), 1),
                         ('include/VectorMath.h', W.replace('Vector4() {}', 'void SetIdentity()').replace('Vector4', 'Matrix'), 0),
                         ('include/VectorMath.h', W.replace('Vector4() {}', 'void Transpose()').replace('Vector4', 'Matrix'), 1),
                         ('include/VectorMath.h', W.replace('Vector4() {}', 'void SetSum(const Vector3 &a, const Vector3 &b) {}').replace('Vector4', 'Vector2'), 1)):
        g = [x for x in check(rel, t, facts, {}) if x[2] == 'STEER']
        if bool(g) != bool(want): fail += 1; print('LOADER OR VECTOR', rel, t, g)
    for k in ABSOLUTE + ('STEER',):      # a ruling must never excuse an absolute kind, and must still work for the others
        if excused(('src/t.cpp', 1, k, ''), [{'kind': k, 'file': 'src/t.cpp', 'text': 'x'}], 'x') != (k == 'STEER'): fail += 1; print('RULING LOGIC', k)
    print('selftest: %d bad samples, %d good samples, %d failures' % (len(cases), len(goods), fail)); return fail

def main():
    facts = load()
    if '--selftest' in sys.argv: sys.exit(1 if selftest(facts) else 0)
    rulings = json.load(open(os.path.join(ROOT, 'tools', 'rulings.json'), encoding='utf-8'))['rulings']
    seen, found, unk, n = {}, [], [], 0
    for top in ('src', 'include'):
        for d, _, fs in os.walk(os.path.join(ROOT, top)):
            for f in sorted(fs):
                if not f.lower().endswith(EXT): continue
                p = os.path.join(d, f); rel = os.path.relpath(p, ROOT).replace('\\', '/'); n += 1
                text = open(p, encoding='latin1').read(); lines = text.split('\n')
                for x in check(rel, text, facts, seen, unk):
                    if not excused(x, rulings, lines[x[1] - 1]): found.append(x)
    for x in found: print('%s:%d: %s: %s' % x)
    if '--unknowns' in sys.argv: [print('open: %s:%d: %s' % u) for u in unk]
    print('%d files, %d marked functions, %d violations, %d unknown members, %d rulings' % (n, len(seen), len(found), len(unk), len(rulings)))
    sys.exit(1 if found else 0)

if __name__ == '__main__': main()
