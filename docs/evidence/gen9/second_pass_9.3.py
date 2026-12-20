"""9.3 T8.c1 second-pass census: unmatched rows whose recorded blocker no longer holds (read-only on every input).

Universe U: rows (VAs) not in config/matched_set.toml at HEAD that carry a recorded blocker:
  (i) a guarded `// FUNCTION: USA` block's `// best:` line (a stale-guard sweep results.jsonl, --sweep);
  (ii) the row's latest match_one.load_ledger() `attempt` has rc != 0;
  (iii) a held row of naming_levers needs (needs_compute in-process; pool_buckets.md must be current).
"Blocker then" = that text. Base B = 79bc0137d (9.1 approval), compared with HEAD (git show; working tree for HEAD).
Freed = at least one trigger fires:
  P a VA or symbol the blocker names (needs VAs; 0x VAs of 5-8 hex digits and symbol names in the blocker text; the row's
    own VA) gained or changed a live line in config/retail/symbols_pin.txt, config/pin_hand.txt or
    config/retail/symbols.txt (a HEAD line absent at B);
  U the row's unit (config/retail/units.toml text range at HEAD) has an opt, delink or kind line that differs from B;
  R the sweep class is flip-new or better, or the blocker cites a since-amended wall: D45 __asm in Vector3::ApproxLength
    (-> D165), __forceinline (-> D166), K39 static/.bss/.data/vsize relink (-> T6) (regexes WALLS below);
  T tools/same_code.py's index lists an identical or near twin matched at HEAD and not matched at B.
Excluded (counted and named, before triggers): >= 20 ledger attempts (by VA or symbol) AND a stop pack for the row
  (its VA in a file under docs/evidence/**/stop_packs*/, C0053).
Held = in U, not excluded, no trigger fires. Names, VAs, sizes, counts only (D46).
Exit 1: a sum fails or an input contract breaks. `--write` writes second_pass_9.3.md beside this script.
usage: second_pass_9.3.py --sweep <results.jsonl> [--write]
"""
import argparse
import json
import re
import subprocess
import sys
import tomllib
from collections import Counter
from pathlib import Path

REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "build.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import build  # noqa: E402
import match_one  # noqa: E402
import naming_levers  # noqa: E402

OUT_MD = Path(__file__).with_suffix(".md")
B = "79bc0137d"
SYMS = ("config/retail/symbols.txt", "config/retail/symbols_pin.txt")
PINS = ("config/retail/symbols_pin.txt", "config/pin_hand.txt", "config/retail/symbols.txt")
NAME_FIELD = {"config/retail/symbols.txt": 3, "config/retail/symbols_pin.txt": 3, "config/pin_hand.txt": 1}
UNIT_KEYS = ("opt", "delink", "kind")
VA_RE = re.compile(r"^0x[0-9A-Fa-f]{8}$")
TEXT_VA = re.compile(r"\b0x([0-9A-Fa-f]{5,8})\b")
NAME_CH = r"[A-Za-z0-9_?@$]"
WALLS = (
    ("D165", re.compile(r"ApproxLength|inline[- ]asm sqrt|rsqrtss|(length|distance|radius)s? (is|are) (an )?inline-asm"),
     re.compile(r"ApproxNormalize"), "D165 admits the pinned core-A asm in Vector3::ApproxLength (amends D45)"),
    ("D166", re.compile(r"__forceinline"), None,
     "D166 allows __forceinline on Vector3::ApproxLength only (amends D116, D117)"),
    ("K39", re.compile(r"\bK39\b|relink.*(static|\.bss|\.data|vsize)|(static|\.bss|\.data|vsize).*relink"), None,
     "K39 relink admit of statics (9.3 T6)"),
)
STOP_PACKS = "docs/evidence/**/stop_packs*/**/*"
REBUILD_SWEEP = "PY docs/evidence/gen9/stale_guards_9.2.2.py --out .run/9.3/t8/sweepN --jobs 8"
PY = sys.executable


def git(*a):
    p = subprocess.run(["git", "-C", str(REPO), *a], capture_output=True, text=True, encoding="utf-8")
    if p.returncode:
        sys.exit(f"git {' '.join(a)}: rc {p.returncode}: {p.stderr.strip()[-300:]}")
    return p.stdout


def now(p):
    return (REPO / p).read_text(encoding="utf-8")


def at_b(p):
    return git("show", f"{B}:{p}")


def live_lines(get, paths):
    """{va: {(path, line)}} of live (non-#) lines whose first token is a VA, over paths at one revision."""
    out = {}
    for p in paths:
        for ln in get(p).splitlines():
            t = ln.split(None, 1)
            if t and VA_RE.match(t[0]):
                out.setdefault(int(t[0], 16), set()).add((p, ln.rstrip()))
    return out


def line_name(p, ln):
    f = ln.split()
    i = NAME_FIELD[p]
    return f[i] if len(f) > i else None


def matched(text):
    return {int(f["va"], 16) if isinstance(f["va"], str) else f["va"]
            for f in tomllib.loads(text).get("function", [])}


def units(text):
    return tomllib.loads(text)["unit"]


def trim(s, n=160):
    s = " ".join((s or "").split())
    return s if len(s) <= n else s[:n - 3] + "..."


def same_code_index():
    """Twins per row from derived/same_code/index.jsonl, after a query that rebuilds it when stale (--help)."""
    p = subprocess.run([PY, str(REPO / "tools/same_code.py"), "--summary"], capture_output=True, text=True,
                       encoding="utf-8", cwd=REPO)
    if p.returncode:
        sys.exit(f"same_code.py --summary: rc {p.returncode}: {(p.stdout + p.stderr).strip()[-400:]}")
    idx = REPO / "derived/same_code/index.jsonl"
    if not idx.is_file():
        sys.exit("derived/same_code/index.jsonl missing after same_code.py --summary (run PY tools/same_code.py --build)")
    out = {}
    for ln in idx.read_text(encoding="utf-8").splitlines():
        if ln.strip():
            r = json.loads(ln)
            va = int(r["va"], 16) if isinstance(r["va"], str) else r["va"]
            out[va] = r
    return out


def pack_vas():
    out = {}
    for p in sorted(REPO.glob(STOP_PACKS)):
        if not p.is_file():
            continue
        rel = p.relative_to(REPO).as_posix()
        for m in re.finditer(r"0x([0-9A-Fa-f]{8})\b", p.read_text(encoding="utf-8", errors="replace")):
            out.setdefault(int(m.group(1), 16), set()).add(rel)
    return out


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--sweep", help="stale-guard sweep results.jsonl (rebuild: " + REBUILD_SWEEP + ")")
    ap.add_argument("--write", action="store_true", help="write second_pass_9.3.md beside this script")
    a = ap.parse_args(argv)
    if not a.sweep or not Path(a.sweep).is_file():
        sys.exit(f"--sweep results.jsonl missing ({a.sweep}); build one with: {REBUILD_SWEEP}")
    fails, md = [], []
    out = md.append

    print("PROGRESS: steps 1/4", flush=True)
    m_now, m_b = matched(now("config/matched_set.toml")), matched(at_b("config/matched_set.toml"))
    sweep = [json.loads(ln) for ln in Path(a.sweep).read_text(encoding="utf-8").splitlines() if ln.strip()]
    need_f = {"file", "line", "va", "best", "symbol", "cls"}  # helper records carry no objdiff/bytes figures
    bad = [r for r in sweep if not need_f <= set(r)]
    if bad:
        sys.exit(f"sweep: {len(bad)} records lack fields {sorted(need_f - set(bad[0]))}")
    src1, no_va = {}, 0
    for r in sorted(sweep, key=lambda r: (r["file"], r["line"])):
        if r["va"] is None:  # helper guards: no FUNCTION marker VA, no best line; not a row
            no_va += 1
        elif r["va"] not in m_now:
            src1.setdefault(r["va"], []).append(r)
    ledger = match_one.load_ledger()
    att = [r for r in ledger if r.get("kind") == "attempt"]
    last = {}
    for r in att:
        if r.get("va"):
            last[int(r["va"], 16)] = r
    src2 = {va: r for va, r in last.items() if int(r.get("rc") or 0) != 0 and va not in m_now}
    nctx = naming_levers.build()
    N = naming_levers.needs_compute(nctx)
    if N["bad"]:
        sys.exit("needs: " + "; ".join(N["bad"]) + " (run PY tools/pool_buckets.py)")
    src3 = {r["va"]: (r, nd) for r, nd in N["held"] if r["va"] not in m_now}
    U = sorted(set(src1) | set(src2) | set(src3))

    print("PROGRESS: steps 2/4", flush=True)
    pl_now, pl_b = live_lines(now, PINS), live_lines(at_b, PINS)
    gained = {va: sorted(ls - pl_b.get(va, set())) for va, ls in pl_now.items() if ls - pl_b.get(va, set())}
    gained_by_name = {}
    for va, ls in gained.items():
        for p, ln in ls:
            n = line_name(p, ln)
            if n and len(n) >= 6:
                gained_by_name.setdefault(n, []).append((va, p, ln))
    names = {}
    for p in SYMS:
        for ln in now(p).splitlines():
            f = ln.split()
            if len(f) >= 4 and VA_RE.match(f[0]) and f[1] == "func":
                names.setdefault(int(f[0], 16), f[3])
    u_now, u_b = units(now("config/retail/units.toml")), {u["name"]: u for u in units(at_b("config/retail/units.toml"))}
    spans = sorted((u["text_start"], u["text_end"], u) for u in u_now if "text_start" in u and "text_end" in u)
    srcs = {p.relative_to(REPO / "src").as_posix().lower(): p.relative_to(REPO / "src").as_posix()
            for p in (REPO / "src").rglob("*") if p.is_file()}

    def unit_at(va):
        for s, e, u in spans:
            if s <= va < e:
                return u
        return None

    print("PROGRESS: steps 3/4", flush=True)
    twins = same_code_index()
    packs = pack_vas()
    n_att = Counter()
    for r in att:
        if r.get("va"):
            n_att[int(r["va"], 16)] += 1
    att_by_sym = Counter(r.get("symbol") for r in att if not r.get("va"))

    def name_of(va):
        return names.get(va) or (src1[va][0]["symbol"] if va in src1 and src1[va][0]["symbol"] else None) \
            or (src2[va].get("symbol") if va in src2 else None) or "-"

    def blocker(va):
        parts = []
        if va in src1:
            parts.append("best: " + src1[va][0]["best"] + (f" (+{len(src1[va]) - 1} guards)" if len(src1[va]) > 1 else ""))
        if va in src2:
            r = src2[va]
            parts.append(f"ledger {r.get('phase')} {r.get('task')}: rc {r.get('rc')}, objdiff {r.get('objdiff')}, "
                         f"bytes {r.get('bytes')}")
        if va in src3:
            r, nd = src3[va]
            parts.append(f"needs {r['pop']} `{r['bucket']}`: "
                         + "; ".join(naming_levers.key_str(k) for k in sorted(nd, key=str)))
        return " | ".join(parts)

    def triggers(va):
        fired = {}
        text = " ".join((r["best"] or "") for r in src1.get(va, []))
        named = {va}
        if va in src3:
            named |= {k[1] for k in src3[va][1] if k[0] == "va"}
        named |= {int(m.group(1), 16) for m in TEXT_VA.finditer(text)}
        hits = [f"0x{v:08X} {p}: {trim(ln, 120)}" for v in sorted(named) for p, ln in gained.get(v, [])]
        for n, ls in gained_by_name.items():
            if re.search(f"(?<!{NAME_CH}){re.escape(n)}(?!{NAME_CH})", text):
                hits += [f"{n} 0x{v:08X} {p}: {trim(ln, 120)}" for v, p, ln in ls if v not in named]
        if hits:
            fired["P"] = sorted(set(hits))
        u = unit_at(va)
        if u:
            ub = u_b.get(u["name"])
            d = [f"{k} {ub.get(k) if ub else '(no unit at B)'!r} -> {u.get(k)!r}" for k in UNIT_KEYS
                 if ub is None or ub.get(k) != u.get(k)]
            if d:
                fired["U"] = [f"{u['name']}: " + "; ".join(d)]
        r_hits = [f"sweep {r['cls']} {r['file']}:{r['line']}: objdiff {r.get('base_objdiff')} -> {r.get('objdiff')}, "
                  f"bytes {r.get('base_bytes')} -> {r.get('bytes')}" for r in src1.get(va, []) if r["cls"] in ("flip-new", "better")]
        for wid, rx, nrx, what in WALLS:
            if rx.search(text) and not (nrx and nrx.search(text)):
                r_hits.append(f"cites the {wid} wall: {what}")
        if r_hits:
            fired["R"] = r_hits
        tw = twins.get(va)
        if tw:
            t_hits = [f"{kind} 0x{(t['va'] if isinstance(t['va'], int) else int(t['va'], 16)):08X} {t['symbol']}"
                      + (f" score {t['score']:.3f}" if kind == "near" else "")
                      for kind in ("identical", "near") for t in tw.get(kind, [])
                      if (t["va"] if isinstance(t["va"], int) else int(t["va"], 16)) in m_now
                      and (t["va"] if isinstance(t["va"], int) else int(t["va"], 16)) not in m_b]
            if t_hits:
                fired["T"] = t_hits
        return fired

    print("PROGRESS: steps 4/4", flush=True)
    freed, held, excl = {}, [], {}
    for va in U:
        na = n_att[va] + att_by_sym.get(name_of(va), 0)
        if na >= 20 and va in packs:
            excl[va] = (na, sorted(packs[va]), triggers(va))
            continue
        f = triggers(va)
        if f:
            freed[va] = f
        else:
            held.append(va)
    tc = Counter(t for f in freed.values() for t in f)
    if len(freed) + len(held) + len(excl) != len(U):
        fails.append(f"U {len(U)} != freed {len(freed)} + held {len(held)} + excluded {len(excl)}")
    per_src = {}
    for sid, s in (("i", src1), ("ii", src2), ("iii", src3)):
        c = (sum(v in freed for v in s), sum(v in held for v in s), sum(v in excl for v in s))
        per_src[sid] = (len(s), *c)
        if sum(c) != len(s):
            fails.append(f"source {sid}: {len(s)} != {' + '.join(map(str, c))}")
    if sum(tc.values()) != sum(len(f) for f in freed.values()) or any(not f for f in freed.values()):
        fails.append("trigger counts do not sum over the freed rows")
    if any(v in m_now for v in U):
        fails.append("a U row is in matched_set.toml at HEAD")

    def unit_file(va):
        if va in src1:
            return "src/" + src1[va][0]["file"]
        u = unit_at(va)
        p = build.unit_path(u) if u else None
        return ("src/" + srcs[p] if p in srcs else f"(no file: {p})") if p else "-"

    head = git("rev-parse", "--short=9", "HEAD").strip()
    out("# 9.3 T8 second pass: rows whose recorded blocker no longer holds\n")
    out(f"Generated by `PY docs/evidence/gen9/second_pass_9.3.py --sweep <results.jsonl> --write` (read-only). "
        f"B = {B} (9.1 approval), HEAD = {head} (working tree). Sweep: {len(sweep)} records, {no_va} without a VA "
        f"(helper guards, not rows), {len({r['va'] for r in sweep if r['va'] is not None})} distinct VAs. "
        f"Names, VAs, sizes, counts only (D46).\n")
    out("## Rule\n")
    out("```")
    out(__doc__.split("\n\n", 1)[1].split("Exit 1:")[0].rstrip())
    out("```\n")
    out("Wall regexes (on the sweep `// best:` text): " + "; ".join(
        f"{w} `{rx.pattern}`" + (f" not `{n.pattern}`" if n else "") for w, rx, n, _ in WALLS) + ".\n")
    out("## Counts\n")
    out(f"- U {len(U)} = freed {len(freed)} + held {len(held)} + excluded {len(excl)}.")
    for sid, lab in (("i", "sweep best line"), ("ii", "latest ledger attempt rc != 0"), ("iii", "needs held")):
        n, f, h, e = per_src[sid]
        out(f"- Source {sid} ({lab}): {n} = freed {f} + held {h} + excluded {e}.")
    out(f"- Overlap: rows in more than one source {sum(1 for v in U if (v in src1) + (v in src2) + (v in src3) > 1)}.")
    out("- Freed by trigger (a row may fire several): "
        + ", ".join(f"{t} {tc.get(t, 0)}" for t in "PURT") + f"; sum {sum(tc.values())}.")
    out(f"- Twin index: {len(twins)} unmatched rows; U rows not in it (T cannot fire) {sum(1 for v in U if v not in twins)}.")
    out("\n## Freed rows\n")
    out("One line per row: VA, symbol, unit file, triggers | blocker then | what changed now.\n")
    for va in sorted(freed):
        f = freed[va]
        chg = "; ".join(f"{t}: " + " / ".join(trim(x, 200) for x in f[t][:3]) + (f" (+{len(f[t]) - 3})" if len(f[t]) > 3 else "")
                        for t in "PURT" if t in f)
        out(f"- 0x{va:08X} {name_of(va)} | {unit_file(va)} | {','.join(t for t in 'PURT' if t in f)} | "
            f"{trim(blocker(va))} | {chg}")
    out(f"\n## Excluded rows (>= 20 attempts and a stop pack): {len(excl)}\n")
    for va in sorted(excl):
        na, ps, f = excl[va]
        out(f"- 0x{va:08X} {name_of(va)} | {unit_file(va)} | {na} attempts | {', '.join(ps)}"
            + (f" | triggers that would fire: {','.join(t for t in 'PURT' if t in f)}" if f else ""))
    out(f"\n## Held rows: {len(held)}\n")
    for sid, s in (("i", src1), ("ii", src2), ("iii", src3)):
        vs = [v for v in held if v in s]
        out(f"- source {sid} ({len(vs)}): " + (", ".join(f"0x{v:08X}" for v in vs) or "none"))
    for f in fails:
        print("FAIL", f)
    out("\n## Checks\n")
    out("- " + ("all sums hold" if not fails else "FAIL: " + "; ".join(fails)))
    print(f"U {len(U)} = freed {len(freed)} + held {len(held)} + excluded {len(excl)}; by trigger {dict(tc)}; "
          f"sources " + "; ".join(f"{k} {v}" for k, v in per_src.items()))
    if a.write:
        OUT_MD.write_text("\n".join(md) + "\n", encoding="utf-8", newline="\n")
        print("wrote", OUT_MD.relative_to(REPO).as_posix())
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
