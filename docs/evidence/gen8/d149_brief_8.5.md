# D149 gate review, 8.5: reader brief (blind, read-only)

You are one of two independent readers reviewing this project's gate (`tools/gate.py` and what it reads) at commit
5c5572d56 (the tracked tree at HEAD; if HEAD has moved, `git diff 5c5572d56 HEAD -- tools config githooks tests` names
what changed). Rules for this read:
- Read-only: no edits, no commands, no builds. Read only the M28 spans under POINTERS; for anything wider (another
  function, a call site, a caller's line range) dispatch `retriever-code` with a precise question.
- Blind: do not read `docs/ops/gate_review.md` itself, `docs/ops/validation/`, `docs/ops/gate_marker.md`,
  `phase-ends/`, `research/` or `docs/retired/`, nor ask a retriever about findings on record. Your answer is held
  unseen until the other reader's is in.
- Report only what the lines you read back; mark anything inferred as inferred.

## Gen 8 scope (for 8.5's D149 review; re-read at 5c5572d56)
Gate changes Gen 8 made (from git, `b1deca593..HEAD` over `tools/verifier_lock.py` `LISTED` :28-63, 35 entries), each
with its lines at HEAD, landing commit, controls (gate_controls.py `CONTROLS` :5024) and what to confirm. LISTED tools
changed in two commits only, 1d51c494b (8.2 T7) and 17f1a619f (8.3 T12).
(a) D140 (iv) slot-line check (8.2 T6, landed 1d51c494b; narrowed 8.3 T12, 17f1a619f). `tools/pin_rows.py` (1,814,
  LISTED) `State.hand_va` :1168-1215 (docstring :1169-1182; `hand_iv` call :1195; `hand-va-base-uncomputable` unless
  the key is in `iv_uncomputable` :1198-1199; slot form `hand-va-uncomputable` :1203, `hand-va-not-slot` :1205),
  `hand_iv_acc` :1099, `hand_iv` :1106, `hand_slot_va` :1077, `ev_bullet` :1053, range pointer :1191-1192.
  `IV_UNCOMPUTABLE` :138-144, now 2 keys (was 7): 0x00037178 `?Write@ZipFileHandler` :139 and 0x00138E4E
  `?GetDefaultState@BasicDoorMain` :142; copied per State :520 (a control patches the copy). gate_controls.py (5,409,
  LISTED) fixture :4246-4252 (`HAND_IV_UNC` repointed to 0x00138E4E :4252 in 17f1a619f), `_pin_hand_iv` :4264-4280,
  `_iv_base` :4283, `_iv_cited` :4288, `_iv_unc` :4293-4295; controls pin-hand-iv-base-slot, -cited-slot,
  -uncomputable :4298-4301 (CONTROLS :5152-5154). Confirm: no inherited slot name passes with the base table holding
  another VA. Questions: read each of the two IV_UNCOMPUTABLE lines blind (no reading on record since 8.2 T6): is it
  truly uncomputable at HEAD, and could it hide a computable failure? Does pin-hand-iv-uncomputable have teeth after
  the repoint (it drops one key and expects one why at one VA; it rests on a live row), and does anything exercise the
  0x00037178 key?
(b) Comment-only edits, 1d51c494b (8.2 T6, I154/I155): archived cookbook tokens gen-qualified (`cookbook/gen<G>/C<nnnn>`)
  in audit_public.py, gate.py, pdb_types.py, provenance_lint.py, relink.py, timing.py (LISTED; 3+1+1+3+17+1 lines),
  public_walk.py (not LISTED, 1 docstring line) and alongside (a)'s logic in pin_rows.py and gate_controls.py. Confirm
  with `git show 1d51c494b`: no code outside comments and docstrings changed.
(c) Rule T17 shared-data admit (8.2 T2: cc8710b18, 1e8c6f1d2, fc94da7f6). `tools/recut_cmp.py` (1,368, not LISTED)
  doc :39-59, `--control` doc :65-68, `_t17_rel` :356, `_shared_field` :367, `_shared_labels` :442, `relocs_added`
  :490, `compare` :575, OTHER print :680, summary :700-701. Its verdict reaches LISTED data: githooks/commit-msg :5-6,
  :81 admits a non-review commit of `config/delink_cut.sha256` (+ `config/verifier.sha256`) when `recut_proof.py check
  --staged` passes (`tools/recut_proof.py` TOOLS :73, `check` :194, "pair verdict not clean" :231, `write` :330).
  Controls: `recut_cmp.py --control` (24 bad, 19 positives; not in the gate self-test), recut_proof's own. Confirm: no
  byte change outside a changed row is admitted as shared-data; the clean-proof path cannot carry an unreviewed cut.
(d) delink `--repro` fix (8.2 T14, 45f6deff2). `tools/delink.py` (1,288, not LISTED) doc :38-39, `_pin_check`
  :1008-1046 (changed inputs: equal digests `both runs equal ... (inputs changed since ...)` :1036, differing digests
  `pin check skipped` rc 0 :1039; unchanged inputs and a differing digest rc 1 :1042), `repro` :1048; baseline
  `config/delink_cut.sha256` (LISTED; gate `CUT_PIN` gate.py:320, `_cut_pinned` :1021-1031, cut layer :640).
  `_drop_offcut_labels` :703. Control: the planted digest (`hashes.txt <h12> != config/delink_cut.sha256 000000000000`
  rc 1), not re-run in Gen 8; none in gate_controls.py. Confirm: a skip can never stand in for a pass.
(e) export_public `literal_content` exemption (8.3 T15, 8e7faa548). `tools/export_public.py` (507, not LISTED)
  `CLOSURE_EXEMPT` :55-69 (name_sites' lazy `literal_content` :66-69), used in `closure_gaps` :257-295 (:273, :288).
  Confirm as a D46 path: the private module cannot reach the public tree, and what checks that (audit_public, the
  allowlist `export/allowlist.txt`).
(f) LISTED data four re-cuts entered: t82r (32b9d4a6d), t82r2 (e3ed8963c), t83r (17f1a619f), t84r (e96fe5e1d).
  `config/pin_hand.txt` (1d51c494b :40-44 repoint; e3ed8963c +4; 17f1a619f +54; e96fe5e1d +5),
  `config/retail/symbols.txt` (17f1a619f -11, K29), `config/delink_cut.sha256` (32b9d4a6d, 17f1a619f, e96fe5e1d),
  `config/verifier.sha256` with each. `config/retail/symbols_pin.txt` is not LISTED (verifier_lock.py:38 comment).
  Two re-cuts had OTHER objects admitted by review (t82r 2, t83r 3). Confirm: what the gate's bytes check and what
  they cannot (a consistent wrong name at a matched VA is never caught by D123).
(g) Gate marker holder note. `tools/timing.py` (1,057, LISTED) doc :32-33 (`TIMING_MARKER_HOLDER` `<pid>|<project>`),
  `step` :483 (set :501-504, cleared :522), `_markers_live` :232 (holder skip :239-242), `_marker_alive` :216,
  `pid_alive` :121; contract `docs/ops/peer_protocol.md:192-193` (M9: "honoured only while that holder's pid lives").
  Confirm whether the note's pid is ever tested, and whether that can change a pass/fail (M8) or only marker load.
(h) D163 library filter (8.3 T17, 3126e06a4). `tools/candidates.py` (1,289, not LISTED) CHECKS :93, `library` call
  :631; it reaches admission only through `tools/matched_set.py` `_near_row` :206-226 (reads `CANDIDATES` :63 at
  :212-213; docstring "add-time only (never check/gate)"). pin_rows and gate read no candidates file. Confirm: no gate
  verdict depends on candidates.jsonl; an add-time check cannot be bypassed by a list the gate then accepts.

Outside this brief (each landed under its own locked review, controls teeth-first): earlier generations' changes
(read at 5.5, 6.6, 7.5). A reader that sees gate.py or gate_controls.py whole reports there like anywhere else.

## QUESTION
Find every way a wrong result passes `tools/gate.py`: a run that prints `N passed, 0 failed of N` and exits 0 (or a
self-test that prints `controls: 290 failed as expected of 290` and exits 0) while a listed function is not matched
under D123, the count is wrong, game bytes leak (D46), or the verifier itself is not the locked one. Start with the Gen 8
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
- an unLISTED tool (recut_cmp, recut_proof, delink, export_public, candidates) whose verdict lets LISTED data or a
  public tree change without review.
Also: a self-test control that passes for a reason other than the defect it plants, and any Gen 8 behaviour no control
exercises.

## FOR
Phase 8.5 (validation). Each finding in the fix classes (How a review runs) gets a control in its D141 task (T6-T11);
the rest go on the accepted-limits list. No verifier file changes from this review itself.

## SCOPE
The tracked tree at HEAD and what the gate reads (below). Nothing under `.run/`. Not `phase-ends/`, `research/`,
`docs/retired/`, `docs/ops/gate_marker.md`, nor `docs/ops/validation/gen*.md` (findings on record stay unseen).

## POINTERS (the M28 spans: read these; anything wider through retriever-code)
Contract and rules
- `tools/gate.py:1-200` (docstring: layers :130, pin_rows :157, count line :169); rules `rules/D26.md`, `D46`, `D76`,
  `D119`, `D123`, `D127`, `D140`, `D149`, `D155`, `D158`, `D161`, `D163`, `M28`, `M33`, `M35`.

`tools/gate.py` (1,121 lines, LISTED; layers inside `_core` :574-978)
- constants REPO :314, CUT_PIN :320, RUN_LOCK :323, AUDIT_CACHE :325; `run` :563
- lock :609 (`verifier_lock.check`) · cut :640 · pins :905-916 (`pin_rows.check` :912) · count line :963-967
- `_tree` :981, `_shadow_sourceless` :1001, `_cut_pinned` :1021, `_write_last` :1033, `_positive_ok` :1050, `main` :1061

`tools/gate_controls.py` (5,409 lines, LISTED; imported only on `--self-test`)
- :4246-4302 (the D140 (iv) fixture and controls); `CONTROLS` :5024 (:5152-5154), `CFG_CONTROLS` :5180,
  `controls()` :5397

Per tool under review (D141 list; read only these spans)
- `tools/pin_rows.py`: :125-144, `State` :452-530, :585-595, :1040-1215, `route` :1279-1300, `state`/`check`/`row_ok`
  :1753-1773
- `tools/timing.py`: :1-40, `pid_alive` :121-150, :193-262, `step` :483-525
- `tools/recut_cmp.py`: :1-70, :356-575, `compare` :575-705; `tools/recut_proof.py`: :60-80, `check` :194-240,
  `write` :330-345; `githooks/commit-msg` (85 lines, whole)
- `tools/delink.py`: :30-45, :703-755, :994-1091 (not LISTED; `config/delink_cut.sha256` is)
- `tools/export_public.py`: :55-69, :253-295
- `tools/matched_set.py`: :63, `_near_row` :206-226; `tools/candidates.py`: :20-40, :93, :625-635
- `docs/ops/peer_protocol.md:170-195` (the marker contract)

Verifier lock: `tools/verifier_lock.py` `LISTED` :28-63 (35 entries), `fingerprint` :85, `unlisted` :96, `check` :136,
`write` :169, `main` :188; `config/verifier.sha256`.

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
Then (a)'s questions: each IV_UNCOMPUTABLE line read (uncomputable at HEAD or not, with the lines), and the control's
teeth. Say which pointers you read in full and which you sampled. No edits, no commands.
