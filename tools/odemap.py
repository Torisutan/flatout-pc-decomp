#!/usr/bin/env python3
"""Which function of the Open Dynamics Engine 0.5 is behind a retail function? ODE is compiled and linked like the game and compared by instruction order.

  odemap.py 0xADDR ...     the five closest ODE functions for each address, with file and line. Read that source before you write the function.
  odemap.py --write        compare everything and write docs/evidence/v11/ode.tsv (identical: library code, does not count; similar: a hint, no proof)

The source lies in <assets>/toolchain/src/ode-0.5 (May 2004, sha256 of the archive 5388c4cd...). It is never committed."""
import collections, glob, os, re, sys
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'lib')); import common as C, match as M
ODE = C.A('toolchain', 'src', 'ode-0.5'); W = C.P('build', 'odemap')
SKIP = ('trimesh', 'testing', 'timer', 'scrapbook', 'export-dif', 'quadtree', 'error.', 'stack.')          # other systems, tests, or code that needs OPCODE
CONFIG = """#ifndef _ODE_CONFIG_H_
#define _ODE_CONFIG_H_
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <malloc.h>
#include <string.h>
#include <float.h>
#include <math.h>
typedef int int32; typedef unsigned int uint32; typedef short int16; typedef unsigned short uint16; typedef signed char int8; typedef unsigned char uint8; typedef unsigned int intP;
#define dSINGLE 1
#define PENTIUM 1
#ifdef __cplusplus
extern "C"
#else
extern
#endif
float g_infinity;
#define dInfinity g_infinity
#define copysignf(a, b) ((float)_copysign(a, b))
#endif
"""
def image():
    if not os.path.isdir(ODE): sys.exit('missing ' + ODE + ', the source of ODE 0.5 (SourceForge project opende)')
    os.makedirs(os.path.join(W, 'inc', 'ode'), exist_ok=True); h = os.path.join(W, 'inc', 'ode', 'config.h'); exe, mp, stub, main = (os.path.join(W, n) for n in ('ode.exe', 'ode.map', 'stub.obj', 'main.cpp'))
    if not (os.path.exists(exe) and os.path.exists(h) and open(h).read() == CONFIG):
        open(h, 'w').write(CONFIG); open(main, 'w').write('extern "C" float g_infinity = 1e30f; int main() { return 0; }\n')
        def one(f):
            o = os.path.join(W, os.path.basename(f) + '.obj'); rc, t = C.tool('cl.exe', *C.cflags('x.cpp'), '/I' + os.path.join(W, 'inc'), '/I' + os.path.join(ODE, 'include'), '/I' + os.path.join(ODE, 'ode', 'src'), '/Fo' + o, f)
            return o if not rc else sys.exit(t[-2000:])
        src = [f for f in sorted(glob.glob(os.path.join(ODE, 'ode', 'src', '*.c*'))) if not any(x in os.path.basename(f) for x in SKIP) and os.path.basename(f) != 'ode_']
        with ThreadPoolExecutor(4) as ex: objs = list(ex.map(one, src + [main]))
        names = set()
        for _ in range(4):
            C.write_stubs(stub, sorted(names) or ['__ode_unused']); rc, t = C.tool('link.exe', '/nologo', '/LTCG', '/OPT:NOREF', '/OPT:NOICF', '/FIXED:NO', '/SUBSYSTEM:CONSOLE', '/OUT:' + exe, '/MAP:' + mp, *objs, stub)
            if not rc: break
            names |= {a or b for a, b in re.findall(r'unresolved external symbol (?:"[^"]*" \((\S+?)\)|(\S+))', t)}
        else: sys.exit(t[-2000:])
    return C.Image(exe, mp), mp

def grams(b, a):
    q = [i.mnemonic + ('m' if any(o.type == 3 for o in i.operands) else '') for i in C.cs.disasm(b, a)]; return collections.Counter(zip(q, q[1:], q[2:], q[3:])), max(len(q), 1)
def close(x, y):
    (g, k), (h, m) = x, y; return 2 * sum((g & h).values()) / max(1, sum(g.values()) + sum(h.values())) if .4 < m / k < 2.5 else 0.0

def place(name):
    """file:line of the definition of a decorated name."""
    n = re.match(r'\?{0,2}\$?(\w+)|_(\w+)', name); n = (n.group(1) or n.group(2)) if n else name; n = n[1:] if name.startswith('_') else n
    for f in sorted(glob.glob(os.path.join(ODE, 'ode', 'src', '*.c*'))) + sorted(glob.glob(os.path.join(ODE, 'include', 'ode', '*.h'))):
        for i, l in enumerate(open(f, encoding='latin1')):
            if re.match(r'(?:\w.*\b)?' + re.escape(n) + r'\s*\(', l) and ';' not in l: return '%s:%d' % (os.path.basename(f), i + 1)
    return '-'

def main():
    img, mp = image(); c = M.Checker(img, [], set()); F = C.functions(); ours = {}
    for l in open(mp, errors='replace'):
        m = re.match(r' 0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) .*\.(?:cpp|c)\.obj\s*$', l)
        if m and not m.group(1).startswith(('_main', '??_', '$')): ours.setdefault(int(m.group(2), 16), m.group(1))
    ours = {n: (a, c.ours(a)) for a, n in ours.items()}; ours = {n: (a, b, grams(b, a)) for n, (a, b) in ours.items() if len(b) >= 60}
    want = [int(x, 16) for x in sys.argv[1:] if x.startswith('0x')]
    for va in want:
        if va not in F: print('0x%08x is no function start' % va); continue
        g = grams(C.retail(va, F[va]), va); print('0x%08x  %d bytes' % (va, F[va]))
        for s, n in sorted(((close(z, g), n) for n, (_, _, z) in ours.items()), reverse=True)[:5]: print('   %3d %%  %-50s %5d bytes  %s' % (100 * s, n[:50], len(ours[n][1]), place(n)))
    if '--write' not in sys.argv: return
    R = {a: grams(C.retail(a, F[a]), a) for a in F if C.BASE + 0x1000 <= a < C.GAME_END and F[a] >= 60}; best = {}
    for n, (a, b, g) in ours.items():
        L = sorted(((close(g, h), r) for r, h in R.items()), reverse=True)[:2]; s, r = L[0]
        same = F[r] == len(b) and c.compare(a, r)[0] == 'MATCHED'
        if same or C.ode(r) and s >= .3 and s - L[1][0] >= .1:
            if (same, s) > best.get(r, (False, 0))[:2]: best[r] = (same, s, n)
    with open(os.path.join(C.EV, 'ode.tsv'), 'w', newline='\n') as h:
        h.write('addr\tresult\tpercent\tname\tplace\n')
        for r, (same, s, n) in sorted(best.items()): h.write('%08x\t%s\t%d\t%s\t%s\n' % (r, 'identical' if same else 'similar', 100 * s, n, place(n)))
    print('identical %d, similar %d' % (sum(v[0] for v in best.values()), sum(not v[0] for v in best.values())))
if __name__ == '__main__': main()
