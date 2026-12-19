# Fixes A, pins_naming (9.2.1 T7.c5)
Verdicts: docs/evidence/gen9/tool_overview_9.2.1/thinker/pins_naming.md:9-53. PY = the card's python. "old" = HEAD's
copy of the tool run in place of tools/<name> (same REPO), before the change. Counts, names and VAs only (D46).

## 0. First step: units_seed (2) stale units (:58)
- `grep "^delink_reason.*status near-corr" config/retail/units.toml`: 5 units cite a near-corr pin; 2 of those pins
  are no longer in symbols_pin.txt (?Init@DollGivesMissionCutscene, ?Init@VinceArrivalFrontPorchCutscene).
- `PY tools/units_seed.py --route --class near-edge` (dry) rc 0: both units still routed, `KEEP
  CaptainsRoomCutscenes.obj#344`, `KEEP FrontPorchCutscenes.obj#346`; class near-edge 90 units, keeps 25. So the marker shows them.

## 1. units_seed (1)-(3), units_seed_controls (:37-44)
- (2) old dry route: 0 marker lines. new: rc 0, marker on exactly 2 KEEPs (#344, #346), `... (reason text changes
  with --apply)`.
- (1) do_write on scratch copies of units.toml/symbols.txt (both header sha != body today), in memory: old rc 2
  `... hand-edited (body-sha1 ...); use --force`; new rc 2 `... carries hand or `--route --apply` edits (...) that a
  re-seed discards: route with `--route --class C [--apply]`, validate with --check; --force only on a ruling`. Real
  `--write` not run (auto mode blocked a run that could write config/).
- (3) `--help` rc 0, 40 lines (was 19, first line only); docstring :8 -> docs/retired/tools_history.md; `--force` help
  names what it discards. `--route` (no --class) rc 2. `--controls` rc 0, `controls: 12 failed as expected of 12`.
- units_seed_controls as a script: old rc 0, no output; new rc 2 `not a CLI: PY tools/units_seed.py --controls`.

## 2. name_sites a-i, name_sites_controls (:11-24)
- b stamp: canonical `PY tools/name_sites.py` rc 0, writes derived/name_sites/{names.jsonl,residue.jsonl,pins.txt}
  and stamp.json (inputs: pin file, candidates.jsonl, matched_set.toml, symbols.txt, symbols_pin.txt, proto_map
  functions.jsonl, ghidra applied functions.jsonl, cut hashes.txt, default.pdb/.exe; retail_folds.jsonl left out:
  only --doc reads it). `--check-cut` rc 0, FAIL 0.
- a+b known-bad: old `--unit SoundStreamer.obj` rc 0 rewrote names.jsonl and pins.txt; old `--check-cut` then rc 0
  (FAIL 0, no warning). new `--check-cut` on that state: rc 2 `REFUSED derived/name_sites is stale
  (derived/name_sites/names.jsonl changed; derived/name_sites/pins.txt changed): run PY tools/name_sites.py first`.
- a known-good: new `--unit SoundStreamer.obj` rc 0 `outputs to .run/<phase>/name_sites/; derived/name_sites
  untouched`; sha256 of the 4 canonical files unchanged; `--check-cut` rc 0.
- c: old `--pins <copy> --check-cut` rc 0; new rc 2 `REFUSED --check-cut with --pins: the cut names a pin only after
  a re-cut; trial a pin with pin_rows State.replant plus candidates.compute (C0511)`.
- a (--doc --pins): new rc 2 `REFUSED --doc with --pins ...`. Old not run (it writes docs/matching/*.md).
- d: check_cut in memory over a residue copy missing one target: old rc 1, 2 `neither pinned nor residue` FAILs, no
  hint; new rc 1, same FAILs plus the one hint line.
- e: old `--near` rc 0, admitted 283 (new 9), near_pins.txt 9 lines. new rc 0, 9 `pin_rows refuses <VA> <name>:
  route-near:no-agreeing-site`, by reason `pin-rows 9`, near_pins.txt 0 lines. Upgrades (in-place rewrites) are
  not replanted: 0 today; see the log.
- f: `--pins <copy> --apply` (scratch pin file): old `dropped ... site-only (no byte check) 1`; new `dropped ...
  site-only: not auto-applied (no byte check, 4.2 T10): hand line under a ruling, or a t<phase>pending key 1`.
- g: `--ambiguous fold-alias` dry rc 0: old ends `wrote 2 line(s) to .run/<phase>/t3/ambiguous_fold-alias.txt` (scratch, deleted); new
  writes .run/<phase>/name_sites/ambiguous_fold-alias.txt (scratch, deleted) plus `dry: ... holds 2 line(s); a VA absent from it is not in
  this class's pool: it needs a ruling, not --apply`.
- h: `--literal-content` dry rc 0, `wrote .run/<phase>/name_sites/literal_content_proposals.txt` (scratch, deleted) (was t9/).
- i: `--help` rc 0, 36 lines (was 55, first line only): forms, writes (dry too), refusals, exits; the 125-line
  docstring stays the full reference (form H: epilog when the docstring does not fit). --control/--ambiguous
  choices behind metavars.
- Controls: `--control positive-planted` rc 1 with `DISAGREE (caught)` (the gate's expectation), disabled-apply rc 0,
  planted rc 0, positive rc 0, fold-alias-planted rc 0. literal-content-planted rc 1 `DID NOT RUN: no real strict key
  to plant on`: the same on old (pre-existing, not this change).
- name_sites_controls as a script: old rc 0, no output; new rc 2 `not a CLI: PY tools/name_sites.py --control <name>`.

## 3. naming_levers (1)-(5) (:26-33)
- (1) state: old `--unit` run made names/pins stale. old `--census` rc 1 `unsorted no-pin/no-residue (unresolved): 3
  keys` (C0557's symptom, no cause). new `--census` and no-flag run: rc 1 `levers: REFUSED derived/name_sites is
  stale (derived/name_sites/names.jsonl changed; derived/name_sites/pins.txt changed): run PY tools/name_sites.py`.
  After a canonical run: `--census` rc 0 (keys 837, unsorted 0), `--needs-control` 7 of 7, `--census-control` 7 of 7.
- (2) `--census --write` (no --out): rc 2 `--census --write needs --out PATH (this phase's file, never an earlier
  phase's)`; `--out` alone rc 2. OUT_CENSUS deleted. Old not run (it writes the 9.1 census file).
- (3) `--prediction` rc 2 (unrecognized); pred_render and its call deleted (needs_controls does not call it,
  verdicts.md:86).
- (4) `--help` rc 0, 32 lines (was 30, first line only). (5) tools.md Index row, `--needs --write` and `--census` lines.

## 4. Doc rows, proto_map, rule alignments (:9, :35, :48, :52-53)
- tools.md: name_scan row (unused LISTED entry, misbehaved control); literal_content row added (not a CLI); name_sites
  row and section; units_seed row and section.
- proto_map `--help` rc 0, 38 lines (was 11), three options with help; `--self-test` rc 0, OK (0 failed).
- family_census: run() first calls fresh_residue() (name_sites.fresh() when residue.jsonl exists). In memory: fresh
  rc 0; after an old `--unit` run rc 2 `REFUSED derived/name_sites is stale (...)`; after the canonical run rc 0. Full
  run not executed (it writes docs/matching/family_census.md).
- candidates defers to pin_rows: skipped. It conflicts with matching's verdict applied by T7.c2 (2b82a4fa9:
  "pin_rows' refusals are not applied"); returned to the expert.

## 5. Checks
- `PY tools/cited_ids.py` rc 0 (dangling 0) before each commit.
- Final state: canonical name_sites run, then `--check-cut` rc 0 FAIL 0.
