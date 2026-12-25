"""Shared helpers: paths, retail image, VC 7.1 driver, COFF stub writer, evidence tables."""
import csv, functools, glob, json, os, re, shutil, struct, subprocess
import capstone
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
P = lambda *a: os.path.join(ROOT, *a)
BASE, TEXT_END, GAME_END = 0x400000, 0x630739, 0x521AE6
# "assets" in local.json may name another folder that holds flatout.exe and toolchain/.
ASSETS = json.load(open(P('local.json'), encoding='utf-8')).get('assets', ROOT) if os.path.exists(P('local.json')) else ROOT
A = lambda *a: os.path.join(ASSETS, *a)
RETAIL = open(A('flatout.exe'), 'rb').read()
assert len(RETAIL) == 2822144, 'wrong flatout.exe: need the v1.1 build'
EV = P('docs', 'evidence', 'v11')
def drive(folder):
    """A drive letter for a folder, until logoff (like subst); '' when there is none. cl looks up every parent folder of every header, and on one PC
    the lookup in C:\\ took 33 ms: windows.h needed 30 s instead of 0.8 s."""
    if os.name != 'nt' or len(folder) < 4: return ''
    import ctypes; k = ctypes.windll.kernel32; buf = ctypes.create_unicode_buffer(1024); want = ('\\??\\' + folder).lower()
    goal = lambda d: buf.value.lower() if k.QueryDosDeviceW(d, buf, 1024) else ''
    D = [c + ':' for c in 'TUVWXYSRQP']
    for d in D:
        if goal(d) == want: return d
    for d in D:
        if not goal(d) and k.DefineDosDeviceW(0, d, folder): return d if goal(d) == want else ''
    return ''
DRIVES = [(f, drive(f)) for f in (os.path.join(os.path.abspath(ASSETS), 'toolchain'), os.path.dirname(os.path.abspath(ASSETS)))]     # toolchain, work copies
VC = A('toolchain', 'msvc710', 'Vc7'); DX = A('toolchain', 'dx_oct2004', 'sdk'); LUA = A('toolchain', 'src', 'lua-5.0.2', 'include')
CFLAGS = ['/nologo', '/c', '/MT', '/O2', '/QIfist', '/GL', '/W3', '/DWIN32', '/DNDEBUG']
# The aliasing switch is the only one that differs between source files. Measured 2026-12-23 over all files, see docs/FACTS.md: /Oa for the game,
# none for the Lua table, window and menu code, /Ow for the player profile and the settings. A file moves only when that is measured over the whole tree.
# MenuScene is split at 0x466760: its inline ViewVolume::SetPerspective needs /Oa in 0x4c8a80 (24.1 to 100 %) and 0x4c68b0, 0x4676d0 and 0x4677d0 fit only without.
ALIAS = {'LuaState': '', 'LuaTable': '', 'GameScript': '/Ow', 'MenuSceneScript': '', 'StateMachine': '', 'BaseLibrary': '', 'Menu': '', 'InputHandler': '', 'Window': '', 'PlayerProfile': '/Ow', 'Settings': '/Ow', 'InventoryScript': '', 'CommandLine': '', 'VirtualKeyboard': ''}
# Only functions marked inline are expanded in these files: the exe calls their short functions, /O2 alone expands them. Measured 2026-12-24 over the whole tree, see
# docs/FACTS.md.
OB1 = ('ForceEffects', 'Joint', 'BodyRecord', 'CollisionSpace', 'PhysicsWorld', 'TrackCollision', 'StateMachine', 'LuaState', 'LinearSolver', 'IslandStep', 'LcpSolver')
OD = ('TrackLoader',)     # without optimization, 2026-12-25: 0x4ca150 is the only game function the exe has that way, see docs/FACTS.md
def cflags(path):
    """Compiler switches for one source file."""
    f = os.path.splitext(os.path.basename(path))[0]
    if f in OD: return [x for x in CFLAGS if x != '/O2'] + ['/Od']
    a = ALIAS.get(f, '/Oa'); return CFLAGS + ([a] if a else []) + (['/Ob1'] if f in OB1 else [])
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); cs.detail = True

def rows(name):
    p = os.path.join(EV, name)
    return list(csv.DictReader(open(p, encoding='utf-8'), delimiter='\t', quoting=csv.QUOTE_NONE)) if os.path.exists(p) else []

@functools.lru_cache(None)
def catch_parts():
    """[(first, last)] per function with catch blocks: from the first block to the last one, by the exe's own exception tables, and to where the function
    goes on after them (`mov eax, there; ret`). A listed start in such a range is no function."""
    out = []; d = lambda a, n: struct.unpack_from('<%dI' % n, RETAIL, a - BASE); ok = lambda a: BASE + 0x1000 <= a < BASE + len(RETAIL) - 64; p = RETAIL.find(b'\x20\x05\x93\x19')
    while p >= 0:
        a = p + BASE; p = RETAIL.find(b'\x20\x05\x93\x19', p + 1)
        if a % 4 or a < TEXT_END: continue
        _, states, _, tries, blocks, _, _ = d(a, 7)
        if states > 1000 or tries > 100 or tries and not ok(blocks): continue
        o = set()
        for t in range(tries):
            _, _, _, n, hs = d(blocks + 20 * t, 5)
            if not 0 < n < 100 or not ok(hs): continue
            for h in range(n):
                c = d(hs + 16 * h, 4)[3]
                if not BASE + 0x1000 <= c < TEXT_END: continue
                o.add(c)
                for i in cs.disasm(retail(c, 512), c):
                    if i.mnemonic == 'ret':
                        q = retail(i.address - 5, 5)
                        if q[0] == 0xB8 and BASE + 0x1000 <= struct.unpack('<I', q[1:])[0] < TEXT_END: o.add(struct.unpack('<I', q[1:])[0])
                        break
                    if i.mnemonic in ('int3', 'jmp'): break
        if o: out.append((min(o), max(o)))
    return out

def functions(extra=True, inner=False):
    """{addr: size} of every retail function; size runs to the next start, without padding."""
    f = {int(r['addr'], 16) for r in rows('functions.tsv') if re.fullmatch('[0-9a-f]{8}', r['addr']) and int(r['addr'], 16) < TEXT_END}
    p = os.path.join(EV, 'split_starts.txt')
    if extra and os.path.exists(p): f |= {int(x, 16) for x in open(p).read().split()}
    if extra: f |= {a for a in (int(r['addr'], 16) for r in rows('libsyms.tsv')) if GAME_END <= a < TEXT_END}       # library functions found by content are starts too
    p = os.path.join(EV, 'not_starts.txt')           # tools/notstarts.py; inner=True keeps them
    if not inner and os.path.exists(p): f -= {int(x, 16) for x in open(p).read().split()}
    s = sorted(a for a in f if not any(x <= a <= y for x, y in catch_parts())); o = {}
    for a, e in zip(s, s[1:] + [TEXT_END]):
        while e > a + 1 and RETAIL[e - 1 - BASE] == 0xCC: e -= 1
        o[a] = e - a
    return o

# Where parts of the Open Dynamics Engine 0.5 were found (tools/odemap.py): joints and box against box; joint motor, step and LCP; matrix and LDLT functions.
# A place to look, not a proof: Bugbear's own functions lie in between.
ODE = ((0x4AC860, 0x4B0FF5), (0x4B4CE0, 0x4B8EAF), (0x502830, 0x50339F))
def ode(a): return any(x <= a <= y for x, y in ODE)

def retail(va, n): return RETAIL[va - BASE:va - BASE + n]          # file offset == RVA in v1.1

# Outside Windows the compiler runs in Wine: <assets>/wine/*.app, or wine from the PATH. Its own prefix keeps other Wine programs untouched.
WINE = None if os.name == 'nt' else (glob.glob(A('wine', '*.app', 'Contents', 'Resources', 'wine', 'bin', 'wine')) + [shutil.which('wine') or 'wine'])[0]

def win(p):
    """Path as the compiler gets it. In Wine, / is Z:. In Windows, a path below one of DRIVES goes through its letter."""
    if WINE: return 'Z:' + p.replace('/', '\\') if os.path.isabs(p) else p
    q = os.path.abspath(p)
    for f, d in DRIVES:
        if d and q.lower().startswith(f.lower() + '\\'): return d + q[len(f):]
    return p

def winarg(a):
    """The same for a whole argument: a path, or an option with a path behind it such as /Fo or /OUT:."""
    m = re.match(r'(/(?:Fo|Fe|I|OUT:|MAP:))(/.*|[A-Za-z]:[\\/].*)$', a)
    return m.group(1) + win(m.group(2)) if m else win(a) if os.path.isabs(a) and os.path.exists(a) else a

def env():
    e = dict(os.environ); e['WINEPATH' if WINE else 'PATH'] = win(os.path.join(VC, 'bin')) + ('' if WINE else ';' + e['PATH'])
    if WINE: e['WINEPREFIX'] = A('wineprefix'); e['WINEDEBUG'] = '-all'
    elif DRIVES[1][1]: t = P('build', 'tmp'); os.makedirs(t, exist_ok=True); e['TMP'] = e['TEMP'] = win(t)
    e['INCLUDE'] = ';'.join(map(win, [P('include'), P('src'), os.path.join(DX, 'Include'), os.path.join(VC, 'include'), os.path.join(VC, 'PlatformSDK', 'Include'), LUA]))
    e['LIB'] = ';'.join(map(win, [os.path.join(DX, 'Lib'), os.path.join(VC, 'lib'), os.path.join(VC, 'PlatformSDK', 'Lib')]))
    return e

@functools.lru_cache(None)
def wine_server():
    """Keep Wine's server alive for 15 idle minutes: starting it for every compiler call costs about 6 seconds each time."""
    n = subprocess.DEVNULL; subprocess.run([os.path.join(os.path.dirname(WINE), 'wineserver'), '-p900'], env=env(), stdin=n, stdout=n, stderr=n)
    # Wine's first program starts its services, and they keep that program's output open: a compiler call in that place never returns.
    subprocess.run([WINE, 'cmd', '/c', 'exit'], env=env(), stdin=n, stdout=n, stderr=n)

def run_exe(exe, *args, cwd=None):
    """Run a Windows program, in Wine where needed."""
    if WINE: wine_server()
    return subprocess.run([*([WINE] if WINE else []), exe if WINE else win(exe), *map(winarg, args)], env=env(), cwd=cwd if WINE else win(cwd or os.getcwd()), capture_output=True, text=True, errors='replace')

def tool(name, *args, cwd=None):
    p = run_exe(os.path.join(VC, 'bin', name), *args, cwd=cwd)
    return p.returncode, p.stdout + p.stderr

def write_stubs(path, names):
    """COFF object defining every unresolved name: functions as a lone `ret`, data as 4 KB of zeros. Never game code."""
    isdata = lambda n: bool(re.search(r'@@[0-3]', n)) or n.startswith(('??_7', '??_C', '__real'))
    f = [n for n in names if not isdata(n)]; d = [n for n in names if isdata(n)]
    text = b'\xc3' + b'\xcc' * 15; code = text * max(1, len(f)); hdr = 20 + 40 * 2; strs = b''; syms = b''
    def sym(n, v, sec, typ):
        nonlocal strs
        b = n.encode('latin1')
        nm = b.ljust(8, b'\0') if len(b) <= 8 else struct.pack('<II', 0, 4 + len(strs))
        if len(b) > 8: strs += b + b'\0'
        return nm + struct.pack('<IhHBB', v, sec, typ, 2, 0)
    for i, n in enumerate(f): syms += sym(n, 16 * i, 1, 0x20)
    for i, n in enumerate(d): syms += sym(n, 4096 * i, 2, 0)
    o = struct.pack('<HHIIIHH', 0x14C, 2, 0, hdr + len(code), len(f) + len(d), 0, 0)
    o += b'.text\0\0\0' + struct.pack('<IIIIIIHHI', 0, 0, len(code), hdr, 0, 0, 0, 0, 0x60500020)
    o += b'.bss\0\0\0\0' + struct.pack('<IIIIIIHHI', 0, 0, 4096 * max(1, len(d)), 0, 0, 0, 0, 0, 0xC0300080)
    open(path, 'wb').write(o + code + syms + struct.pack('<I', 4 + len(strs)) + strs)
    return set(names)

def imports(read, base, table):
    """{address of the import slot: (dll, name or #ordinal)} of an image. read(va, n) returns bytes, table is the import directory."""
    text = lambda va: read(va, 256).split(b'\0')[0].decode('latin1'); o = {}
    while table:
        names, _, _, dll, slots = struct.unpack('<5I', read(table, 20)); k = 0
        if not dll: break
        while True:
            v, = struct.unpack('<I', read(base + (names or slots) + 4 * k, 4))
            if not v: break
            o[base + slots + 4 * k] = (text(base + dll).lower(), '#%d' % (v & 0xFFFF) if v >> 31 else text(base + v + 2)); k += 1
        table += 20
    return o
IMPORTS = imports(retail, BASE, BASE + struct.unpack_from('<I', RETAIL, struct.unpack_from('<I', RETAIL, 60)[0] + 24 + 96 + 8)[0])

class Image:
    """A linked exe with its map and relocation table."""
    def __init__(self, exe, mapf):
        d = self.d = open(exe, 'rb').read(); e = struct.unpack_from('<I', d, 60)[0]; n = struct.unpack_from('<H', d, e + 6)[0]
        o = e + 24 + struct.unpack_from('<H', d, e + 20)[0]; self.base = struct.unpack_from('<I', d, e + 52)[0]; self.secs = []
        for i in range(n): vs, va, rs, ro = struct.unpack_from('<IIII', d, o + 40 * i + 8); self.secs.append((self.base + va, max(vs, rs), ro, rs)); self.wr = getattr(self, 'wr', []) + [bool(struct.unpack_from('<I', d, o + 40 * i + 36)[0] & 0x80000000)]
        self.syms = {}; self.funcs = set(); self.obj = {}
        for m in re.finditer(r'^ [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})( f)?(?: i)?(?:\s+(\S+))?', open(mapf, errors='replace').read(), re.M):
            a = int(m.group(2), 16)
            if a < self.base: continue
            self.syms.setdefault(a, []).append(m.group(1)); self.obj[a] = m.group(4) or ''; self.funcs |= {a} if m.group(3) else set()
        self.addrs = sorted(self.syms); self.rel = set()
        rva, size = struct.unpack_from('<II', d, e + 24 + 96 + 40)
        r = self.read(self.base + rva, size); p = 0
        t = struct.unpack_from('<I', d, e + 24 + 96 + 8)[0]; self.imports = imports(self.read, self.base, self.base + t) if t else {}
        while p + 8 <= len(r):
            pg, bs = struct.unpack_from('<II', r, p)
            if bs < 8: break
            for (w,) in struct.iter_unpack('<H', r[p + 8:p + bs]):
                if w >> 12 == 3: self.rel.add(self.base + pg + (w & 0xFFF))
            p += bs
    def writable(self, va): return any(w and s <= va < s + z for (s, z, _, _), w in zip(self.secs, self.wr))
    def read(self, va, n):
        for s, sz, ro, rs in self.secs:
            if s <= va < s + sz: b = self.d[ro + va - s:ro + min(rs, va - s + n)] if va - s < rs else b''; return b + b'\0' * (n - len(b))
        return b''
