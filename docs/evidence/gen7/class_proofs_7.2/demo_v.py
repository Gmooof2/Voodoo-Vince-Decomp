"""7.2 T3.c3 scratch: class V shown row and sibling plant.
CLI: demo_v.py <??_7X@@6B@> <freed function symbol> -> lines; appends to result_v.txt.
Writes scratch pin copies beside itself: pin_v_shown.txt (X retagged corr-verified by class V), pin_v_plant.txt
(X's row renamed to sibling Y, Y's own row dropped). Existing layers on each copy: pin_rows State.replant (the gate's
own control path) under the HEAD tag and D113/M30 tags; candidates.compute() with SYMS_PIN repointed."""
import argparse
import sys
from collections import Counter

import common
from common import pin_rows
from check_v import V

VTAG = "proto-pdb-public+site-corr+vptr-store"  # scratch tag of the class (no TAGS entry at HEAD)
TAGS = [("HEAD", None, None), ("D113 slot-bytes", "proto-pdb-public+site-corr+slot-bytes", "corr-verified"),
        ("M30 slot-names", "proto-pdb-public+site-corr+slot-names", "corr-verified"), ("class V", VTAG, "corr-verified")]


def pin_fails(s0, path, va, name):
    s = s0.replant(path)
    rs = [r for r in s.by_row_va.get(va, ()) if r["name"] == name]
    return s, (rs[0]["fails"] if rs else ["no-row"])


def cand_row(pin_path, fva):
    import candidates
    candidates.ARGS = argparse.Namespace(config=None)
    old = candidates.SYMS_PIN
    candidates.SYMS_PIN = pin_path
    try:
        res = candidates.compute()
    finally:
        candidates.SYMS_PIN = old
    for key in ("out", "near"):  # identical/ambiguous rows in out, near rows in near
        for r in res[key]:
            if r["va"] == fva:
                return key, r["checks"]["reloc"]
    return None


def base_ctor(s, cls):
    """First ??0 public called (rel32) by the proto ctor(s) of class cls -> set of names."""
    out = set()
    for n, ps in s.byname.items():
        if not n.startswith("??0" + cls):
            continue
        for p in ps:
            ln = s.procs.get(p)
            b = s.img.pbytes(p, ln) if ln else None
            if not b:
                continue
            masks, _e = pin_rows.mask_proc(b, p, s.img.plo, s.img.phi)
            for o, _w, k in masks:
                if k == "rel":
                    t = pin_rows.target(b, p, o, k)
                    calls = {x for x in s.pubs.get(t, ()) if x.startswith("??0") and not x.startswith("??0" + cls)}
                    if calls:
                        out |= calls
                        break
    return out


def main(argv):
    x, fsym = argv[0], argv[1]
    s0 = common.state()
    v0 = V(s0)
    out = []
    row = next(r for r in s0.by_row_name[x])
    va = row["va"]
    fva = next(iter(common.accepted_vas(s0, fsym)))
    why, info = v0.check(va, x)
    out.append(f"== class V shown row 0x{va:08X} {x} (HEAD {row['tag']} {row['status']}); blocks 0x{fva:08X} {fsym}")
    out.append(f"HEAD class V check: {why or 'settled'}; slots {info.get('slots')} differ {info.get('slots_differ')}; own "
               + "; ".join(f"{n}@{rv and hex(rv)} {h}" for n, rv, h in info.get("own", ())))
    out.append(f"HEAD pin_rows row fails: {row['fails'] or 'none'}")
    for label, tag, st in TAGS[1:]:
        p = common.write_pin_copy(common.HERE / "pin_v_tmp.txt", {row["line"]: common.row_line(row, tag=tag, status=st)})
        _s, f = pin_fails(s0, p, va, x)
        out.append(f"pin_rows on X retagged {label} ({st}): {f or 'pass'}")
    shown = common.write_pin_copy(common.HERE / "pin_v_shown.txt",
                                  {row["line"]: common.row_line(row, tag=VTAG, status="corr-verified")})
    s1, _f = pin_fails(s0, shown, va, x)
    w1, _i = V(s1).check(va, x)
    out.append(f"scratch pin_v_shown.txt: class V check on the retagged row: {w1 or 'settled'}")
    out.append(f"candidates reloc of 0x{fva:08X} at HEAD pins: {cand_row(common.pin_rows.PIN, fva)}")
    out.append(f"candidates reloc of 0x{fva:08X} on pin_v_shown.txt: {cand_row(shown, fva)}")
    # sibling plant: same proto slot count, same base ctor, most shared proto slot targets
    cls = x[4:-3]
    px = next(iter(s0.byname[x]))
    xs = [pv for pv, _rv in s0.vt_slots(px, va)]
    xb = base_ctor(s0, cls)
    sib = []
    for pv, n in v0.vtp.items():
        if n == x or not n.endswith("@@6B@") or len(s0.byname.get(n, ())) != 1:
            continue
        ys = [p for p, _r in s0.vt_slots(pv, va)]
        if len(ys) != len(xs) or not xb or base_ctor(s0, n[4:-3]) != xb:
            continue
        sib.append((sum(a == b for a, b in zip(xs, ys)), n))
    sib.sort(reverse=True)
    out.append(f"siblings (same proto slot count {len(xs)}, same base ctor {sorted(xb)}): {len(sib)}; top "
               + ", ".join(f"{n} shared {k}" for k, n in sib[:3]))
    y = sib[0][1]
    yrows = {r["line"]: None for r in s0.by_row_name.get(y, ())}
    for label, tag, st in TAGS:
        ed = dict(yrows)
        ed[row["line"]] = common.row_line(row, name=y, tag=tag, status=st)
        p = common.write_pin_copy(common.HERE / ("pin_v_plant.txt" if label == "HEAD" else "pin_v_tmp.txt"), ed)
        s2, f = pin_fails(s0, p, va, y)
        if label == "HEAD":
            w2, i2 = V(s2).check(va, y)
            out.append(f"PLANT 0x{va:08X} {y} (X's row renamed, Y's own rows dropped: {len(yrows)}): class V REFUSED "
                       f"{w2}; own " + "; ".join(f"{n}@{rv and hex(rv)} {h}" for n, rv, h in i2.get("own", ()))
                       if w2 else f"PLANT {y}: class V NOT REFUSED")
        out.append(f"plant pin_rows ({label}, {row['tag'] if tag is None else tag} {st or row['status']}): {f or 'pass'}")
    (common.HERE / "pin_v_tmp.txt").unlink(missing_ok=True)
    txt = "\n".join(out) + "\n"
    with open(common.HERE / "result_v.txt", "a", encoding="utf-8") as fh:
        fh.write(txt)
    print(txt)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
