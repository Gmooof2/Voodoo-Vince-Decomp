"""T3.c5 scratch: the registerme / abs-site evidence classes over their census rows (read-only, nothing written
outside this folder). Usage: PY check_classes.py [--out FILE]

registerme row P (residue would: registerme) settles at t when ALL hold:
  R1 P has one PDB public ??0RegisterMe@X@@QAE@XZ (X from the name)
  R2 t is a recounted body of P (S.eset[P]) and img.match(P, t, len) (masked-equal)
  R3 P's body pushes exactly one ??_C@ literal, t's body exactly one .rdata/.data NUL-terminated literal, same mask
     offset, bytes equal through NUL
  R4 the retail literal text == X                       (R2-R4 = pool_buckets.rm_scan, D133)
  R5 exactly one body of P meets R2-R4
  R6 no other row of the class meets R2-R4 at t
  R7 name_sites' writer chain at (P, t): no other name at t, P's public named nowhere else, callee bytes (check())
abs-site row P settles at t when ALL hold (ambiguous residue rows, pool_buckets.cls_abs_site, D134):
  A1 t is a recounted body of P
  A2 an accepted caller (symbols.txt / pin, unique public, masked-equal) has an abs mask whose proto dest is P and
     whose retail dest is t (agree >= 1)
  A3 every accepted-caller abs site of P reaches t (no disagreeing site)
  A4 every accepted-caller abs site reaching t carries P (no other proto dest at t)
  A5 exactly one body of P meets A1-A4; A6 R7's writer chain
near / absent rows (no recounted body): the census's test on abs_all (every accepted abs site of P reaches one rd,
every site at rd carries P), plus N1 img.match(P, rd, len) for a bytes-backed name.
"""
import argparse
import re
import sys
import tomllib
from collections import Counter, defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(REPO / "tools"))
import name_sites  # noqa: E402
import pool_buckets  # noqa: E402

RES = REPO / "docs" / "matching" / "ambiguous_residue.md"
CEN = REPO / "docs" / "matching" / "offpool_census.md"
ROW = re.compile(r"^- (0x[0-9A-F]{8}) (\S+) len (\d+), .*\| would: ([a-z0-9, -]+) \|")


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(Path(__file__).parent / "check_classes.txt"))
    a = ap.parse_args(argv)
    rows = defaultdict(list)
    for ln in RES.read_text(encoding="utf-8").splitlines():
        m = ROW.match(ln)
        if m:
            for w in m.group(4).split(", "):
                rows[w].append((int(m.group(1), 16), m.group(2)))
    na = [(int(m.group(1), 16), m.group(2), m.group(3)) for ln in CEN.read_text(encoding="utf-8").splitlines()
          if (m := re.match(r"^- (0x[0-9A-F]{8}) (\S+) \| \d+ \| \S+ \| (near outside the lane|absent) \(b\) \| "
                            r"abs-site \|", ln))]
    print(f"PROGRESS: rows registerme {len(rows['registerme'])} abs-site {len(rows['abs-site'])} near/absent {len(na)}")
    img, pubs, procs = name_sites.load()
    S, tab_va, tab_name, pub_vas, _u = name_sites.amb_state(img, pubs, procs)
    matched = {f["symbol"] for f in tomllib.loads((REPO / "config" / "matched_set.toml").read_text(encoding="utf-8"))
               .get("function", [])}
    rm_x, rm_ok, rm_row, _d = pool_buckets.rm_scan(img, pubs, S.rlen, S.eset)
    print("PROGRESS: state 1/1")
    L = []

    def landed(P, t):  # the row's public already in the table at t; matched_set lists it
        n = sorted(pubs.get(P, ()))
        return ("pinned" if n and t in tab_name.get(n[0], ()) else "unpinned",
                "matched" if n and n[0] in matched else "unmatched")

    def run(cls, pred):
        cnt, land, ex = Counter(), Counter(), {}
        at = defaultdict(set)
        for P, _n in rows[cls]:
            for t in S.eset.get(P, ()):
                if pred(P, t):
                    at[t].add(P)
        for P, nm in rows[cls]:
            es = sorted(S.eset.get(P, ()))
            ok = [t for t in es if pred(P, t)]
            if not es:
                r = "no-body"
            elif not ok:
                r = f"no-body-passes ({rm_row.get(P, 'N') if cls == 'registerme' else 'site'})"
            elif len(ok) > 1:
                r = "R5/A5 multi-body"
            elif at[ok[0]] - {P}:
                r = "R6 body-claimed-by-other-row"
            else:
                t = ok[0]
                why, _e = name_sites.amb_verdict(S, procs, tab_va, tab_name, pub_vas, cls, P, t)
                r = "settled" if why in (None, "already-named") else f"R7/A6 {why}"
                land[(r,) + landed(P, t)] += 1
                if r == "settled":
                    ex.setdefault("settled", (P, nm, t, why))
            cnt[r] += 1
            ex.setdefault(r, (P, nm, ok[:2]))
        L.append(f"## {cls}: rows {len(rows[cls])} = " + " + ".join(f"{k} {v}" for k, v in sorted(cnt.items())))
        L.append("- one-body rows by landing: " + ", ".join(f"{r} {a}/{b} {v}" for (r, a, b), v in sorted(land.items())))
        for k, v in sorted(ex.items()):
            L.append(f"- example {k}: " + " ".join(f"0x{x:08X}" if isinstance(x, int) else str(x) for x in v))
        print(f"PROGRESS: classes {'12'[cls == 'abs-site']}/2")

    run("registerme", lambda P, t: pool_buckets.cls_registerme(S, P, t))
    run("abs-site", lambda P, t: S.pred["abs-site"](S, P, t))

    # near / absent abs-site rows: the census test on abs_all (index rebuilt here, same function)
    _pd, _rd, _src, abs_all, _o = pool_buckets.abs_index(img, S.ctx, name_sites.SYMS_PIN)
    inv = defaultdict(set)
    for rd, v in abs_all.items():
        for pd, cva in v:
            if cva != rd:
                inv[pd].add(rd)
    cnt = Counter()
    L.append(f"## abs-site near/absent rows: {len(na)}")
    for P, nm, pool in na:
        rds = inv.get(P, set())
        if len(rds) != 1:
            r = f"sites reach {len(rds)} VAs"
        else:
            rd = next(iter(rds))
            if not all(pd == P for pd, cva in abs_all[rd] if cva != rd):
                r = "other proto dest at rd"
            else:
                ln_ = procs.get(P)
                mt = img.match(P, rd, ln_) if ln_ else None
                nms = sorted(tab_va.get(rd, ()))
                own = sorted(pubs.get(P, ()))
                r = "N1 masked-equal" if mt is not None else "N1 not masked-equal (site-corr only)"
                r += "; rd named " + ("own" if own and own[0] in nms else "other" if nms else "none")
                r += "; " + ("matched" if own and own[0] in matched else "unmatched")
                L.append(f"- 0x{P:08X} {nm} ({pool}) rd 0x{rd:08X} sites {sum(1 for _ in abs_all[rd])}: {r}"
                         f"{' ' + nms[0] if nms and own and own[0] not in nms else ''}")
        cnt[r] += 1
    L.append("- by reason: " + "; ".join(f"{k} {v}" for k, v in sorted(cnt.items())))
    Path(a.out).write_text("\n".join(L) + "\n", encoding="utf-8")
    print("\n".join(L[:12]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
