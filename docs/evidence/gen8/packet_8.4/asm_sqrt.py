"""Packet 8.4 K38 (T12.c1): count the inline-asm sqrt class (`rsqrtss`) in retail .text.

Usage: PY docs/evidence/gen8/packet_8.4/asm_sqrt.py [--scratch DIR] [--shapes]

Reads the retail XBE and the prototype default.exe through tools/vv_inputs.py, retail names from
config/retail/symbols.txt (+ symbols_pin.txt), unnamed containers from derived/ghidra/retail-2953b782/functions.jsonl,
prototype procs from derived/pdb_info/default/{modules,publics}.json, matched rows from config/matched_set.toml,
lanes from docs/matching/next_candidates.md, buckets from docs/matching/pool_buckets.md "Rows by bucket", wall notes
from config/pool_notes.toml.
Prints names, VAs, mnemonic names and counts only (D46): no bytes, operands only as masked classes.
--scratch DIR: also write DIR/asm_sqrt_rows.tsv (one line per function) for the page's tables.
--shapes: print each distinct masked template (mnemonics with operand classes) and its functions.
Exit 0 on success; non-zero when an input is missing.
"""
import json
import re
import sys
import tomllib
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "tools"))
import vv_inputs  # noqa: E402
import xbe_info  # noqa: E402

EIGHT = [0x000CBF57, 0x000C28FB, 0x00116013, 0x001162EF, 0x0010FE2A, 0x0009DFC9, 0x0009E321, 0x000B1D39]
WINDOW = 10  # instructions from rsqrtss on: the 8-row sequence is rsqrtss .. ffree (10 instructions)
# asm cores (masked): A = the 8 rows' sqrt with zero guard; B = reciprocal sqrt stored to a slot, the multiplies after it
# are compiler code; C = FastReciprocalSquareRoot's Newton step (SSE throughout)
CORE_A = ("rsqrtss X,S", "fld S", "movss S,X", "fld S", "fmul st(1)", "fldz", "fxch st(2)", "fcompi st(2)",
          "fcmovbe st(0),st(1)", "ffree st(1)")
GHIDRA = "derived/ghidra/retail-2953b782/functions.jsonl"


def core(tp):
    if tp == CORE_A:
        return "A"
    if tp[:2] == ("rsqrtss X,X", "movss S,X"):
        return "B"
    return "C" if "mulss X,X" in tp else "?"


def cs():
    import capstone
    return capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


def mask(op):
    """Operand classes: xmm register -> X, general register -> R, memory -> M (ebp/esp slot -> S), imm -> I."""
    out = []
    for o in [x.strip() for x in op.split(",") if x.strip()]:
        if "ptr [" in o or o.startswith("["):
            out.append("S" if re.search(r"\[(ebp|esp)\b", o) else "M")
        elif o.startswith("xmm"):
            out.append("X")
        elif o.startswith("st"):
            out.append(o)
        elif re.fullmatch(r"-?(0x)?[0-9a-f]+", o):
            out.append("I")
        else:
            out.append("R")
    return ",".join(out)


def load_syms():
    rows = []
    for f in ("config/retail/symbols.txt", "config/retail/symbols_pin.txt"):
        p = ROOT / f
        if not p.exists():
            continue
        for ln in p.read_text(encoding="utf-8").splitlines():
            t = ln.split()
            if len(t) >= 4 and t[0].startswith("0x") and t[1] == "func" and t[2] != "-":
                rows.append((int(t[0], 16), int(t[2], 16), t[3]))
    best = {}
    for va, sz, name in rows:  # first file wins per VA
        best.setdefault(va, (sz, name))
    return sorted((va, sz, nm) for va, (sz, nm) in best.items())


def lanes():
    """VA -> (lane, rank) from next_candidates.md section tables."""
    out, lane = {}, None
    for ln in (ROOT / "docs/matching/next_candidates.md").read_text(encoding="utf-8").splitlines():
        if ln.startswith("## Passing rows") or ln.startswith("## Failing rows"):
            lane = "identical"
        elif ln.startswith("## Near lane"):
            lane = "near"
        elif ln.startswith("## Ambiguous lane"):
            lane = "ambiguous"
        elif ln.startswith("## "):
            lane = None
        m = re.match(r"\| (\d+) \| (0x[0-9A-F]{8}) \|", ln)
        if m and lane:
            out.setdefault(int(m.group(2), 16), (lane, int(m.group(1))))
    return out


def buckets():
    """(lane, rank) -> bucket from pool_buckets.md 'Rows by bucket' lists (identical and near lanes)."""
    out, lane, inrows = {}, None, False
    for ln in (ROOT / "docs/matching/pool_buckets.md").read_text(encoding="utf-8").splitlines():
        if ln.startswith("## "):
            lane = {"## Identical lane": "identical", "## Near lane": "near"}.get(ln.strip())
            inrows = False
        elif ln.startswith("### "):
            inrows = ln.startswith("### Rows by bucket")
        elif inrows and lane and ln.startswith("- "):
            m = re.match(r"- (\S+) \(\d+\): (.*)", ln)
            if m and m.group(2).strip() != "-":
                for r in m.group(2).split(","):
                    out[(lane, int(r))] = m.group(1)
    return out


def notes():
    d = tomllib.loads((ROOT / "config/pool_notes.toml").read_text(encoding="utf-8"))
    flat = {}

    def walk(x):
        for k, v in x.items():
            if isinstance(v, dict):
                walk(v)
            else:
                flat[k] = v
    walk(d)
    return flat


def text_section(x):
    return [s for s in x["sections"] if s["name"] == ".text"][0]


def proto_procs():
    """Prototype S_GPROC32 records: [(va, len, name, module, kind)], VA = seg1 base + off; mangled publics -> VA."""
    import va_dis
    data = va_dis.proto_exe()
    base, secs = va_dis._pe_sections(data)
    mods = json.loads((ROOT / "derived/pdb_info/default/modules.json").read_text(encoding="utf-8"))
    procs = []
    for m in mods:
        for p in m.get("procs", []):
            if p.get("seg") == 1:
                procs.append((base + secs[0][1] + p["off"], p["length"], p["name"], m["name"], p["kind"]))
    pubs = json.loads((ROOT / "derived/pdb_info/default/publics.json").read_text(encoding="utf-8"))
    pub = {p["name"]: base + secs[p["seg"] - 1][1] + p["off"] for p in pubs if 1 <= p["seg"] <= len(secs)}
    return data, va_dis, sorted(procs), pub


def site_templates(md, buf, va):
    ins = list(md.disasm(buf, va))
    sites = []
    for i, x in enumerate(ins):
        if x.mnemonic == "rsqrtss":
            w = ins[i:i + WINDOW]
            sites.append((x.address, tuple(f"{y.mnemonic} {mask(y.op_str)}".strip() for y in w)))
    has_and = any(x.mnemonic == "and" and x.op_str.startswith("esp,") for x in ins)
    ebp = (len(ins) > 1 and ins[0].mnemonic == "push" and ins[0].op_str == "ebp"
           and ins[1].mnemonic == "mov" and ins[1].op_str == "ebp, esp")
    return sites, has_and, ebp


def yn(v):
    return "?" if v is None else "y" if v else "n"


def main(argv):
    scratch = Path(argv[argv.index("--scratch") + 1]) if "--scratch" in argv else None
    xd = vv_inputs.input_path("retail_xbe").read_bytes()
    x = xbe_info.parse_xbe(xd)
    t = text_section(x)
    tva, tsz = t["virtualAddr"], t["rawSize"]
    toff = xbe_info.va_to_off(x, tva)
    text = xd[toff:toff + tsz]
    syms = [s for s in load_syms() if tva <= s[0] < tva + tsz]
    md = cs()

    raw = [tva + m.start() for m in re.finditer(re.escape(b"\xf3\x0f\x52"), text)]
    matched = {r["va"]: r["symbol"] for r in tomllib.loads(
        (ROOT / "config/matched_set.toml").read_text(encoding="utf-8")).get("function", [])}
    ln, bk, nt = lanes(), buckets(), notes()

    def row(va, sz, name, sites, has_and, ebp):
        lane, rank = ln.get(va, (None, None))
        note = nt.get(f"0x{va:08X}") or nt.get(name)
        bucket = ("matched" if va in matched else bk.get((lane, rank)) if lane in ("identical", "near")
                  else (note[0] + " (off-pool note)") if note else "off-pool")
        return dict(va=va, size=sz, name=name, sites=sites, has_and=has_and, ebp=ebp, matched=va in matched,
                    lane=lane or "-", rank=rank, bucket=bucket or "-", note=(note[0] if note else "-"))

    funcs, covered = [], set()
    for va, sz, name in syms:
        chunk = text[va - tva:va - tva + sz]
        if b"\xf3\x0f\x52" not in chunk:
            continue
        sites, has_and, ebp = site_templates(md, chunk, va)
        if sites:
            covered.update(a for a, _ in sites)
            funcs.append(row(va, sz, name, sites, has_and, ebp))

    # raw hits outside a named function: container from the Ghidra function list (bodyMin..bodyMax)
    gfile = ROOT / GHIDRA
    if not gfile.exists():
        raise SystemExit(f"{GHIDRA} missing: rebuild it with the Ghidra export (HOW_WE_WORK.md Tools)")
    gh = [json.loads(s) for s in gfile.read_text(encoding="utf-8").splitlines() if s.strip()]
    seen = {f["va"] for f in funcs}
    for a in [a for a in raw if a not in covered]:
        g = [d for d in gh if int(d["bodyMin"], 16) <= a <= int(d["bodyMax"], 16)]
        if not g or int(g[0]["entry"], 16) in seen:
            continue
        va = int(g[0]["entry"], 16)
        sz = int(g[0]["bodyMax"], 16) + 1 - va
        sites, has_and, ebp = site_templates(md, text[va - tva:va - tva + sz], va)
        if sites:
            seen.add(va)
            covered.update(s for s, _ in sites)
            funcs.append(row(va, sz, "ghidra:" + g[0]["name"], sites, has_and, ebp))

    # still uncovered: code no symbol and no Ghidra function holds; one container per gap between named symbols,
    # template decoded from the hit itself (boundaries unknown: frame and and-esp columns are '?')
    starts = [s[0] for s in syms]
    gaps = defaultdict(list)
    for a in [a for a in raw if a not in covered]:
        gaps[max(v for v in starts if v <= a)].append(a)
    for prev, hits in sorted(gaps.items()):
        sites = []
        for a in hits:
            s, _, _ = site_templates(md, text[a - tva:a - tva + 64], a)
            if s and s[0][0] == a:
                sites.append(s[0])
        if sites:
            covered.update(s for s, _ in sites)
            f = row(hits[0], 0, f"unattributed (gap after 0x{prev:08X})", sites, None, None)
            f["bucket"] = "off-pool (no symbol)"
            funcs.append(f)
    uncovered = [a for a in raw if a not in covered]

    templ = Counter(tp for f in funcs for _, tp in f["sites"])
    tid = {tp: i + 1 for i, (tp, _) in enumerate(sorted(templ.items(), key=lambda kv: (-kv[1], kv[0])))}
    for f in funcs:
        f["tids"] = sorted(set(tid[tp] for _, tp in f["sites"]))
        f["cores"] = "+".join(sorted(set(core(tp) for _, tp in f["sites"])))

    n_sites = sum(len(f["sites"]) for f in funcs)
    print(f"retail .text 0x{tva:08X}+0x{tsz:X}: raw F3 0F 52 hits {len(raw)}, decoded rsqrtss sites {n_sites} "
          f"in {len(funcs)} containers ({sum(not f['name'].startswith(('ghidra:', 'unattributed')) for f in funcs)}"
          f" named, {sum(f['name'].startswith('ghidra:') for f in funcs)} Ghidra-only, "
          f"{sum(f['name'].startswith('unattributed') for f in funcs)} unattributed); raw hits undecoded "
          f"{len(uncovered)}")
    print(f"distinct masked templates ({WINDOW} instr from rsqrtss): {len(templ)}; core A (the 8 rows' sqrt) is "
          f"T{tid[CORE_A]}")
    cores = Counter(core(tp) for f in funcs for _, tp in f["sites"])
    print("asm cores (sites): " + ", ".join(f"{k} {n}" for k, n in sorted(cores.items())) +
          "; containers by core set: " + ", ".join(f"{k} {n}" for k, n in sorted(Counter(
              f["cores"] for f in funcs).items())))
    print("containers per lane: " + ", ".join(f"{k} {n}" for k, n in sorted(Counter(f["lane"] for f in funcs).items())))
    by_b = Counter(f["bucket"] for f in funcs)
    print("containers per bucket: " + ", ".join(f"{b} {n}" for b, n in sorted(by_b.items())))
    s_b = Counter()
    for f in funcs:
        s_b[f["bucket"]] += len(f["sites"])
    print("sites per bucket: " + ", ".join(f"{b} {n}" for b, n in sorted(s_b.items())))
    a_only = [f for f in funcs if f["cores"] == "A"]
    other = [f for f in a_only if f["va"] not in EIGHT]
    print(f"core-A-only containers: {len(a_only)} (of the 8: {len([f for f in a_only if f['va'] in EIGHT])}; "
          f"beyond the 8: {len(other)}, of which bucket is not wall-d45: "
          f"{len([f for f in other if f['bucket'] != 'wall-d45'])})")
    print("  beyond-the-8 core-A-only by bucket: " + ", ".join(
        f"{b} {n}" for b, n in sorted(Counter(f["bucket"] for f in other).items())))
    print(f"containers with core A plus another core: {len([f for f in funcs if 'A' in f['cores'] and f['cores'] != 'A'])}"
          f"; containers without core A: {len([f for f in funcs if 'A' not in f['cores']])}")
    print(f"matched functions holding rsqrtss: {sum(f['matched'] for f in funcs)}")
    print(f"frames: ebp {sum(bool(f['ebp']) for f in funcs)}, with and esp {sum(bool(f['has_and']) for f in funcs)}, "
          f"unknown {sum(f['ebp'] is None for f in funcs)}")
    print("va|size|name|matched|lane|rank|bucket|sites|tids|cores|ebp|and_esp")
    for f in sorted(funcs, key=lambda f: f["va"]):
        print(f"0x{f['va']:08X}|{f['size']}|{f['name']}|{'y' if f['matched'] else 'n'}|{f['lane']}|{f['rank']}|"
              f"{f['bucket']}|{len(f['sites'])}|{','.join(map(str, f['tids']))}|{f['cores']}|"
              f"{yn(f['ebp'])}|{yn(f['has_and'])}{' *8' if f['va'] in EIGHT else ''}")
    if "--shapes" in argv:
        for tp, i in sorted(tid.items(), key=lambda kv: kv[1]):
            fs = [f"0x{f['va']:08X}" for f in funcs if i in f["tids"]]
            print(f"T{i} core {core(tp)} x{templ[tp]}: " + " ; ".join(tp) + "  <- " + " ".join(fs))

    # prototype: rsqrtss sites per prototype proc, small procs (out-of-line helpers), and the 8 rows' counterparts
    data, va_dis, procs, pub = proto_procs()
    psites = {}
    for va, n, name, mod, kind in procs:
        try:
            buf = va_dis.pe_bytes(data, va, n)
        except SystemExit:
            continue
        if b"\xf3\x0f\x52" in buf:
            s, _, _ = site_templates(md, buf, va)
            if s:
                psites[(va, n, name, mod, kind)] = s
    pc = Counter(core(tp) for v in psites.values() for _, tp in v)
    print(f"prototype: rsqrtss sites {sum(len(v) for v in psites.values())} in {len(psites)} PDB procs; cores "
          + ", ".join(f"{k} {n}" for k, n in sorted(pc.items())))
    for (va, n, name, mod, kind), v in sorted(psites.items()):
        if n <= 0x60:
            print(f"  small proc 0x{va:08X} len {n} {name} [{mod}] {kind}: sites {len(v)}, cores "
                  + "+".join(sorted(set(core(tp) for _, tp in v))))
    for f in sorted(funcs, key=lambda f: f["va"]):
        if f["va"] in EIGHT:
            pva = pub.get(f["name"])
            hit = [k for k in psites if k[0] == pva]
            pcores = "+".join(sorted(set(core(tp) for _, tp in psites[hit[0]]))) if hit else "-"
            print(f"  row 0x{f['va']:08X} {f['name'].split('@@')[0]}: proto 0x{pva or 0:08X} "
                  f"sites proto {len(psites[hit[0]]) if hit else 0} retail {len(f['sites'])}; "
                  f"cores proto {pcores} retail {f['cores']}")
    if scratch:
        scratch.mkdir(parents=True, exist_ok=True)
        with open(scratch / "asm_sqrt_rows.tsv", "w", encoding="utf-8") as fh:
            for f in sorted(funcs, key=lambda f: f["va"]):
                fh.write(f"0x{f['va']:08X}\t{f['size']}\t{f['name']}\t{f['matched']}\t{f['lane']}\t{f['bucket']}\t"
                         f"{len(f['sites'])}\t{f['cores']}\t{f['note']}\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
