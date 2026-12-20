"""Fixture checks for census.py / lex.py (known-good and known-bad lines in fixtures/src/a/fix.cpp). Exit 1 on any miss."""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import census  # noqa: E402

FIX = HERE / "fixtures" / "src" / "a" / "fix.cpp"
EXPECT = {
    "ifdef_nm": 1, "ifndef_nm": 1, "else_in_nm": 2, "if0": 1,
    "inc_relative": 1, "inc_srcroot": 1, "inc_bare": 1, "inc_angle": 2, "inc_string": 1,
    "blockcomment_lines": 2, "classdef_col0": 2, "helper_def": 2, "ns_std": 1, "pad_decl": 1, "field_decl": 1,
    "matched_funcs": 1, "fake_own": 1, "fake_trail": 2, "fake_matched": 2, "fake_nm": 1,
    "no_before_after": 2, "fake_handform": 1, "fake_handform_no_stands": 0, "stands_not_after_fake": 0,
    "best_obj100": 1, "best_bytesok": 1, "best_claim": 1, "name_pdb_trail": 1, "name_pdb_own": 2, "names_line": 1,
    "pat_model": 3, "pat_model_nm": 2, "pat_model_other": 1, "pat_count": 2, "pat_tool": 3, "pat_tool_matched": 2,
    "pat_id_task": 2, "pat_id_cookbook": 1, "pat_id_rule": 1, "pat_id_research": 1, "pat_id_record": 1,
    "pat_any_id": 3, "pat_any_id_matched": 1, "pat_any_id_nm": 1, "pat_any_id_other": 1, "pat_hash": 1,
    "own_free": 10, "own_free_matched": 2, "own_free_nm": 4, "own_free_other": 4, "own_free_cont": 1,
    "own_FUNCTION": 2, "own_NAME": 2, "own_NAMES": 1, "own_stands": 1, "own_best": 1,
}


def main():
    c, crows, hrows, drows = census.scan_file(FIX, {0x00125F88})
    bad = 0
    for k, v in EXPECT.items():
        if c.get(k, 0) != v:
            print(f"MISS {k}: got {c.get(k, 0)} want {v}")
            bad += 1
    # known-bad lines must not be picked up
    texts = [r[-1] for r in crows]
    if any("not // a comment" in t or "a comment" == t for t in texts):
        print("MISS: string literal // read as a comment")
        bad += 1
    if any(r[3] == "free" and "T1.c1" in r[-1] for r in crows):
        print("MISS: block comment read as // comment")
        bad += 1
    names = sorted(d[3] for d in drows)
    if names != ["Base", "Derived"]:
        print(f"MISS classdefs {names}")
        bad += 1
    hn = sorted(h[2] for h in hrows)
    if hn != ["Helper", "swap2"]:
        print(f"MISS helpers {hn}")
        bad += 1
    locs = {(r[1]): r[5] for r in crows}
    print(f"fixture: {len(EXPECT) + 4 - bad}/{len(EXPECT) + 4} checks pass")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
