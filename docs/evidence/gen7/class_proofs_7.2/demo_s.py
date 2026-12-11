"""7.2 T3.c3 scratch: class S shown rows and swap plant.
CLI: demo_s.py <static A> <static B> <freed function symbol> -> lines; appends to result_s.txt.
Writes pin_s_shown.txt (A, B retagged corr-verified by class S) and pin_s_plant.txt (A and B names swapped, HEAD tag).
Existing layers: pin_rows State.replant under the HEAD tag, D113 site-bundle and the class tag; candidates.compute()
with SYMS_PIN repointed (demo_v.cand_row)."""
import sys

import common
from check_s import S
from demo_v import cand_row, pin_fails

STAG = "proto-pdb-public+site-corr+single-caller"  # scratch tag of the class (no TAGS entry at HEAD)
TAGS = [("HEAD", None, None), ("D113 site-bundle", "proto-pdb-public+site-corr+site-bundle", "corr-verified"),
        ("class S", STAG, "corr-verified")]


def main(argv):
    a, b, fsym = argv
    s0 = common.state()
    c0 = S(s0)
    ra, rb = s0.by_row_name[a][0], s0.by_row_name[b][0]
    fva = next(iter(common.accepted_vas(s0, fsym)))
    out = [f"== class S shown rows 0x{ra['va']:08X} {a}, 0x{rb['va']:08X} {b} (HEAD {ra['tag']} {ra['status']}); "
           f"block 0x{fva:08X} {fsym}"]
    for r in (ra, rb):
        why, info = c0.check(r["va"], r["name"])
        out.append(f"HEAD class S check {r['name']}: {why or 'settled'} {info}")
        out.append(f"HEAD pin_rows {r['name']}: {r['fails'] or 'none'}")
    for label, tag, st in TAGS[1:]:
        p = common.write_pin_copy(common.HERE / ("pin_s_shown.txt" if label == "class S" else "pin_s_tmp.txt"),
                                  {r["line"]: common.row_line(r, tag=tag, status=st) for r in (ra, rb)})
        s1, fa = pin_fails(s0, p, ra["va"], a)
        _s, fb = pin_fails(s0, p, rb["va"], b)
        out.append(f"pin_rows retagged {label} ({st}): {a} {fa or 'pass'}; {b} {fb or 'pass'}")
        if label == "class S":
            c1 = S(s1)
            out.append("scratch pin_s_shown.txt: class S check: " + "; ".join(
                f"{r['name']} {c1.check(r['va'], r['name'])[0] or 'settled'}" for r in (ra, rb)))
    out.append(f"candidates reloc of 0x{fva:08X} at HEAD pins: {cand_row(common.pin_rows.PIN, fva)}")
    out.append(f"candidates reloc of 0x{fva:08X} on pin_s_shown.txt: {cand_row(common.HERE / 'pin_s_shown.txt', fva)}")
    for label, tag, st in TAGS:
        ed = {ra["line"]: common.row_line(ra, name=b, tag=tag, status=st),
              rb["line"]: common.row_line(rb, name=a, tag=tag, status=st)}
        p = common.write_pin_copy(common.HERE / ("pin_s_plant.txt" if label == "HEAD" else "pin_s_tmp.txt"), ed)
        s2, fa = pin_fails(s0, p, ra["va"], b)
        _s, fb = pin_fails(s0, p, rb["va"], a)
        if label == "HEAD":
            c2 = S(s2)
            for va, n in ((ra["va"], b), (rb["va"], a)):
                why, info = c2.check(va, n)
                got = info.get("got")
                out.append(f"PLANT 0x{va:08X} {n}: class S " + (f"REFUSED {why}" + (f" (counterpart 0x{got:08X})" if got else "")
                                                               if why else "NOT REFUSED"))
        out.append(f"plant pin_rows ({label}, {tag or ra['tag']} {st or ra['status']}): {b}@0x{ra['va']:08X} "
                   f"{fa or 'pass'}; {a}@0x{rb['va']:08X} {fb or 'pass'}")
    (common.HERE / "pin_s_tmp.txt").unlink(missing_ok=True)
    txt = "\n".join(out) + "\n"
    with open(common.HERE / "result_s.txt", "a", encoding="utf-8") as fh:
        fh.write(txt)
    print(txt)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
