"""9.1 T5.c1 rows freed by T4's pin pass (593fce05b) and the named-lane recount (read-only on every input); prints counts.

§1 named lane: pool at T3 (docs/matching/next_candidates.md `## Named lane` tables at 93a1cc61f, git show) vs now
(candidates.compute() + named_lane). Added rows by cause: K43 pin (VA in K43); route name (the VA's own symbols*.txt
line new in 593fce05b); unit release (its unit's `delink` changed in 593fce05b's units.toml). Left rows by why. Pass/fail
flips. New func VAs (symbols*.txt func lines now, VA absent at T3) by named-lane reason.
§2 C0508 score: held rows of naming_levers --needs (needs_compute in-process; pool_buckets.md must be current: run
`PY tools/pool_buckets.py` first) whose every need is a VA with a live line in symbols.txt, symbols_pin.txt or
pin_hand.txt (named in full); freed by T4 = at least one need VA has such a line new in 593fce05b vs 593fce05b^.
List exit: needs.md `## Rows` at 593fce05b^ vs held now, attributed by matched_set.toml at 593fce05b^ and now.
§3 per freed row: draft = a `// FUNCTION: USA 0x<VA8>` marker in src/ guarded by `#ifdef NON_MATCHING` (the guard within
the marker's comment run below it, or the marker inside the guard; a guard whose first `// best:` says `not drafted`
is not a draft), a draft kept in a stop pack README (docs/evidence/**/stop_packs*/*.md, C0053), or a ledger row
(match_one.load_ledger(), by VA or symbol). Kinds as docs/evidence/gen9/named_lane_9.1.py KINDS.
Names, VAs, sizes, counts only (D46). Exit 1: a sum fails or an input contract breaks. `--write` writes freed_rows_9.1.md.
usage: freed_rows_9.1.py [--write]
"""
import argparse
import bisect
import importlib.util
import re
import subprocess
import sys
import tomllib
from collections import Counter
from pathlib import Path

REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "build.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import build  # noqa: E402
import candidates  # noqa: E402
import match_one  # noqa: E402
import naming_levers  # noqa: E402

OUT_MD = Path(__file__).with_suffix(".md")
T3, T4 = "93a1cc61f", "593fce05b"
K43 = {0x001276EA, 0x00051F8C, 0x00100618}
CARRIERS = {0x00107F5C, 0x00107FBF, 0x00127519}
SYMS = ("config/retail/symbols.txt", "config/retail/symbols_pin.txt")
PINS = SYMS + ("config/pin_hand.txt",)
NC = "docs/matching/next_candidates.md"
VA_RE = re.compile(r"^0x[0-9A-Fa-f]{8}$")
NEEDS_ROW = re.compile(r"^- ([pn]) (0x[0-9A-F]{8}) (.*?) `([^`]*)` (\d+) \| (.*)$")
MARK = re.compile(r"^\s*// FUNCTION: USA (0x[0-9A-Fa-f]{8})\b")
GUARD = "#ifdef NON_MATCHING"


def load_kinds():
    spec = importlib.util.spec_from_file_location("named_lane_91", REPO / "docs/evidence/gen9/named_lane_9.1.py")
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m.KINDS, m.kind_of


def git(*a):
    p = subprocess.run(["git", "-C", str(REPO), *a], capture_output=True, text=True, encoding="utf-8")
    if p.returncode:
        sys.exit(f"git {' '.join(a)}: rc {p.returncode}: {p.stderr.strip()[-300:]}")
    return p.stdout


def now(p):
    return (REPO / p).read_text(encoding="utf-8")


def func_vas(text):
    """symbols*.txt text -> {va} of func rows (as candidates.load_symbols: va kind size name source status)."""
    out = set()
    for ln in text.splitlines():
        f = ln.split()
        if len(f) >= 6 and not ln.startswith("#") and f[1] == "func":
            out.add(int(f[0], 16))
    return out


def live_lines(get, paths):
    """{va: {line}} of live (non-#) lines whose first token is a VA, over paths at one revision."""
    out = {}
    for p in paths:
        for ln in get(p).splitlines():
            t = ln.split(None, 1)
            if t and VA_RE.match(t[0]):
                out.setdefault(int(t[0], 16), set()).add(ln.rstrip())
    return out


def nc_named(text):
    """next_candidates.md text -> ({va: (name, pass)}, stated pool) from `## Named lane` tables."""
    rows, sec, sub, pool = {}, None, None, None
    for ln in text.splitlines():
        if ln.startswith("## "):
            sec, sub = ln[3:].strip(), None
        elif ln.startswith("### "):
            sub = ln[4:].strip()
        elif sec and sec.startswith("Named lane"):
            m = re.search(r" Pool (\d+)\.$", ln)
            if ln.startswith("- Named rows") and m:
                pool = int(m.group(1))
            if sub in ("Named passing rows", "Named failing rows (rank order)") and ln.startswith("| ") \
                    and not ln.startswith(("| rank", "|---")):
                c = [x.strip() for x in re.split(r"(?<!\\)\|", ln)[1:-1]]
                if not re.fullmatch(r"\d+", c[0]):
                    continue
                rows[int(c[1], 16)] = (c[3].replace("\\|", "|"), sub.startswith("Named passing"))
    return rows, pool


def matched(text):
    return {int(f["va"], 16) if isinstance(f["va"], str) else f["va"]
            for f in tomllib.loads(text).get("function", [])}


def units_delink(text):
    return {u["name"]: u.get("delink") for u in tomllib.loads(text)["unit"]}


def src_drafts():
    """-> ({va: [(rel path, line)]} guarded drafts, {va: [(rel, line)]} guards marked `not drafted`, {va: [(rel, line)]}
    unguarded markers: compiled code, not a draft by this page's rule)."""
    drafts, nd, ung = {}, {}, {}
    for p in sorted((REPO / "src").rglob("*")):
        if not p.is_file() or p.suffix.lower() not in (".c", ".cpp", ".h", ".hpp", ".inl"):
            continue
        rel = p.relative_to(REPO).as_posix()
        lines = p.read_text(encoding="utf-8", errors="replace").splitlines()
        stack = []  # per #if level: True while inside an #ifdef NON_MATCHING branch

        def best_says_not(j):  # the guard at line j: its first `// best:` line within the next 3 lines
            for k in lines[j + 1:j + 4]:
                if k.strip().startswith("// best:"):
                    return "not drafted" in k
            return False
        for i, ln in enumerate(lines):
            s = ln.strip()
            if s.startswith(("#if", "#ifdef", "#ifndef")):
                stack.append(s == GUARD)
            elif s.startswith(("#else", "#elif")) and stack:
                stack[-1] = False
            elif s.startswith("#endif") and stack:
                stack.pop()
            m = MARK.match(ln)
            if not m:
                continue
            va = int(m.group(1), 16)
            gj = None
            if any(stack):
                gj = i
            else:
                for j in range(i + 1, min(i + 6, len(lines))):
                    t = lines[j].strip()
                    if t == GUARD:
                        gj = j
                        break
                    if t and not t.startswith("//"):
                        break
            if gj is not None:
                (nd if gj != i and best_says_not(gj) else drafts).setdefault(va, []).append((rel, i + 1))
            else:
                ung.setdefault(va, []).append((rel, i + 1))
    return drafts, nd, ung


def pack_drafts():
    out = {}
    for p in sorted((REPO / "docs/evidence").glob("**/stop_packs*/*.md")):
        for i, ln in enumerate(p.read_text(encoding="utf-8").splitlines()):
            m = MARK.match(ln)
            if m:
                out.setdefault(int(m.group(1), 16), []).append((p.relative_to(REPO).as_posix(), i + 1))
    return out


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--write", action="store_true", help="write freed_rows_9.1.md beside this script")
    a = ap.parse_args(argv)
    candidates.ARGS = argparse.Namespace(config=None)
    stale = candidates.fresh()
    if stale:
        sys.exit("candidates.jsonl stale: " + "; ".join(stale) + " (run PY tools/candidates.py --write)")
    KINDS, kind_of = load_kinds()
    fails, md = [], []
    out = md.append

    # ---- §1 named lane recount
    print("PROGRESS: sections 1/3", flush=True)
    t3, t3_pool = nc_named(git("show", f"{T3}:{NC}"))
    if t3_pool is None or len(t3) != t3_pool:
        fails.append(f"T3 named tables {len(t3)} rows != stated pool {t3_pool}")
    res = candidates.compute()
    ctx, funcs = res["nmctx"], res["funcs"]
    _ex, npool, why = candidates.named_lane(**ctx)
    nrow = {r["va"]: r for r in res["named"]}
    if {p[1] for p in npool} != set(nrow):
        fails.append(f"named_lane pool {len(npool)} != compute() named rows {len(nrow)}")
    units, ustarts = ctx["units"], ctx["ustarts"]

    def unit_at(va):
        i = bisect.bisect_right(ustarts, va) - 1
        return units[i] if i >= 0 and units[i]["text_start"] <= va < units[i]["text_end"] else None

    def name_of(va):
        return (funcs.get(va) or {}).get("name") or "-"

    sl_pre = live_lines(lambda p: git("show", f"{T4}^:{p}"), SYMS)
    sl_t4 = live_lines(lambda p: git("show", f"{T4}:{p}"), SYMS)
    dl_pre = units_delink(git("show", f"{T4}^:config/retail/units.toml"))
    dl_t4 = units_delink(git("show", f"{T4}:config/retail/units.toml"))
    m_t3 = matched(git("show", f"{T3}:config/matched_set.toml"))
    m_now = matched(now("config/matched_set.toml"))

    def cause(va):
        u = unit_at(va)
        if va in K43:
            return "K43 pin"
        if sl_t4.get(va, set()) - sl_pre.get(va, set()):
            return "route name"
        if u and dl_pre.get(u["name"]) != dl_t4.get(u["name"]):
            return "unit release"
        return "unattributed"

    def left_why(va):
        if va not in funcs:
            return "no symbols line"
        w = why.get(va)
        return "to another lane" if w == "in lane" else f"excluded: {w}" if w else "unattributed"

    added = sorted(set(nrow) - set(t3))
    left = sorted(set(t3) - set(nrow))
    ac = Counter(cause(va) for va in added)
    lc = Counter(left_why(va) for va in left)
    flips = [(va, t3[va][1], nrow[va]["pass"]) for va in sorted(set(t3) & set(nrow)) if t3[va][1] != nrow[va]["pass"]]
    new_m = sorted(va for va in set(t3) & set(nrow) if va in m_now and va not in m_t3)
    if len(t3) + len(added) - len(left) != len(nrow):
        fails.append(f"recount: {len(t3)} + {len(added)} - {len(left)} != {len(nrow)}")
    if sum(ac.values()) != len(added) or ac["unattributed"]:
        fails.append(f"added causes {dict(ac)} do not sum to {len(added)} or leave rows unattributed")
    if sum(lc.values()) != len(left) or lc["unattributed"]:
        fails.append(f"left reasons {dict(lc)} do not sum to {len(left)} or leave rows unattributed")
    old_f = set()
    for p in SYMS:
        old_f |= func_vas(git("show", f"{T3}:{p}"))
    cur_f = set()
    for p in SYMS:
        cur_f |= func_vas(now(p))
    newf = sorted(cur_f - old_f)
    nfr = {va: ("pool" if va in nrow else why.get(va, "not in compute() funcs")) for va in newf}
    nfc = Counter(nfr.values())
    if sum(nfc.values()) != len(newf):
        fails.append("new func VA reasons do not sum")
    out("# 9.1 T5 rows freed by T4's pin pass; named-lane recount\n")
    out(f"Generated by `PY docs/evidence/gen9/freed_rows_9.1.py --write` (read-only). T3 = {T3}, T4 = {T4} "
        f"(pin pass). Names, VAs, sizes, counts only (D46).\n")
    out("## §1 Named lane recount\n")
    out(f"- Pool: T3 {len(t3)} (stated {t3_pool}) -> now {len(nrow)}: added {len(added)}, left {len(left)}; "
        f"{len(t3)} + {len(added)} - {len(left)} = {len(t3) + len(added) - len(left)}.")
    out("- Added by cause: " + (", ".join(f"{k} {v}" for k, v in sorted(ac.items())) or "none") + ".")
    for va in added:
        out(f"  - 0x{va:08X} {name_of(va)} | {nrow[va]['size'] if 'size' in nrow[va] else funcs[va]['size']} | "
            f"{cause(va)} | {'pass' if nrow[va]['pass'] else 'fail'}")
    out("- Left by reason: " + (", ".join(f"{k} {v}" for k, v in sorted(lc.items())) or "none") + ".")
    for va in left:
        out(f"  - 0x{va:08X} {t3[va][0]} | {left_why(va)}" + (" | matched since T3" if va in m_now else ""))
    out(f"- Pass/fail flips (rows in both): {len(flips)}.")
    for va, was, is_ in flips:
        out(f"  - 0x{va:08X} {name_of(va)}: {'pass' if was else 'fail'} -> {'pass' if is_ else 'fail'}")
    out(f"- Rows in both matched since T3 (matched_set.toml): {len(new_m)}"
        + ("" if not new_m else ": " + ", ".join(f"0x{v:08X}" for v in new_m)) + ".")
    out(f"- New func VAs in symbols*.txt since T3: {len(newf)}; by named-lane reason: "
        + ", ".join(f"{k} {v}" for k, v in sorted(nfc.items())) + ".")
    for va in newf:
        out(f"  - 0x{va:08X} {name_of(va)} | {nfr[va]}")
    print(f"named: T3 {len(t3)} -> now {len(nrow)}; added {len(added)} {dict(ac)}; left {len(left)} {dict(lc)}; "
          f"flips {len(flips)}; new func VAs {len(newf)} {dict(nfc)}")

    # ---- §2 C0508 score
    print("PROGRESS: sections 2/3", flush=True)
    nctx = naming_levers.build()
    N = naming_levers.needs_compute(nctx)
    if N["bad"]:
        fails += [f"needs: {b} (run PY tools/pool_buckets.py)" for b in N["bad"]]
    held = {r["va"]: (r, nd) for r, nd in N["held"]}
    if len(held) != len(N["held"]):
        fails.append("needs: a VA held twice (identical and near)")
    pl_now = live_lines(now, PINS)
    pl_t4 = live_lines(lambda p: git("show", f"{T4}:{p}"), PINS)
    pl_pre = live_lines(lambda p: git("show", f"{T4}^:{p}"), PINS)
    fresh = {va for va, ls in pl_t4.items() if ls - pl_pre.get(va, set())}

    def full(nd):
        return bool(nd) and all(k[0] == "va" and k[1] in pl_now for k in nd)
    tot = sorted(va for va, (_r, nd) in held.items() if full(nd))
    freed = [va for va in tot if any(k[1] in fresh for k in held[va][1])]
    pre_rows = {}
    for ln in git("show", f"{T4}^:docs/matching/needs.md").splitlines():
        m = NEEDS_ROW.match(ln)
        if m:
            pre_rows[int(m[2], 16)] = (m[1], m[3], int(m[5]))
    if not pre_rows:
        fails.append(f"needs.md at {T4}^: no rows parsed")
    m_pre = matched(git("show", f"{T4}^:config/matched_set.toml"))
    exits = sorted(set(pre_rows) - set(held))
    entered = sorted(set(held) - set(pre_rows))

    def exit_why(va):
        if va in m_now and va not in m_pre:
            return "matched since T4^"
        if va in m_pre:
            return "matched at T4^"
        return "needs cleared or lane moved"
    ec = Counter(exit_why(va) for va in exits)
    out("\n## §2 C0508 score (held rows named in full)\n")
    out(f"- Held now (naming_levers needs_compute): {len(held)} (identical {N['got'][0]}, near {N['got'][1]}; "
        f"pool_buckets.md {N['want'][0]} + {N['want'][1]}).")
    out(f"- Named in full now (every need a VA with a live line in symbols.txt, symbols_pin.txt or pin_hand.txt; "
        f"symbols.txt's proto-pdb lines included): {len(tot)} rows.")
    out(f"- Freed by T4 (at least one need VA with a line new in {T4} vs {T4}^, marked `+`): {len(freed)} rows, "
        f"{sum(held[v][0]['size'] for v in freed)} B.")
    for va in freed:
        r, nd = held[va]
        ks = "; ".join(f"0x{k[1]:08X}" + ("+" if k[1] in fresh else "") for k in sorted(nd))
        out(f"  - 0x{va:08X} {r['pop']} {name_of(va)} `{r['bucket']}` {r['size']} | {ks}")
    part = [va for va, (_r, nd) in held.items() if any(k[0] == "va" and k[1] in fresh for k in nd)]
    out(f"- Held rows with at least one need VA newly lined in {T4} (named in full or not): {len(part)}; "
        f"not in full: {len(part) - len(freed)}.")
    out(f"- List exit (needs.md `## Rows` at {T4}^ {len(pre_rows)} rows, held now {len(held)}): exited {len(exits)}"
        + (" (" + ", ".join(f"{k} {v}" for k, v in sorted(ec.items())) + ")" if exits else "")
        + f", newly held {len(entered)}.")
    for va in exits:
        out(f"  - exited 0x{va:08X} {pre_rows[va][1]} {pre_rows[va][2]} | {exit_why(va)}")
    for va in entered:
        r, nd = held[va]
        out(f"  - entered 0x{va:08X} {r['pop']} {name_of(va)} {r['size']} | "
            + "; ".join(naming_levers.key_str(k) for k in sorted(nd, key=str)))
    if sum(ec.values()) != len(exits) or len(pre_rows) - len(exits) + len(entered) != len(held):
        fails.append(f"list exit: {len(pre_rows)} - {len(exits)} + {len(entered)} != {len(held)}")
    print(f"needs: held {len(held)}; in full {len(tot)}; freed by T4 {len(freed)}; list exit {len(exits)} "
          f"{dict(ec)}; entered {len(entered)}")

    # ---- §3 drafts of the freed rows
    print("PROGRESS: sections 3/3", flush=True)
    sd, snd, sung = src_drafts()
    pk = pack_drafts()
    ledger = match_one.load_ledger()
    srcs = {p.relative_to(REPO / "src").as_posix().lower(): p.relative_to(REPO).as_posix()
            for p in (REPO / "src").rglob("*") if p.is_file()}

    def unit_src(va):
        u = unit_at(va)
        p = build.unit_path(u) if u else None
        return srcs.get(p, f"(no file: {p})" if p else "-") if u else "-"

    def draft(va):
        ks = []
        if va in sd:
            ks.append("src " + ", ".join(f"{f}:{n}" for f, n in sd[va]))
        if va in pk:
            ks.append("stop pack " + ", ".join(f"{f}:{n}" for f, n in pk[va]))
        n = sum(1 for r in ledger if r.get("va") == f"0x{va:08X}" or r.get("symbol") == name_of(va))
        if n:
            ks.append(f"ledger {n} rows")
        return ks
    rerun, carried, nodraft = [], [], []
    for va in freed:
        d = draft(va)
        (carried if va in CARRIERS else rerun if d else nodraft).append((va, d))
    kc = Counter()
    out("\n## §3 Drafts of the freed rows\n")
    out("Draft: `// FUNCTION: USA 0x<VA8>` in src/ guarded by `#ifdef NON_MATCHING` (a guard whose `// best:` says "
        "`not drafted` is not a draft), a draft kept in a stop pack README (C0053), or a match_one ledger row.\n")
    out(f"### Re-run list (drafted, carriers excluded): {len(rerun)}\n")
    for va, d in rerun:
        out(f"- 0x{va:08X} {name_of(va)} | {unit_src(va)} | {'; '.join(d)}")
    out(f"\n### Carriers (excluded from the re-run list): {len(carried)}\n")
    for va, d in carried:
        ug = "; src marker unguarded " + ", ".join(f"{f}:{n}" for f, n in sung[va]) if va in sung else ""
        out(f"- 0x{va:08X} {name_of(va)} | {unit_src(va)} | {'; '.join(d) or 'no draft'}{ug}")
    for va in sorted(CARRIERS - {v for v, _d in carried}):
        out(f"- 0x{va:08X} {name_of(va)}: not a freed row")
    out(f"\n### No draft, by kind (for 9.2 and 9.3): {len(nodraft)}\n")
    by = {k: [] for k in KINDS}
    for va, _d in nodraft:
        u = unit_at(va)
        k = kind_of(name_of(va), u["name"] if u else None)
        by[k].append(va)
        kc[k] += 1
    for k in KINDS:
        if by[k]:
            out(f"- {k} {len(by[k])}")
            for va in by[k]:
                note = " (src guard says not drafted: " + ", ".join(f"{f}:{n}" for f, n in snd[va]) + ")" \
                    if va in snd else ""
                out(f"  - 0x{va:08X} {name_of(va)} {held[va][0]['size']} | {unit_src(va)}{note}")
    if len(rerun) + len(carried) + len(nodraft) != len(freed) or sum(kc.values()) != len(nodraft):
        fails.append("§3: re-run + carriers + no-draft != freed, or kinds do not sum")
    print(f"drafts: freed {len(freed)} = re-run {len(rerun)} + carriers {len(carried)} + no draft {len(nodraft)} "
          f"{dict(kc)}")

    for f in fails:
        print("FAIL", f)
    out("\n## Checks\n")
    out("- " + ("all sums hold" if not fails else "FAIL: " + "; ".join(fails)))
    if a.write:
        OUT_MD.write_text("\n".join(md) + "\n", encoding="utf-8", newline="\n")
        print("wrote", OUT_MD.relative_to(REPO).as_posix())
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
