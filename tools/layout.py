#!/usr/bin/env python3
"""Layout test: the compiler's real member offsets against every `// +0x..` comment in include/.

  python tools/layout.py [-v]        exit 1 on any difference
  python tools/layout.py --selftest  a wrong offset must be caught
"""
import glob, os, re, subprocess, sys, tempfile
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'lib')); import common as C
CLASS = re.compile(r'^\s*(?:class|struct)\s+(\w+)\b[^;]*$'); MEMBER = re.compile(r'(\w+)\s*(?:\[[^\]]*\]\s*)*;\s*//\s*\+0x([0-9A-Fa-f]+)')

def members(text):
    """[(class, member, offset)] for every commented data member."""
    out = []; cur = None
    for l in text.split('\n'):
        k = CLASS.match(l.split('//')[0]); m = MEMBER.search(l)
        if k: cur = k.group(1)
        if l.startswith('}'): cur = None
        if m and cur: out.append((cur, m.group(1), int(m.group(2), 16)))
    return out

def measure(headers, want):
    os.makedirs(C.P('build'), exist_ok=True); d = tempfile.mkdtemp(dir=C.P('build')); cpp, exe = os.path.join(d, 'l.cpp'), os.path.join(d, 'l.exe')
    # winsock2.h cannot follow a full windows.h, and as the first include it leaves #pragma pack 4 behind: every double after it moves.
    L = ['#define WIN32', '#define WIN32_LEAN_AND_MEAN', '#include <windows.h>', '#include <winsock2.h>', '#include <mmsystem.h>', '#include <stdio.h>', '#include <stddef.h>',
         '#define private public', '#define protected public'] + ['#include "%s"' % C.win(h).replace('\\', '/') for h in headers]
    L += ['int main()', '{'] + ['\tprintf("%s %s %%u\\n", (unsigned)offsetof(%s, %s));' % (c, m, c, m) for c, m, _ in want]
    L += ['\tprintf("%s sizeof %%u\\n", (unsigned)sizeof(%s));' % (c, c) for c in dict.fromkeys(c for c, _, _ in want)] + ['\treturn 0;', '}']
    open(cpp, 'w').write('\n'.join(L) + '\n')
    rc, t = C.tool('cl.exe', '/nologo', '/W0', '/Od', '/Fo' + os.path.join(d, 'l.obj'), '/Fe' + exe, cpp, '/link', '/OPT:REF')
    if rc: print(t); sys.exit(2)
    return {tuple(l.split()[:2]): int(l.split()[2]) for l in C.run_exe(exe).stdout.split('\n') if l}

def check(headers, verbose=False):
    want = [x for h in headers for x in members(open(h, encoding='latin1').read())]
    if not want: return 0, 0
    got = measure(headers, want); bad = 0
    for c, m, o in want:
        if got.get((c, m)) != o: bad += 1; print('LAYOUT %s::%s is at +0x%X, comment says +0x%X' % (c, m, got.get((c, m), -1), o))
    if verbose:
        for (c, m), v in got.items():
            if m == 'sizeof': print('%-20s size 0x%X' % (c, v))
    return bad, len(want)

def selftest():
    fail = 0
    for text, n in (('class A\n{\npublic:\n\tvirtual void F();\n\tint m_a;\t// +0x04\n\tfloat m_b[2];\t// +0x08\n};\n', 0), ('class A\n{\npublic:\n\tint m_a;\t// +0x04\n};\n', 1)):
        p = os.path.join(tempfile.mkdtemp(), 't.h'); open(p, 'w').write(text); bad, k = check([p])
        if bad != n or not k: fail += 1; print('SELFTEST got %d of %d, expected %d' % (bad, k, n))
    print('layout selftest: %d failures' % fail); return fail

if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(1 if selftest() else 0)
    bad, n = check(sorted(glob.glob(C.P('include', '**', '*.h'), recursive=True)), '-v' in sys.argv)
    print('layout: %d members checked, %d wrong' % (n, bad)); sys.exit(1 if bad else 0)
