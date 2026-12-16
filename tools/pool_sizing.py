"""Lane sizing (5.1 T9) and near sizing (5.4 T7) sections of pool_buckets.md (moved from tools/pool_buckets.py, 6.3 T4).

Imported only by pool_buckets.main, after pool_buckets has loaded, so the `from pool_buckets import` below takes the one
loaded instance (pool_buckets registers itself under its name when run as __main__); no import cycle at load.
"""
import bisect
import re
import struct
import tomllib
from collections import Counter, defaultdict
from types import SimpleNamespace

import byte_compare
import candidates
import coff_info
import match_one
import proto_map
from pool_buckets import (BUCKETS, NOTES, NOTES_VA, REPO, UNITS, abs_index, amb_index, bracket, bracket_windows,
                          cls_caller_xref, cls_d113, cls_d115, cls_k1, family, fold_alias, fold_k1, near_chk,
                          near_name_ok, recount, refuse, rm_scan, unit_at, vt_slot_pairs, xref_ok)


def lane_sizing(fx, entries, why, sums, fail, matched, irows, res, keep=None):
    """5.1 T9: size the ambiguous rows and the near no-name rows by the evidence that would settle each pair; sizing
    only, nothing written to a pin file. Plants (wrong body, wrong proto per class) run first; one passing -> FAIL,
    no counts. Returns the `## Lane sizing` doc lines, or None on a failed plant. 5.3 T1: irows = unmatched identical
    pool rows (freed counts); res is filled with the ambiguous_residue.md row lines. 5.4 T7: keep (a dict) receives
    the state near_sizing reads (S, A, ev, YC, ycls, edge-settled units, slot_rv, every accepted-caller abs site)."""
    import name_sites
    import pin_rows  # VT_CAP; vt_slots is pin_rows.State.vt_slots re-run on name_sites' img (no State build)
    import symbol_statuses
    try:
        img, pubs, procs = name_sites.load()
        ctx = name_sites.near_ctx(img, pubs, procs)
        units = sorted((u for u in tomllib.loads(candidates.need(UNITS).read_text(encoding="utf-8"))["unit"]
                        if "text_start" in u), key=lambda u: u["text_start"])
        funcs, _data = candidates.load_symbols()
    except (name_sites.Refuse, candidates.Refuse) as e:
        refuse(str(e))
    ustarts, pub_vas = [u["text_start"] for u in units], sorted(pubs)

    slots, nvt = vt_slot_pairs(img, ctx, pub_vas)  # T13.2.c3: lifted
    slot_rv = defaultdict(set)
    for pv, rv in slots:
        slot_rv[rv].add(pv)
    secb = ctx["secb"]
    secb_lo = [a for a, _b in secb]

    def sec_end(v):  # end of the retail exec section holding v, else None
        i = bisect.bisect_right(secb_lo, v) - 1
        return secb[i][1] if i >= 0 and v < secb[i][1] else None

    # 5.3 T1 data-slot: every accepted non-vtable data line, dwords from offset 0 to its size (size `-`: to the next
    # proto public, VT_CAP cap), no stop at a non-exec dword; pairs (proto exec dword, retail dword in a retail exec section)
    dslots, ndl = set(), 0
    for tab, ok in ((candidates.SYMS, symbol_statuses.STATUSES), (candidates.SYMS_PIN, candidates.PIN_STATUSES)):
        for ln in candidates.need(tab).read_text(encoding="utf-8").splitlines():
            f = ln.split()
            if len(f) < 6 or ln.startswith("#") or f[1] != "data" or f[3].startswith("??_7") or f[-1] not in ok \
                    or f[-1] in ("site-corr", "boundary", "near-corr"):
                continue
            pt = ctx["pubname"].get(" ".join(f[3:-2]), set())
            if len(pt) != 1:
                continue
            pt, rt = next(iter(pt)), int(f[0], 16)
            if f[2] != "-":
                nd = int(f[2], 16) // 4
            else:
                i = bisect.bisect_right(pub_vas, pt)
                nd = min((pub_vas[i] - pt) // 4 if i < len(pub_vas) else pin_rows.VT_CAP, pin_rows.VT_CAP)
            ndl += 1
            for k in range(nd):
                pd, rd = img.pbytes(pt + 4 * k, 4), img.rbytes(rt + 4 * k, 4)
                if pd is None or rd is None:
                    break
                pv, rv = struct.unpack("<I", pd)[0], struct.unpack("<I", rd)[0]
                if img.pexec(pv) and sec_end(rv) is not None:
                    dslots.add((pv, rv))

    # 5.3 T1 recount: proto_map's matcher (proto_map.py:444-445, :488-494) uncapped over the retail exec sections;
    # bodies = hits that are Ghidra entries or config/gap_functions.toml gaps (progress.GAPS); functions.jsonl untouched
    gaps = {g["va"] for g in tomllib.loads((REPO / "config" / "gap_functions.toml").read_text(encoding="utf-8"))
            .get("gap", [])}
    A, H, pbs, rlen = recount(img, fx, entries, gaps)  # 5.3 T3: lifted to a module function
    under = [(P, r, h) for (P, r, _es), h in zip(A, H) if r["hits"] < proto_map.HIT_CAP]
    bad = [f"0x{P:08X}" for P, r, h in under if set(h) != {int(v, 16) for v in r["targetVAs"]}]
    sums.append(f"recount: rows under cap {len(under)} agree {len(under) - len(bad)}")
    if bad:
        fail.append(sums[-1] + " (disagree: " + ", ".join(bad) + ")")
    capd = [(r, es) for P, r, es in A if r["hits"] >= proto_map.HIT_CAP]
    kch = sum(1 for r, es in capd if len(es) != len({int(v, 16) for v in r["targetVAs"]} & entries))
    kn = Counter("0" if len(es) == 0 else "1" if len(es) == 1 else "2+" for _r, es in capd)
    allb = {t for _P, _r, es in A for t in es}
    nbe = sum(1 for t in allb if t in entries)
    sums.append(f"recount: capped rows {len(capd)}, k changed {kch}, k now 0/1/2+ {kn['0']}/{kn['1']}/{kn['2+']}, "
                f"bodies distinct {len(allb)} (entries {nbe}, gap {len(allb) - nbe})")
    if sum(kn.values()) != len(capd) or any(t not in entries and t not in gaps for t in allb):
        fail.append(sums[-1])

    claims, erow, rowt, eset, tclaim = amb_index(A, H)  # 5.3 T3: lifted
    # bracket: matched rows of the row's one unit (identical targetVAs[0], near-identical candidateVA) around P
    S = SimpleNamespace(img=img, pubs=pubs, ctx=ctx, rlen=rlen, eset=eset, erow=erow, claims=claims, tclaim=tclaim,
                        brk=bracket_windows(fx, units, matched, A), nc={}, nok={}, slots=slots)  # 5.3 T3, T13.2.c3
    chk = lambda P, t: near_chk(S, P, t)  # noqa: E731  (T13.2.c3: lifted with its cache)
    name_ok = lambda P: near_name_ok(S, P)  # noqa: E731

    def outside_window(P, t):
        if t not in eset.get(P, ()) or len(pubs.get(P, ())) != 1 or not name_ok(P) or P not in pbs \
                or chk(P, t)["reason"] != "outside-window" or not xref_ok(ctx, P, t):
            return False
        ptok = proto_map.tokens(pbs[P], P, img.plo, img.phi)[0]
        rb = img.rbytes(t, min(sec_end(t), t + 15 * len(ptok)) - t) or b""
        ctok = proto_map.tokens(rb, t, img.rlo, img.rhi)[0][:len(ptok)]
        return proto_map.similarity(ptok, ctok) >= proto_map.THRESHOLD

    # 5.4 T9 registerme (T11.1.c1: lifted to rm_scan)
    rm_x, rm_ok, rm_row, rm_d = rm_scan(img, pubs, rlen, eset)

    # 5.3 T1 c3 abs-site and 5.4 T9 chain (T11.1.c1: lifted to abs_index): accepted callers, then every
    # registerme-settled (P, t) as a caller
    abs_pd, abs_rd, abs_src, abs_all, _off = abs_index(img, ctx, candidates.SYMS_PIN, rm_ok, rlen)

    PRED = {"k1": lambda P, t: cls_k1(S, P, t),  # T13.2.c3: the 5.1 T9 four lifted to module functions over S
            "D115": lambda P, t: cls_d115(S, P, t),
            "D113": lambda P, t: cls_d113(S, P, t),
            "caller-xref": lambda P, t: cls_caller_xref(S, P, t),
            # 5.3 T1 candidates (no writer); each first requires t in es(P)
            "fold-alias": lambda P, t: fold_alias(S, P, t),
            "fold-k1": lambda P, t: fold_k1(S, P, t),
            "outside-window": outside_window,
            "bracket": lambda P, t: bracket(S, P, t),
            "data-slot": lambda P, t: t in eset.get(P, ()) and (P, t) in dslots,
            "registerme": lambda P, t: (P, t) in rm_ok,  # 5.4 T9
            "abs-site": lambda P, t: t in eset.get(P, ()) and any(rd == t and c != t for rd, c in abs_pd.get(P, ()))
            and all(rd == t for rd, c in abs_pd.get(P, ()) if c != t)
            and all(pd == P for pd, c in abs_rd.get(t, ()) if c != t)}
    CLS = tuple(PRED)
    RULED, CAND = CLS[:4], CLS[4:]
    ev = {(c, P, t): PRED[c](P, t) for P, _r, es in A for t in es for c in CLS}

    plants, unpl = [], []  # before counting: each class's first settled pair, fed a wrong body and a wrong proto
    esorted = sorted(entries)
    ppubs = [v for v in pub_vas if v in procs]
    for c in CLS:
        st = sorted((P, t) for (c2, P, t), v in ev.items() if c2 == c and v)
        if not st:
            unpl.append(c)
            continue
        P, t = st[0]
        t2 = next((x for es in erow[P] for x in es if x != t and not ev.get((c, P, x))), None)
        if t2 is None:
            t2 = next(x for x in esorted[bisect.bisect_right(esorted, t):] if x not in rowt[P])
        P2 = next(v for v in ppubs[bisect.bisect_right(ppubs, P):] if pubs[v] != pubs[P])
        plants += [(c, pp, tt, PRED[c](pp, tt)) for pp, tt in ((P, t2), (P2, t))]
    nref = sum(1 for p in plants if not p[3])
    sums.append(f"plants {len(plants)} = refused {nref}")
    if len(plants) != 2 * (len(CLS) - len(unpl)) or nref != len(plants):  # was the literal 8 (4 ruled classes)
        fail.append(sums[-1] + "; DID NOT FAIL: " + ", ".join(f"{c} (0x{pp:08X}, 0x{tt:06X})"
                                                             for c, pp, tt, ok in plants if ok))
        return None

    hb = lambda n: "2-3" if n <= 3 else "4-31" if n < 32 else "32-99" if n < 100 else "100+"  # noqa: E731
    rc, bc, xr = Counter(), Counter(), Counter()
    cnew, both, agr, dis = Counter(), Counter(), Counter(), []
    sub, kk, hh = defaultdict(Counter), defaultdict(Counter), defaultdict(Counter)
    for (P, r, es), h in zip(A, H):
        cls = next((c for c in RULED if any(ev[(c, P, t)] for t in es)), "none")
        rc[cls] += 1
        for c in CLS:
            bc[c] += sum(1 for t in es if ev[(c, P, t)])
        if cls == "caller-xref":
            xr[chk(P, next(t for t in es if ev[(cls, P, t)]))["reason"]] += 1
        k = len(es)
        rt = {t for t in es if cls != "none" and ev[(cls, P, t)]}
        for c in CAND:
            ct = {t for t in es if ev[(c, P, t)]}
            if not ct:
                continue
            rc[c] += 1
            if not rt:
                cnew[c] += 1
                continue
            both[c] += 1
            if rt & ct:
                agr[c] += 1
            else:
                dis.append(f"- disagree {c} vs {cls} 0x{P:08X}: ruled 0x{min(rt):06X}, cand 0x{min(ct):06X} "
                           f"{r['names'][0][:60]}")
        for c in [cls] + [c for c in CAND if any(ev[(c, P, t)] for t in es)]:
            sub[c]["short-inline-copy" if r["length"] < 64 or k == 1 else "multiple-targets" if k >= 2 else "other"] += 1
            kk[c]["0" if k == 0 else "1" if k == 1 else "2+"] += 1
            hh[c][hb(len(h))] += 1
    CN = RULED + ("none",)
    sums.append(f"ambiguous {len(A)} = " + " + ".join(f"{c} {rc[c]}" for c in CN))
    if sum(rc[c] for c in CN) != len(A):
        fail.append(sums[-1])
    allt = sorted({int(v, 16) for _P, r, _es in A for v in r["targetVAs"]})
    dl = {t for t in allt if (u := unit_at(units, ustarts, t)) and u["kind"] == "game" and u["delink"]}
    ne = sum(1 for t in allt if t in entries)

    byva = {r["protoVA"]: r for r in fx}
    nn = sorted(p for p, w in why.items() if w[0] == "no name evidence")
    nx, nrs = Counter(), Counter()
    for p in nn:
        P, c = int(p, 16), int(byva[p]["candidateVA"], 16)
        site = any(rd == c for rd, _cv in ctx["by_pd"].get(P, ()))
        nx["both" if site and c in slot_rv else "site-only" if site else "slot-only" if c in slot_rv else "neither"] += 1
        nx["site conflict"] += any(rd != c for rd, _cv in ctx["by_pd"].get(P, ()))
        nx["slot agreeing"] += P in slot_rv.get(c, ())
        nrs[chk(P, c)["reason"]] += 1
    NX = ("both", "site-only", "slot-only", "neither")
    sums.append(f"near no-name {len(nn)} = " + " + ".join(f"{k} {nx[k]}" for k in NX))
    if sum(nx[k] for k in NX) != len(nn):
        fail.append(sums[-1])

    # yield bound 5.2 T17 (was 5.2 T15 scratch delinked.py): rows of the ruled classes, their settled bodies, delinked
    # game units. 5.3 T3: every ruled class (was k1 + D115 only): RULED, then the 5.3 T1 rulings D128-D130 in YC order
    pin = coff_info.pinned_sha() or ""
    gsize = {int(f["entry"], 16): f["size"] for f in candidates.load_jsonl(
        REPO / "derived" / "ghidra" / f"retail-{pin[:8]}" / "applied" / "functions.jsonl")}
    YC = RULED + ("bracket", "fold-alias", "fold-k1")  # was ("k1", "D115")
    yrows, ybodies, yout = Counter(), {}, 0  # ybodies: settled body VA -> class of the first row settling it
    ycls = []  # 5.3 T10.2: per row of A, its first settling ruled class in YC order (the residue reads it)
    for P, r, es in A:
        cls = next((c for c in YC if any(ev[(c, P, t)] for t in es)), "none")
        ycls.append(cls)
        if cls != "none":
            yrows[cls] += 1
            for t in es:
                if ev[(cls, P, t)]:
                    ybodies.setdefault(t, cls)
    yin = {t: u["name"] for t in ybodies
           if (u := unit_at(units, ustarts, t)) and u["kind"] == "game" and u["delink"]}
    for P, r, es in A:
        cls = next((c for c in YC if any(ev[(c, P, t)] for t in es)), "none")
        if cls != "none" and not any(t in yin for t in es if ev[(cls, P, t)]):
            yout += 1
    yfresh = sorted(t for t in yin if t not in funcs)
    ybins = Counter("<=64" if gsize.get(t, 0) <= 64 else "65-128" if gsize.get(t, 0) <= 128 else "129-256"
                    if gsize.get(t, 0) <= 256 else ">256" for t in yfresh)
    ny = sum(yrows.values())
    sums.append(f"yield rows {ny} = " + " + ".join(f"{c} {yrows[c]}" for c in YC))
    if any(yrows[c] != rc[c] for c in RULED) or ny != sum(1 for _P, _r, es in A  # was (k1, D115) == rc
                                                         if any(ev[(c, _P, t)] for c in YC for t in es)):
        fail.append(sums[-1])

    cs = lambda C, ks: ", ".join(f"{k} {C[k]}" for k in ks)  # noqa: E731
    # 5.3 T1 c2: per class (ruled: the row's class; candidate: any settled body) rows and settled bodies by family and
    # row-length bin; settled bodies in a delinked game unit not yet named; identical pool rows naming them would free
    FAM, LB = ("creationFunc", "ctor", "dtor", "Message", "FrameTick", "other"), ("<=64", "65-128", "129-256", ">256")
    lbin = lambda n: "<=64" if n <= 64 else "65-128" if n <= 128 else "129-256" if n <= 256 else ">256"  # noqa: E731
    isdl = lambda t: bool((u := unit_at(units, ustarts, t)) and u["kind"] == "game" and u["delink"])  # noqa: E731
    rowcls = [next((c for c in RULED if any(ev[(c, P, t)] for t in es)), "none") for P, _r, es in A]
    unres = [s for s in ({x["target"] for x in r["sites"] if x["resolved"] is None} for r in irows) if s]
    PL, nbad = [], []
    for c in CLS:
        frow, brow, cb = Counter(), Counter(), {}  # cb: settled body -> (family, bin) of the first row settling it
        for (P, r, es), rcl in zip(A, rowcls):
            st = [t for t in es if ev[(c, P, t)]]
            if not st or (c in RULED and rcl != c):
                continue
            fm, lb = family(r["names"][0]), lbin(r["length"])
            frow[fm] += 1
            brow[lb] += 1
            for t in st:
                cb.setdefault(t, (fm, lb))
        if sum(frow.values()) != rc[c]:
            nbad.append(c)
        ub = sorted(t for t in cb if t not in funcs and isdl(t))
        U = set(ub)
        ubins = Counter(lbin(gsize.get(t, 0)) for t in ub)
        PL += [f"- {c}: rows {sum(frow.values())} by family {cs(frow, FAM)}; by length {cs(brow, LB)} | bodies "
               f"{len(cb)} by family {cs(Counter(f for f, _b in cb.values()), FAM)}; by length "
               f"{cs(Counter(b for _f, b in cb.values()), LB)}",
               f"- {c}: settled bodies in a delinked game unit, not yet named {len(ub)} (bytes "
               f"{sum(gsize.get(t, 0) for t in ub)}; bins {cs(ubins, LB)}; units "
               f"{len({unit_at(units, ustarts, t)['name'] for t in ub})}); identical pool rows freed fully "
               f"{sum(1 for s in unres if s <= U)}, touched {sum(1 for s in unres if s & U)}"]
    # 5.3 T1 c3 candidate-only supply: rows no ruled class settles but a candidate does; bodies counted once
    con, cob = 0, defaultdict(set)  # cob: settled body -> candidate classes settling it
    for (P, _r, es), rcl in zip(A, rowcls):
        if rcl != "none":
            continue
        hit = False
        for c in CAND:
            for t in es:
                if ev[(c, P, t)]:
                    cob[t].add(c)
                    hit = True
        con += hit
    cod = sorted(t for t in cob if isdl(t))
    cou = [t for t in cod if t not in funcs]
    PL.append(f"- candidate-only supply: rows settled by no ruled class but by a candidate {con}; their settled bodies "
              f"distinct {len(cob)}, in a delinked game unit {len(cod)}, not yet named {len(cou)} (bytes "
              f"{sum(gsize.get(t, 0) for t in cou)}; bins {cs(Counter(lbin(gsize.get(t, 0)) for t in cou), LB)}; units "
              f"{len({unit_at(units, ustarts, t)['name'] for t in cou})}); by class "
              + ", ".join(f"{c} {sum(1 for t in cou if c in cob[t])}" for c in CAND))
    sums.append(f"class breakdown rows == class rows: {len(CLS) - len(nbad)}/{len(CLS)}")
    if nbad:
        fail.append(sums[-1] + " (" + ", ".join(nbad) + ")")

    # creationFunc reach: caller site, vtable slot, data pointer (4-aligned dword == t in a retail data section: no
    # SEC_EXEC flag, plus .rdata (flags 0x6) and .data (0x7), which carry the XBE exec bit 0x4 in this image)
    cfr = sum(1 for _P, r, _es in A if family(r["names"][0]) == "creationFunc")
    cfb = sorted({t for _P, r, es in A if family(r["names"][0]) == "creationFunc" for t in es})
    dsecs = [(s["virtualAddr"], img.xb[s["rawAddr"]:s["rawAddr"] + s["rawSize"]]) for s in img.x["sections"]
             if not s["flags"] & proto_map.SEC_EXEC or s.get("name") in (".rdata", ".data")]
    dext = []  # accepted data lines of both tables (statuses as the vtable rule), size `-` = 1 byte
    for tab, ok in ((candidates.SYMS, symbol_statuses.STATUSES), (candidates.SYMS_PIN, candidates.PIN_STATUSES)):
        for ln in candidates.need(tab).read_text(encoding="utf-8").splitlines():
            f = ln.split()
            if len(f) < 6 or ln.startswith("#") or f[1] != "data" or f[-1] not in ok \
                    or f[-1] in ("site-corr", "boundary", "near-corr"):
                continue
            dext.append((int(f[0], 16), int(f[0], 16) + (int(f[2], 16) if f[2] != "-" else 1)))
    dext.sort()
    dlo = [a for a, _b in dext]
    # 5.3 T1 c3 code immediate: any-offset dword == t in a retail exec section (not .rdata/.data, see above); the hit's
    # containing func (last symbols func at or before it, hit < va + size when sized) accepted or not
    csecs = [(s["virtualAddr"], img.xb[s["rawAddr"]:s["rawAddr"] + s["rawSize"]]) for s in img.x["sections"]
             if s["flags"] & proto_map.SEC_EXEC and s.get("name") not in (".rdata", ".data")]
    fok = (set(candidates.PIN_STATUSES) | set(symbol_statuses.STATUSES)) - {"site-corr", "boundary", "near-corr"}
    fvas = sorted(funcs)
    cfx = Counter()
    for t in cfb:
        pk = struct.pack("<I", t)
        for va0, b in csecs:
            i = b.find(pk)
            while i >= 0:
                j = bisect.bisect_right(fvas, va0 + i) - 1
                fn = funcs[fvas[j]] if j >= 0 else None
                acc = (fn is not None and fn["status"] in fok
                       and (fn["size"] is None or va0 + i < fvas[j] + fn["size"]))
                cfx["immh"] += 1
                cfx["imm_a" if acc else "imm_b"] += 1
                i = b.find(pk, i + 1)
        cfx["imm"] += any(pk in b for _va0, b in csecs)
        pk, ps = struct.pack("<I", t), []
        for va0, b in dsecs:
            i = b.find(pk)
            while i >= 0:
                if (va0 + i) % 4 == 0:
                    ps.append(va0 + i)
                i = b.find(pk, i + 1)
        site, slot = t in ctx["by_rd"], t in slot_rv
        cfx["site"] += site
        cfx["slot"] += slot
        cfx["data"] += bool(ps)
        cfx["ptrs"] += len(ps)
        cfx["inext"] += sum(1 for v in ps if (j := bisect.bisect_right(dlo, v) - 1) >= 0 and v < dext[j][1])
        cfx["none"] += not (site or slot or ps)
    PL.append(f"- creationFunc reach (rows {cfr}, bodies {len(cfb)}, all classes): caller site {cfx['site']}, vtable "
              f"slot {cfx['slot']}, data pointer {cfx['data']} (pointers {cfx['ptrs']}, inside an accepted data line's "
              f"extent {cfx['inext']}: data-slot's reach); code immediate {cfx['imm']} (immediates {cfx['immh']}: in an "
              f"accepted caller {cfx['imm_a']}, in an unnamed or unaccepted function {cfx['imm_b']}); none "
              f"{cfx['none']} (without code immediates)")
    # 5.4 T9 registerme / abs-site chain / creationFunc chain
    rmr = Counter(rm_row[P] for P, _r, _es in A if P in rm_x)
    rmb = Counter(t for _P, t in rm_ok)
    rm2 = sorted(t for t, n in rmb.items() if n >= 2)
    PL.append(f"- registerme: rows {sum(rmr.values())}; settled {rmr['S']} (literal text == class name), literal bytes "
              f"equal but text differs {rmr['D']}" + (" (" + ", ".join(f"0x{P:08X} {X} {txt!r}" for P, X, txt in rm_d)
                                                     + ")" if rm_d else "")
              + f", equal literal but img.match refused {rmr['M']}, no literal match {rmr['N']}; bodies settled by 2+ "
              f"rows {len(rm2)}" + (" (" + ", ".join(f"0x{t:06X}" for t in rm2) + ")" if rm2 else ""))
    srcn = Counter(abs_src.values())
    via = Counter()
    for P, _r, es in A:
        sv = {abs_src[(P, rd, c)] for t in es if ev[("abs-site", P, t)] for rd, c in abs_pd.get(P, ()) if rd == t and c != t}
        for s in sv:
            via[s] += 1
    PL.append(f"- abs-site callers: accepted {srcn['accepted']} sites, chain {srcn['chain']} sites; rows settled via "
              f"accepted {via['accepted']}, via chain {via['chain']}")
    cch = Counter()
    cpairs, cmiss = [], []  # 5.4 T9 c2: chained (P, rd) of classes e/h; rows (P, r, rd) of class x
    for (P, r, es), h in zip(A, H):
        if family(r["names"][0]) != "creationFunc":
            continue
        rds = {rd for rd, c in abs_pd.get(P, ()) if abs_src[(P, rd, c)] == "chain"}
        if not rds:
            cch["u"] += 1
        elif len(rds) > 1 or any(pd != P for rd in rds for pd, c in abs_rd[rd] if abs_src[(pd, rd, c)] == "chain"):
            cch["f"] += 1
        else:
            rd = next(iter(rds))
            kc = "e" if rd in es and rd in entries else "g" if rd in gaps else "h" if rd in h else "x"
            cch[kc] += 1
            if kc in ("e", "h"):
                cpairs.append((P, rd))
            elif kc == "x":
                cmiss.append((P, r, rd))
    sums.append(f"creationFunc chain: rows {cfr} = ctor unsettled {cch['u']} + push rd an entry (settles) {cch['e']} "
                f"+ rd a gap {cch['g']} + rd a non-entry hit of the row (R183 candidate) {cch['h']} + rd not a hit "
                f"{cch['x']} + refused by conflict (t pushed from 2+ ctors with different protos, retail fold) {cch['f']}")
    PL.append("- " + sums[-1])
    if sum(cch.values()) != cfr:
        fail.append(sums[-1])
    pl_t9 = len(PL)  # 5.4 T9 c2 lines go here, built after the edge loop

    # k = 0 rows (R183): a hit has start evidence if a caller site, a vtable slot or a pin func line reaches it
    def sev(t):
        return (t in ctx["by_rd"], t in slot_rv, t in funcs and funcs[t]["status"] in candidates.PIN_STATUSES)
    k0, k0e, k0x = 0, 0, Counter()
    r183 = {}
    for (P, r, es), h in zip(A, H):
        if es:
            continue
        k0 += 1
        ev_ = [sev(t) for t in h]
        r183[P] = sum(1 for e in ev_ if any(e))
        k0e += r183[P] > 0
        k0x["a"] += sum(e[0] for e in ev_)
        k0x["b"] += sum(e[1] for e in ev_)
        k0x["c"] += sum(e[2] for e in ev_)
        k0x["H"] += r183[P]
    sums.append(f"k0 rows {k0} = start evidence {k0e} + none {k0 - k0e}")
    if k0 != kn["0"] + sum(1 for P, r, es in A if not es and r["hits"] < proto_map.HIT_CAP) or k0 < k0e:
        fail.append(sums[-1])
    PL.append(f"- k0 rows {k0} = start evidence {k0e} (sites {k0x['a']}, slots {k0x['b']}, pins {k0x['c']}; hits with "
              f"evidence {k0x['H']}) + none {k0 - k0e} (inlined into callers)")

    # edge proposal: kept game units (delink false) whose delink_reason names an M27 edge row of class ambiguous
    EDGE = re.compile(r"M27 (start|end): ([^;]+?) proto (0x[0-9A-Fa-f]+) class ambiguous")  # one note: no `;`
    arow = {P: (r, es, rcl) for (P, r, es), rcl in zip(A, rowcls)}
    idt = sorted(v for r in fx if r["class"] == "identical" and len(r["targetVAs"]) == 1
                 and (v := int(r["targetVAs"][0], 16)) not in matched)
    eP, EL, ecnt, eu, efree = defaultdict(list), [], Counter(), 0, 0
    esett = set()  # 5.4 T7: (unit name, index) with >= 1 settled edge (ruled or candidates only)
    for u in units:
        eds = EDGE.findall(u.get("delink_reason", "")) if u["kind"] == "game" and not u["delink"] else []
        if not eds:
            continue
        eu += 1
        tag = u["name"].split("\\")[-1] + f"#{u['index']}"
        parts, sett = [], False
        for side, nm, pv in eds:
            P = int(pv, 16)
            eP[P].append(f"{tag} {side}")
            r, es, rcl = arow.get(P, (None, [], "none"))
            cl = [rcl] if rcl != "none" else [c for c in CAND if any(ev[(c, P, t)] for t in es)]
            kind = "ruled" if rcl != "none" else "candidates only" if cl else "none"
            ecnt[kind] += 1
            sett |= bool(cl)
            body = f" 0x{min(t for t in es if ev[(cl[0], P, t)]):06X}" if cl else ""
            parts.append(f"{side} 0x{P:08X} {nm[:60]}" + ("" if r else " (not an ambiguous row)")
                         + f" -> {'/'.join(cl) or 'none'}{body}")
        nfree = bisect.bisect_left(idt, u["text_end"]) - bisect.bisect_left(idt, u["text_start"])
        efree += nfree if sett else 0
        if sett:
            esett.add((u["name"], u["index"]))
        EL.append(f"- {tag} (0x{u['text_start']:06X}-0x{u['text_end']:06X}): " + "; ".join(parts)
                  + f"; identical rows a cut would free {nfree}")
    ne_ = sum(ecnt.values())

    # 5.4 T9 c2 chain sites: rel masks of every chained creationFunc pair (img.match) -> sites (pd, rd2)
    csites, cref = set(), 0
    for P, rd in cpairs:
        n = rlen[P]
        m = img.match(P, rd, n)
        if m is None:
            cref += 1
            continue
        pb, rb = img.pbytes(P, n), img.rbytes(rd, n)
        for o, _w, k in m[1]:
            if k != "rel":
                continue
            pd = name_sites.target(pb, P, o, k)
            if not P <= pd < P + n:
                csites.add((pd, name_sites.target(rb, rd, o, k)))
    cs_pd = defaultdict(set)
    for pd, rd2 in csites:
        cs_pd[pd].add(rd2)
    agree = lambda P: sorted(t for t in cs_pd.get(P, ()) if t in eset.get(P, ()))  # noqa: E731
    cgain, cconf, d115b = Counter(), [], {}  # d115b: D115 row P -> its D115-settled bodies
    for (P, _r, es), cl in zip(A, ycls):
        if agree(P):
            cgain[cl if cl in ("D115", "none") else "other"] += 1
            if cl not in ("D115", "none"):
                cgain["o:" + cl] += 1
        if cl == "D115":
            d115b[P] = {t for t in es if ev[("D115", P, t)]}
            cconf += [(P, t) for t in sorted(cs_pd.get(P, ())) if t not in d115b[P]]
    ngain = len({P for P, _r, _es in A} & {pd for pd, rd2 in csites if rd2 in eset.get(pd, ())})
    nng = sum(1 for p in nn if int(byva[p]["candidateVA"], 16) in cs_pd.get(int(p, 16), ()))
    ed115, eend = [], defaultdict(set)  # edge protos of a D115 row (the edge ctors); end-edge protos per unit
    for u in units:
        for side, _nm, pv in (EDGE.findall(u.get("delink_reason", "")) if u["kind"] == "game" and not u["delink"]
                              else ()):
            P = int(pv, 16)
            if side == "end":
                eend[(u["name"], u["index"])].add(P)
            if P in d115b and P not in ed115:
                ed115.append(P)
    eag = [f"0x{P:08X} -> 0x{t:06X}" for P in ed115 for t in sorted(cs_pd.get(P, ())) if t in d115b[P]]
    exs = [f"0x{P:08X} -> 0x{t:06X}" for P in ed115 for t in sorted(cs_pd.get(P, ())) if t not in d115b[P]]
    sums.append(f"chain sites: ambiguous rows gaining an agreeing site {ngain} = D115 {cgain['D115']} + none "
                f"{cgain['none']} + other classes {cgain['other']}")
    if ngain != cgain["D115"] + cgain["none"] + cgain["other"]:
        fail.append(sums[-1])
    oc = ", ".join(f"{c} {cgain['o:' + c]}" for c in YC if cgain["o:" + c])
    T9L = [f"- chain sites: pairs {len(cpairs)} (img.match refused {cref}), rel sites {len(csites)}; " + sums[-1][13:]
           + (f" ({oc})" if oc else "") + f"; near no-name rows gaining one {nng} of {len(nn)}; D115 edge ctor protos "
           f"({', '.join(f'0x{P:08X}' for P in ed115) or 'none'}) gaining an agreeing site: {', '.join(eag) or 'none'}"
           + f", conflicting: {', '.join(exs) or 'none'}; conflicts (pd == P of a D115 row, rd2 != its "
           f"D115 body) {len(cconf)}" + (" (" + ", ".join(f"0x{P:08X} -> 0x{t:06X}" for P, t in cconf[:10]) + ")"
                                        if cconf else "")]
    # 5.4 T9 c2 registerme bodies by placement
    rm_t = defaultdict(set)
    for P, t in rm_ok:
        rm_t[t].add(P)
    rbp, eall = Counter(), set().union(*eend.values())
    for t in rm_t:
        u = unit_at(units, ustarts, t)
        if u is None or u["kind"] != "game":
            rbp["o"] += 1
            rbp["eo"] += bool(rm_t[t] & eall)
        elif u["delink"]:
            rbp["n" if t in funcs else "u"] += 1
        else:
            rbp["k"] += 1
            rbp["e"] += bool(rm_t[t] & eend.get((u["name"], u["index"]), set()))
    sums.append(f"registerme bodies {len(rm_t)} = delinked game unit named {rbp['n']} + delinked unnamed {rbp['u']} "
                f"+ kept game unit {rbp['k']} + outside every game unit {rbp['o']}")
    if len(rm_t) != rbp["n"] + rbp["u"] + rbp["k"] + rbp["o"]:
        fail.append(sums[-1])
    T9L.append(f"- registerme bodies: {sums[-1][18:]} (M27 end-edge procs: in their kept unit {rbp['e']}, "
               f"outside every game unit {rbp['eo']})")
    # 5.4 T9 c2 registerme misses: no literal match rows (proto abs dests) and creationFunc chain rd not a hit
    ml = []
    for P, r, _es in A:
        if P not in rm_x or rm_row.get(P) != "N":
            continue
        pb = img.pbytes(P, rlen[P])
        ds = [f"0x{d:08X} " + ("??_C@" if any(x.startswith("??_C@") for x in pubs.get(d, ())) else "not ??_C@")
              for o, _w, k in (proto_map.mask_proc(pb, P, img.plo, img.phi)[0] if pb is not None else ())
              if k == "abs" and (d := name_sites.target(pb, P, o, k)) is not None]
        ml.append(f"0x{P:08X} {r['names'][0][:60]} (abs dests: {', '.join(ds) or 'none'})")
    xl = []
    for P, r, rd in cmiss:
        j = bisect.bisect_right(fvas, rd) - 1
        xl.append(f"0x{P:08X} {r['names'][0][:60]} rd 0x{rd:06X} (nearest func at or below: "
                  + (f"0x{fvas[j]:06X} {funcs[fvas[j]]['name'][:60]}" if j >= 0 else "none") + ")")
    T9L.append(f"- registerme misses: no literal match {len(ml)}: {'; '.join(ml) or 'none'} | creationFunc chain rd "
               f"not a hit {len(xl)}: {'; '.join(xl) or 'none'}")
    PL[pl_t9:pl_t9] = T9L

    # residue: rows no ruled class settles, one line each (ambiguous_residue.md). 5.3 T10.2: every ruled class in YC
    # (D128-D130 included), was RULED only (rowcls), so bracket and fold-k1 settled rows sat in the residue
    for (P, r, es), h, rcl in zip(A, H, ycls):
        if rcl != "none":
            continue
        k = len(es)
        k1 = "k0" if k == 0 else "k2+" if k >= 2 else f"shared {claims[es[0]]}"
        d115 = ("no bodies" if not es else f"{chk(P, es[0])['reason']} (name step)" if not name_ok(P)
                else cs(Counter(chk(P, t)["reason"] for t in es), sorted({chk(P, t)["reason"] for t in es})))
        xs = "conflict" if any(rd in set(es) for rd, _c in ctx["by_pd"].get(P, ())) else "no-site"
        wd = [c for c in CAND if any(ev[(c, P, t)] for t in es)]
        res.append(f"- 0x{P:08X} {r['names'][0][:60]} len {r['length']}, k {k}, hits {len(h)} | k1: {k1} | D115: "
                   f"{d115} | D113: no slot pair | caller-xref: {xs} | would: {', '.join(wd) or 'none'} | R183: "
                   f"{r183[P] if P in r183 else '-'} | edge: {', '.join(eP.get(P, ())) or '-'}")
    nres = sum(1 for c in ycls if c == "none")
    sums.append(f"residue rows {len(res)} = rows no ruled class settles {nres}")  # was = none {rc['none']}
    if len(res) != nres:
        fail.append(sums[-1])
    sums.append(f"ambiguous {len(A)} = assigned (yield rows) {ny} + residue {len(res)}")  # 5.3 T10.2
    if len(A) != ny + len(res):
        fail.append(sums[-1])
    allh = sorted({t for h in H for t in h})
    dlh = sum(1 for t in allh if isdl(t))
    neh = sum(1 for t in allh if t in entries)
    L = ["## Lane sizing", "",
         f"5.1 T9, sizing only. Ambiguous rows ({len(A)}): bodies = recounted hits (5.3 T1: proto_map's matcher, no "
         "hit cap) that are Ghidra entries or gap functions; a row takes "
         "the first ruled class settling any body: k1 (one entry body, no other ambiguous row has it), D115 (near_check "
         "pass), D113 (an accepted vtable slot pair, "
         f"{nvt} vtables, {len(slots)} slot pairs), caller-xref (a caller site P -> t, no other proto dest at t), "
         "none. Bodies per class overlap.", "",
         f"- recount: rows under cap {len(under)} agree {len(under) - len(bad)} (hits set == functions.jsonl "
         "targetVAs)",
         f"- recount: capped rows {len(capd)}, k changed {kch}, k now 0/1/2+ {kn['0']}/{kn['1']}/{kn['2+']}, bodies "
         f"distinct {len(allb)} (entries {nbe}, gap {len(allb) - nbe})", "",
         "Classes, ruled first, then candidates (candidate, no writer; each needs t among the row's bodies): "
         "fold-alias (P has >= 2 publics, caller xref agree >= 1 and conflicts 0, img.match), fold-k1 (the row's one "
         "body, every row claiming it has only that body), outside-window (near_check outside-window, one public, "
         f"similarity >= {proto_map.THRESHOLD} to the section end, xref agree >= 1, conflicts 0), bracket (the row's one "
         "unit, the only body between its matched neighbours' retail ends), data-slot (a dword pair of an accepted "
         f"non-vtable data line, {ndl} lines, {len(dslots)} pairs), registerme (5.4 T9: a `??0RegisterMe@X@@QAE@XZ` "
         "row and body push one string literal at the same mask offset, equal bytes, text == X, img.match), abs-site "
         "(an `abs` immediate of an accepted caller or, 5.4 T9, a registerme-settled pair as chain caller, "
         f"P -> t, agree >= 1 and conflicts 0; {sum(map(len, abs_pd.values()))} sites). Candidate rows count apart "
         "from the ruled rows.", ""]
    for c in CN + CAND:
        L.append(f"- {c}" + (" (candidate, no writer)" if c in CAND else "") + f": rows {rc[c]}"
                 + (f", not settled by a ruled class {cnew[c]}" if c in CAND else "")
                 + (f", bodies {bc[c]}" if c in bc else "")
                 + f"; sub-kind {cs(sub[c], ('short-inline-copy', 'multiple-targets', 'other'))}"
                 + f"; k {cs(kk[c], ('0', '1', '2+'))}; hits {cs(hh[c], ('2-3', '4-31'))}, 32+ "
                 + f"{hh[c]['32-99'] + hh[c]['100+']} ({cs(hh[c], ('32-99', '100+'))})")
    L += ["", "Agreement (rows a candidate and a ruled class both settle; agree = a common settled body):", ""]
    L += [f"- {c}: rows both {both[c]}, agree {agr[c]}, disagree {both[c] - agr[c]}" for c in CAND] + dis + [""]
    L += [f"- caller-xref rows by near_check reason: {cs(xr, sorted(xr))}",
          f"- distinct retail bodies (all uncapped hits; capped targetVAs in parentheses): {len(allh)} ({len(allt)}); "
          f"entry {neh} ({ne}), non-entry {len(allh) - neh} ({len(allt) - ne}); in a delinked game unit {dlh} "
          f"({len(dl)}), not {len(allh) - dlh} ({len(allt) - len(dl)}); named in symbols "
          f"{sum(1 for t in allh if t in funcs)} ({sum(1 for t in allt if t in funcs)})",
          f"- yield bound, every ruled class ({', '.join(YC)}; a row takes the first settling class): settled rows "
          f"{ny} ({cs(yrows, YC)}); settled bodies distinct {len(ybodies)}; in a delinked "
          f"game unit {len(yin)} (not {len(ybodies) - len(yin)}); not yet named {len(yfresh)} (bytes "
          f"{sum(gsize.get(t, 0) for t in yfresh)}; bins {cs(ybins, ('<=64', '65-128', '129-256', '>256'))}; units "
          f"{len({yin[t] for t in yfresh})}); settled rows with every settled body outside a delinked game unit {yout}",
          "", "Per class (5.3 T1; ruled: rows of that class, candidate: rows it settles; family from names[0], length "
          "bins by row length, bodies binned by their first row; unnamed bodies binned by Ghidra size; freed = "
          "unmatched identical pool rows whose unresolved site targets are all (fully) / any (touched) of them):", ""]
    L += PL + ["", f"Edge proposal (no cut): kept game units whose delink_reason has an M27 edge of class ambiguous: "
               f"units {eu}, edges {ne_}; settled by ruled {ecnt['ruled']}, by candidates only "
               f"{ecnt['candidates only']}, none {ecnt['none']}; identical rows freed if every settled edge were cut "
               f"(units with >= 1 settled edge) {efree}", ""] + EL
    L += ["", f"Residue: {len(res)} rows no ruled class settles, one line each in `ambiguous_residue.md`.",
          "", f"Near no-name rows ({len(nn)}), pair (protoVA, candidateVA): site = an accepted caller reaches it, "
          "slot = an accepted vtable slot holds it.", "",
          f"- {cs(nx, NX)}; site conflicts {nx['site conflict']}; slot with agreeing protoVA {nx['slot agreeing']}",
          f"- near_check reasons: {cs(nrs, sorted(nrs))}", "", "Plants (in memory, before counting):", ""]
    L += [f"- {c} (0x{pp:08X}, 0x{tt:06X}): refused" for c, pp, tt, _ok in plants]
    L += [f"- {c}: no settled pair, not planted" for c in unpl]
    if keep is not None:  # 5.4 T7
        keep.update(S=S, A=A, ev=ev, YC=YC, ycls=ycls, esett=esett, slot_rv=slot_rv, abs_all=abs_all, funcs=funcs,
                    units=units, ustarts=ustarts)
    return L + [""]


def near_sizing(fx, why, sums, fail, K, cand, unm_n, out_n, out, matched, led, objs, pin, used):
    """5.4 T7: size the near lane and the near-identical rows outside it by the routes that exist today; sizing only,
    nothing written. K = lane_sizing's keep; cand = every candidates.jsonl row; out = the identical lane's buckets.
    Parts (a)-(g), each with a checked sum. Returns the `## Near sizing (5.4 T7)` doc lines. used collects the
    NOTES/NOTES_VA keys (d) hits (5.4 T12.1.c7: ambiguous ??_G rows are guarded there)."""
    import name_sites
    import symbol_statuses
    S, A, ev, YC, funcs, units, ustarts = (K[k] for k in ("S", "A", "ev", "YC", "funcs", "units", "ustarts"))
    pubs, ctx = S.pubs, S.ctx
    cs = lambda C, ks: ", ".join(f"{k} {C[k]}" for k in ks if C[k])  # noqa: E731
    short = lambda u: u.split("\\")[-1]  # noqa: E731
    BINS = ("<=32", "33-64", "65-128", "129-512", ">512")
    sbin = lambda n: ("<=32" if n <= 32 else "33-64" if n <= 64 else "65-128" if n <= 128  # noqa: E731
                      else "129-512" if n <= 512 else ">512")
    BK = [k for k, _v, _n in BUCKETS]
    RB = ("stdsig-reloc", "reloc-provisional", "reloc-code", "reloc-data")
    bk = {id(r): k for o in (out, out_n) for k, rs in o.items() for r in rs}  # ids: near and identical rows differ
    byva = {r["protoVA"]: r for r in fx}
    pin8 = (coff_info.pinned_sha() or "")[:8]
    gf = {int(g["entry"], 16): (g["size"], int(g["bodyMax"], 16)) for g in candidates.load_jsonl(
        REPO / "derived" / "ghidra" / f"retail-{pin8}" / "applied" / "functions.jsonl")}
    acc_st = set(symbol_statuses.STATUSES) | set(candidates.PIN_STATUSES)

    def tries(r):  # match_one.is_attempt runs on the row (assign's dedupe)
        return sum(1 for x in {id(x): x for x in led[r["va"]] + led[r["symbol"]]}.values() if match_one.is_attempt(x))

    def check(s, ok):
        sums.append(s)
        if not ok:
            fail.append(s)

    L = ["## Near sizing (5.4 T7)", "",
         "Sizing only: no pin, lane, units.toml or candidates change. Every figure from this run's state (near lane "
         "buckets, the outside reasons, lane_sizing's ruled classes and edge proposal, units.toml, the ledger).", ""]

    # (a) near lane unmatched by bucket x size bin and by unit
    byu = defaultdict(list)
    for r in unm_n:
        byu[r["unit"]].append(r)
    nb_ = sum(len(v) for v in out_n.values())
    check(f"near sizing (a) unmatched near {len(unm_n)} = by unit {sum(map(len, byu.values()))} = by bucket {nb_}",
          len(unm_n) == sum(map(len, byu.values())) == nb_)
    L += [f"### (a) Near lane unmatched: {len(unm_n)}", "", "By bucket x size bin (row size, bytes):", ""]
    L += [f"- {k} {len(out_n[k])}: " + cs(Counter(sbin(r["size"]) for r in out_n[k]), BINS) for k in BK if out_n.get(k)]
    L += ["", f"By unit ({len(byu)} units, count desc): count; buckets; bins", ""]
    for u, rs in sorted(byu.items(), key=lambda kv: (-len(kv[1]), kv[0])):
        L.append(f"- {short(u)} {len(rs)}; " + cs(Counter(bk[id(r)] for r in rs), BK) + "; "
                 + cs(Counter(sbin(r["size"]) for r in rs), BINS))

    # (b) name not admitted, size `-`: the route that would size each pin line
    nna = sum(1 for w in why.values() if w[0] == "name not admitted")
    nb = sorted(p for p, w in why.items() if w == ("name not admitted", "size -"))
    tstarts = sorted({va for va, *_ in name_sites.load_table()})
    brt, BL, bnd = Counter(), [], Counter()
    for p in nb:
        va = int(byva[p]["candidateVA"], 16)
        f, u, g = funcs[va], unit_at(units, ustarts, va), gf.get(va)
        j = bisect.bisect_right(tstarts, va)
        ins = [tstarts[j]] if g and j < len(tstarts) and tstarts[j] < va + g[0] else []
        gw = ("no Ghidra entry at va" if g is None else "non-contiguous" if g[0] != g[1] - va + 1
              else f"table start inside (0x{ins[0]:06X})" if ins else None)
        if gw is None:
            rt, d = "ghidra-extent", f"size 0x{g[0]:X}"
        else:
            ext, cf = None, byte_compare.cut_dir(pin) / u["name"].replace("\\", "__").replace("/", "__")
            if cf.name not in objs and cf.is_file():
                objs[cf.name] = byte_compare.load_obj(cf)[1]
            c = objs.get(cf.name)
            fs = [y for y in c["symbols"].values() if byte_compare.is_func(y) and y["name"] == f["name"]] if c else []
            if fs:
                _s, lo, hi = byte_compare.extent(c, fs[0])
                ext = hi - lo
            rt, d = ("cut-extent", f"size 0x{ext:X}; Ghidra: {gw}") if ext else \
                ("none", gw + ("; no cut object" if c is None else "; no cut func symbol"))
        brt[rt] += 1
        bnd[("boundary pin" if candidates.BOUNDARY.match(f["name"]) else "named", rt)] += 1
        BL.append(f"- {p} 0x{va:06X} {f['name'][:70]} [{f['status']}] {short(u['name'])}: {rt} ({d})")
    check(f"near sizing (b) name not admitted size - {len(nb)} = " + " + ".join(
        f"{k} {brt[k]}" for k in ("ghidra-extent", "cut-extent", "none")),
          sum(brt.values()) == len(nb) and len(nb) <= nna)
    L += ["", f"### (b) Name not admitted, size `-`: {len(nb)} (reason total {nna})", "",
          "Route that would size the pin line: ghidra-extent (corr_near's extent gate: a Ghidra entry at va, contiguous "
          "size == bodyMax - va + 1, no symbols table start inside), cut-extent (only the cut func symbol's extent), "
          "none (why). Line: protoVA candidateVA name unit: route.", "",
          f"- by route: {cs(brt, ('ghidra-extent', 'cut-extent', 'none'))}",
          "- by line name (boundary pin = a cut-boundary label `boundary_<VA>`, candidates.BOUNDARY, not name "
          "evidence: sizing it admits no row name): " + ", ".join(f"{a} {b} {n}" for (a, b), n in sorted(bnd.items())),
          ""] + BL

    # (c) reloc rows: each unresolved (else provisional) target by the naming route that could reach it
    rr = [r for k in RB for r in out_n.get(k, [])]
    amb_t, near_c = defaultdict(list), defaultdict(list)
    for P, _r, es in A:
        for t in es:
            amb_t[t].append(P)
    for r in fx:
        if r["class"] == "near-identical" and r.get("candidateVA"):
            near_c[int(r["candidateVA"], 16)].append(int(r["protoVA"], 16))
    drecs = []

    def code_route(t):
        for P in amb_t.get(t, ()):
            c = next((c for c in YC if ev.get((c, P, t))), None)
            if c:
                return c
        if any(near_chk(S, P, t)["verdict"] == "pass" for P in near_c.get(t, ())):
            return "near-corr"
        if K["slot_rv"].get(t):
            return "D113"
        if any(cls_caller_xref(S, pd, t) for pd, _c in ctx["by_rd"].get(t, ())):
            return "caller-xref"
        return "none: " + ("near_check " + near_chk(S, near_c[t][0], t)["reason"] if near_c.get(t)
                           else "ambiguous body, no ruled class" if t in amb_t else "no proto row reaches it")

    def data_route(t):
        pds = {pd for pd, c in K["abs_all"].get(t, ()) if c != t}
        if len(pds) != 1:
            return "none: " + ("no accepted abs site" if not pds else "abs site conflict")
        pd = next(iter(pds))
        ns = pubs.get(pd, ())
        if len(ns) != 1:
            return "none: " + ("no-public" if not ns else "multi-public")
        n = next(iter(ns))
        if n.startswith("??_7"):
            return "vtable-D113"
        if n.startswith(("??_C@", "__real@")):
            return "literal"
        if not drecs:
            drecs.append(name_sites.data_records(S.img))
        sz = name_sites.rec_size(drecs[0], pd, n)
        return "gdata-size" if isinstance(sz, int) else f"none: {sz}"

    troute, tkind, rfree = {}, {}, Counter()
    for r in rr:
        un = [s for s in r["sites"] if s["resolved"] is None]
        ts = un or [s for s in r["sites"] if not candidates.accepted(s["resolved"], s["target"], funcs)]
        for s in ts:
            t = s["target"]
            if t in troute:
                continue
            tkind[t] = "code" if s["kind"] == "rel" or t in gf else "data"
            troute[t] = ("pinned-provisional" if s["resolved"] is not None
                         else code_route(t) if tkind[t] == "code" else data_route(t))
        rfree["freed" if ts and all(not troute[s["target"]].startswith("none") for s in ts) else "blocked"] += 1
    rc_ = Counter(v.split(":")[0] for v in troute.values())
    RTS = ("pinned-provisional",) + tuple(YC) + ("near-corr", "vtable-D113", "literal", "gdata-size", "none")
    nsub = Counter(v[6:] for v in troute.values() if v.startswith("none"))
    check(f"near sizing (c) reloc rows {len(rr)} = freed if every reachable target named {rfree['freed']} + blocked "
          f"{rfree['blocked']}", rfree["freed"] + rfree["blocked"] == len(rr) and sum(rc_.values()) == len(troute))
    L += ["", f"### (c) Near reloc rows: {len(rr)} ({cs(Counter(bk[id(r)] for r in rr), RB)})", "",
          "Targets: a row's unresolved site targets, else its provisional ones (status not accepted). Code (rel, or a "
          "Ghidra entry): pinned-provisional, the ruled classes via an ambiguous row whose body it is (" + ", ".join(YC)
          + "), near-corr (near_check pass of a near-identical row whose candidateVA it is), D113 (an accepted vtable "
          "slot holds it), caller-xref (an accepted caller site, no other proto dest), else none. Data: pinned-"
          "provisional, else the one proto dest of the accepted callers' abs sites at it, its one PDB public: "
          "vtable-D113 (??_7), literal (??_C@/__real@), gdata-size (pdb_types size of its S_GDATA32 record, name_sites "
          "--promote-data step b), else none.", "",
          f"- targets distinct {len(troute)} (code {sum(1 for k in tkind.values() if k == 'code')}, data "
          f"{sum(1 for k in tkind.values() if k == 'data')}); by route: {cs(rc_, RTS)}",
          f"- none by why: {cs(nsub, sorted(nsub))}",
          f"- rows freed if every reachable target were named {rfree['freed']}, blocked {rfree['blocked']} "
          "(stdsig-reloc rows also need the std route)"]

    # (d) ??_G rows and their class ctors
    G_RE = re.compile(r"^\?\?_G(.+)@@[A-Z][A-Z]EPAXI@Z$")
    gall = [r for r in cand if r.get("lane") == "ambiguous" and r["symbol"].startswith("??_G")]
    gpass = [r for r in gall if r["pass"]]
    gr = sorted((r for r in gpass if (r["symbol"], r["va"]) not in matched), key=lambda r: r["va"])
    msym = {s for s, _v in matched}
    crow = defaultdict(list)  # candidates rows of ctors by class prefix lookup
    for r in cand:
        if r["symbol"].startswith("??0"):
            crow[r["symbol"]].append(r)
    ctor_pub = defaultdict(set)
    for n, vs in ctx["pubname"].items():
        if n.startswith("??0"):
            ctor_pub[n].update(vs)
    ycls = {P: c for (P, _r, _es), c in zip(A, K["ycls"])}

    def ctor_place(X):
        pre = "??0" + X + "@@"
        if any(s.startswith(pre) for s in msym):
            return "matched already", "-"
        named = sorted(f["status"] for f in funcs.values() if f["name"].startswith(pre))
        ok_ = [s for s in named if s in acc_st or s == "near-corr"]
        rt = f"named ({ok_[0]})" if ok_ else f"pinned-provisional ({named[0]})" if named else None
        crs = [r for s, rs in crow.items() if s.startswith(pre) for r in rs if (s, r["va"]) not in matched]
        if crs:
            r = crs[0]
            ln = r.get("lane", "identical")
            pl = f"{ln} lane " + (bk.get(id(r), "?") if ln != "ambiguous" else "pass" if r["pass"] else "fail")
            return pl, rt or ("name pinned, row in lane" if ln != "ambiguous" else "none")
        pvs = sorted(v for n, vs in ctor_pub.items() if n.startswith(pre) for v in vs)
        if not pvs:
            return "no proto row: no ctor public", rt or "none"
        for v in pvs:
            fr = byva.get(f"0x{v:08X}")
            if fr is None:
                continue
            if fr["class"] == "ambiguous":
                c = ycls.get(v, "none")
                return f"ambiguous ({c})", rt or (c if c != "none" else "none")
            if fr["class"] == "near-identical":
                w = why.get(fr["protoVA"])
                rv = int(fr["candidateVA"], 16) if fr.get("candidateVA") else None
                nc = rv is not None and near_chk(S, v, rv)["verdict"] == "pass"
                return f"outside lane: {w[0]}" + (f" ({w[1]})" if w and w[1] else "") if w else "near lane", \
                    rt or ("near-corr" if nc else "none")
            return f"class {fr['class']}", rt or "none"
        return "no proto row: public, no functions.jsonl row", rt or "none"

    gpl, GL, gnb = Counter(), defaultdict(list), Counter()
    for r in gr:
        m = G_RE.match(r["symbol"])
        pl, rt = ctor_place(m.group(1)) if m else ("no class parse", "none")
        gpl[pl] += 1
        note = NOTES.get(r["symbol"]) or NOTES_VA.get(r["va"])  # 5.4 T12.1.c7: guard by NOTES/NOTES_VA
        if note:
            used.add(r["symbol"] if r["symbol"] in NOTES else r["va"])
            gnb[note[0]] += 1
        GL[pl].append(f"  - 0x{r['va']:06X} {r['symbol'][:70]} {short(r['unit'])}: route {rt}"
                      + (f" — {note[0]}: {note[1]}" if note else ""))
    check(f"near sizing (d) ??_G passing unmatched {len(gr)} = by ctor place {sum(gpl.values())}",
          sum(gpl.values()) == len(gr) == len(gpass) - sum(1 for r in gpass if (r["symbol"], r["va"]) in matched))
    L += ["", f"### (d) `??_G` rows: {len(gr)}", "",
          "Filter: candidates.jsonl lane ambiguous, `symbol` starts `??_G` (names[0] is undecorated), pass, not in "
          f"matched_set. Reconcile: lane `??_G` rows {len(gall)}, passing {len(gpass)}, passing matched "
          f"{len(gpass) - len(gr)}, passing unmatched {len(gr)}. Class X from `??_GX@@?AEPAXI@Z`; ctor = PDB publics / "
          "candidates rows `??0X@@`. Place: matched already, a candidates lane row (identical, near + bucket, "
          "ambiguous pass/fail), else the ctor public's functions.jsonl row (ambiguous + settling class, outside "
          "reason, class), else no proto row. Route: named (symbols status), a ruled class, near-corr, or none. "
          "A row a NOTES/NOTES_VA key guards ends ` — <bucket>: <reason>` (5.4 T12.1.c7).", "",
          f"- guarded by NOTES/NOTES_VA {sum(gnb.values())}: {cs(gnb, sorted(gnb)) or 'none'}", ""]
    for pl in sorted(GL, key=lambda k: (-gpl[k], k)):
        L += [f"- {pl}: {gpl[pl]}"] + GL[pl]
    # 5.4 T12.1.c7: other ambiguous-lane rows (not `??_G`) a NOTES/NOTES_VA key guards; listed so the key is used
    go = sorted((r for r in cand if r.get("lane") == "ambiguous" and not r["symbol"].startswith("??_G")
                 and (r["symbol"], r["va"]) not in matched
                 and (NOTES.get(r["symbol"]) or NOTES_VA.get(r["va"]))), key=lambda r: r["va"])
    L += ["", f"Other ambiguous-lane rows (not `??_G`, unmatched) a NOTES/NOTES_VA key guards: {len(go)}", ""]
    for r in go:
        note = NOTES.get(r["symbol"]) or NOTES_VA.get(r["va"])
        used.add(r["symbol"] if r["symbol"] in NOTES else r["va"])
        L.append(f"- 0x{r['va']:06X} {r['symbol'][:70]} {short(r['unit'])} — {note[0]}: {note[1]}")

    # (e) unit not delink by unit
    nd = [p for p, w in why.items() if w == ("cut", "unit not delink")]
    cu = Counter()
    for p in nd:
        u = unit_at(units, ustarts, int(byva[p]["candidateVA"], 16))
        cu[(u["name"], u["index"])] += 1
    se = [k for k in cu if k in K["esett"]]
    check(f"near sizing (e) unit not delink {len(nd)} = by unit {sum(cu.values())} ({len(cu)} units; settled-edge "
          f"{len(se)} units, {sum(cu[k] for k in se)} rows)", sum(cu.values()) == len(nd))
    L += ["", f"### (e) Outside, unit not delink: {len(nd)} ({len(cu)} units)", "",
          "Count desc; `settled-edge` = the unit has >= 1 M27 ambiguous edge a ruled or candidate class settles "
          f"(edge proposal; {len(K['esett'])} units).", ""]
    L += [f"- {short(n)}#{i} {c}" + (" settled-edge" if (n, i) in K["esett"] else "")
          for (n, i), c in sorted(cu.items(), key=lambda kv: (-kv[1], kv[0]))]

    # (f) fold rows
    fby = defaultdict(int)
    for x in candidates.load_jsonl(candidates.need(candidates.FOLDS)):
        fby[int(x["retailVA"], 16)] += len(x.get("protos", ()))
    fl = sorted(p for p, w in why.items() if w[0] == "fold")
    FL, pays = [], 0
    for p in fl:
        P, va = int(p, 16), int(byva[p]["candidateVA"], 16)
        u = unit_at(units, ustarts, va)
        dl = bool(u and u["kind"] == "game" and u["delink"])
        nc, k1 = near_chk(S, P, va), cls_k1(S, P, va)
        ok = dl and (nc["verdict"] == "pass" or k1)
        pays += ok
        al = funcs.get(va)
        FL.append(f"- {p} 0x{va:06X} {byva[p]['names'][0][:60]}: group {fby.get(va, 0)}; unit "
                  f"{short(u['name']) if u else '-'} delink {'yes' if dl else 'no'}; alias named "
                  f"{al['name'][:50] + ' (' + al['status'] + ')' if al else 'no'}; near_check {nc['reason']}"
                  f"{'; k1' if k1 else ''} -> {'lane' if ok else 'no'}")
    check(f"near sizing (f) fold {len(fl)} = would enter the lane {pays} + not {len(fl) - pays}",
          len(fl) == sum(1 for w in why.values() if w[0] == "fold"))
    L += ["", f"### (f) Outside, fold: {len(fl)}", "",
          "Line: protoVA foldVA name: fold group size (retail_folds protos at the VA); owning unit, delinked; another "
          "alias named in symbols at the VA; near_check reason (k1 if cls_k1) -> lane if delinked and (pass or k1).", ""]
    L += FL + ["", f"- verdict: a fold-VA naming rule (C0154) would put {pays} row(s) in the lane: "
               + ("pays" if pays else "does not pay")]

    # (g) pilot ranking
    gcls = defaultdict(list)  # class X -> its ??_G lane rows (any unit)
    for r in gall:
        m = G_RE.match(r["symbol"])
        if m and (r["symbol"], r["va"]) not in matched:
            gcls[m.group(1)].append(r)
    rdy = ("ready", "ready-opt-unknown")
    PR = []
    for u, rs in byu.items():
        if len(rs) < 3:
            continue
        nr = sum(1 for r in rs if bk[id(r)] in rdy)
        nbin = len({sbin(r["size"]) for r in rs})
        pair = next((r["symbol"] for r in rs if r["symbol"].startswith("??0") and bk[id(r)] in rdy + RB
                     and any(g["pass"] or all(v["pass"] for k, v in g["checks"].items() if k != "reloc")
                             for g in gcls.get(r["symbol"][3:].split("@@")[0], ()))), None)
        at = [tries(r) for r in rs]
        PR.append((-nr, -nbin, pair is None, sum(at), u, len(rs), sum(1 for x in at if x), pair))
    PR.sort()
    nu3 = sum(1 for v in byu.values() if len(v) >= 3)
    check(f"near sizing (g) pilot units ranked {len(PR)} = near units with >= 3 unmatched {nu3}", len(PR) == nu3)
    L += ["", f"### (g) Pilot ranking: near units with >= 3 unmatched rows: {len(PR)} (top 8)", "",
          "Rank: ready rows (ready, ready-opt-unknown) desc, distinct size bins desc, a ctor row (ready or reloc) with "
          "its `??_G` (pass, or failing reloc only) first, ledger attempts asc. No pick.", ""]
    L += [f"{i}. {short(u)}: rows {n}, ready {-a}, bins {-b}, ctor+??_G {p or '-'}, attempts {t} on {na} rows"
          for i, (a, b, _np, t, u, n, na, p) in enumerate(PR[:8], 1)]
    return L + [""]
