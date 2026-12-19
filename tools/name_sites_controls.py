"""name_sites' --control bodies (6.3 T5: moved out of tools/name_sites.py, which loads this module lazily on --control).

Not a CLI: `PY tools/name_sites.py --control C` dispatches here; the controls, their printed text and exit codes are
name_sites' (see its docstring and docs/ops/tools.md "## name_sites"). `import name_sites` is the running module:
name_sites.main registers itself as sys.modules["name_sites"] before the import, so `name_sites.SYMS_PIN` (--pins) and
`name_sites.drop_disabled` (the disabled-apply mutation) are the live ones.
"""
import sys

if __name__ == "__main__":  # 9.2.1 T7: run as a script it used to exit 0 silently, read as a pass
    print("not a CLI: PY tools/name_sites.py --control <name>")
    sys.exit(2)

import bisect
import contextlib
import io
import re
import shutil
from collections import Counter, defaultdict

import byte_compare
import name_sites
import proto_map
from name_sites import (AMB_NEW_CTL, AMB_T11_CTL, CORR_ROUTES, CORR_SRC, FOLDS, FUNCS, SYMS, amb_pairs, amb_push_site,
                        amb_replant, amb_state, amb_verdict, apply_promote, apply_write, check, corr_replant,
                        corr_state, corr_text, derive, disabled_pins, load_jsonl, load_table, near_check, near_ctx,
                        near_rows, need, pin_line, promote_inputs, promote_route, route_one, safe, target, unit_of_va)


def real_ok(img, t, nm):
    """5.5 T5 (S6): `__real@<hex>` names the constant at t: the retail bytes there equal <hex> little-endian."""
    h = nm[len("__real@"):]
    if not (nm.startswith("__real@") and re.fullmatch(r"[0-9a-f]{8}|[0-9a-f]{16}", h)):
        return False
    b = bytes.fromhex(h)[::-1]
    return img.rbytes(t, len(b)) == b



def run_positive(img, pubs, procs, table, rows, plant=False):
    _c, _r, per_site, _p = derive(img, pubs, procs, table, rows, all_sites=True)
    proto_names, other, real = defaultdict(set), defaultdict(set), defaultdict(set)
    for va, _k, _sz, nm, src in table:
        (proto_names if src.startswith("proto-pdb") else other)[va].add(nm)
        if "+real-bytes" in src and nm.startswith("__real@"):
            real[va].add(nm)
    planted = None
    if plant:  # 5.5 T5 (S6) positive-planted: a second __real@ VA whose sites all agree gets another VA's name, in memory
        agree = defaultdict(set)
        for _r2, _s2, t, n in per_site:
            if t in real:
                agree[t].add(n in real[t] and n in proto_names[t])
        vas = [t for t in sorted(agree) if agree[t] == {True}]
        if len(vas) < 2:
            print("name_sites --control positive-planted: fewer than two agreeing __real@ VAs")
            return 0
        planted, wrong = vas[0], sorted(real[vas[1]])[0]
        proto_names[planted], real[planted] = {wrong}, {wrong}
    checked, bad, underived, others, others_agree = set(), [], 0, 0, 0
    for r, s, t, n in per_site:
        if t in proto_names:
            if n is None:
                underived += 1
            elif n in proto_names[t]:
                checked.add(t)
            else:
                pva = int(r["protoVA"], 16)
                bad.append((t, n, sorted(proto_names[t]), r["symbol"], s["off"],
                            target(img.pbytes(pva, r["size"]), pva, s["off"], s["kind"])))
        elif t in other:
            others += 1
            others_agree += n in other[t]
    # 3.4 T2: callee-moved: the proto site target pt is itself a proto_map identical row whose one target X != t
    # (the retail site calls another function than the proto's callee counterpart) -> excluded, counted, printed.
    ident = {}
    for fr in load_jsonl(need(FUNCS)):
        if fr["class"] == "identical" and len(fr["targetVAs"]) == 1:
            ident[int(fr["protoVA"], 16)] = int(fr["targetVAs"][0], 16)
    excluded, kept, constdiff = [], [], []
    for t, n, want, sym, off, pt in bad:
        x = ident.get(pt)
        if any(real_ok(img, t, m) for m in real[t] if m != n):  # 5.5 T5 (S6): byte-verified +real-bytes pin, other name
            constdiff.append((t, n, want, sym, off))
            continue
        (excluded if x is not None and x != t else kept).append((t, n, want, sym, off, pt, x))
    print(f"name_sites --control {'positive-planted' if plant else 'positive'}: {len(checked)} retail VAs checked "
          f"(proto-pdb names), {len(kept)} disagreement(s), {len(excluded)} excluded callee-moved, "
          f"{len(constdiff)} constant-differs, {underived} site(s) with no single public")
    print(f"  other sources (ghidra, xbsymdb, retail-disasm, ...): {others} site(s), {others_agree} agree (counted only)")
    for t, n, want, sym, off in sorted(set((a, b, tuple(c), d, e) for a, b, c, d, e in constdiff)):
        print(f"  CONSTANT-DIFFERS 0x{t:08X}: derived {n}, table +real-bytes pin {', '.join(want)} (site {sym} +0x{off:X})")
    for t, _n, _w, sym, off, pt, x in sorted(set((a, b, tuple(c), d, e, f, g) for a, b, c, d, e, f, g in excluded)):
        print(f"  EXCLUDED 0x{t:08X} callee-moved: proto 0x{pt:08X} -> identical 0x{x:08X} (site {sym} +0x{off:X})")
    for t, n, want, sym, off, _pt, _x in sorted(set((a, b, tuple(c), d, e, f, g) for a, b, c, d, e, f, g in kept))[:20]:
        print(f"  DISAGREE 0x{t:08X}: derived {n} != table {', '.join(want)} (site {sym} +0x{off:X})")
    if plant:
        hit = any(k[0] == planted for k in kept)
        print(f"  planted 0x{planted:08X} name {', '.join(sorted(real[planted]))}: "
              f"{'DISAGREE (caught)' if hit else 'NOT caught'}")
        return 1 if hit else 0
    return 1 if kept else 0


def run_planted(img, pubs, procs, table, rows):
    pick = next((r for r in sorted(rows, key=lambda r: r["va"]) if any(s["resolved"] is None for s in r["sites"])
                 and img.masked_equal(int(r["protoVA"], 16), r["va"], r["size"])), None)
    if pick is None:
        print("name_sites --control planted: no identical pool row with an unresolved site")
        return 1
    planted = dict(pick, protoVA=f"0x{int(pick['protoVA'], 16) + 0x10:08X}")
    rows = [planted if r is pick else r for r in rows]
    cands, residue, _ps, _pv = derive(img, pubs, procs, table, rows)
    mine = [x for x in residue if x["rowSymbol"] == pick["symbol"] and x["rowVA"] == f"0x{pick['va']:08X}"]
    nsites = sum(s["resolved"] is None for s in pick["sites"])
    derived = [c for c in cands if c[4] is planted]
    ok = len(mine) == nsites and all(x["reason"] == "proto-mismatch" for x in mine) and not derived
    print(f"name_sites --control planted: row {pick['symbol']} 0x{pick['va']:08X} protoVA {pick['protoVA']} -> "
          f"{planted['protoVA']}: {len(mine)}/{nsites} site(s) proto-mismatch, {len(derived)} derived -> "
          f"{'PASS' if ok else 'FAIL'}")
    return 0 if ok else 1



def run_planted_data(img, pubs):
    pins, acc = promote_inputs(with_promoted=True)
    ents, (byname, pub_vas, drecs) = promote_route(img, pubs, pins, acc)
    ok_e = [e for e in ents if e["verdict"] == "pass"]
    if not ok_e:
        print("name_sites --control planted-data: no passing pin")
        return 1
    A = ok_e[0]
    a = int(A["va"], 16)
    B = next((b for b in ok_e[1:] if b["size"] and img.pbytes(int(b["protoVA"], 16), b["size"]) != img.rbytes(a, b["size"])),
             None)
    if B is None:
        print("name_sites --control planted-data: no passing pin whose bytes differ at A")
        return 1
    e = route_one(img, pubs, byname, pub_vas, drecs, a, B["name"], acc)
    n = apply_promote([e], None)
    ok = e["verdict"] == "fail" and n == 0
    print(f"name_sites --control planted-data: VA {A['va']} ({safe(A['name'])}) planted name {safe(B['name'])}: "
          f"verdict {e['verdict']} {e['reason']}, {n} line(s) rewritten -> {'PASS' if ok else 'FAIL'}")
    return 0 if ok else 1


def run_planted_corr(bss=False):
    st, lines, cands = corr_state()
    cands = [c for c in cands if bss or c["kind"] != "bss"]  # 4.2 T8: --bss plants the bss bundle route too
    texts = {c["line"]: corr_text(c) for c in cands}
    by = corr_replant(st, lines, texts, "planted-base")
    good = [c for c in cands if not by[c["line"]]["fails"]]
    short = [r for r in CORR_ROUTES if sum(c["route"] == r for c in good) < 2]
    reopen = []  # 6.6 T16.c2 (C0452): promotion consumed the free rows; re-open promoted pairs in the copy only
    if short:
        src = {CORR_SRC[r]: r for r in short}
        for r in st.rows:
            route = src.get(f"{r.get('tag')} {r.get('status')}")  # promoted: tag + status == CORR_SRC[route]
            n, va = r["name"], r["va"]
            if route is None or n.startswith(("??_C@", "__real@")):
                continue
            if (route in ("func", "near")) != (r["kind"] == "func"):
                continue
            kind = ("func" if r["kind"] == "func" else "bss" if st.img.rbytes(va, 1) is None
                    else "vtable" if route == "slots" else "typeinfo" if n.startswith("__TI") else "global")
            if kind == "bss" and not bss:
                continue
            f = lines[r["line"] - 1].split()
            if len(f) < 4 or int(f[0], 16) != va or f[3] != n:
                continue
            reopen.append({"va": va, "name": n, "kind": kind, "route": route, "line": r["line"], "rk": r["kind"],
                           "size": None if f[2] == "-" else int(f[2], 16)})
        if reopen:
            rb = corr_replant(st, lines, {c["line"]: corr_text(c) for c in reopen}, "planted-reopen")
            by.update({c["line"]: rb[c["line"]] for c in reopen})
    plants = []
    for route in CORR_ROUTES:
        g = [c for c in good if c["route"] == route]
        if len(g) < 2 and route in short:
            g = [c for c in reopen if c["route"] == route and not by[c["line"]]["fails"]]
            if len(g) >= 2:
                print(f"  {route}: re-opened promoted pair 0x{g[0]['va']:08X} ({safe(g[0]['name'])}), "
                      f"0x{g[1]['va']:08X} ({safe(g[1]['name'])})")
        if len(g) < 2:
            print(f"  {route}: {len(g)} passing row(s), no pair planted")
            continue
        a, b = g[0], g[1]
        plants += [(a, b["name"]), (b, a["name"])]
    if not plants:
        print("name_sites --control planted-corr: no pair to plant -> FAIL")
        return 1
    for c, n in plants:
        texts[c["line"]] = corr_text(c, n)
    by = corr_replant(st, lines, texts, "planted", strict=False)
    leaks = 0
    for c, n in plants:
        r = by[c["line"]]
        leaks += not r["fails"]
        print(f"  {c['route']}: VA 0x{c['va']:08X} ({safe(c['name'])}) planted {safe(n)}: "
              + (";".join(r["fails"]) or "NOT REFUSED"))
    ok = leaks == 0
    print(f"name_sites --control planted-corr: {len(plants)} planted row(s), {leaks} not refused -> "
          f"{'PASS' if ok else 'FAIL'}")
    return 0 if ok else 1


def run_slotnames_planted():
    """9.2.2 T8.c2: --promote-class's slot-names stage, known answer. Tables passing +site-corr+slot-names (the site-corr
    ??_7 rows retagged, plus rows already so tagged); the first with a slot whose only accepted name is one pin row (no
    symbols.txt name of the slot target there) gets that row retagged site-corr in a copy: the table must fail
    route-slotnames:*. Writes nothing."""
    import pin_rows
    try:
        st = pin_rows.state()
        if name_sites.SYMS_PIN.resolve() != pin_rows.PIN.resolve():
            st = st.replant(name_sites.SYMS_PIN)
    except pin_rows.Refuse as e:
        raise name_sites.Refuse(f"pin_rows: {e}")
    lines = name_sites.SYMS_PIN.read_bytes().decode("utf-8").split("\n")
    src = name_sites.CLASS_SRC["slotnames"]
    texts = {}
    for r in st.rows:
        if (r["kind"] == "data" and r["status"] == "site-corr" and r["tag"] == "proto-pdb-public+site-corr"
                and r["name"].startswith("??_7")):
            f = lines[r["line"] - 1].split()
            if len(f) == 6 and int(f[0], 16) == r["va"] and f[3] == r["name"]:
                texts[r["line"]] = " ".join(f[:4] + [src])
    by = corr_replant(st, lines, texts, "slotnames-base") if texts else {}
    tables = [by[i] for i in texts if not by[i]["fails"]]
    tables += [r for r in st.rows if f"{r.get('tag')} {r.get('status')}" == src and not r["fails"]]
    print(f"  {len(tables)} passing slot-names table(s) ({len(texts)} site-corr ??_7 retagged)")
    plant = None
    for t in tables:
        for pv, rv in st.vt_slots(t["protos"][0], t["va"]) if len(t["protos"]) == 1 else ():
            want = set(st.pubs.get(pv, ()))
            want |= {pin_rows.undecorated(x) for x in want} - {None}
            if set(st.sy_va.get(rv, ())) & want:
                continue
            acc = [x for x in st.by_row_va.get(rv, ()) if x["name"] in want
                   and x["status"] in pin_rows.ACCEPTED_STATUS and not x["fails"]]
            f = lines[acc[0]["line"] - 1].split() if len(acc) == 1 else []
            if len(f) == 6 and int(f[0], 16) == rv and f[3] == acc[0]["name"] and acc[0]["line"] not in texts:
                plant = (t, acc[0], " ".join(f[:4] + ["proto-pdb-public+site-corr", "site-corr"]))
                break
        if plant:
            break
    if not plant:
        print("name_sites --control slotnames-planted: no table with a pin-row-only slot name to plant -> FAIL")
        return 1
    t, x, txt = plant
    by2 = corr_replant(st, lines, {**texts, x["line"]: txt}, "slotnames-planted", strict=False)
    why = [w for w in by2[t["line"]]["fails"] if w.startswith("route-slotnames:")]
    print(f"  table 0x{t['va']:08X} ({safe(t['name'])}): slot 0x{x['va']:08X} ({safe(x['name'])}) planted site-corr: "
          + (";".join(why) or "NOT REFUSED (fails: " + ";".join(by2[t["line"]]["fails"]) + ")"))
    ok = bool(why)
    print(f"name_sites --control slotnames-planted: {'PASS' if ok else 'FAIL'}")
    return 0 if ok else 1


NEAR_POS_FLOOR = 10  # 3.4 T2 ruling: near-positive needs >= 10 named (judged) rows


def run_near_positive(img, pubs, procs, unit, rows_path):
    """3.4 T2 --control near-positive: every identical candidates.jsonl row of the unit (done included) passes
    near_check(protoVA, va) with the row's symbol as N. 3.4 T2 ruling: tests judgeable rows only: named = pass with the
    row's symbol; no-caller = refused no-xref (no accepted caller, abstain); wrong = anything else. Exit 0 iff wrong 0
    and named >= NEAR_POS_FLOOR. T34.c1: refused = fail multi-public (near_check abstains on a multi-public proto VA,
    the C0451 ZipFileHandler rows); not judged, not wrong."""
    ctx = near_ctx(img, pubs, procs)
    rows = sorted((r for r in load_jsonl(need(rows_path)) if r["unit"] == unit and r.get("lane", "identical") ==
                   "identical"), key=lambda r: r["va"])
    k = Counter()
    for r in rows:
        c = near_check(ctx, int(r["protoVA"], 16), r["va"])
        ok = c["verdict"] == "pass" and c["name"] == r["symbol"]
        v = ("named" if ok else "no-caller" if c["verdict"] == "fail" and c["reason"] == "no-xref"
             else "refused" if c["verdict"] == "fail" and c["reason"] == "multi-public" else "wrong")  # T34.c1 refused
        k[v] += 1
        why = c["reason"] if c["verdict"] == "fail" else "pass" if ok else "name-differs"
        print(f"  {v.upper()} 0x{r['va']:08X} {r['symbol']}: {why}, sim {c['sim']}, agree {c['agree']}, "
              f"conflicts {c['conflicts']}")
    ok = k["wrong"] == 0 and k["named"] >= NEAR_POS_FLOOR
    print(f"name_sites --control near-positive --unit {unit}: {len(rows)} identical row(s): named {k['named']}, "
          f"no-caller {k['no-caller']}, refused {k['refused']}, wrong {k['wrong']} (judged {k['named'] + k['wrong']}, floor {NEAR_POS_FLOOR}) "
          f"-> {'PASS' if ok else 'FAIL'}")
    return 0 if ok else 1


def run_near_planted(img, pubs, procs, unit):
    """3.4 T2 --control near-planted: (1) swapped name (R2.protoVA, R1.va) of the unit's first two passing near rows;
    (2) decoy window: the first near row (VA order) whose proto_map decoy gap (gap + DECOY_SHIFT, wrap, first with
    candidates) has best_candidate >= THRESHOLD/100 -> (protoVA, decoy VA). Exit 0 iff both near_check verdicts fail."""
    ctx = near_ctx(img, pubs, procs)
    uof, _units = unit_of_va()
    rows = near_rows(ctx)
    ps = []
    for rva, pva, _r in rows:
        if uof(rva) == unit and near_check(ctx, pva, rva)["verdict"] == "pass":
            ps.append((rva, pva))
            if len(ps) == 2:
                break
    planted = []
    if len(ps) == 2:
        planted.append(("swapped name", ps[1][1], ps[0][0], None))
    else:
        print(f"  swapped name: {len(ps)} passing near row(s) in the unit, need 2")
    anchors, aprotos, ngaps, cache = ctx["anchors"], ctx["aprotos"], len(ctx["anchors"]) + 1, {}

    def gap(g):  # as proto_map.py gap(): tokens of each gap range from its start, candidate starts
        if g not in cache:
            out = []
            for a, b in proto_map.gap_ranges(anchors, g, ctx["secb"]):
                t, st, term, pad, _e = proto_map.tokens(img.rbytes(a, b - a) or b"", a, img.rlo, img.rhi)
                out.append((t, st, proto_map.candidate_starts(term, pad)))
            cache[g] = out
        return cache[g]

    def has_cand(g):
        return any(cands for _t, _s, cands in gap(g))
    for _rva, pva, _r in rows:
        g = bisect.bisect_left(aprotos, pva)
        dg = next((h % ngaps for h in range(g + proto_map.DECOY_SHIFT, g + proto_map.DECOY_SHIFT + ngaps)
                   if has_cand(h % ngaps)), None)
        if dg is None:
            continue
        ptok = proto_map.tokens(img.pbytes(pva, procs[pva]), pva, img.plo, img.phi)[0]
        dr, dva = proto_map.best_candidate(ptok, gap(dg))
        if dr is not None and dr >= proto_map.THRESHOLD / 100:
            planted.append(("decoy window", pva, dva, round(100.0 * dr, 2)))
            break
    else:
        print("  decoy window: no near row with a decoy best_candidate >= THRESHOLD")
    refused = 0
    for kind, pva, rva, dsim in planted:
        c = near_check(ctx, pva, rva)
        refused += c["verdict"] == "fail"
        print(f"  {kind}: proto 0x{pva:08X} ({c['name']}) -> retail 0x{rva:08X}: verdict {c['verdict']} {c['reason']}"
              f", sim {c['sim']}" + (f", decoy similarity {dsim}" if dsim is not None else ""))
    ok = len(planted) == 2 and refused == 2
    print(f"name_sites --control near-planted --unit {unit}: {refused} refused as expected of {len(planted)} "
          f"-> {'PASS' if ok else 'FAIL'}")
    return 0 if ok else 1


def run_near_callee_planted(img, pubs, procs):
    """4.2 T1 --control near-callee-planted (3.5 T7's missing control; near-planted never reaches the caller piece): wrong
    names on called functions, all near rows. Truth = a near row near_check passes (accepted callers agree on it).
    look-alike: another public of the row's proto gap at the row's VA; those that clear window and similarity must be
    refused by the caller piece alone. sibling: a different callee of the same accepted caller at the row's VA. forged:
    one conflicting caller injected in memory on each side. moved: every real site whose masked-equal caller's proto
    target public differs from the accepted names at the retail target (not a fold; `_X@4` and `X` are one name: library
    rows of symbols.txt are undecorated). forged agree: a caller claiming a look-alike at a VA that has a true caller.
    Exit 0 iff look-alike, sibling and forged are non-empty and every case is refused (look-alike at no-xref or
    xref-conflict; forged and forged agree at xref-conflict). Limit, by reading: a callee whose only accepted caller's
    retail target moved has nothing left to conflict with; `moved` counts how often that shape exists in the tree."""
    import candidates
    import symbol_statuses
    ctx = near_ctx(img, pubs, procs)
    folds = {int(e["retailVA"], 16) for e in load_jsonl(need(FOLDS))}
    aprotos = ctx["aprotos"]
    passing = [(rva, pva) for rva, pva, _r in near_rows(ctx) if near_check(ctx, pva, rva)["verdict"] == "pass"]
    pvas = sorted(p for p in procs if len(pubs.get(p, ())) == 1)
    by_caller = defaultdict(set)
    for pd, sites in ctx["by_pd"].items():
        for rd, cva in sites:
            by_caller[cva].add((pd, rd))
    k, leaks = Counter(), []

    def plant(kind, pva, rva, want=None):
        c = near_check(ctx, pva, rva)
        k[f"{kind} {c['reason']}"] += 1
        bad = c["verdict"] == "pass" or (want is not None and c["reason"] not in want)
        if bad:
            leaks.append(f"{kind}: proto 0x{pva:08X} ({safe(c['name'] or '-')}) -> retail 0x{rva:08X}: {c['verdict']} "
                         f"{c['reason']}, sim {c['sim']}, agree {c['agree']}, conflicts {c['conflicts']}")
        return c
    XREF = ("no-xref", "xref-conflict")
    n_look = n_sib = 0
    forged_at = None
    for rva, pva in passing:
        g = bisect.bisect_left(aprotos, pva)
        lo, hi = aprotos[g - 1] if g else 0, aprotos[g] if g < len(aprotos) else 1 << 32
        n = procs[pva]
        for w in pvas[bisect.bisect_right(pvas, lo):bisect.bisect_left(pvas, hi)]:
            if w == pva or not 0.4 * n <= procs[w] <= 2.5 * n:
                continue
            c = near_check(ctx, w, rva)
            if c["reason"] in ("similarity-below", "outside-window", "not-func"):
                k["look-alike screened"] += 1
                continue
            n_look += 1
            plant("look-alike", w, rva, XREF)
            if forged_at is None:
                forged_at = (w, rva, next(c for _pd, c in ctx["by_rd"][rva] if c != rva))
        for _pd, cva in ctx["by_rd"].get(rva, ()):
            for pd2, rd2 in sorted(by_caller[cva]):
                if pd2 != pva and rd2 != rva and len(pubs.get(pd2, ())) == 1:
                    n_sib += 1
                    plant("sibling", pd2, rva)
    forged = 0
    if passing:
        rva, pva = passing[0]
        cva = next(c for _rd, c in ctx["by_pd"][pva] if c != rva)
        for key, side, val in (("by_pd", pva, (rva + 0x10, cva)), ("by_rd", rva, (pva + 0x10, cva))):
            by = dict(ctx[key])
            by[side] = list(by.get(side, ())) + [val]
            c = near_check(dict(ctx, **{key: by}), pva, rva)
            forged += c["reason"] == "xref-conflict"
            print(f"  forged conflict {key}: proto 0x{pva:08X} -> retail 0x{rva:08X}: {c['verdict']} {c['reason']}, "
                  f"agree {c['agree']}, conflicts {c['conflicts']}")
    if forged_at:
        w, rva, cva = forged_at
        by = dict(ctx["by_pd"])
        by[w] = list(by.get(w, ())) + [(rva, cva)]
        c = near_check(dict(ctx, by_pd=by), w, rva)
        forged += c["reason"] == "xref-conflict"
        print(f"  forged agree: proto 0x{w:08X} -> retail 0x{rva:08X}: {c['verdict']} {c['reason']}, agree {c['agree']}, "
              f"conflicts {c['conflicts']}")

    def bare(n):
        return re.sub(r"@\d+$", "", n).lstrip("_")
    names = defaultdict(set)
    for tab, ok in ((SYMS, symbol_statuses.STATUSES), (name_sites.SYMS_PIN, candidates.PIN_STATUSES)):
        for ln in need(tab).read_text(encoding="utf-8").splitlines():
            if ln.strip() and not ln.startswith("#"):
                f = ln.split()
                if f[1] == "func" and f[-1] in ok:
                    names[int(f[0], 16)].add(bare(" ".join(f[3:-2])))
    agree, moved = 0, set()
    for pd, sites in ctx["by_pd"].items():
        ns = pubs.get(pd, set())
        for rd, _c in sites:
            if len(ns) != 1 or not names.get(rd):
                continue
            if bare(next(iter(ns))) in names[rd]:
                agree += 1
            elif rd in folds:
                k["moved fold-excluded"] += 1
            else:
                moved.add((pd, rd))
    for pd, rd in sorted(moved):
        plant("moved", pd, rd)
    for t in sorted(k):
        print(f"  {t}: {k[t]}")
    for ln in leaks[:40]:
        print(f"  LEAK {ln}")
    ok = n_look > 0 and n_sib > 0 and forged == 3 and not leaks
    print(f"name_sites --control near-callee-planted: {len(passing)} passing callee row(s); caller sites naming the "
          f"accepted name {agree}, moved {len(moved)}; planted look-alike {n_look}, sibling {n_sib}, forged {forged} of 3, "
          f"moved {len(moved)}; {len(leaks)} not refused -> {'PASS' if ok else 'FAIL'}")
    return 0 if ok else 1


@contextlib.contextmanager
def amb_unpinned(tab_va, tab_name, t):
    """T13.2: tab_va/tab_name without body t's names (in memory), restored on exit."""
    gone = set(tab_va.get(t, ()))
    for n in gone:
        tab_name[n].discard(t)
    tab_va.pop(t, None)
    try:
        yield gone
    finally:
        if gone:
            tab_va[t] = set(gone)
        for n in gone:
            tab_name[n].add(t)


def run_amb_control(img, pubs, procs, ctl):
    """5.3 T3 controls over the writer's chain (amb_verdict; pin_rows only for the positive): bracket-positive (the
    first bracket pair passing the chain, its lines kept by pin_rows), bracket-planted (a row body outside its bracket,
    inside its unit), bracket-ambiguous (a row with two bodies inside its bracket), fold-alias-planted (a fold-alias row
    at a sibling body its callers do not name; none: a body not among its hits), fold-k1-planted (a fold-k1 row at a
    hit other than its named body). Planted: exit 0 when refused ("failed as expected"), else DID NOT FAIL exit 1.
    T13.2.c3 k1-/D115-/D113-/caller-xref-planted: the class's first settled pair at a wrong body (one the rest of the
    chain passes when there is one); exit 0 only when refused class-<cls>."""
    S, tab_va, tab_name, pub_vas, uof = amb_state(img, pubs, procs)
    if ctl in AMB_T11_CTL:
        return amb_t11_control(S, procs, tab_va, tab_name, pub_vas, uof, ctl)
    if ctl == "bracket-own-dtor":  # T13.2: ??_GPropellerMain at 0x000A3EC9 (its dtor call is not ??1PropellerMain)
        t = 0x000A3EC9
        P = next((p for p in sorted(S.pubs) if any(n.startswith("??_GPropellerMain@@") for n in S.pubs[p])), None)
        if P is None:
            print(f"name_sites --control {ctl}: no ??_GPropellerMain public -> FAIL")
            return 1
        with amb_unpinned(tab_va, tab_name, t):
            r, _es = amb_verdict(S, procs, tab_va, tab_name, pub_vas, "bracket", P, t)
        print(f"name_sites --control {ctl}: 0x{P:08X} {sorted(S.pubs[P])[0][:60]} -> 0x{t:08X} (pin lines removed): "
              + (f"refused {r}: failed as expected" if r else "DID NOT FAIL"))
        return 0 if r else 1
    ent = sorted({t for _P, _r, es in S.A for t in es})
    plant = None
    free = lambda P, x: not tab_va.get(x) and not any(tab_name[n] for n in S.pubs.get(P, ()))  # noqa: E731
    # plants: P's publics not yet in the table and an unnamed plant body, so only the targeted check refuses
    if ctl == "bracket-positive":
        for P, t in amb_pairs(S, "bracket", uof):
            r, es = amb_verdict(S, procs, tab_va, tab_name, pub_vas, "bracket", P, t)
            if r is None:
                lines = [pin_line(e) for e in es]
                kept, drop = amb_replant(lines)
                ok = len(kept) == len(lines)
                print(f"name_sites --control bracket-positive: 0x{P:08X} -> 0x{t:08X} {len(lines)} line(s); pin_rows "
                      f"kept {len(kept)}{'' if ok else ' ' + str(sorted(set(drop.values())))} -> "
                      f"{'PASS' if ok else 'FAIL'}")
                return 0 if ok else 1
        print("name_sites --control bracket-positive: no bracket pair passes the chain -> FAIL")
        return 1
    if ctl in ("bracket-planted", "bracket-ambiguous"):
        cls = "bracket"
        for P in sorted(S.brk):
            b = S.brk[P]
            inw = sorted(x for x in S.eset.get(P, ()) if b[0] <= x < b[1] and b[2] <= x < b[3])
            if ctl == "bracket-planted" and len(inw) == 1 and S.pred[cls](S, P, inw[0]):
                t2 = next((x for x in sorted(S.eset[P]) if not b[0] <= x < b[1] and b[2] <= x < b[3]
                           and free(P, x)), None)
                if t2 is not None:
                    plant = (P, t2, f"body outside the bracket 0x{b[0]:08X}-0x{b[1]:08X}, inside the unit")
                    break
            if ctl == "bracket-ambiguous" and len(inw) >= 2 and free(P, inw[0]):
                plant = (P, inw[0], f"{len(inw)} bodies inside the bracket 0x{b[0]:08X}-0x{b[1]:08X}")
                break
    elif ctl == "fold-alias-planted":
        cls = "fold-alias"
        for P, t in amb_pairs(S, cls, uof):
            t2 = next((x for x in sorted(S.eset[P]) if x != t and free(P, x)), None)
            if t2 is not None:
                plant = (P, t2, f"sibling body of 0x{t:08X} its callers do not name")
                break
        if plant is None:
            for P, t in amb_pairs(S, cls, uof):
                t2 = next((x for x in ent if x not in S.rowt[P] and free(P, x)), None)
                if t2 is not None:
                    plant = (P, t2, f"body not among the row's hits (alias body 0x{t:08X})")
                    break
    elif ctl in AMB_NEW_CTL:  # T13.2.c3: the class's first settled pair fed a wrong body; only class-<cls> refuses
        cls = ctl[:-len("-planted")]
        with_rest = None  # prefer a wrong body the rest of the chain passes (class step skipped), else any free one
        for P, t in amb_pairs(S, cls, uof):
            pool = [x for x in sorted(S.rowt[P] | S.eset[P]) if x != t] + [x for x in ent if x not in S.rowt[P]]
            fr = [x for x in pool if free(P, x)]
            if not fr:
                continue
            sv = S.pred[cls]
            S.pred[cls] = lambda *_a: True
            try:
                with_rest = next((x for x in fr[:64] if amb_verdict(S, procs, tab_va, tab_name, pub_vas, cls, P, x)[0]
                                  is None), None)
            finally:
                S.pred[cls] = sv
            t2 = with_rest if with_rest is not None else fr[0]
            plant = (P, t2, f"wrong body for settled 0x{t:08X}"
                     + ("; rest of the chain passes it" if with_rest is not None else "; rest of the chain refuses it"))
            break
        if plant is not None:
            P, t2, what = plant
            r, _es = amb_verdict(S, procs, tab_va, tab_name, pub_vas, cls, P, t2)
            ok = r == f"class-{cls}"
            print(f"name_sites --control {ctl}: 0x{P:08X} {sorted(S.pubs.get(P, ('?',)))[0][:60]} -> 0x{t2:08X} "
                  f"({what}): " + (f"refused {r}: failed as expected" if ok else f"DID NOT FAIL (verdict {r or 'pass'})"))
            return 0 if ok else 1
    else:
        cls = "fold-k1"
        for P, t in amb_pairs(S, cls, uof):
            if not tab_va.get(t):
                continue
            sp = sorted(S.pubs.get(P, ()))  # a hit whose callee bytes pass: only the class check refuses it
            t2 = next((x for x in sorted(S.rowt[P]) if x != t and free(P, x) and sp
                       and check(S.img, procs, S.pubs, tab_va, pub_vas, x, sp[0], "func", P)[0]), None)
            if t2 is not None:
                plant = (P, t2, f"hit other than the named body 0x{t:08X}")
                break
    if plant is None:
        print(f"name_sites --control {ctl}: no plant found -> FAIL")
        return 1
    P, t2, what = plant
    r, _es = amb_verdict(S, procs, tab_va, tab_name, pub_vas, cls, P, t2)
    print(f"name_sites --control {ctl}: 0x{P:08X} {sorted(S.pubs.get(P, ()))[0][:60]} -> 0x{t2:08X} ({what}): "
          + (f"refused {r}: failed as expected" if r else "DID NOT FAIL"))
    return 0 if r else 1


def amb_t11_control(S, procs, tab_va, tab_name, pub_vas, uof, ctl):
    """T11.1.c1 controls over the writer's chain, exit 0 only when refused class-<cls>: registerme-planted (the first
    registerme pair's row at another settled RegisterMe body, i.e. a body with another class's literal, one the rest of
    the chain passes), abs-site-planted (the first abs-site pair's row, entry or D135, at another free hit of
    the row, else its body under another free row hitting it), push-start-planted (a D135 candidate whose push sites hold but whose
    pushed dest is no masked hit of the row)."""
    cls = "registerme" if ctl == "registerme-planted" else "abs-site"
    free = lambda P, x: not tab_va.get(x) and not any(tab_name[n] for n in S.pubs.get(P, ()))  # noqa: E731

    def rest_ok(P, x):  # the chain with the class step skipped
        sv = S.pred[cls]
        S.pred[cls] = lambda *_a: True
        try:
            return free(P, x) and amb_verdict(S, procs, tab_va, tab_name, pub_vas, cls, P, x)[0] is None
        finally:
            S.pred[cls] = sv

    @contextlib.contextmanager
    def reopened(vas, ent=None):  # T34.c1 fallback: names at vas unpinned, ent no Ghidra entry; in memory, never written
        with contextlib.ExitStack() as st:
            for v in sorted(vas):
                st.enter_context(amb_unpinned(tab_va, tab_name, v))
            had = ent is not None and ent in S.entries
            if had:
                S.entries.discard(ent)
            try:
                yield
            finally:
                if had:
                    S.entries.add(ent)

    own = lambda P: {v for n in S.pubs.get(P, ()) for v in tab_name[n]}  # noqa: E731  P's settled bodies

    def outs(P, x):  # T34.c1: x's named out-of-body dests for P's row (its own settled callees, e.g. creationFunc)
        n = procs.get(P)
        if not n or not S.img.masked_equal(P, x, n):
            return set()
        pb, rb = S.img.pbytes(P, n), S.img.rbytes(x, n)
        return {rd for o, _w, k in proto_map.mask_proc(pb, P, S.img.plo, S.img.phi)[0]
                for rd in (target(rb, x, o, k),) if not x <= rd < x + n and tab_va.get(rd)}

    plant, pairs = None, amb_pairs(S, cls, uof)
    ro = (set(), None)  # T34.c1: (VAs unpinned, entry dropped) when the plant came from the fallback
    if ctl == "registerme-planted":
        bodies = sorted({t for _P, t in S.rm_ok})
        for P, t in pairs:
            t2 = next((x for x in bodies if x != t and rest_ok(P, x)), None)
            if t2 is not None:
                plant = (P, t2, f"settled RegisterMe body of another class's literal; own body 0x{t:08X}")
                break
        if plant is None:  # T34.c1: every settled body named; re-open P's settled pair, the plant body and its callees
            for P, t in pairs:
                for x in bodies:
                    if x == t:
                        continue
                    vs = own(P) | {t, x} | outs(P, x)
                    with reopened(vs):
                        if rest_ok(P, x):
                            plant, ro = (P, x, f"settled RegisterMe body of another class's literal; own body "
                                                f"0x{t:08X}"), (vs, None)
                    if plant is not None:
                        break
                if plant is not None:
                    break
    elif ctl == "abs-site-planted":  # entry and D135 pairs: another hit of the row, else another row hitting t
        for P, t in pairs:
            t2 = next((x for x in sorted(S.eset.get(P, set()) | S.rowt.get(P, set())) if x != t and rest_ok(P, x)),
                      None)
            if t2 is not None:
                plant = (P, t2, f"wrong body, another hit of the row; pushed 0x{t:08X}")
                break
        if plant is None:
            for P, t in pairs:
                P2 = next((q for q, _r, _es in S.A if q != P and t in S.rowt.get(q, ())
                           and S.pubs.get(q) != S.pubs.get(P) and rest_ok(q, t)), None)
                if P2 is not None:
                    plant = (P2, t, f"wrong proto for body 0x{t:08X}; pushed by 0x{P:08X}'s site")
                    break
        if plant is None:  # T34.c1: every settled pair named; re-open P's settled pair and the plant body
            for P, t in pairs:
                for x in sorted(S.eset.get(P, set()) | S.rowt.get(P, set())):
                    if x == t:
                        continue
                    vs = own(P) | {x}
                    with reopened(vs):
                        if rest_ok(P, x):
                            plant, ro = (P, x, f"wrong body, another hit of the row; pushed 0x{t:08X}"), (vs, None)
                    if plant is not None:
                        break
                if plant is not None:
                    break
    else:
        for P, _r, _es in S.A:
            for t in sorted({rd for rd, _c in S.abs_pd.get(P, ())}):
                if amb_push_site(S, P, t) and S.img.match(P, t, S.rlen[P]) is None and rest_ok(P, t):
                    plant = (P, t, "pushed non-entry dest, no masked hit of the row")
                    break
            if plant is not None:
                break
        if plant is None:  # T34.c1: the T11 plant dest became a Ghidra entry; re-open it as a pushed non-entry dest
            for P, _r, _es in S.A:
                for t in sorted({rd for rd, _c in S.abs_pd.get(P, ())}):
                    if P not in S.rlen or S.img.match(P, t, S.rlen[P]) is not None:
                        continue
                    vs = own(P) | {t}
                    with reopened(vs, t):
                        if amb_push_site(S, P, t) and rest_ok(P, t):
                            plant, ro = (P, t, "pushed dest re-opened as non-entry, no masked hit of the row"), (vs, t)
                    if plant is not None:
                        break
                if plant is not None:
                    break
    if plant is None:
        pred = {"registerme-planted": "registerme pair x settled RegisterMe body, rest_ok",
                "abs-site-planted": "abs-site pair x another hit of the row (or another row hitting t), rest_ok",
                "push-start-planted": "amb_push_site and no img.match, rest_ok"}[ctl]
        print(f"name_sites --control {ctl}: no plant found by [{pred}] on live rows nor re-opened settled pairs -> FAIL")
        return 1
    P, t2, what = plant
    with reopened(*ro):
        r, _es = amb_verdict(S, procs, tab_va, tab_name, pub_vas, cls, P, t2)
    if ro[0]:
        what += "; re-opened in memory: unpinned " + ", ".join(f"0x{v:08X}" for v in sorted(ro[0])) + (
            f", entry 0x{ro[1]:08X} dropped" if ro[1] is not None else "")
    ok = r == f"class-{cls}"
    print(f"name_sites --control {ctl}: 0x{P:08X} {sorted(S.pubs.get(P, ('?',)))[0][:60]} -> 0x{t2:08X} ({what}): "
          + (f"refused {r}: failed as expected" if ok else f"DID NOT FAIL (verdict {r or 'pass'})"))
    return 0 if ok else 1


def run_disabled_control():
    """5.4 T1 --control disabled-apply over apply_write, on a scratch copy under .run/<phase>/ (deleted at the end; no
    replant): a live line X cut from a copy of symbols_pin.txt and proposed back with the DISABLED 0x000FEF28 line: X
    written, 0x000FEF28 dropped and reported; then with drop_disabled mutated off, refused rc 2 and the file unchanged.
    Exit 0 when all hold, else 1. (t4-replay, the 5.3 T4.c1 replay from git blobs, retired 6.3 T5.)"""
    ctl = "disabled-apply"
    tmp = byte_compare._phase_run_dir() / "name_sites_disabled"
    shutil.rmtree(tmp, ignore_errors=True)
    tmp.mkdir(parents=True)
    saved = name_sites.SYMS_PIN, name_sites.drop_disabled
    nc = lambda text: [ln for ln in text.splitlines() if ln.strip() and not ln.startswith("#")]  # noqa: E731
    va = lambda ln: int(ln.split()[0], 16)  # noqa: E731
    pins_of = lambda ls: [{"va": ln.split()[0]} for ln in ls]  # noqa: E731

    def run(lines):
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rc = apply_write(pins_of(lines), lines, None, replant=False)
        print("    | " + buf.getvalue().rstrip().replace("\n", "\n    | ") if buf.getvalue().strip() else "    | (no output)")
        return rc, buf.getvalue()
    try:
        ok = True
        dis = disabled_pins()
        F = (dis.get(0x000FEF28) or next(iter(dis.values())))[0]
        n_va = Counter(v for v, *_ in load_table())
        text = name_sites.SYMS_PIN.read_bytes().decode("utf-8")
        X = next(ln for ln in reversed(nc(text)) if n_va[va(ln)] == 1 and va(ln) not in dis)
        pre = "".join(ln + "\n" for ln in text.splitlines() if ln != X)
        name_sites.SYMS_PIN = tmp / "symbols_pin.txt"
        name_sites.SYMS_PIN.write_bytes(pre.encode("utf-8"))
        rc, out = run([X, F])
        got = nc(name_sites.SYMS_PIN.read_bytes().decode("utf-8"))
        good = rc == 0 and got == nc(pre) + [X] and f"dropped DISABLED VA(s): 0x{va(F):08X}" in out
        print(f"name_sites --control {ctl}: 0x{va(X):08X} + DISABLED 0x{va(F):08X}: rc {rc}, "
              + ("X written, DISABLED dropped and reported: passed as expected" if good else
                 f"DID NOT PASS (DISABLED written: {va(F) in {va(ln) for ln in got}})"))
        ok &= good
        name_sites.SYMS_PIN.write_bytes(pre.encode("utf-8"))
        name_sites.drop_disabled = lambda lines, pins=None: (lines, pins)  # the mutation: no drop
        rc, _out = run([X, F])
        same = name_sites.SYMS_PIN.read_bytes() == pre.encode("utf-8")
        print(f"name_sites --control {ctl} (drop mutated off): rc {rc}, file "
              f"{'unchanged' if same else 'written'}: " + ("refused: failed as expected" if rc == 2 and same
                                                             else "DID NOT FAIL"))
        ok &= rc == 2 and same
        return 0 if ok else 1
    finally:
        name_sites.SYMS_PIN, name_sites.drop_disabled = saved
        shutil.rmtree(tmp, ignore_errors=True)


def run_literal_content_planted(tool=None):
    """8.3 T9 (D161) --control literal-content-planted [--tool PATH]: the route module (tools/literal_content.py, or
    the copy at PATH: a mutant) over the real census C1 keys, then planted cases, each on a copy.copy() of the Route
    with one input replaced in memory, each refused by its own check: A (a strict key's string, its references and
    public seen at VA+1, not 4-aligned, byte before printable; every strict string is 4-aligned in place),
    B (the content copied to another referenced .rdata VA), C (a proto .rdata/.data copy at a 4-aligned item start),
    D (a second ??_C@ public with the bytes), mid-string (a 4-aligned target, byte before printable: held), a literal
    one byte off (one retail byte changed: no public, D), name at another VA (table), one name for two VAs, conflict
    key 0x001EF988 (refused), a strict float key (refused by kind alone), the backstop (pin_rows replant) on one name
    at two VAs; and one real strict string key proposed and admitted by the backstop. Scratch
    .run/<phase>/literal_content_ctl/ (removed). Exit 0 when all hold, else 1."""
    import copy
    import importlib.util
    from pathlib import Path
    ctl = "literal-content-planted"
    path = Path(tool).resolve() if tool else Path(name_sites.__file__).resolve().parent / "literal_content.py"
    if not path.is_file():
        raise name_sites.Refuse(f"--tool {tool}: not a file")
    spec = importlib.util.spec_from_file_location("literal_content_under_test", path)
    lc = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(lc)
    hx = lc.hx
    print(f"name_sites --control {ctl}: route module {path.name}")
    cen = lc.Census()
    route = lc.Route(cen.img, cen.x["byname"], load_table())
    J = route.judge(cen.ty)
    passes = lambda e: e["conds"] and all(v == "pass" for v in e["conds"].values())  # noqa: E731
    good = sorted(t for t, e in J.items() if e["ty"] == "string" and passes(e) and e["name"] and not e["why"]
                  and e["det"]["before"] == b"\0" and e["len"] >= 3)
    t0 = next(iter(good), None)
    t1 = next((t for t in good if t != t0), None)
    ta = next((t for t in good if t % 4 == 0), None)
    tf = next((t for t, e in sorted(J.items()) if e["ty"] in ("float4", "float8") and passes(e) and e["name"]
               and set(e["why"]) <= {f"kind:{e['ty']}"}), None)
    if None in (t0, t1, ta, tf):
        print(f"name_sites --control {ctl}: DID NOT RUN: no real strict key to plant on (t0 {hx(t0)}, t1 {hx(t1)}, "
              f"4-aligned {hx(ta)}, float {hx(tf)})")
        return 1
    n0, c0 = J[t0]["name"], route.content(t0, "string")
    n1, c1 = J[t1]["name"], route.content(t1, "string")

    def cp(patch=None):
        r = copy.copy(route)
        if patch:
            orig = route.rbytes

            def rb(va, n):
                b = orig(va, n)
                if b is None:
                    return b
                b = bytearray(b)
                for v, x in patch.items():
                    if va <= v < va + n:
                        b[v - va] = x
                return bytes(b)
            r.rbytes = rb
        return r

    plants = []  # (label, route copy, {key: type} judged, key checked, verdict wanted, own reason wanted or None)
    S = lambda *ts: {t: cen.ty.get(t) for t in ts}  # noqa: E731
    ts = t0 + 1
    r = cp()

    def rb(va, n):
        b = route.rbytes(va - 1, n)
        if b is None:
            return b
        b = bytearray(b)
        if va <= ts - 1 < va + n:
            b[ts - 1 - va] = 0x41
        return bytes(b)
    r.rbytes = rb
    r.refs = lambda t, f=route.refs: f(t0) if t == ts else f(t)
    r.referenced = lambda v, f=route.referenced: v != t0 and f(v)
    plants.append((f"A: {hx(t0)}'s string at +1, not 4-aligned, byte before printable", r, {ts: "string"}, ts,
                   "refuse", "A:fail"))
    r = cp()
    o = route.R.lo
    assert o + len(c0) < t0
    r.rbuf = c0 + route.rbuf[len(c0):]
    r.referenced = lambda v, f=route.referenced: v == o or f(v)
    plants.append((f"B: content also at referenced .rdata {hx(o)}", r, S(t0), t0, "refuse", "B:fail"))
    r = cp()
    sv, buf = route.pim[0]
    i = next(i for i in range((-sv) % 4, len(buf) - len(c0), 4) if not route.in_lit(sv + i))
    r.pim = [(sv, buf[:i] + c0 + buf[i + len(c0):])] + route.pim[1:]
    plants.append((f"C: proto copy at {hx(sv + i)}", r, S(t0), t0, "refuse", "C:fail"))
    r = cp()
    r.lit = defaultdict(set, route.lit)
    r.lit[c0] = route.lit[c0] | {"??_C@_0PLANTED@"}
    plants.append(("D: a second ??_C@ public with the bytes", r, S(t0), t0, "refuse", "D:fail"))
    plants.append(("mid-string: 4-aligned, byte before printable", cp({ta - 1: 0x41}), S(ta), ta, "hold", None))
    x = next(v for v in (c0[1] ^ 1, c0[1] ^ 2, c0[1] ^ 4) if v and v != c0[1])
    off = bytearray(c0)
    off[1] = x
    if bytes(off) in route.lit:
        print(f"name_sites --control {ctl}: DID NOT RUN: the one-byte-off content at {hx(t0)} has a public")
        return 1
    plants.append(("a literal one byte off (retail byte +1 changed)", cp({t0 + 1: x}), S(t0), t0, "refuse", "D:fail"))
    r = cp()
    r.tab = defaultdict(set, route.tab)
    r.tab[n0] = route.tab.get(n0, set()) | {t0 + 0x1000}
    plants.append((f"name already at another VA {hx(t0 + 0x1000)}", r, S(t0), t0, "refuse", "other-va"))
    r = cp()
    r.lit = defaultdict(set, route.lit)
    r.lit[c1] = {n0}
    plants.append((f"one name for two VAs (with {hx(t1)})", r, S(t0, t1), t0, "refuse", "two-vas"))
    plants.append((f"one name for two VAs (with {hx(t0)})", r, S(t0, t1), t1, "refuse", "two-vas"))
    plants.append(("conflict key (float4)", cp(), S(0x001EF988), 0x001EF988, "refuse", None))
    plants.append((f"strict {J[tf]['ty']} key (kind alone)", cp(), S(tf), tf, "refuse", f"kind:{J[tf]['ty']}"))
    ok = True
    for lab, rr, tys, t, want, why in plants:
        if None in tys.values():
            print(f"  {lab} {hx(t)}: DID NOT RUN (not a C1 key)")
            ok = False
            continue
        e = rr.judge(tys)[t]
        good_ = e["verdict"] == want and (why is None or why in e["why"])
        print(f"  {lab} {hx(t)}: {e['verdict']} ({','.join(e['why']) or '-'}): "
              + (f"{'held' if want == 'hold' else 'refused'} as expected" if good_ else "DID NOT FAIL"))
        ok &= good_
    tmp = byte_compare._phase_run_dir() / "literal_content_ctl"
    shutil.rmtree(tmp, ignore_errors=True)
    tmp.mkdir(parents=True)
    pin_text = name_sites.SYMS_PIN.read_bytes().decode("utf-8")
    try:
        bs = lc.backstop(cen, pin_text, [lc.line_for(t0, n0), lc.line_for(t1, n0)], tmp / "pin_two.txt")
        fl = [";".join(f) for f in bs["first"].values()]
        good_ = not bs["admitted"] and all(fl)
        print(f"  backstop: one name at {hx(t0)} and {hx(t1)}: round 1 {' | '.join(fl) or '-'}; admitted "
              f"{len(bs['admitted'])}: " + ("refused as expected" if good_ else "DID NOT FAIL"))
        ok &= good_
        tr = min(t for t, e in J.items() if e["verdict"] == "propose")
        bs = lc.backstop(cen, pin_text, [J[tr]["line"]], tmp / "pin_real.txt")
        fl = ";".join(next(iter(bs["first"].values())))
        good_ = bs["admitted"] == [J[tr]["line"]] and not fl and bs["moved"] == 0
        print(f"  real strict string key {hx(tr)}: proposed; backstop round 1 {fl or 'admitted'}, existing rows moved "
              f"{bs['moved']}: " + ("admitted as expected" if good_ else "NOT ADMITTED"))
        ok &= good_
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    print(f"name_sites --control {ctl}: " + ("all planted cases refused, the real key admitted" if ok else "FAILED"))
    return 0 if ok else 1
