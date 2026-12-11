"""T3.c5 scratch: the registerme rows refused callee-bytes: what each body's outgoing dests are named (read-only).
Prints counts only (named / unnamed outgoing rel+abs dests, and whether the push at +0x1A is a named creationFunc)."""
import re
import struct
import sys
from collections import Counter
from pathlib import Path

REPO = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(REPO / "tools"))
import name_sites  # noqa: E402
import pool_buckets  # noqa: E402
import proto_map  # noqa: E402

ROW = re.compile(r"^- (0x[0-9A-F]{8}) \S+ len \d+, .*\| would: registerme \|")
rows = [int(m.group(1), 16) for ln in (REPO / "docs/matching/ambiguous_residue.md").read_text(encoding="utf-8")
        .splitlines() if (m := ROW.match(ln))]
img, pubs, procs = name_sites.load()
S, tab_va, tab_name, pub_vas, _u = name_sites.amb_state(img, pubs, procs)
c = Counter()
ex = []
for P in rows:
    ok = [t for t in sorted(S.eset.get(P, ())) if pool_buckets.cls_registerme(S, P, t)]
    if len(ok) != 1:
        continue
    t = ok[0]
    why, _e = name_sites.amb_verdict(S, procs, tab_va, tab_name, pub_vas, "registerme", P, t)
    if why != "callee-bytes":
        continue
    n = S.rlen[P]
    pb, rb = img.pbytes(P, n), img.rbytes(t, n)
    un = []
    for o, _w, k in proto_map.mask_proc(pb, P, img.plo, img.phi)[0]:
        rd, pd = name_sites.target(rb, t, o, k), name_sites.target(pb, P, o, k)
        if img.pexec(pd) and not (set(tab_va.get(rd, ())) & set(pubs.get(pd, ()))):
            un.append((o, ("unnamed " if not tab_va.get(rd) else "named-other(" + ",".join(sorted(tab_va[rd]))[:50] + ") ") +
                       sorted(pubs.get(pd, ["?"]))[0][:40]))
    c[tuple(sorted({u[1].split("@")[0] + ("@" + u[1].split("@")[2] if u[1].count("@") > 2 else "")
                    for u in un}))] += 1
    if len(ex) < 3:
        ex.append((f"0x{P:08X}", f"0x{t:08X}", un))
print(f"callee-bytes rows {sum(c.values())}; unnamed exec dests by proto name shape:")
for k, v in c.most_common():
    print(f"  {v}: {k}")
for e in ex:
    print("  e.g.", e)
