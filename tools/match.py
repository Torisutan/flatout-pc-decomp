#!/usr/bin/env python3
"""Compile src/ with /GL, link once with /LTCG, and compare every marked function with v1.1. The only writer of docs/ledger.json and docs/instances.json.

  python tools/match.py [0xADDR ...] [-v]     build, check everything, show the named functions, and record the result
                                              (recording is refused on rule violations or regressions; --dry never records)
  python tools/match.py 0xADDR --note "..." [--park|--unpark] [--replace]   add a finding to the notes; parked functions leave the queue
  python tools/match.py --review 0xADDR --note "..."   MATCHED -> DONE after a Rule 0 review
  python tools/match.py --selftest            matcher must accept the known good functions and reject tampered ones

Verdicts: MATCHED  bytes identical and every address operand verified
          CANDIDATE bytes identical, some operand could not be verified (listed)
          DIFF     anything else
"""
import functools, bisect, datetime, glob, hashlib, json, os, re, shutil, struct, subprocess, sys, types, zipfile
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'lib')); import common as C, status
BUILD = os.environ.get('FO_BUILD', C.P('build')); MADE = C.P('docs', 'instances.json'); LEDGER = C.P('docs', 'ledger.json'); ATT = C.P('docs', 'attempts.json'); JOURNAL = C.P('docs', 'journal.jsonl')
FMARK = re.compile(r'^\s*//\s*FUNCTION:\s*FLATOUT\s+0x([0-9A-Fa-f]{8})'); VMARK = re.compile(r'^\s*//\s*VTABLE:\s*FLATOUT\s+0x([0-9A-Fa-f]{8})')
XMARK = re.compile(r'^\s*//\s*EXPANDED:\s*FLATOUT((?:\s+0x[0-9A-Fa-f]{8})+)\s*$')              # helper without a copy of its own: retail functions that contain it
IMARK = re.compile(r'^\s*//\s*INSTANCE:\s*FLATOUT\s+0x([0-9A-Fa-f]{8})\s+(\S+)\s*$')      # template instance: retail address and decorated name
GMARK = re.compile(r'^\s*//\s*FOLDED:\s*FLATOUT\s+0x([0-9A-Fa-f]{8})\s+(\S+)\s*$')      # a second function of ours whose code the original's linker joined with the one at that address
LIBS = 'user32 gdi32 advapi32 shell32 ole32 winmm ws2_32 msacm32 d3d9 dinput8 d3dx9'.split()      # DLLs the game imports from, besides kernel32, and the static D3DX: its native objects call ??_H and ??_I, so these keep __stdcall as in retail
ADDRC = re.compile(r'//\s*0x([0-9A-Fa-f]{8})\b')
OPS = {'operator new': '??2', 'operator delete': '??3', 'operator new[]': '??_U', 'operator delete[]': '??_V', 'operator=': '??4', 'operator==': '??8', 'operator!=': '??9', 'operator[]': '??A', 'operator*': '??D',
       'operator-': '??G', 'operator+': '??H', 'operator+=': '??Y', 'operator-=': '??Z', 'operator*=': '??X', 'operator<': '??M', 'operator>': '??O', 'operator()': '??R'}

def pattern(q):
    """Regex for the decorated names of a qualified C++ name (all overloads)."""
    parts = q.split('::'); n, sc = parts[-1], parts[:-1]; tail = ''.join(re.escape(s) + '@' for s in reversed(sc))
    if sc and n == sc[-1]: return r'^\?\?0' + tail + '@'
    if n.startswith('~'): return r'^\?\?1' + tail + '@'
    n = re.sub(r'\s+', ' ', n).replace(' [', '[')
    if n in OPS: return '^' + re.escape(OPS[n]) + tail + '@'
    return r'^\?' + re.escape(n) + '@' + tail + '@' + ('' if sc else '|^_' + re.escape(n) + r'(?:@\d+)?$')

def prefixes(q):
    """Literal beginnings of the names that pattern(q) accepts: finds them in a sorted list instead of trying every name."""
    return [re.sub(r'\\(.)', r'\1', re.split(r'\(\?:', x.lstrip('^'))[0]) for x in pattern(q).split('|^')]

def strip(s): return re.sub(r'//.*', '', s)

LOCAL = re.compile(r'\s+static\s+(?!const\b)[\w:<>*& ]+?\w+(?:\[[^\]]*\])*\s*(?:=[^;]*)?;\s*//\s*(0x[0-9a-fA-F]{8})\b')      # a variable inside a function, with its address

def declared(files):
    """[(qualified name, retail address, kind, where)] from markers and trailing `// 0xADDR` comments."""
    out = []
    for f in files:
        L = open(f, encoding='latin1').read().split('\n'); scope = []; depth = 0; rel = os.path.relpath(f, C.ROOT).replace('\\', '/'); pend = None; inside = 0
        for i, l in enumerate(L):
            c = strip(l); m = FMARK.match(l); v = VMARK.match(l); t = IMARK.match(l) or GMARK.match(l)
            if t: out.append((t.group(2), int(t.group(1), 16), 'inst', '%s:%d' % (rel, i + 1)))
            z = LOCAL.match(l); inside = int(m.group(1), 16) if m else 0 if l.startswith('}') else inside
            if z and inside: out.append((str(inside), int(z.group(1), 16), 'local', '%s:%d' % (rel, i + 1)))
            if m:
                head = ' '.join(strip(x) for x in L[i + 1:i + 10]).split('{')[0]
                g = re.search(r'((?:\w+::)*(?:operator\s*(?:\(\)|\[\]|[^\s\w(]+|(?:new|delete)(?:\s*\[\])?)|~?\w+))\s*\(', head)
                if g: out.append(('::'.join([s for s in scope if s] + [g.group(1)]) if scope else g.group(1), int(m.group(1), 16), 'src', '%s:%d' % (rel, i + 1)))
            elif v: pend = int(v.group(1), 16)
            k = re.match(r'\s*(?:class|struct|namespace)\s+(\w+)[^;]*$', c)
            if k and pend: out.append(('::'.join([s for s in scope if s] + [k.group(1)]), pend, 'vtable', '%s:%d' % (rel, i + 1))); pend = None
            a = ADDRC.search(l)
            if a and not m and not v and not l.strip().startswith('//'):
                g = re.search(r'((?:operator\s*\S+?|~?\w+))\s*\(', c); d = re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=[^;]*)?;', c)
                n = g or d
                if n: out.append(('::'.join([s for s in scope if s] + [n.group(1)]), int(a.group(1), 16), 'func' if g else 'data', '%s:%d' % (rel, i + 1)))
            if k and '{' not in c and '}' not in c: scope_next = k.group(1)
            else: scope_next = None
            for ch in re.findall(r'[{}]', c):
                if ch == '{': scope.append(k.group(1) if k else (getattr(declared, 'nxt', None) or '')); declared.nxt = None
                elif scope: scope.pop()
            if scope_next: declared.nxt = scope_next
    return out

def build(src, inc, out=None, extra=()):
    out = out or BUILD; os.makedirs(out, exist_ok=True)
    hh = lambda f: hashlib.sha1(repr([x for x in C.cflags(f) if not x.startswith('/I')]).encode()); own = {}; store = C.A('build', 'objects'); os.makedirs(store, exist_ok=True)
    for f in sorted(inc): own.setdefault(os.path.basename(f).lower(), []).append(f)
    def uses(f, seen):
        """Our headers that f includes, directly or not, also under #if. Only a change in these recompiles f."""
        for n in re.findall(rb'^[ \t]*#[ \t]*include[ \t]*[<"]([^>"]+)', open(f, 'rb').read(), re.M):
            for h in own.get(n.decode('latin1').replace('\\', '/').split('/')[-1].lower(), ()):
                if h not in seen: seen.add(h); uses(h, seen)
        return seen
    def one(f):
        o = os.path.join(out, re.sub(r'\W', '_', os.path.relpath(f, C.ROOT)) + '.obj'); key = hashlib.sha1(hh(f).digest() + b''.join(os.path.basename(h).encode() + open(h, 'rb').read() for h in sorted(uses(f, set()), key=os.path.basename)) + os.path.basename(f).encode() + open(f, 'rb').read()).hexdigest()
        if os.path.exists(o) and os.path.exists(o + '.key') and open(o + '.key').read() == key: return o, ''
        kept = os.path.join(store, key + '.obj')        # shared by all work copies: same flags, source and headers = same object
        if os.path.exists(kept): shutil.copyfile(kept, o); open(o + '.key', 'w').write(key); return o, ''
        rc, t = C.tool('cl.exe', *C.cflags(f), '/Fo' + o, f)
        if rc: return None, t
        part = '%s.%d' % (kept, os.getpid()); shutil.copyfile(o, part)
        try: os.replace(part, kept)
        except PermissionError:         # another process is just writing or reading the same object: its content is the same
            os.remove(part)
            if not os.path.exists(kept): return None, 'cannot write ' + kept
        open(o + '.key', 'w').write(key); return o, '\n'.join(x for x in t.split('\n') if 'warning' in x)
    def place(f):                           # by the lowest address of the file's functions, as the files lie in the exe. Font.cpp first: it supplies
        a = re.findall(r'^// FUNCTION: FLATOUT (0x[0-9a-fA-F]+)', open(f, encoding='latin1').read(), re.M)      # wstring::_Copy, see docs/FACTS.md
        return os.path.basename(f) != 'Font.cpp', min([int(x, 16) for x in a] or [1 << 32]), f
    with ThreadPoolExecutor(4) as ex: R = list(ex.map(one, sorted(src, key=place)))
    bad = [t for o, t in R if not o]
    if bad: print('\n'.join(bad)); sys.exit(2)
    for _, t in R:
        if t: print(t)
    objs = [o for o, _ in R]; exe, mp = os.path.join(out, 'fo.exe'), os.path.join(out, 'fo.map'); stub = os.path.join(out, 'stubs.obj'); names = set()
    for _ in range(4):
        C.write_stubs(stub, sorted(names) or ['__fo_unused'])
        rc, t = C.tool('link.exe', '/nologo', '/LTCG', '/OPT:NOREF', '/OPT:NOICF', '/FIXED:NO', '/SUBSYSTEM:WINDOWS', '/ENTRY:WinMainCRTStartup', '/OUT:' + exe, '/MAP:' + mp, *objs, stub, *[l + '.lib' for l in LIBS], *extra)
        new = set(re.findall(r'unresolved external symbol (?:"[^"]*" \((\S+?)\)|(\S+))', t)); new = {a or b for a, b in new} - names
        if rc == 0: return C.Image(exe, mp), names
        if not new: break
        names |= new
    print(t[-3000:]); sys.exit(2)

class Checker:
    def __init__(self, img, decl, stubs):
        self.i = img; self.F = C.functions(); self.starts = sorted(self.F); self.known = {}; self.lib = {}; self.stubs = stubs; self.errors = []
        for r in C.rows('libsyms.tsv'): self.lib.setdefault(r['name'], set()).add(int(r['addr'], 16))
        self.where = {}; every = [(n, a) for a, ns in img.syms.items() for n in ns]; self.marked = {}; self.frames = []; self.local = {}; self.placed = []; self.users = None
        self.cuts = [a for a in img.addrs if not all(n.startswith('$L') for n in img.syms[a])]           # a $L name is a catch block inside a function
        order = sorted((n, k) for k, (n, _) in enumerate(every)); names = [n for n, _ in order]
        def find(ps):
            o = set()
            for p in ps:
                k = bisect.bisect_left(names, p)
                while k < len(names) and names[k].startswith(p): o.add(order[k][1]); k += 1
            return [every[k] for k in sorted(o)]
        self.inst = {}; self.proved = {}
        for q, a, kind, w in decl:
            if kind == 'local': self.local.setdefault(int(q), []).append(a); continue
            if kind == 'inst':
                for n, x in find([q]):
                    if n == q: self.inst.setdefault(x, set()).add(a)
                continue
            if kind == 'vtable': hits = find(['??_7' + ''.join(s + '@' for s in reversed(q.split('::'))) + '@'])
            else: pat = re.compile(pattern(q)); hits = [(n, x) for n, x in find(prefixes(q)) if pat.search(n)]
            if kind == 'src': self.marked[a] = (q, w, hits)
            for n, x in hits: self.known.setdefault(x, set()).add(a)
    def end(self, va):
        """Last byte + 1 of a retail function: up to the next start, minus int3 padding."""
        return va + self.F[va]
    def ours(self, x):
        k = bisect.bisect_right(self.cuts, x); e = self.cuts[k] if k < len(self.cuts) else x + 65536
        b = self.i.read(x, e - x); return b.rstrip(b'\xcc')
    # Records the compiler writes for exceptions (VC 7.1 ehdata.h): i = number, 0 = null, c = code, z = text; others = pointer to that record, * = as many as the number before.
    RECORD = {'throw': 'i c 0 list', 'list': 'i *catchable', 'catchable': 'i type i i i i c', 'type': 'c 0 z', 'info': 'i i +unwind i +try 0 0', 'unwind': 'i c', 'try': 'i i i i +handler', 'handler': 'i type i c'}
    def table(self, kind, t, rt):
        """Compare one record of ours at t with the retail one at rt, and everything it points to. None = the same."""
        last = 0
        for f in self.RECORD[kind].split():
            if f == 'z':
                z = self.i.read(t, 1024).split(b'\0')[0] + b'\0'; return None if z == C.retail(rt, len(z)) else 'type %r, retail %r' % (z[:40], C.retail(rt, 40))
            v, w = struct.unpack('<I', self.i.read(t, 4))[0], struct.unpack('<I', C.retail(rt, 4))[0]; e = None; n = last
            if f == 'i' or f == '0' or not v or not w:
                if v != w or f == '0' and v: return '%s record %x, retail %x' % (kind, v, w)
                last = v
            elif f == 'c':
                if not any(x <= v < x + k and w - a == v - x for x, a, k in self.frames):      # catch blocks lie inside the function
                    e = self.piece(v, w) if kind == 'unwind' else self.target(v, w, 0, 0, 0, 0)
            elif f[0] == '*':         # the list itself follows
                for j in range(n):
                    e = e or self.table(f[1:], *(struct.unpack('<I', b)[0] for b in (self.i.read(t + 4 * j, 4), C.retail(rt + 4 * j, 4))))
            elif f[0] == '+':
                z = 4 * len(self.RECORD[f[1:]].split())
                for j in range(n): e = e or self.table(f[1:], v + z * j, w + z * j)
            else: e = self.table(f, v, w)
            if e: return e
            t += 4; rt += 4
    def piece(self, t, rt):
        """The few instructions that destroy one local object when an exception passes: up to the first jump or return."""
        n = 0
        for i in C.cs.disasm(self.i.read(t, 128), t):
            n += i.size
            if i.mnemonic in ('jmp', 'ret'): break
        else: return '?cleanup code without an end'
        v, why = self.compare(t, rt, self.i.read(t, n), n)[:2]; return None if v == 'MATCHED' else '?cleanup code: ' + why[0]
    def handler(self, t, rt):
        """`mov eax, table; jmp __CxxFrameHandler`, the handler a function with try or destructors registers."""
        a, b = self.i.read(t, 10), C.retail(rt, 10)
        if not a[0] == b[0] == 0xB8 or not a[5] == b[5] == 0xE9: return 'handler code differs'
        at = lambda b, x: (struct.unpack_from('<I', b, 1)[0], x + 10 + struct.unpack_from('<i', b, 6)[0]); (d, j), (e, k) = at(a, t), at(b, rt)
        return self.target(j, k, 0, 0, 0, 0) or self.table('info', d, e)
    def slots(self, t, rt):
        """Every entry of a table of virtual functions."""
        k = bisect.bisect_right(self.i.addrs, t); end = self.i.addrs[k] if k < len(self.i.addrs) else t + 4096; n = 0
        while t + 4 * n < end and t + 4 * n in self.i.rel:
            v, w = struct.unpack('<I', self.i.read(t + 4 * n, 4))[0], struct.unpack('<I', C.retail(rt + 4 * n, 4))[0]
            if self.i.syms.get(v, ['?'])[0].startswith('??_R4'): break                # locator of the table behind this one
            e = self.target(v, w, 0, 0, 0, 0)
            if e: return e
            n += 1
        return None if n else 'empty table'
    def instance(self, x, va):
        """Is our template instance at x the retail function at va? Declaring it is not enough: its own bytes and operands must match too."""
        n = self.i.syms[x][0]; data = self.handler if n.startswith('__ehhandler$') else self.slots if n.startswith('??_7') else None
        if not data and va not in self.F: return False
        if (x, va) not in self.proved:
            old = dict(self.proved); self.proved[x, va] = True         # a recursive call may rely on the pair being tested
            if data(x, va) if data else self.compare(x, va)[0] != 'MATCHED': self.proved = {**old, (x, va): False}
        return self.proved[x, va]
    def imported(self, t, rt):
        """(our import, retail import) when both or one of the addresses is an import slot or a `jmp [slot]` thunk, else None."""
        def one(a, table, read):
            b = read(a, 6); return table.get(a) or (table.get(struct.unpack('<I', b[2:])[0]) if b[:2] == b'\xff\x25' else None)
        a, b = one(t, self.i.imports, self.i.read), one(rt, C.IMPORTS, C.retail); return (a, b) if a or b else None
    @staticmethod
    def code(a, x, rel):
        """Instructions of the function bytes a at x. The compiler puts switch tables behind the code: stop at the first one, since decoding a table
        gives instructions that do not exist. When code also follows the table, decode everything."""
        out = []; stop = len(a); jumps = []; inside = lambda v: x <= v < x + len(a)
        for i in C.cs.disasm(a, x):
            o = i.address - x
            if o >= stop: break
            out.append(i)
            if i.disp_offset and i.size - i.disp_offset >= 4 and x + o + i.disp_offset in rel:
                v = struct.unpack_from('<I', a, o + i.disp_offset)[0]
                if inside(v) and v > i.address: stop = min(stop, v - x)
            if i.mnemonic[0] == 'j' and i.op_str.startswith('0x'): jumps.append(int(i.op_str, 16))
        jumps += [struct.unpack_from('<I', a, p)[0] for p in range(stop, len(a) - 3) if x + p in rel]
        return list(C.cs.disasm(a, x)) if stop < len(a) and any(inside(v) and v - x >= stop for v in jumps) else out
    def target(self, t, rt, size, src, ret, n, refs=(), starts=(), step=0):
        """Does our address t mean retail address rt? None = yes, otherwise the reason. Prefix '?' = unverified.
        refs, starts: for the constant of a cmp, the addresses the function uses and those it loads as constants.
        step: for an access with a register in its address, how far the register can be ahead, see reach()."""
        if src <= t < src + n: return None if rt - ret == t - src else 'jumps to +%x, retail +%x' % (t - src, rt - ret)
        for t0, A, top in self.placed:
            if t0 <= t < top: return None if rt - A == t - t0 else 'variable of the function at %08x, retail uses %08x' % (t - t0 + A, rt)
        if self.nameless(t, rt): return None
        k = bisect.bisect_right(self.i.addrs, t) - 1; b = self.i.addrs[k]; off = t - b; ns = self.i.syms[b]; nm = ns[0]
        if self.placed and off == 0 and re.match(r'_\$E\d+$', nm) and rt in self.F:           # the routine that destroys that variable at the end of the program
            v, why = self.compare(t, rt)[:2]; return None if v == 'MATCHED' else '?cleanup routine: ' + why[0]
        if off == 0 and k and refs:     # loop bound `p < &array[N]`: one past the end is the address of whatever our linker put behind the array
            q = self.i.addrs[k - 1]
            if rt - (t - q) in self.known.get(q, ()) and any(q <= r < t for r in refs): return None
        for r in starts:                # the same bound for a loop over `array[i].member`: start and end lie equally far behind the array's start and end
            j = bisect.bisect_right(self.i.addrs, r) - 1; q = self.i.addrs[j]
            if r > q and j + 1 < len(self.i.addrs) and t - (r - q) == self.i.addrs[j + 1] and rt - (t - q) in self.known.get(q, ()): return None
        if step and k + 1 < len(self.i.addrs):        # `array[i - 1]`: at most one step before the array lies whatever our linker put there
            q = self.i.addrs[k + 1]
            if 0 < q - t <= step and rt >= C.TEXT_END and rt + (q - t) in self.known.get(q, ()): return None
        im = self.imported(t, rt)
        if im and im[0]: return None if im[0] == im[1] else 'import %s, retail %s' % tuple('%s!%s' % x if x else 'no import' for x in im)
        if im: return '%s %s, retail import %s!%s' % ('?operand' if any(s in self.stubs for s in ns) else 'operand', nm, *im[1])
        if b in self.inst:
            if rt - off not in self.inst[b]: return 'operand %s is declared as the instance at %s, retail uses %08x' % (nm, '/'.join('%08x' % x for x in self.inst[b]), rt)
            if self.i.writable(b) and rt - off >= C.TEXT_END: return None              # a variable: declared like every other global
            if rt >= C.TEXT_END and size and off == 0 and not nm.startswith('??_7'):           # a constant of the library: at the declared address and with equal content
                x, y = self.i.read(t, size), C.retail(rt, size); return None if x == y else 'constant %s, retail %s' % (x.hex(), y.hex())
            return None if self.instance(b, rt - off) else '?instance %s differs from retail %08x' % (nm, rt)
        if b in self.known: 
            if rt - off in self.known[b]: return None
            return 'operand %s+%x is declared at %s, retail uses %08x' % (nm, off, '/'.join('%08x' % (x + off) for x in self.known[b]), rt)
        if off == 0 and nm.startswith(('__ehhandler$', '__TI')):          # compiler data without a name in the source: the whole content decides
            e = self.handler(t, rt) if nm[2] == 'e' else self.table('throw', t, rt); return e and '?%s: %s' % (nm[:60], e.lstrip('?'))
        if off == 0 and nm.startswith('??_8'): return None if self.offsets(t, rt) else 'table of virtual bases %s differs from retail %08x' % (nm, rt)
        if off == 0 and (nm.startswith(('??_E', '??_G')) or '@std@@' in nm and nm[0] == '?') and self.instance(b, rt): return None      # deleting destructors come from the compiler, std from its headers
        for s in ns:
            if s in self.lib: return None if rt - off in self.lib[s] else 'operand %s is library %s, retail uses %08x' % (s, '/'.join('%08x' % x for x in self.lib[s]), rt)
        if C.BASE + 0x1000 <= rt < C.TEXT_END: return '?%s has no known address (retail %08x)' % (nm, rt)
        if any(s in self.stubs for s in ns): return '?%s has no known address (retail %08x)' % (nm, rt)
        named = off == 0 and re.match(r'\?\w', nm)                 # a variable of ours needs a declared address; only literals compare by content
        if (0x631000 <= rt < 0x66B000 or nm.startswith('??_C')) and not self.i.writable(t) and not named and not nm.startswith('??_7') or nm.startswith('??_C'):
            if nm.startswith('__real@') or size in (4, 8, 10) and not nm.startswith('??_C'):
                w = size or 4; return None if self.i.read(t, w) == C.retail(rt, w) else 'constant %s, retail %s' % (self.i.read(t, w).hex(), C.retail(rt, w).hex())
            a = self.i.read(t, 4096).split(b'\0')[0]; z = C.retail(rt, len(a) + 1)
            return None if a + b'\0' == z and (len(a) or nm.startswith('??_C')) else 'string %r, retail %r' % (a[:40], z[:40])
        return '?%s has no declared address (retail %08x)' % (nm, rt)
    def offsets(self, t, rt):
        """Is the table of virtual bases at t (`??_8`, made by the compiler) the one at rt? Everything up to the next name has to be equal, at least two entries."""
        k = bisect.bisect_right(self.i.addrs, t); n = self.i.addrs[k] - t if k < len(self.i.addrs) else 0
        return 8 <= n <= 64 and n % 4 == 0 and 0x631000 <= rt < C.TEXT_END + 0x100000 and rt % 4 == 0 and self.i.read(t, n) == C.retail(rt, n)
    def nameless(self, t, rt):
        """Is t a variable of a library object that the linker map does not name (`static` in the library's own file), and rt the same one? The variables of
        one object keep their distances: the next name behind t has to belong to a library object, and at least two declared variables of that object
        within 64 bytes, and all of them, have to lie at the same distance in retail."""
        if t in self.i.syms or not self.i.writable(t) or rt < C.TEXT_END: return False
        k = bisect.bisect_right(self.i.addrs, t); o = self.i.obj.get(self.i.addrs[k], '') if k < len(self.i.addrs) else ''
        near = [a for a in self.i.addrs[k:k + 16] if a - t <= 64 and self.i.obj.get(a) == o and a in self.inst] if ':' in o else []
        return len(near) > 1 and all(rt + (a - t) in self.inst[a] for a in near)
    def place(self, fields, b, x, va):
        """(our address, retail address, our end) of the one variable declared inside the function at va, or None. The linker map does not name it, so
        the declared address counts only when every access lies at the same distance on both sides (the flag `already constructed` follows the
        variable) and nobody else uses that memory: in ours only the function and its cleanup routine `_$E`, in retail no function we know."""
        A, = self.local[va]; rt = lambda p: struct.unpack_from('<I', b, p)[0]; F = {p: t for p, (t, kind, _) in fields.items() if kind == 'abs' and p + 4 <= len(b)}
        T = {t for p, t in F.items() if rt(p) == A}
        if len(T) != 1: return None
        t0, = T; k = bisect.bisect_right(self.i.addrs, t0); hi = self.i.addrs[k] if k < len(self.i.addrs) else t0 + 4096
        if t0 in self.i.syms or not self.i.writable(t0): return None
        used = {p: t for p, t in F.items() if t0 <= t < hi}; top = max(used.values()) + 4
        if any(rt(p) - A != t - t0 for p, t in used.items()): return None
        if self.users is None: self.users = sorted((struct.unpack('<I', self.i.read(r, 4))[0], r) for r in self.i.rel)
        for v, r in self.users[bisect.bisect_left(self.users, (t0, 0)):bisect.bisect_left(self.users, (top, 0))]:
            c = self.cuts[bisect.bisect_right(self.cuts, r) - 1]
            if c != x and not re.match(r'_\$E\d+$', self.i.syms[c][0]): return None
        for v in {t - t0 + A for t in used.values()}:
            w = struct.pack('<I', v); q = C.RETAIL.find(w)
            while 0 <= q < C.TEXT_END - C.BASE:
                f = self.starts[bisect.bisect_right(self.starts, q + C.BASE) - 1]
                if f != va and f in self.marked: return None
                q = C.RETAIL.find(w, q + 1)
        return t0, A, top
    @staticmethod
    def reach(i, ahead):
        """How many bytes before an array the address in instruction i may stand: what its register is multiplied by, or what the function adds to
        that register (`add eax, 4` before `mov [eax + array - 4], ecx`). ahead: {register: largest constant added to it}. 0 without a register."""
        m = next((q.mem for q in i.operands if q.type == 3), None)
        return max(m.scale * max(1, ahead.get(m.index, 0)) if m.index else 0, max(1, ahead.get(m.base, 0)) if m.base and (not m.index or m.base in ahead) else 0) if m else 0
    @staticmethod
    def ahead(code):
        """{register: largest constant that `add register, constant` or `inc register` adds to it}; the stack pointer does not count."""
        o = {}
        for i in code:
            r = i.operands[0].reg if i.mnemonic in ('add', 'inc') and i.operands[0].type == 1 and i.operands[0].size == 4 else 0
            if r and i.reg_name(r) != 'esp' and (i.mnemonic == 'inc' or i.operands[1].type == 2): o[r] = max(o.get(r, 0), 1 if i.mnemonic == 'inc' else i.operands[1].imm)
        return o
    def compare(self, x, va, a=None, n=None):
        a = a or self.ours(x); n = n or self.end(va) - va; b = C.retail(va, n); why = []; unk = []
        if len(a) != n: why.append('length %d, retail %d' % (len(a), n))
        fields = {}; bounds = set(); loads = set(); steps = {}; code = self.code(a, x, self.i.rel); ahead = self.ahead(code)
        for i in code:
            o = i.address - x; r = bytes(i.bytes)
            if (r[0] in (0xE8, 0xE9) and i.size == 5) or (r[0] == 0x0F and i.size == 6 and 0x80 <= r[1] <= 0x8F):
                p = o + i.size - 4; t = i.address + i.size + struct.unpack('<i', r[-4:])[0]
                if not x <= t < x + len(a): fields[p] = (t, 'rel', 0)
            for p in range(o, o + i.size - 3):
                if x + p in self.i.rel:
                    s = next((q.size for q in i.operands if q.type == 3), 4) if i.disp_offset and p == o + i.disp_offset else 0
                    fields[p] = (struct.unpack_from('<I', a, p)[0], 'abs', s)
                    if s and p == o + i.disp_offset: steps[p] = self.reach(i, ahead)
                    if i.mnemonic == 'cmp' and i.imm_offset and p == o + i.imm_offset: bounds.add(p)
                    if i.mnemonic == 'mov' and i.imm_offset and p == o + i.imm_offset and i.operands[0].type == 1: loads.add(p)
        for p in range(len(a) - 3):                                  # jump tables after the code
            if x + p in self.i.rel and p not in fields: fields[p] = (struct.unpack_from('<I', a, p)[0], 'abs', 0)
        mask = {q + k for q in fields for k in range(4)}
        bad = [k for k in range(min(len(a), n)) if k not in mask and a[k] != b[k]]
        if bad: why.append('%d bytes differ, first at +%x' % (len(bad), bad[0]))
        if not why:
            refs = [t for p, (t, kind, _) in fields.items() if kind == 'abs' and p not in bounds]
            starts = [fields[p][0] for p in loads]
            self.frames.append((x, va, n)); spot = self.place(fields, b, x, va) if len(self.local.get(va, ())) == 1 else None
            if spot: self.placed.append(spot)
            for p, (t, kind, s) in sorted(fields.items()):
                v = struct.unpack_from('<I', b, p)[0]; rt = (va + p + 4 + struct.unpack_from('<i', b, p)[0]) if kind == 'rel' else v
                e = self.target(t, rt, s, x, va, len(a), *((refs, starts) if p in bounds else ()), step=steps.get(p, 0))
                if e: (unk if e[0] == '?' else why).append('+%x: %s' % (p, e.lstrip('?')))
            self.frames.pop()
            if spot: self.placed.pop()
        same = max(0.0, 1 - (len(bad) + abs(len(a) - n)) / max(n, 1))
        return ('DIFF' if why else 'CANDIDATE' if unk else 'MATCHED'), why or unk, n, same
    def check(self, va):
        q, w, hits = self.marked[va]
        if not hits: return 'DIFF', ['%s is not in the linked image (inlined, or name not found)' % q], self.end(va) - va, 0.0, None
        r = [(*self.compare(x, va), x) for _, x in hits]; o = {'MATCHED': 0, 'CANDIDATE': 1, 'DIFF': 2}
        return min(r, key=lambda z: (o[z[0]], -z[3]))

def listing(chk, x, va):
    import difflib
    def dis(b, base, own):
        o = []
        for i in C.cs.disasm(b, base):
            t = '%s %s' % (i.mnemonic, i.op_str); lo, hi = (chk.i.base, chk.i.base + 0x2000000) if own else (C.BASE + 0x1000, 0x6DD000)
            def f(m):
                v = int(m.group(0), 16)
                if base <= v < base + len(b): return 'L+%x' % (v - base)
                return 'ADDR' if 0x401000 <= v < hi else m.group(0)
            o.append((i.address - base, re.sub(r'0x[0-9a-f]+', f, t)))
        return o
    a = dis(chk.ours(x), x, True); b = dis(C.retail(va, chk.end(va) - va), va, False)
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, [t[1] for t in a], [t[1] for t in b], autojunk=False).get_opcodes():
        if op == 'equal':
            if i2 - i1 > 4: print('      ...  %d equal' % (i2 - i1)); continue
            for k in range(i1, i2): print('      %04x  %s' % a[k])
        else:
            for t in a[i1:i2]: print('  our %04x  %s' % t)
            for t in b[j1:j2]: print('  ret %04x  %s' % t)

def record(new, chk, lost, texts, dry, made={}):
    """Automatic tracking: attempts, journal, ledger, backup, STATUS.md. Nothing here is written by hand."""
    now = datetime.datetime.now().strftime('%Y-%m-%d %H:%M:%S'); led = load(LEDGER); att = load(ATT); ev = []
    for k, r in new.items():
        a = att.setdefault(k, {'tries': 0, 'best': 0.0, 'stale': 0, 'src': ''}); h = texts.get(k, '')
        if r['status'] in ('MATCHED', 'DONE'): a.update(best=100.0, stale=0, src=h, why=''); a.pop('withdrawn', None); continue
        if h != a['src']:
            up = r['same'] > a['best'] + 0.05; a.update(tries=a['tries'] + 1, stale=0 if up else a['stale'] + 1, best=max(a['best'], r['same']), src=h)
        a['why'] = r['why']; a['now'] = r['same']          # best may come from another state of the other files
    json.dump(att, open(ATT, 'w', newline='\n'), indent=1, sort_keys=True)
    r = subprocess.run([sys.executable, C.P('tools', 'check_rules.py')], capture_output=True, text=True)
    if r.returncode: print(r.stdout + 'NOT RECORDED: fix the rule violations above'); return 1
    if lost: print('NOT RECORDED: an earlier match broke; fix it first (last good sources: newest zip in backup/)'); return 1
    if dry: return 0
    for k, r in new.items():
        o = led.get(k, {})
        if o.get('status') == 'DONE' and r['status'] == 'MATCHED' and o.get('src') == texts.get(k): r.update(status='DONE', review=o.get('review'))
        r['src'] = texts.get(k, '')
        if o.get('status') != r['status']: ev.append({'t': now, 'fn': k, 'name': r['name'], 'from': o.get('status', 'OPEN'), 'to': r['status'], 'size': r['size'], 'tries': att[k]['tries']})
    for k in set(led) - set(new): ev.append({'t': now, 'fn': k, 'name': led[k]['name'], 'from': led[k]['status'], 'to': made.get(k, {}).get('status', 'OPEN')})
    keep = lambda r: {x: r[x] for x in ('name', 'file', 'size', 'status', 'src', 'review') if x in r}
    json.dump({k: {x: r[x] for x in ('name', 'kind', 'size', 'status')} for k, r in made.items()}, open(MADE, 'w', newline='\n'), indent=1, sort_keys=True)
    json.dump({k: keep(r) for k, r in new.items()}, open(LEDGER, 'w', newline='\n'), indent=1, sort_keys=True)
    if ev:
        with open(JOURNAL, 'a', newline='\n') as h: [h.write(json.dumps(e) + '\n') for e in ev]
        d = C.P('backup'); os.makedirs(d, exist_ok=True)
        with zipfile.ZipFile(os.path.join(d, now.replace(':', '').replace(' ', '_') + '.zip'), 'w', zipfile.ZIP_DEFLATED) as z:
            for t in ('src', 'include', 'docs'):
                for f in glob.glob(C.P(t, '**', '*'), recursive=True):
                    if os.path.isfile(f) and 'evidence' not in f: z.write(f, os.path.relpath(f, C.ROOT))
        for e in ev: print('recorded %s %s: %s -> %s' % (e['fn'], e['name'], e['from'], e['to']))
    status.render(); return 0

@functools.lru_cache(None)
def classes(text):
    """End of the head of each class in the source (first definition) and the names of all function templates, read in one pass."""
    heads = {}
    for m in re.finditer(r'\b(?:class|struct)\s+(\w+)\b(?=([^;{}()]*\{))', text): heads.setdefault(m.group(1), m.end(2))
    return heads, {n for m in re.finditer(r'\btemplate\s*<([^;{}]*)', text) for n in re.findall(r'\b(\w+)\s*\(', m.group(1))}

@functools.lru_cache(None)
def body_of(text, start):
    d = 1; e = start
    while d and e < len(text): d += {'{': 1, '}': -1}.get(text[e], 0); e += 1
    return text[start:e]

def origin(q, text):
    """Who made the function behind an INSTANCE line: 'compiler' (deleting destructors, array loops, special members that our class does not declare),
    'library' (made from a template of the C++ library) or 'own' (from a template or an inline member that stands in our source)."""
    if re.match(r'\?\?_[0-9A-Z]', q): return 'compiler'
    f = re.match(r'\?\?\$(\w+)@', q); m = re.match(r'\?\?(\w)\??\$?(\w+)@', q); g = re.match(r'\?(\w+)@(?:\?\$)?(\w+)@', q)
    if f: return 'own' if f.group(1) in classes(text)[1] else 'library'
    c = (m or g).group(2) if m or g else ''; h = classes(text)[0].get(c)
    if not h: return 'library' if '@std@@' in q else 'own'
    if m and m.group(1) in '014':
        body = body_of(text, h); copy = bool(re.search('@AB[UV]0@', q)) and m.group(1) == '0'
        want = {'0': r'(?<![~\w])%s\s*\(\s*const\s+%s\b' % (c, c) if copy else r'(?<![~\w])%s\s*\((?!\s*const\s+%s\b)' % (c, c), '1': r'~\s*%s\s*\(' % c, '4': r'\boperator\s*=\s*\('}[m.group(1)]
        if not re.search(want, body): return 'compiler'
    return 'own'

def instances(chk, files):
    """Every INSTANCE address without a function of its own in the source, compared like a marked function: {addr: name, kind, size, status}."""
    text = '\n'.join(strip(l) for f in files for l in open(f, encoding='latin1').read().split('\n')); by = {}; rank = {'MATCHED': 0, 'CANDIDATE': 1, 'DIFF': 2}; o = {}; at = {}
    for x, ns in chk.i.syms.items():
        for n in ns: at.setdefault(n, x)
    for f in files:
        for l in open(f, encoding='latin1').read().split('\n'):
            m = IMARK.match(l)
            if m: by.setdefault(int(m.group(1), 16), set()).add(m.group(2))
    for va, ns in by.items():
        if va in chk.marked or va not in chk.F or va >= status.LUA: continue
        r = [(*chk.compare(at[n], va)[:2], n) for n in sorted(ns) if n in at] or [('DIFF', ['not in the linked image'], min(ns))]; v, why, n = min(r, key=lambda z: rank[z[0]])
        o['0x%08x' % va] = {'name': n, 'kind': origin(n, text), 'size': chk.F[va], 'status': v, 'why': '; '.join(why[:1])[:200]}
    return o

def folded(chk, texts):
    """What is wrong with the FOLDED lines: each names a function of ours that must be byte-identical with the one at its address, which has a function of its own in our source."""
    at = {n: x for x, ns in chk.i.syms.items() for n in ns}; own = set(chk.marked) | {int(m.group(1), 16) for t in texts for m in map(IMARK.match, t.split('\n')) if m}; bad = []
    for m in (m for t in texts for m in map(GMARK.match, t.split('\n')) if m):
        va, n = int(m.group(1), 16), m.group(2); v = chk.compare(at[n], va)[0] if n in at and va in chk.F else 'missing'
        if v != 'MATCHED' or va not in own: bad.append('%s at 0x%08x: %s' % (n, va, v if v != 'MATCHED' else 'no function of its own there'))
    return bad

MAY_BREAK = {'0x0045c710', '0x0040c560', '0x0047f070', '0x00486e90', '0x004f2f70', '0x004f3030'}          # IngameMenu::UpdateStuntResults (2026-12-24) and LoadCollisionSounds (2026-12-25), where loads swing with unrelated code elsewhere. They count only while they match
def dropped(led, new, made, att={}):
    """Earlier matches that do not match now. A function that is made from our own template since then is compared behind its INSTANCE line instead.
    One that was withdrawn on purpose is not among them; the mark goes when the function matches again."""
    own = lambda k: made.get(k, {}).get('kind') == 'own' and made[k]['status'] == 'MATCHED' and k not in new
    return [k for k, r in led.items() if r['status'] in ('MATCHED', 'DONE') and new.get(k, {}).get('status') != 'MATCHED' and not own(k) and not (k in new and att.get(k, {}).get('withdrawn'))]
def broken(lost): return [k for k in lost if k not in MAY_BREAK]

def load(p): return json.load(open(p, encoding='utf-8')) if os.path.exists(p) else {}

def bodies(chk):
    """{addr: hash of the function's source text} so attempts count real edits only."""
    o = {}
    for va, (q, w, _) in chk.marked.items():
        f, l = w.rsplit(':', 1); L = open(C.P(f), encoding='latin1').read().split('\n')[int(l):]; t = []
        for x in L:
            if FMARK.match(x): break
            t.append(x)
        o['0x%08x' % va] = hashlib.sha1('\n'.join(t).encode('latin1')).hexdigest()[:12]
    return o

def main():
    av = sys.argv[1:]
    if '--selftest' in av: sys.exit(selftest())
    want = [int(x, 16) for x in av if re.fullmatch('0x[0-9A-Fa-f]+', x)]; note = av[av.index('--note') + 1] if '--note' in av else ''
    if '--note' in av and (not re.search('[A-Za-z]{3}', note) or note.startswith('--') or not want): sys.exit('no note: match.py 0xADDR --note "text"')
    if '--withdraw' in av:          # only ever lowers: a match whose source does not hold under Rule 0 may differ again, with the reason. The next run records it
        k = '0x%08x' % want[0] if want else ''; att = load(ATT)
        if load(LEDGER).get(k, {}).get('status') not in ('MATCHED', 'DONE') or not note: print('needs a MATCHED function and --note "<why the source does not hold>"'); sys.exit(1)
        att[k]['withdrawn'] = note; json.dump(att, open(ATT, 'w', newline='\n'), indent=1, sort_keys=True); print(k, 'withdrawn: change the source, then run match.py'); return
    if '--review' in av:
        k = '0x%08x' % want[0]; led = load(LEDGER)
        if led.get(k, {}).get('status') != 'MATCHED' or not note: print('needs a MATCHED function and --note "<what was reviewed>"'); sys.exit(1)
        led[k].update(status='DONE', review=note); json.dump(led, open(LEDGER, 'w', newline='\n'), indent=1, sort_keys=True)
        open(JOURNAL, 'a', newline='\n').write(json.dumps({'t': datetime.datetime.now().strftime('%Y-%m-%d %H:%M:%S'), 'fn': k, 'name': led[k]['name'], 'from': 'MATCHED', 'to': 'DONE', 'note': note}) + '\n')
        status.render(); print(k, 'DONE'); return
    if note and want:
        att = load(ATT); k = '0x%08x' % want[0]; e = att.setdefault(k, {'tries': 0, 'best': 0.0, 'stale': 0, 'src': ''}); e['note'] = note if '--replace' in av or not e.get('note') else e['note'] if note in e['note'] else e['note'] + ' | ' + note
        if '--park' in av: att[k]['parked'] = True
        if '--unpark' in av: att[k].pop('parked', None); att[k]['stale'] = 0
        json.dump(att, open(ATT, 'w', newline='\n'), indent=1, sort_keys=True); status.render(); print('noted', k); return
    src = [f for e in ('cpp', 'c') for f in glob.glob(C.P('src', '**', '*.' + e), recursive=True)]; inc = [f for d in ('include', 'src') for f in glob.glob(C.P(d, '**', '*.h'), recursive=True)]
    if not src: status.render(); print('no source files yet'); return
    img, stubs = build(src, inc); chk = Checker(img, declared(inc + src), stubs); new = {}; T = {}; led = load(LEDGER)
    for va in sorted(chk.marked):
        v, why, n, same, x = chk.check(va); q, w, _ = chk.marked[va]; k = '0x%08x' % va
        new[k] = {'name': q, 'file': w.split(':')[0], 'size': n, 'status': v, 'same': round(100 * same, 1), 'why': '; '.join(why[:2])[:200]}; T.setdefault(v, []).append(n)
        if not want or va in want:
            if want or v != 'MATCHED': print('%s %-9s %5d bytes %5.1f%%  %s  (%s)' % (k, v, n, 100 * same, q, w)); [print('      ' + z) for z in why[:12]]
            if (va in want or '-v' in av) and v == 'DIFF' and x: listing(chk, x, va)
    for f in src:          # a helper that retail only expands is proved by the functions around it
        for l in open(f, encoding='latin1').read().split('\n'):
            m = XMARK.match(l)
            if m and not any(new.get(a.lower(), {}).get('status') == 'MATCHED' for a in m.group(1).split()): print('NOT RECORDED: none of the functions is MATCHED: %s: %s' % (os.path.relpath(f, C.ROOT), l.strip())); sys.exit(1)
    bad = folded(chk, [open(f, encoding='latin1').read() for f in inc + src])
    if bad: [print('NOT RECORDED: folded function', z) for z in bad]; sys.exit(1)
    print('total: ' + ', '.join('%s %d (%d bytes)' % (s, len(z), sum(z)) for s, z in sorted(T.items())))
    made = instances(chk, inc + src); lost = dropped(led, new, made, load(ATT)); old = load(MADE); gone = [k for k, r in old.items() if r['status'] == 'MATCHED' and (made.get(k) or new.get(k) or {}).get('status') not in ('MATCHED', 'DONE')]
    for d in ('own', 'compiler', 'library'): z = [r['status'] for r in made.values() if r['kind'] == d]; print('made by the compiler, %-8s ' % d + ', '.join('%s %d' % (s, z.count(s)) for s in sorted(set(z))))
    for k in want: 
        if '0x%08x' % k in made: r = made['0x%08x' % k]; print('0x%08x %s %s, %s: %s' % (k, r['status'], r['name'], r['kind'], r['why']))
    for k in lost: print('REGRESSION' if broken([k]) else 'LOST, known to swing', k, led[k]['name'], new.get(k, {}).get('status', 'missing'))
    for k in gone: print('REGRESSION', k, old[k]['name'], made.get(k, {}).get('status', 'missing'), made.get(k, {}).get('why', ''))
    sys.exit(record(new, chk, broken(lost) + gone, bodies(chk), '--dry' in av, made))

SELF = {'include/t.h': '''struct LineOfSightIn { char a[0x3c]; float m_max, m_min; char b[0x2c]; int m_c; bool m_d, m_e; LineOfSightIn(); };
bool Eq(const int &a, const int &b);
''', 'src/t.cpp': '''#include "../include/t.h"
// FUNCTION: FLATOUT 0x004b26b0
LineOfSightIn::LineOfSightIn() { m_d = true; m_e = false; m_max = 100.0f; m_min = 0.01f; m_c = 0; }
// FUNCTION: FLATOUT 0x00420650
bool Eq(const int &a, const int &b) { return a == b; }
int main() { return 0; }
'''}
def selftest():
    import tempfile
    fail = 0
    def run(files):
        d = tempfile.mkdtemp(dir=os.environ.get('TEMP')); fs = []
        for n, t in files.items(): p = os.path.join(d, n); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w').write(t); fs.append(p)
        img, st = build([f for f in fs if f.endswith('.cpp')], [f for f in fs if f.endswith('.h')], os.path.join(d, 'b'))
        c = Checker(img, declared(fs), st); r = {va: c.check(va)[0] for va in c.marked}; shutil.rmtree(d, ignore_errors=True); return r
    jobs = []; expect = lambda *x: jobs.append(x)        # each one is its own build in its own folder: run them side by side below
    S = SELF; swap = lambda a, b: {**S, 'src/t.cpp': S['src/t.cpp'].replace(a, b)}
    expect('good constructor', S, 0x4B26B0, 'MATCHED'); expect('good compare', S, 0x420650, 'MATCHED')
    expect('wrong constant', swap('100.0f', '101.0f'), 0x4B26B0, 'DIFF'); expect('wrong member', swap('m_c = 0', 'm_max = 0'), 0x4B26B0, 'DIFF')
    # address operands: Fade::Out uses two float globals/constants and must fail when they are swapped or wrong
    fade = lambda a, b, h='': {'src/f.cpp': 'struct F { char p[0x150]; float m_a, m_b, m_c, m_d; int m_e; void Out(); };\n%s// FUNCTION: FLATOUT 0x00462f70\nvoid F::Out() { m_c = m_b; m_a = (%s - m_b) * %s; m_d = 0; m_e = 1; }\nint main() { return 0; }\n' % (h, a, b)}
    k = [struct.unpack('<f', C.retail(struct.unpack('<I', C.retail(0x462F70 + o, 4))[0], 4))[0] for o in FADE_OPS]
    expect('float operands', fade('%rf' % k[0], '%rf' % k[1]), 0x462F70, 'MATCHED'); expect('wrong float value', fade('%rf' % k[0], '%rf' % (k[1] * 2)), 0x462F70, 'DIFF')
    expect('undeclared global', fade('g_x', '%rf' % k[1], 'float g_x = 1;\n'), 0x462F70, 'DIFF' if k[0] == 0 else 'CANDIDATE')
    if broken(['0x0045c710', '0x0040c560', '0x00401000']) != ['0x00401000'] or len(MAY_BREAK) != 6: fail += 1; print('FAIL only six functions may break')
    else: print('ok   only two functions may break')
    with ThreadPoolExecutor(4) as ex: got = list(ex.map(lambda x: run(x[1]).get(x[2]), jobs))
    for (tag, _, _, v), g in zip(jobs, got):
        if g != v: fail += 1; print('FAIL', tag, 'got', g, 'expected', v)
        else: print('ok  ', tag, v)
    # imports are compared by DLL and name, template instances by address and by their own bytes; both must reject wrong ones
    d = tempfile.mkdtemp(dir=os.environ.get('TEMP')); f = os.path.join(d, 'i.cpp')
    open(f, 'w').write("""#include <windows.h>
int g_arr[2]; // 0x006a7f18
int g_next; // 0x006c0090
void *operator new[](size_t n); // 0x004d86a0
template <class T> struct Cmp { static bool Same(const T &a, const T &b); static bool Other(const T &a, const T &b); };
template <class T> bool Cmp<T>::Same(const T &a, const T &b) { return a == b; }
template <class T> bool Cmp<T>::Other(const T &a, const T &b) { return a != b; }
template struct Cmp<int>;
// INSTANCE: FLATOUT 0x00420650 ?Same@?$Cmp@H@@SA_NABH0@Z
// INSTANCE: FLATOUT 0x00420650 ?Other@?$Cmp@H@@SA_NABH0@Z
// INSTANCE: FLATOUT 0x00632e74 ?g_minus@@3JB
// INSTANCE: FLATOUT 0x00632e74 ?g_two@@3JB
extern const long g_minus = -1, g_two = 2;
int main(int c, char **v) { g_arr[c] = c; g_next = c; Sleep(c); MessageBoxA(0, v[0], v[0], c); return Cmp<int>::Same(c, *(int *)v[0]) + Cmp<int>::Other(c, *(int *)v[0]) + (&g_minus)[c] + (&g_two)[c]; }
""")
    img, st = build([f], [], os.path.join(d, 'b')); c = Checker(img, declared([f]), st); shutil.rmtree(d, ignore_errors=True)
    slot = lambda T, n: next(a for a, (_, x) in T.items() if x == n); at = lambda n: next(a for a, ns in img.syms.items() if n in ns); say = lambda t, rt: (lambda e: 'ok' if e is None else 'unverified' if e[0] == '?' else 'wrong')(c.target(t, rt, 4, 0, 0, 0))
    ours, ret = (lambda n: slot(img.imports, n)), (lambda n: slot(C.IMPORTS, n)); same, other = at('?Same@?$Cmp@H@@SA_NABH0@Z'), at('?Other@?$Cmp@H@@SA_NABH0@Z')
    for tag, got, want in (('import kernel32', say(ours('Sleep'), ret('Sleep')), 'ok'), ('import user32', say(ours('MessageBoxA'), ret('MessageBoxA')), 'ok'), ('wrong import', say(ours('Sleep'), ret('ExitProcess')), 'wrong'),
                           ('import against function', say(ours('Sleep'), 0x420650), 'wrong'), ('function against import', say(same, ret('Sleep')), 'wrong'), ('good instance', say(same, 0x420650), 'ok'),
                           ('instance at another address', say(same, 0x4B26B0), 'wrong'), ('instance with other code', say(other, 0x420650), 'unverified'),
                           ('library constant', say(at('?g_minus@@3JB'), 0x632E74), 'ok'), ('constant with other content', say(at('?g_two@@3JB'), 0x632E74), 'wrong'),
                           ('constant at another address', say(at('?g_minus@@3JB'), 0x632E78), 'wrong')):
        if got != want: fail += 1; print('FAIL', tag, 'got', got, 'expected', want)
        else: print('ok  ', tag, want)
    line = '// FOLDED: FLATOUT 0x%08x %s'; a, b = '?Same@?$Cmp@H@@SA_NABH0@Z', '?Other@?$Cmp@H@@SA_NABH0@Z'; mine = '// INSTANCE: FLATOUT 0x00420650 ' + a
    for tag, t, want in (('folded function', [mine, line % (0x420650, a)], 0), ('folded with other code', [mine, line % (0x420650, b)], 1), ('folded at another address', [mine, line % (0x4B26B0, a)], 1),
                         ('folded but not in the image', [mine, line % (0x420650, '?None@@YAXXZ')], 1), ('folded without a function of its own', [line % (0x420650, a)], 1)):
        got = len(folded(c, ['\n'.join(t)]))
        if got != want: fail += 1; print('FAIL', tag, 'got', got, 'expected', want)
        else: print('ok  ', tag)
    # one past the end of an array, switch tables, library names
    H = C.retail(0x62ECF0, 10); F, = struct.unpack_from('<I', H, 1); old = c.i.read; fake = {}          # tables of the compiler: retail against itself, then with one field changed
    one = lambda kind, a: c.table(kind, a, a); c.i.read = lambda a, n: fake.get(a, C.retail(a, n))[:n]; keep = c.target; c.target = lambda v, w, *z, **y: None if v == w else 'other'
    good = one('info', F), one('throw', 0x668864); fake[F + 4] = struct.pack('<I', 9); bad = [one('info', F)]; fake.clear(); u, = struct.unpack('<I', C.retail(F + 16, 4)); h, = struct.unpack('<I', C.retail(u + 16, 4))
    for a, v in ((u + 4, 7), (h + 12, 0x4033E0), (0x668868, 0x420E54), (0x668888, 0x695200)):
        if a != 0x668888: fake[a] = struct.pack('<I', v)
        else: l, = struct.unpack('<I', C.retail(0x668870, 4)); ct, = struct.unpack('<I', C.retail(l + 4, 4)); ty, = struct.unpack('<I', C.retail(ct + 4, 4)); fake[ty + 8] = b'.?AVother@std@@\0'
        bad.append(one('info', F) or one('throw', 0x668864)); fake.clear()
    c.i.read = old; c.target = keep
    class Small: pass        # unnamed data of a library object: four variables of `lib:x.obj` behind the unnamed one at 0x5000
    def unnamed(rt=0x695FC4, obj='lib:x.obj', inst=((0x5008, 0x695FCC), (0x5010, 0x695FD4)), t=0x5000, w=True):
        s = Small(); s.i = Small(); s.i.addrs = [0x4FB0, 0x5004, 0x5008, 0x5010]; s.i.syms = {a: ['v'] for a in s.i.addrs}; s.i.obj = {0x4FB0: 'lib:y.obj', 0x5004: obj, 0x5008: obj, 0x5010: obj}
        s.i.writable = lambda a: w; s.inst = {a: {b} for a, b in inst}; return Checker.nameless(s, t, rt)
    def bases(v, rt=0x6632A8, n=8): s = Small(); s.i = Small(); s.i.addrs = [0x5000, 0x5000 + n]; s.i.read = lambda a, k: v[:k]; return Checker.offsets(s, 0x5000, rt)
    vb = next(a for a in range(0x663000, 0x664000, 4) if C.retail(a, 4) == bytes(4) and 0 < struct.unpack('<i', C.retail(a + 4, 4))[0] < 0x100); T = C.retail(vb, 8)
    for tag, got, want in (('table of virtual bases', bases(T, vb), True), ('table with another offset', bases(T[:4] + struct.pack('<i', struct.unpack('<i', T[4:])[0] + 4), vb), False), ('table elsewhere', bases(T, vb + 4), False),
                           ('table cut short', bases(T, vb, 4), False), ('unnamed library variable', unnamed(), True), ('unnamed variable elsewhere', unnamed(0x695FC8), False), ('unnamed variable of ours', unnamed(obj='x.obj'), False),
                           ('one neighbour only', unnamed(inst=((0x5008, 0x695FCC),)), False), ('neighbours disagree', unnamed(inst=((0x5008, 0x695FCC), (0x5010, 0x695FD8))), False),
                           ('named variable', unnamed(t=0x5004, rt=0x695FC8), False), ('unnamed constant', unnamed(w=False), False)):
        if got != want: fail += 1; print('FAIL', tag, 'got', got, 'expected', want)
        else: print('ok  ', tag, want)
    q = at('?g_arr@@3PAHA'); b4 = lambda *z, step: c.target(*z, 4, 0, 0, 0, step=step) is None; k = img.addrs[img.addrs.index(q) - 1]
    def far(h): z = list(C.cs.disasm(bytes.fromhex(h), 0)); return Checker.reach(z[-1], Checker.ahead(z))       # the last instruction is the access
    steps = [far(h) for h in ('83c004d99804226b00', 'd99804226b00', '83c104d99804226b00', '83e804d99804226b00', '03c1d99804226b00', '83c404d99c2404226b00', '83c004d91d04226b00', '40d91c8504226b00')]
    # a variable inside a function: the exe's own 0x4237c0 stands for ours, its variable moved to 0x600010 of a made-up image with one named variable in front
    va, A, B = 0x4237C0, 0x6C607C, 0x600010; code = C.retail(va, c.F[va]); own = {p: struct.unpack_from('<I', code, p)[0] for p in range(len(code) - 3) if A <= struct.unpack_from('<I', code, p)[0] < A + 32}
    def place(other='_$E2', shift=0, named=(), marked=(), addr=A, second=0):
        rel = {0x500000: B + 4, 0x510000: B + 20}; ns = {0x500000: ['?f@@YAXXZ'], 0x510000: [other], 0x600000: ['g'], 0x600100: ['h'], **{a: ['n'] for a in named}}
        f = {p: (v - A + B + (shift if v != A else 0), 'abs', 4) for p, v in own.items()}
        if second: f[next(p for p, v in own.items() if v == A)] = (B + second, 'abs', 4)
        m = types.SimpleNamespace(addrs=sorted(ns), syms=ns, writable=lambda a: a >= 0x600000, rel=set(rel), read=lambda a, n: struct.pack('<I', rel[a]))
        k = types.SimpleNamespace(i=m, local={va: [addr]}, users=None, cuts=[0x500000, 0x510000, 0x600000], starts=c.starts, marked=dict.fromkeys(marked)); return Checker.place(k, f, code, 0x500000, va)
    spots = [bool(place()), place(shift=4), place(other='?g@@YAXXZ'), place(marked=[0x62FCB0]), place(named=[B]), place(addr=A + 1), place(second=64)]
    names = [bool(LOCAL.match(x)) for x in ('\tstatic String text;\t// 0x006c607c', '\tstatic int s_a[4][2] = { 0 }; // 0x006c607c', '\tstatic String text;', '\tstatic const float k = 1; // 0x006c607c', 'static int g_a; // 0x006c607c', '\tString text; // 0x006c607c')]
    was = {'a': {'status': 'MATCHED'}}; made = lambda kind, st: {'a': {'kind': kind, 'status': st}}
    moved = [dropped(was, {}, made('own', 'MATCHED')), dropped(was, {}, made('own', 'DIFF')), dropped(was, {}, made('compiler', 'MATCHED')), dropped(was, {}, {}), dropped(was, {'a': {'status': 'DIFF'}}, made('own', 'MATCHED')), dropped(was, was, {}), dropped(was, {'a': {'status': 'DIFF'}}, {}, {'a': {'withdrawn': 'why'}}), dropped(was, {}, {}, {'a': {'withdrawn': 'why'}}), dropped(was, {'a': {'status': 'DIFF'}}, {}, {'b': {'withdrawn': 'why'}})]
    for tag, got, want in (('function now made from a template', moved, [[], ['a'], ['a'], ['a'], ['a'], [], [], ['a'], ['a']]), ('variable of a function', spots, [True] + [None] * 6), ('declaration of such a variable', names, [True, True, False, False, False, False]), ('register advanced before the access', steps, [4, 1, 1, 1, 1, 1, 0, 4]), ('exception tables', good, (None, None)), ('changed exception tables', [bool(x) for x in bad], [True] * 5), ('one before the array', b4(q - 4, 0x6A7F14, step=4) and k <= q - 4, True),
                           ('two before the array', b4(q - 8, 0x6A7F10, step=4), False), ('before the array without a register', b4(q - 4, 0x6A7F14, step=0), False), ('before another array', b4(q - 4, 0x6C008C, step=4), False)):
        if got != want: fail += 1; print('FAIL', tag, 'got', got, 'expected', want)
        else: print('ok  ', tag)
    q = at('?g_arr@@3PAHA'); t = img.addrs[img.addrs.index(q) + 1]; c.known[t] = {0x6C0090}; end = 0x6A7F18 + t - q; ok = lambda *z: c.target(*z) is None
    b = C.retail(0x4413D0, 136); rel = {0x4413D0 + 0x14} | {0x441448 + 4 * j for j in range(4)}; last = lambda b: max(i.address for i in Checker.code(b, 0x4413D0, rel))
    far = b[:0x7C] + struct.pack('<I', 0x441454) + b[0x80:]; D = [(n, a) for n, a, _, _ in declared([os.path.abspath(__file__)]) if n.startswith('operator new')]
    for tag, got, want in (('end of the array', ok(t, end, 4, 0, 0, 0, [q]), True), ('end without the array in use', ok(t, end, 4, 0, 0, 0, [t]), False), ('end outside a comparison', ok(t, end, 4, 0, 0, 0), False),
                           ('wrong end', ok(t, end + 4, 4, 0, 0, 0, [q]), False), ('end of a member loop', ok(t + 4, end + 4, 4, 0, 0, 0, [q], [q + 4]), True), ('member loop from another offset', ok(t + 4, end + 4, 4, 0, 0, 0, [q], [q]), False),
                           ('member loop, wrong end', ok(t + 4, end + 8, 4, 0, 0, 0, [q], [q + 4]), False), ('neighbour itself', ok(t, 0x6C0090, 4, 0, 0, 0, [q]), True), ('wrong switch target', ok(0x1008, 0x200C, 0, 0x1000, 0x2000, 64), False),
                           ('switch table is no code', last(b) < 0x441448, True), ('code behind a table is read', last(far) >= 0x441448, True),
                           ('operator new[]', bool(re.search(pattern('operator new[]'), '??_U@YAPAXI@Z')) and not re.search(pattern('operator new[]'), '??2@YAPAXI@Z') and ('operator new[]', 0x4D86A0) in D, True),
                           ('library names', [sorted(c.lib.get(n, ())) for n in ('_memcpy', '_memmove', '?_Xran@_String_base@std@@QBEXXZ', '?_Xlen@_String_base@std@@QBEXXZ')], [[0x5EB890], [0x5E62A0], [0x5219C2], [0x521A02]])):
        if got != want: fail += 1; print('FAIL', tag, 'got', got, 'expected', want)
        else: print('ok  ', tag)
    ot = 'template <class T> class Box\n{\n\tvoid Grow();\n};\nstruct Told\n{\n\tTold(const Told &o);\n\t~Told();\n};\nstruct Quiet\n{\n\tint a;\n};\ntemplate <class T> int Make(T *t) { return 0; }\n'
    for q, w in (('??_GTold@@UAEPAXI@Z', 'compiler'), ('??_9@$BCE@AE', 'compiler'), ('?Grow@?$Box@H@@QAEXXZ', 'own'), ('?Grow@?$Box@V?$basic_string@DU?$char_traits@D@std@@@std@@@@QAEXXZ', 'own'), ('??0Told@@QAE@ABU0@@Z', 'own'), ('??0Told@@QAE@XZ', 'compiler'),
                 ('??1Told@@QAE@XZ', 'own'), ('??1Quiet@@QAE@XZ', 'compiler'), ('??4Quiet@@QAEAAU0@ABU0@@Z', 'compiler'), ('??$Make@UTold@@@@YAHPAUTold@@@Z', 'own'), ('?append@?$basic_string@DU?$char_traits@D@std@@@std@@QAEAAV12@PBD@Z', 'library'),
                 ('??$use_facet@V?$numpunct@D@std@@@std@@YAABV?$numpunct@D@0@ABVlocale@0@@Z', 'library'), ('??1Unseen@@QAE@XZ', 'own')):
        got = origin(q, ot); fail += got != w; print('ok  ' if got == w else 'FAIL', 'origin of', q[:50], got)
    print('selftest failures:', fail); return 1 if fail else 0
FADE_OPS = []
for _i in C.cs.disasm(C.retail(0x462F70, 57), 0x462F70):
    if _i.disp_size == 4 and 0x600000 < (_i.disp & 0xFFFFFFFF) < 0x700000: FADE_OPS.append(_i.address - 0x462F70 + _i.disp_offset)
if __name__ == '__main__': main()
