# fixes_a 9.2.1 finish (T7.c8)

## candidates defers to pin_rows (th/pins_naming.md:52, C0511)
- change: compute() demotes a pin whose pin_rows row fails name-not-public / dup-name-two-vas to `pin-refused:<fail>` (pin_rows.state, replant onto SYMS_PIN; pin_refused(), demote()); docstring :4-6.
- red (demote a no-op): `PY tools/candidates.py --control pin-refused` rc 1, 3x `DID NOT REFUSE` (pin_rows name-not-public / dup-name-two-vas x2, accepted True -> True).
- green: same rc 0, `pin-refused: 3/3 hold`, no other pin row refused.
- known-good: `PY tools/candidates.py --check`: every EXPECT* count holds (0 `expected` lines); then `stale stamp` (units.toml, cut hashes.txt changed since --write; pre-existing, not this change). pin_rows rows refused today: 0 of 9189.
- `--help` rc 0, 80 lines (full docstring, over 40 before this change too).
- C0511: trap line "Both are required ... accepts a pin by its status" deleted.

## registerme/litpins retire (th/cut_relink.md:65)
- condition: T7.c3 run today: candidates 0, pins 0, refused 0 (empty pins.txt, refused.txt; logs/T7.c3.md:26).
- deleted tools/registerme/litpins.py (dir now empty, removed); tools.md row dropped; docs/retired/tools_history.md line (last at 1ee500506); C0416:7 script pointer -> retired.
- left: config/retail/symbols_pin.txt:7890 header comment names litpins.py as the B11 lines' source (history; a pin-file edit restamps candidates and the cut inputs).
- `PY tools/cited_ids.py` rc 0.

## cookbook upkeep
- titles + inner headers + INDEX rows (+ tags of removed traps): C0497, C0558, C0563, C0567, C0568, C0569; C0439 golden bullet deleted (gate_golden retired, no stdout golden left: git grep), title/header/tags.
- C0520, C0536, C0541, C0548: knowledge left in each (not trap-only): left live. C0507 left.

## .run/ cites (run_cleanup --cites)
- scripts moved (plain mv) to docs/evidence/gen9/fixes_a_9.2.1/scripts/: kr_check.py (T7.c1), pb_harness.py, run_old.py (T7.c2; REPO parents[4] -> [5]); cites repointed.
- data/log cites reworded `(scratch, deleted)` or `.run/<phase>/` form: cut_relink :23, evidence_census :23, matching_a :27, pins_naming :30, :42-43, :45, runtime_box :7; public_route_peers :39 names the folder in words.
- `PY tools/run_cleanup.py --cites`: 0 fixes_a_9.2.1 files.

## precheck_controls re-pin (th/matching.md:59; T7.c2: known-good 0/3 at `gate_check rc 2`)
- REVS head cf4d4c7c4, pre 0c408a7c0 (= FINISH^), FINISH b29fbd14f (9.1 T12, 4 rows); was 1d0ba1b6a / 9eb282e34 / 9ec58943d (53 rows).
- good-batch and R2 plant FINISH's 4 src files plus head's CUT_FILES (units.toml, units_text.txt, delink_cut.sha256): re-cut t91r3 (4e7d43cb3) came after FINISH; without them good-batch rc 1 at relink `cut/.text holds 516 object(s), not the .text cut`.
- R2: ctor now guarded at pre: unguarded by plant (fails pin_rows rc 1 only; gate_check rc 0).
- `PY tests/precheck_controls.py` (pa_guard, 8m57s) rc 0: `controls: 12 failed as expected of 12; known-good 3 ok of 3`. R3 matched_set+gate_check rc 1, R4 gate_check rc 1, pin-rows-i10 pin_rows rc 1. `--help` rc 0, 28 lines.
