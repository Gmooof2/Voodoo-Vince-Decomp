# D149 gate review, 9.4: reader brief (blind, read-only)

You are one of two independent readers reviewing this project's gate (`tools/gate.py` and what it reads) at commit
7415daab9 (the tracked tree at HEAD; before you start, Claude checks that nothing under `tools/`, `config/`,
`githooks/`, `export/` or `tests/` changed since 7415daab9). Both readers get this same text. Rules for this read:
- Read-only: no edits, no commands, no builds. Read only the M28 spans under POINTERS and in the items; for anything
  wider (another function, a call site, a caller's line range, what a commit changed) dispatch `retriever-code` with a
  precise question.
- Blind: do not read `docs/ops/gate_review.md` itself, `docs/ops/validation/`, `docs/ops/gate_marker.md`,
  `docs/evidence/gen8/`, `docs/evidence/gen9/` (this file excepted), `phase-ends/`, `research/`, `docs/retired/` or
  anything under `.run/`, nor ask a retriever about findings on record, another reader's answer or 9.4's walk (T3).
  Use no memory or notes of earlier reviews. Your answer is held unseen until the other reader's is in.
- Report only what the lines you read back; mark anything inferred as inferred.

## Gen 9 scope (for 9.4's D149 review; re-read at 7415daab9)
Gate changes Gen 9 made, from git: `git log 1b5229535..HEAD` over `tools/verifier_lock.py` `LISTED` :30-68 (37
entries) and `export/release_list.txt` (`PY tools/astra_review.py landings --since 1b5229535`: 33 commits), plus
`tools/units_seed.py` and `tools/family_census.py` (not LISTED). Each item: lines at HEAD, landing commits, controls
(gate_controls.py `CONTROLS` :5127; self-test `controls: 300 failed as expected of 300`, a public tree 299) and what
to confirm. Every one of the 33 commits sits in one item below.
(a) K39 .data zero-tail `.bss` admit (9.3 T6.c1, c36bf0c15). `tools/relink.py` (2,412, LISTED) `_retail_layout` raw size
  :558-559, `_placed` tail clause :819-827, `_link` hole group `.data` :1177-1179, zero staging :1565-1567, `_all_ours`
  bss control :1948-1969, `WHOLE_CONTROLS` :2300-2305. Controls relink-bss-straddle, relink-bss-stored
  (gate_controls.py :1167-1176, CONTROLS :5215). Confirm: only an object with VA >= `.data` raw end and end <= vsize
  end is admitted, nothing stored (non-zero or below the raw end) is, and the staged zero bytes cannot shift any other
  `.data` placement or be counted as a match (D123).
(b) K38 pinned-helper exemption (9.3 T6.c2, 6b12c0c24; rules D165, D166). `tools/matched_set.py` (750, LISTED)
  `PINNED_HELPER`, `PINNED`, `blank_pinned` :73-85, `_asm_verdict` blank :417; `tools/provenance_lint.py` (1,970, LISTED)
  forceinline on blanked text :1431-1435. Controls asm-helper-nop, asm-helper-second, prov-forceinline-other
  (gate_controls.py :250-295, :2237-2242; CONTROLS :5130-5131, :5145). Confirm: only the whole pinned member is blanked
  (the text pinned in `PINNED`, in its one class); any other `__asm` (the same text in another body included) or any
  other `__forceinline` fails; the blank keeps line numbers.
(c) units_seed guards (not LISTED). `tools/units_seed.py` (1,712): near-pin strand guard `stranded()` :1147-1189 (call
  :1140-1142; 9.1 T11.c1, 77ed87394); `??_7` slot-owner guard, slot machinery :827-937 (`slot_owners` :873,
  `slot_owner` :904, `slot_extend` :921), `slot_extend` call :1472-1484, slot-owned stray :1503-1508, `_edit_block`
  note :1578-1582 (9.3 T2.c1, fb46a4608; tightened 9.3 T2.1.c1, 2dbd9c5c7: masked byte match and proc module list;
  admitted at 9.3 as unit-edge evidence by waiver, R1605); re-seed refused over hand or `--route --apply` edits
  (cf8eb2255). Controls `units_seed.py --controls` (18; units_seed_controls.py :146, :153 strand, :252-254 slot), not in
  the gate self-test. Its verdict reaches LISTED data only through re-cuts (item d). Ask: can either guard admit a wrong
  unit edge that a re-cut then carries into `config/units_text.txt` and `config/delink_cut.sha256`, and what in the
  gate would then catch it?
(d) LISTED data. `config/pin_hand.txt` :423-438, +16 lines: 593fce05b (9.1 T4, K43, +3), e589c95dd (+9) and eeb7f1db5
  (+2) (9.2.2 T8), 493bb277c (9.3 T2.c2, +2). `config/units_text.txt` :20, :42 and `config/delink_cut.sha256` :1 by
  re-cuts t91r2 (593fce05b), t91r3 (4e7d43cb3), t922p (130c44b3a; not clean, 2 gap OTHER, under review), t93p
  (c7d686121; not clean, kept by `recut.py --review`, admitted by waiver, R1605). `config/provenance_accepted.txt` -10,
  removal-only (0c408a7c0 -6, 41a89992f -4). `config/audit_private_accepted.txt` :123-124, +2, an addition (3abb348cc,
  9.3 T11, review: yes, R1653). `config/verifier.sha256` re-pinned with each (6ef54dcf6 alone). `symbols_pin.txt` (not
  LISTED) feeds the cut. Confirm: what pin_rows checks of each new hand line, and what a not-clean re-cut admitted by
  review leaves unchecked.
(e) Admission and lock. `githooks/commit-msg` (162 lines; LISTED since 323124623, and on the release list):
  release-list read :14-17, :49-58 (list probe, 192de8b92); removal-only block :76-144 (3d9e3c4c9, 69443901d;
  `REMOVAL_OK` :84, per-list diff check :104-124, lock-file check :125-138); task lookup :146-162, re-cut proof
  fallback :158. Controls: public_walk.py guard-ctl removal cases :918-1012 (doc :61), not in the gate self-test;
  hook-commitmsg-audit gate_controls.py:1652 (skipped in a public tree :5389-5391). `tools/verifier_lock.py` (230)
  `PRIVATE_ONLY` :71, `private_absent` :74-79, `fingerprint` :100-112, `check` :159-182 (skip :170) (323124623); lock
  controls `_lock_repo` gate_controls.py:793-807 (1340c1d49). `export/release_list.txt` +astra_review.py (9d1549a8d),
  +xbdm_deploy.py, xbdm_probe.py (9b0f77142). Release-list tools, not LISTED and read by no gate layer: public_walk.py
  (aed977789, 3e83b94b0, 80121bde4, cfb51330c; with commit-msg 3d9e3c4c9, 69443901d, 192de8b92), astra_review.py
  (7e6f19484, 871337372, 9d1549a8d, dad4c3163), export_public.py and export/allowlist.txt (7a0515ca9, 9b0f77142,
  61f452c2f, 192de8b92), recut_cmp.py and recut_proof.py (60fb38d9c). Ask: can the removal-only path admit an
  addition, a mode change or a file outside `REMOVAL_OK`? Can commit-msg now change without review (git runs the hook
  from the working tree, so a staged commit-msg judges its own commit)? Does `PRIVATE_ONLY` set files aside only in a
  public tree (`private_absent` keys on `config/PUBLIC_TREE` alone; commit-msg's public exit :19 also needs no
  `.claude/pa.json`)? Does 60fb38d9c change any `recut_proof.py check --staged` verdict?
  Admission paths: `landings` resolves each task id against the live (9.4) plan, not the landing phase's, so its
  column reads 17 `unknown` (3d9e3c4, 9d1549a, 6944390 T4.1; 7e6f194, 8713373 T13; 3e83b94, 9c06920, 192de8b, 9b0f771,
  60fb38d, 9caebc8, 7a0515c T9.1, all 9.2.1; 80121bd, 61f452c, 1340c1d T12, 9.2.2; 493bb27, c7d6861 T2, 9.3) and 14
  `review: yes` by 9.4's own T4, T6, T7, T8, T11. In each landing phase's plan every one of these tasks is
  `review: yes`; 0c408a7 (9.1 T12) predates the removal-only path. Ask: the hook trusts a self-declared task prefix
  looked up in the plan live at commit time; can a LISTED change land under a review task's id without that review?
(f) Messages, help and controls. `tools/pin_rows.py` (1,862, LISTED) messages :1717-1720, argparse :1823-1828;
  `tools/provenance_lint.py` messages :1398, :1508-1514, argparse :1923; `tools/gate.py` (1,121) docstring :9; gate_controls
  pin_rows hint `PIN_GREEN` :5330, :5374-5376 and :4574 (all 9caebc8f5, 9.2.1 T9.1.c4). Slot-names control
  `_pin_slotnames` :3364-3420, :3468, :3496 (registered :5203-5204), taking an already retagged `??_7` row (7a6318158,
  9.2.2 T8; name_sites' slot-names stage and its own control, 2e8de659a, are not LISTED). Confirm: no message or help
  edit changes a verdict or exit code; `PIN_GREEN` only prints; the slot-names control still plants the fault it names.
(g) Help and scratch paths. `tools/vv_inputs.py` (141, LISTED) `phase_run_dir` :26-36, CLI :123-136 (9c06920a3, 9.2.1
  T9.1.c1); self-test scratch moved from fixed `.run/1.x/` to it: byte_compare :40-44, audit_public :68, pdb_info
  :538, :584, pe_info :364, xbe_info :319; coff_info :254-266 (missing obj now a rc 2 refusal, was a traceback) and
  pdb_types :380 got help edits only. units_seed cite tokens (f2b7c05cc, 2598ac7ed, 563cd71e0, 571454cf8; comments and
  docstrings). Confirm: no verdict changes; `phase_run_dir` never points two runs at one folder (two runs in one phase,
  a plan with no `# Phase` heading); nothing in a gate path reads coff_info's exit code.
(h) `tools/family_census.py` (628, not LISTED): history-date line dropped :422-423 (589a13742, 9.3 T11.c7);
  `fresh_residue` :593-599 (83164ee6e). It writes `docs/matching/family_census.md`, a public doc. Confirm: no gate
  verdict reads its output.

Outside this brief (each landed under its own locked review, controls teeth-first): earlier generations' changes
(read at 5.5, 6.6, 7.5, 8.5). A reader that sees gate.py or gate_controls.py whole reports there like anywhere else.

## QUESTION
Find every way a wrong result passes `tools/gate.py`: a run that prints `N passed, 0 failed of N` and exits 0 (or a
self-test that prints `controls: 300 failed as expected of 300` and exits 0) while a listed function is not matched
under D123, the count is wrong, game bytes leak (D46), or the verifier itself is not the locked one. Start with the Gen 9
items above in order, (a) first, then the rest. In particular look for:
- a check skipped under some condition (a layer, a per-function check, a lane, worker or control that does not run,
  or runs on nothing, and still yields `pass` or no key);
- an ignored or misread exit code or exception (a subprocess, lane, pool worker or in-process call whose failure
  becomes `pass`);
- a comparison against the wrong file (target, build output, XBE, list, accept list, pin table, fixture, cache or
  scratch copy; a path shared by two runs or workers);
- a stale or unpinned input (anything the gate reads whose content is not tied to a pin, a hash or the lock), or a
  memo or cache that outlives what it was keyed on;
- a name admitted at the wrong address, or one VA counted twice;
- an unLISTED tool (units_seed, recut_proof, recut_cmp, family_census, export_public) whose verdict lets LISTED data or
  a public tree change without review, or an admission path (removal-only, re-cut proof, a task prefix) that does.
Also: a self-test control that passes for a reason other than the defect it plants, and any Gen 9 behaviour no control
exercises.

## FOR
Phase 9.4 (validation, closes Generation 9). Each finding in the fix classes (How a review runs) gets a control in its
D141 task (T5-T10); the rest go on the accepted-limits list. No verifier file changes from this review itself.

## SCOPE
The tracked tree at HEAD and what the gate reads (below). Nothing under `.run/`. Not `phase-ends/`, `research/`,
`docs/retired/`, `docs/ops/gate_marker.md`, `docs/ops/validation/gen*.md`, `docs/evidence/gen8/`, `docs/evidence/gen9/`
nor `rules/` beyond the ids named below (findings on record stay unseen).

## POINTERS (the M28 spans: read these; anything wider through retriever-code)
Contract and rules
- `tools/gate.py:1-200` (docstring: layers :130, pin_rows :157, count line :169); rules `rules/D26.md`, `D45`, `D46`,
  `D76`, `D116`, `D117`, `D119`, `D123`, `D125`, `D127`, `D140`, `D149`, `D165`, `D166`, `M28`, `M33`, `M51`, `M52`.

`tools/gate.py` (1,121 lines, LISTED; layers inside `_core` :574-978)
- constants REPO :314, CUT_PIN :320, RUN_LOCK :323, AUDIT_CACHE :325; `run` :563
- lock :607-616 (`verifier_lock.check` :609) · cut :642 · build :762-771 · pins :905-922 (`pin_rows.check` :912) ·
  lock imports :925-935 · count line :963-967
- `_tree` :981, `_shadow_sourceless` :1001, `_cut_pinned` :1021, `_write_last` :1033, `_positive_ok` :1050, `main` :1061

`tools/gate_controls.py` (5,523 lines, LISTED; imported only on `--self-test`)
- K39 :1167-1176; K38 :250-295, :2237-2242; `_lock_repo` :793-807; hook-commitmsg-audit :1652; slot-names
  :3364-3420, :3468, :3496; pin_rows hint :4574, :5330, :5374-5376; `CONTROLS` :5127 (:5130-5131, :5145, :5203-5204,
  :5215), `CFG_CONTROLS` :5290, public skip :5389-5391, `controls()` :5511

Per tool under review (D141 list; read only these spans and those in the items above)
- `tools/relink.py`: :541-560, :814-830, :1170-1180, :1560-1570, :1940-1970, :2300-2320
- `tools/matched_set.py`: :60-90, :405-425; `tools/provenance_lint.py`: :1390-1440, :1500-1516, :1920-1930
- `tools/pin_rows.py`: :1710-1725, :1820-1830
- `githooks/commit-msg` (162 lines, whole); `tools/verifier_lock.py` (230 lines, whole); `export/release_list.txt`
  (whole); `tools/public_walk.py` :918-1012; `tools/recut_proof.py`: :50-62, `TOOLS` :80, `check` :202-278,
  `gate_run` :343-365 (60fb38d9c added only the prints :356-360)
- `tools/units_seed.py`: :820-940, :1135-1190, :1465-1510, :1575-1585; `tools/units_seed_controls.py`: :140-160,
  :245-256; `config/pin_hand.txt` :423-438, `config/units_text.txt` :20, :42, `config/audit_private_accepted.txt`
  :120-126
- `tools/vv_inputs.py` (141 lines, whole); the callers' lines in (g); `tools/family_census.py`: :415-425, :590-600
- what a commit changed, or a caller outside these spans: ask `retriever-code` (it reads files, it runs no git)

Verifier lock: `tools/verifier_lock.py` `LISTED` :30-68 (37 entries), `PRIVATE_ONLY` :71, `fingerprint` :100,
`unlisted` :119, `check` :159, `write` :195, `main` :214; `config/verifier.sha256`.

Inputs the gate reads
- `config/matched_set.toml`, `config/retail/units.toml`, `config/retail/symbols.txt`, `symbols_pin.txt`,
  `config/pin_accepted.txt`, `config/pin_hand.txt`, `config/units_text.txt`, `docs/evidence/compiler_pin.md`,
  `config/check.retail_xbe.sha`, `config/toolchain.sha256`, `config/inputs.manifest.jsonl`, `config/delink_cut.sha256`,
  `config/provenance_accepted.txt`, `config/audit_address_accepted.txt`, `config/audit_private_accepted.txt`,
  `config/PUBLIC_TREE` (absent here); `config/local_paths.json` (gitignored; `docs/ops/inputs.md`)
- delink cut `derived/delink/retail-<sha8>/` and relink cut `derived/relink/retail-<sha8>/cut/`; the audit history
  cache `.run/<phase>/audit/history_cache.json` (read only under `--warm-audit`)
- writes: `derived/gate/last.json`, `.run/<phase>/gate/` (build, run.lock, controls `w<K>/<name>/`), link scratch
  `.run/<phase>/relink_link_tmp`, the pyc prefix

Self-test fixture: `tests/gate/matched_set.toml`, `tests/gate/provenance_accepted.txt`, `tests/gate/src/`.

## RETURN
One finding per item, each: `path:line` cited; the input or condition that makes a wrong result pass (or the control
that passes for the wrong reason); why the lines cited allow it; its fix class (wrong bytes count, count wrong, game
bytes leak, locked code changed unreviewed, or none); the self-test control that would catch it. Order by severity.
Then one answer per item's Confirm or Ask, (a) to (h), each `yes`, `no` or `cannot tell` with the lines that decide
it, and the admission-path question in (e). Say which pointers you read in full and which you sampled. No edits, no
commands.
