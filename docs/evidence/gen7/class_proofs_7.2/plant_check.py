"""T3.c5 scratch: plant a sibling row's name at this row's body and run the class's own evidence on it.
Usage: PY plant_check.py registerme|abs-site P_ROW [P_SIBLING]   (proto VAs, hex)
Without P_SIBLING: list the class rows whose recounted bodies include P_ROW's settled body (byte-identical siblings).
The plant is (P_SIBLING, t) with t = P_ROW's one settled body; bytes: img.match(P_SIBLING, t) is printed to show the
masks cannot tell them apart; the refusal must come from the literal (registerme) or the abs sites (abs-site)."""
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(REPO / "tools"))
import name_sites  # noqa: E402
import pool_buckets  # noqa: E402

cls, P = sys.argv[1], int(sys.argv[2], 16)
img, pubs, procs = name_sites.load()
S, tab_va, tab_name, pub_vas, _u = name_sites.amb_state(img, pubs, procs)
pred = (lambda p, t: pool_buckets.cls_registerme(S, p, t)) if cls == "registerme" else \
    (lambda p, t: S.pred["abs-site"](S, p, t))
ok = [t for t in sorted(S.eset.get(P, ())) if pred(P, t)]
assert len(ok) == 1, f"row 0x{P:08X} has {len(ok)} passing bodies"
t = ok[0]
nm = lambda p: sorted(pubs.get(p, ["-"]))[0]  # noqa: E731
print(f"row 0x{P:08X} {nm(P)} settles at t 0x{t:08X} (len {S.rlen[P]})")
if len(sys.argv) < 4:
    sib = sorted(p for p, es in S.eset.items() if t in es and p != P)
    print(f"siblings with t among their bodies: {len(sib)}; first 8: " +
          ", ".join(f"0x{p:08X} {nm(p)}" for p in sib[:8]))
    sys.exit(0)
P2 = int(sys.argv[3], 16)
t2 = [x for x in sorted(S.eset.get(P2, ())) if pred(P2, x)]
print(f"sibling 0x{P2:08X} {nm(P2)}: own settled body {', '.join(f'0x{x:08X}' for x in t2) or '-'}; "
      f"t in its bodies: {t in S.eset.get(P2, ())}")
m = img.match(P2, t, S.rlen[P2])
print(f"bytes: img.match(sibling, t, {S.rlen[P2]}) = {'masked-equal' if m is not None else 'differs'}")
print(f"PLANT: {nm(P2)} at 0x{t:08X}")
if cls == "registerme":
    rx, rok, rrow, rd = pool_buckets.rm_scan(img, pubs, S.rlen, {P2: {t}})
    code = rrow.get(P2)
    txt = next((x[2] for x in rd if x[0] == P2), None)
    print(f"class check: rm_scan code {code} (S settle; D literal bytes equal, text != X; M bytes refused; N no single "
          f"equal literal pair); X = {rx.get(P2)}; t's literal reads {rx.get(P)} (R4 on the settled row){txt or ''}")
    why = {"N": "R3 pushed literal bytes differ (proto ??_C@ of X vs retail literal at t)",
           "D": "R4 literal text != X", "M": "R2 not masked-equal"}.get(code)
    print(f"REFUSED registerme: {why}" if code != "S" else "NOT REFUSED")
else:
    sites = [(rd, c) for rd, c in S.abs_pd.get(P2, ()) if c != t]
    at_t = [(pd, c) for pd, c in S.abs_rd.get(t, ()) if c != t]
    print(f"class check: sites of sibling {[(f'0x{rd:08X}', f'caller 0x{c:08X}') for rd, c in sites]}; "
          f"sites at t carry {[(f'0x{pd:08X}', f'caller 0x{c:08X}') for pd, c in at_t]}")
    agree = any(rd == t for rd, _c in sites)
    dis = [rd for rd, _c in sites if rd != t]
    other = [pd for pd, _c in at_t if pd != P2]
    v = pool_buckets.cls_abs_site(S, P2, t)
    ps = name_sites.amb_push_start(S, P2, t)
    print(f"A2 agree {agree}; A3 disagreeing sites {len(dis)}; A4 other proto dests at t {len(other)}; "
          f"cls_abs_site {v}; push-start {ps}")
    print("REFUSED abs-site: " + ("no-agreeing-site " if not agree else "") + ("site-disagrees " if dis else "")
          + ("other-proto-dest-at-t" if other else "") if not (v or ps) else "NOT REFUSED")
