#!/usr/bin/env python3
"""Everything known about a retail function: annotated disassembly, callers with their call sites, decompiler output.  show.py 0xADDR [--callers] [--c]"""
import glob, os, re, struct, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'lib')); import common as C, status
import bisect
av = sys.argv[1:]; va = int(av[0], 16); F = C.functions(); S = sorted(F); G, out, inn, lib = status.scope(); led = status.load('ledger.json'); att = status.load('attempts.json')
lua = {}; [lua.setdefault(int(r['func'], 16), []).append(r['name']) for r in C.rows('lua_names.tsv')]
decl = {}
for f in glob.glob(C.P('include', '**', '*.h'), recursive=True):
    for l in open(f, encoding='latin1'):
        m = re.search(r'^(.*?)//\s*0x([0-9A-Fa-f]{8})', l)
        if m and m.group(1).strip(): decl[int(m.group(2), 16)] = m.group(1).strip()
def label(a):
    if a in decl: return decl[a]
    if '0x%08x' % a in led: return led['0x%08x' % a]['name']
    if a in lib: return lib[a]['lib'] + ':' + lib[a]['name']
    if a in lua: return 'script:' + '/'.join(lua[a])
    if a in F: return 'FN_%08x (%s)' % (a, status.state('0x%08x' % a, led, att))
    if 0x631000 <= a < 0x66B000:
        b = C.retail(a, 120).split(b'\0')[0]
        if len(b) > 2 and all(9 <= c < 127 for c in b): return repr(b.decode())
        return 'float %.9g | double %.12g' % (struct.unpack('<f', C.retail(a, 4))[0], struct.unpack('<d', C.retail(a, 8))[0])
    if 0x66B000 <= a < 0x6DD3E4: return 'global'
    return ''
def dis(a, e, hi=None):
    for i in C.cs.disasm(C.retail(a, e - a), a):
        if i.mnemonic == 'int3': continue
        n = [int(x, 16) for x in re.findall(r'0x[0-9a-f]{6}\b', i.op_str)]; t = '; '.join(filter(None, (label(x) for x in n if 0x401000 <= x < 0x6DD3E4 and not a <= x < e)))
        print('%s %08x  %-20s %-8s %-38s %s' % ('>' if i.address == hi else ' ', i.address, bytes(i.bytes).hex()[:20], i.mnemonic, i.op_str, '; ' + t if t else ''))
end = va + F[va]
print('0x%08x size %d  %s  %s' % (va, end - va, label(va), att.get('0x%08x' % va, {}))); dis(va, end)
print('callees:', ', '.join('%08x %s' % (c, label(c)) for c in sorted(out.get(va, ())))); print('callers:', ', '.join('%08x %s' % (c, label(c)) for c in sorted(inn.get(va, ()))))
if '--callers' in av:
    for r in [r for r in C.rows('calls_game.tsv') if int(r['callee'], 16) == va][:6]:
        s = int(r['site'], 16); print('-- call site %08x in %s' % (s, r['caller'])); L = []
        c = int(r['caller'], 16) if r['caller'] else s
        for i in C.cs.disasm(C.retail(c, s - c + 24), c): L.append(i)
        L = [i for i in L if i.address <= s + 12][-14:]
        if L: dis(L[0].address, L[-1].address + L[-1].size, s)
p = C.P('ghidra', 'decomp', '%08x.c' % va)
if '--c' in av and os.path.exists(p): print(open(p, encoding='utf-8').read())
