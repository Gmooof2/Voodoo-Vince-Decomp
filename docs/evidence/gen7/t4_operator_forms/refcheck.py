"""T4.c1 scratch: does the retail link drop unreferenced COMDAT functions?
Prints names, VAs and counts only (D46). Usage: refcheck.py <build_dir> <retail_xbe> <proto_exe> <repo>"""
import sys, os, re, struct, json, tomllib
from collections import defaultdict

build, repo = sys.argv[1:3]
sys.path.insert(0, os.path.join(repo, 'tools'))
from vv_inputs import input_path
xbe_path = str(input_path('retail_xbe')); exe_path = str(input_path('prototype_dir', 'default.exe'))
MINLEN = 8  # fixed bytes a pattern needs to be searched (shorter -> "short", not searched)

def read_coff(path):
    d = open(path, 'rb').read()
    mach, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0)
    strt = symp + nsym * 18
    def name8(raw):
        if raw[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', raw, 4)[0]
            e = d.index(b'\0', strt + off); return d[strt + off:e].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')
    secs = []
    for i in range(nsec):
        o = 20 + opt + i * 40
        raw = d[o:o + 8]
        nm = raw.rstrip(b'\0').decode('latin1')
        if nm.startswith('/'):
            off = int(nm[1:]); e = d.index(b'\0', strt + off); nm = d[strt + off:e].decode('latin1')
        vs, va, rsz, rptr, relp, _, nrel, _, ch = struct.unpack_from('<IIIIIIHHI', d, o + 8)
        secs.append(dict(name=nm, size=rsz, ptr=rptr, relp=relp, nrel=nrel, ch=ch, sel=None, syms=[]))
    syms = {}
    i = 0
    while i < nsym:
        o = symp + i * 18
        nm = name8(d[o:o + 8])
        val, sn, typ, sc, naux = struct.unpack_from('<IhHBB', d, o + 8)
        syms[i] = (nm, val, sn, typ, sc)
        if sc == 3 and naux and 0 < sn <= nsec and val == 0:  # section symbol aux: selection
            a = o + 18
            secs[sn - 1]['sel'] = d[a + 14]
        if 0 < sn <= nsec and sc == 2:
            secs[sn - 1]['syms'].append((nm, val, typ))
        i += 1 + naux
    for s in secs:
        rel = []
        for k in range(s['nrel']):
            ro = s['relp'] + k * 10
            rva, si, rt = struct.unpack_from('<IIH', d, ro)
            rel.append((rva, syms[si][0]))
        s['rel'] = rel
        s['data'] = d[s['ptr']:s['ptr'] + s['size']] if s['ptr'] else b''
    return secs

def pattern(data, rel):
    mask = bytearray(len(data))
    for rva, _ in rel:
        for k in range(4):
            if rva + k < len(mask): mask[rva + k] = 1
    parts = []; fixed = 0
    for b, m in zip(data, mask):
        if m: parts.append(b'.')
        else: parts.append(re.escape(bytes([b]))); fixed += 1
    return re.compile(b''.join(parts), re.S), fixed

def image(path, kind):
    d = open(path, 'rb').read(); spans = []
    if kind == 'xbe':
        base = struct.unpack_from('<I', d, 0x104)[0]
        n, sh = struct.unpack_from('<II', d, 0x11C)
        for i in range(n):
            fl, va, vs, ra, rs = struct.unpack_from('<IIIII', d, sh - base + i * 0x38)
            spans.append((ra, rs, va))
    else:
        pe = struct.unpack_from('<I', d, 0x3C)[0]
        nsec = struct.unpack_from('<H', d, pe + 6)[0]; osz = struct.unpack_from('<H', d, pe + 20)[0]
        ib = struct.unpack_from('<I', d, pe + 24 + 28)[0]
        for i in range(nsec):
            o = pe + 24 + osz + i * 40
            vs, va, rs, ra = struct.unpack_from('<IIII', d, o + 8)
            spans.append((ra, rs, ib + va))
    def off2va(off):
        for ra, rs, va in spans:
            if ra <= off < ra + rs: return va + off - ra
        return None
    return d, off2va

def hits(img, pat):
    d, off2va = img
    out = []
    for m in pat.finditer(d):
        v = off2va(m.start())
        if v is not None: out.append(v)
        if len(out) > 20: break
    return out

# --- objects
objs = []
for root, _, files in os.walk(build):
    for f in files:
        if f.lower().endswith('.obj'): objs.append(os.path.join(root, f))
objs.sort()
refs = set(); defs = defaultdict(set); comdats = []; allfuncs = {}
for p in objs:
    secs = read_coff(p)
    for s in secs:
        if s['name'].startswith('.debug'): continue
        for _, t in s['rel']: refs.add(t)
        for nm, val, typ in s['syms']:
            if typ == 0x20: defs[nm].add(p)
        if s['name'].startswith('.text') and (s['ch'] & 0x1000) and (s['ch'] & 0x20) and s['sel'] != 5:
            fn = [nm for nm, val, typ in s['syms'] if val == 0 and typ == 0x20]
            if fn: comdats.append((p, fn[0], s['data'], s['rel']))
        if s['name'].startswith('.text') and s['data']:
            for nm, val, typ in s['syms']:
                if typ == 0x20 and val == 0 and len(s['syms']) == 1: allfuncs[nm] = (s['data'], s['rel'])

ms = tomllib.load(open(os.path.join(repo, 'config/matched_set.toml'), 'rb'))
mrows = {r['symbol']: r for r in ms.get('function', [])}
def ukey(u):
    parts = u.replace('/', '\\').lower().split('\\'); return (parts[-1], parts[0] == 'core')
def okey(p):
    q = p.replace('\\', '/').lower(); return (os.path.basename(q), '/core/' in q)
munits = {ukey(r['unit']) for r in mrows.values()}

syms_retail = {}  # va -> name
for ln in open(os.path.join(repo, 'config/retail/symbols.txt')):
    if ln.startswith('#'): continue
    f = ln.split()
    if len(f) >= 4 and f[1] == 'func': syms_retail[int(f[0], 16)] = f[3]
retail_names = set(syms_retail.values())
pubs = {e['name'] for e in json.load(open(os.path.join(repo, 'derived/pdb_info/default/publics.json')))}

xbe = image(xbe_path, 'xbe'); exe = image(exe_path, 'pe')

# --- positive control: referenced matched COMDATs, found at their matched VA in retail
ctl_tried = ctl_found = ctl_at_va = 0
for p, fn, data, rel in comdats:
    if fn in refs and fn in mrows and ctl_tried < 60:
        pat, fixed = pattern(data, rel)
        if fixed < MINLEN: continue
        ctl_tried += 1; h = hits(xbe, pat)
        if h: ctl_found += 1
        if mrows[fn]['va'] in h: ctl_at_va += 1
print(f'CONTROL referenced matched COMDATs: tried {ctl_tried} found {ctl_found} at_matched_va {ctl_at_va}')
if ctl_found < 20:
    print('CONTROL FAILED: search broken'); sys.exit(2)

# referenced/named twin patterns for fold detection
ref_pats = defaultdict(set)
for nm, (data, rel) in allfuncs.items():
    if nm in refs: ref_pats[(data_mask := pattern(data, rel)[0].pattern)].add(nm)

unref = []
for p, fn, data, rel in comdats:
    if fn in refs or okey(p) not in munits or len(defs[fn]) != 1: continue
    unref.append((p, fn, data, rel))
print(f'unreferenced N {len(unref)}')

cnt = {k: defaultdict(int) for k in ('retail', 'proto')}
pub_named = 0; rows = []
for p, fn, data, rel in unref:
    pat, fixed = pattern(data, rel)
    inpub = fn in pubs; pub_named += inpub
    if fixed < MINLEN:
        cnt['retail']['short'] += 1; cnt['proto']['short'] += 1
        rows.append((fn, 'short', '', 'short', '', inpub)); continue
    twin = ref_pats.get(pat.pattern, set()) - {fn}
    res = []
    for k, img in (('retail', xbe), ('proto', exe)):
        h = hits(img, pat)
        if not h: st = 'absent'
        elif twin or (k == 'retail' and any(v in syms_retail and syms_retail[v] != fn for v in h)):
            st = 'folded'
        else: st = 'clean'
        cnt[k][st] += 1
        res.append((st, ','.join(f'0x{v:08X}' for v in h[:3]) + ('+' if len(h) > 3 else '')))
    rows.append((fn, res[0][0], res[0][1], res[1][0], res[1][1], inpub))

def xrefs(path, kind):
    """Over-approximate the image's code/data references: every E8/E9/0F8x rel32 target and every 4-byte value."""
    d = open(path, 'rb').read(); spans = []
    if kind == 'xbe':
        base = struct.unpack_from('<I', d, 0x104)[0]; n, sh = struct.unpack_from('<II', d, 0x11C)
        for i in range(n):
            fl, va, vs, ra, rs = struct.unpack_from('<IIIII', d, sh - base + i * 0x38); spans.append((ra, rs, va))
    else:
        pe = struct.unpack_from('<I', d, 0x3C)[0]; nsec = struct.unpack_from('<H', d, pe + 6)[0]
        osz = struct.unpack_from('<H', d, pe + 20)[0]; ib = struct.unpack_from('<I', d, pe + 24 + 28)[0]
        for i in range(nsec):
            vs, va, rs, ra = struct.unpack_from('<IIII', d, pe + 24 + osz + i * 40 + 8); spans.append((ra, rs, ib + va))
    s = set()
    for ra, rs, va in spans:
        b = d[ra:ra + rs]
        for i in range(len(b) - 3):
            s.add(int.from_bytes(b[i:i + 4], 'little'))
        for i in range(len(b) - 5):
            c = b[i]
            if c == 0xE8 or c == 0xE9:
                s.add((va + i + 5 + int.from_bytes(b[i + 1:i + 5], 'little', signed=True)) & 0xFFFFFFFF)
            elif c == 0x0F and 0x80 <= b[i + 1] <= 0x8F:
                s.add((va + i + 6 + int.from_bytes(b[i + 2:i + 6], 'little', signed=True)) & 0xFFFFFFFF)
    return s

xr = {'retail': xrefs(xbe_path, 'xbe'), 'proto': xrefs(exe_path, 'pe')}
for k, col in (('retail', 2), ('proto', 4)):
    single = [r for r in rows if r[col - 1] == 'clean' and r[col] and ',' not in r[col]]
    noref = [r for r in single if int(r[col], 16) not in xr[k]]
    multi = sum(1 for r in rows if r[col - 1] == 'clean' and ',' in r[col])
    print(f'{k}: clean single-hit {len(single)} of which NO xref in image {len(noref)}; clean multi-hit {multi}')
    for r in noref[:15]: print(f'  {k} NOXREF {r[col]} {r[0]} pdb_public={r[5]}')
# retail-wide: named retail functions (symbols.txt) with no reference anywhere in the image
nox = [(v, n) for v, n in sorted(syms_retail.items()) if v not in xr['retail']]
print(f'retail symbols.txt funcs {len(syms_retail)}; with no xref in image {len(nox)}')
for v, n in nox[:15]: print(f'  retail-sym NOXREF 0x{v:08X} {n}')

for k in ('retail', 'proto'):
    c = cnt[k]
    print(f'{k}: clean {c["clean"]} folded {c["folded"]} absent {c["absent"]} short(<{MINLEN} fixed bytes, not searched) {c["short"]}')
print(f'PDB publics named {pub_named}/{len(unref)}; in retail symbols.txt by name {sum(1 for r in rows if r[0] in retail_names)}')
print('ROWS name | retail status vas | proto status vas | in_pdb_publics | in_retail_symbols')
for fn, rs, rv, ps, pv, ip in rows:
    print(f'{fn} | {rs} {rv} | {ps} {pv} | {ip} | {fn in retail_names}')
