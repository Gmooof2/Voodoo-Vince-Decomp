# 7.2 T3 class proofs (moved from .run/7.2/t3/c3 and c5 by 7.2 T13)

Scratch prototypes of the evidence classes T3 proved but did not apply (V7.2-C8..C10; technique C0185).
7.3 rules classes V and S; these are the working checks to port into pin_rows/name_sites. Names, VAs, counts only (D46;
audit_public --paths: 0 hits at the move).

- from t3/c3 (classes V and S, on tools/pin_rows.State):
  - check_v.py: class V, differing-slot vtable by vptr store (V7.2-C8) -> result_v.txt
  - check_s.py: class S, single-caller bss static (V7.2-C9) -> result_s.txt
  - combined.py: V+S settled together -> freed rows (appends to result_s.txt)
  - demo_v.py, demo_s.py: shown row + sibling plant per class (write pin copies beside themselves)
  - mo_wrap.py: match_one with gate.SYMTABS' pin table replaced by a scratch pin copy
  - common.py: shared helpers (`REPO = HERE.parents[3]`)
- from t3/c5 (registerme / abs-site premise check, T3 Deviations):
  - check_classes.py -> check_classes.txt; plant_check.py -> plant_registerme.txt, plant_abs_site.txt;
    rm_callee.py -> rm_callee.txt (`REPO = Path(__file__).parents[4]`)
- not moved: c5/pinedit.py (edits c5's tree copy only), ledger_c5.jsonl (pass lines are in V7.2-C8/C9).

Running: the scripts write beside themselves and find the repo by depth. Copy the folder to `.run/<phase>/t<n>/<dir>/`
(same depth) and run there with PY; never run them in place. Results here are the 7.2 T3 HEAD figures; a re-run at a
later HEAD will differ.
