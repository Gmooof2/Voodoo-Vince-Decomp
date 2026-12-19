# T9.1.c5 — cut/relink fixes (recut_cmp, recut_proof, recut.py --review)

Spec: `docs/evidence/gen9/tool_overview_9.2.1/thinker/cut_relink.md` :11-12, :30, :41-43, :86-88; R1519 item 4.
Scratch (deleted in T9.1.c7; HEAD copies under `<scratch>/head/`, REPO line pinned to the repo in the recut_cmp / recut_proof
copies so they find config/; C0441 note). Logs in the phase's scratch logs (not kept). No real re-cut, no rebind, no gate run.

## 1. recut_cmp: `old relocation changed` names the field (spec :30)
- Change: `_changed_why()` / `_tlabel()`; the refusal at the lost-relocation site reads
  `old relocation changed: field 0x<off> target <old> -> <new>` (+ `; <new> has no VA in the symbol files` when
  `_key_va` is None; + `; field bytes equal: a rename by delinker fallback if <new> has the old row's VA in
  derived/xdk/**/crosscheck.jsonl` when the 4 field bytes are equal), or `... target <old> lost` with no relocation at
  that offset. Prefix and `; shared-data: <why>` suffix kept; still `(None, reason)`; tag logic (`"shared-data: " in why`)
  untouched. Verdicts unchanged.
- Control: new bad case `added-old-changed-named` (the `added-old-changed` plant: old relocation rebound to the pinned
  name) must fail AND print one line holding `<obj>: `, `old relocation changed: field 0x<off> target `, the old symbol
  name, ` -> <new>; field bytes equal: ...`. Bad cases may now carry a tuple of substrings one line must hold.
- Command: `PY tools/recut_cmp.py --control --tool <scratch>/head/recut_cmp.py`
  - HEAD copy: rc 1, `controls: 24 failed as expected of 25; positives 19 passed of 19`; the new case
    `failed, no line with ...; printed: core__XBox__OfficialRelease__Globals.obj: shared-data refused: old relocation
    changed; shared-data: field at 0x6 (VA 0x00125F65) is code ...` (the old bare text).
- `PY tools/recut_cmp.py --control`: rc 0, `controls: 25 failed as expected of 25; positives 19 passed of 19`.
- Wrong accept caught by: every existing bad case still requires rc != 0 (verdict unchanged); the new case pins the text.

## 2. recut_proof: gate_run prints the gate's reasons (spec :11-12 row recut_proof)
- Change: when the gate is not clean, before the existing `recut_proof: gate not clean ...` line: `recut_proof: gate FAIL
  / REFUSED lines N [(first 20)]`, the first 20 lines starting `FAIL` or `gate: REFUSED` (indented), `recut_proof: gate
  last line: <line>`. Return value and rc unchanged (write / rebind still exit 1). Docstring D46 line extended.
- Control (`docs/evidence/gen9/fixes_b_9.2.1/scripts/gate_stub.py`, moved from scratch in T9.1.c7): gate_run() of a given copy with subprocess.run stubbed to a
  not-clean gate (24 FAIL lines, a `gate: REFUSED` and `FAIL lock` after them, a planted last line), LAST absent.
  `PYTHONPATH=tools PY docs/evidence/gen9/fixes_b_9.2.1/scripts/gate_stub.py <copy>`
  - HEAD copy: rc 1, `FAIL/REFUSED shown 0/20; ... last line shown False` (only the rc/count line and the not-clean line).
  - working: rc 0, `FAIL/REFUSED shown 20/20; beyond 20 shown 0; last line shown True`, returned None.
- `PY tools/recut_proof.py --control`: rc 0, `controls: 30 failed as expected of 30; positives 5 passed of 5` (unchanged).
- Wrong accept: none possible from this change (print-only on the refusal path; the `return None` is untouched).

## 3. recut.py `--review T<id>`: reviewed route for a NOT-clean re-cut (R1519 item 4)
- Flag: `--review T<id>`. Refused rc 2 before anything (no run folder) unless `PY tools/plan_edit.py show --task T<id>
  --json` exits 0 with a dict whose `id` is T<id> and `"review": true`; a failed lookup refuses.
- Kept only when `recut_proof write` exits non-zero AND printed its own not-clean line (`recut_proof: a pair is not
  clean; no proof written` or `recut_proof: gate not clean ...`): with --review that step's stdout is streamed and read
  (Popen); without --review step() is today's subprocess.run, unchanged. Every other failure (a step rc, a proof
  REFUSED/bind failure, an exception, the stamp re-check) restores as today.
- Kept run prints: `recut: not clean, kept: ...; no proof written; pre copy ...; reasons above and: PY
  tools/recut_cmp.py <pre>/delink <delink> --pins-pre <run>/symbols_pin.pre.txt`, then the follow-up
  `recut: follow-up: 1) review the reasons in T<id> and commit the cut (config/delink_cut.sha256,
  config/verifier.sha256, config/units_text.txt if changed) with tools/commit_task.sh under T<id>; 2) PY
  tools/recut_proof.py rebind (refused until the gate is clean), then commit config/recut_proof.json; 3) PY
  tools/gate.py`, last line `recut: the cut is NOT clean; kept for review task T<id> (rc 1)`; exit 1.
- recut.py writes no proof on this route; the restore list (OUTS) is simply not written back, so config/recut_proof.json
  stays HEAD's (bound to the old cut) and `recut_proof check --staged` cannot admit the cut as clean.
- Controls (7 new CTL_CASES rows): `review: pair not clean kept`, `review: gate not clean kept` (rc 1; new delink obj and
  verifier kept, DC changed, no proof, no failed/, follow-up names `recut_proof.py rebind` and `tools/gate.py`, exact
  last line, and `recut_proof.check()` on the changed config files staged refuses); `review: step failure restores`,
  `review: proof refusal restores` (rc 1, restored); `review: task not review`, `review: plan lookup fails` (rc 2,
  refusal text, no run folder, tree unchanged); `no --review: not clean restores` (today's behaviour, holds on HEAD too:
  it guards the flag-less path, not the fix).
- Command: `PY tools/recut.py --control --tool <scratch>/head/recut.py`
  - HEAD copy: rc 1, `bad cases held 17/23, good case 1/1`: the six --review cases DID NOT HOLD (HEAD prints usage, rc 2);
    `no --review: not clean restores` held.
- `PY tools/recut.py --control`: rc 0, `bad cases held 23/23, good case 1/1` (16 old + 7 new). `--help` rc 0.
- Live, read-only (`docs/evidence/gen9/fixes_b_9.2.1/scripts/live_probe.py T9.1 T1 T9.99`): review_refused T9.1 -> None; T1 -> `not a review:
  yes task`; T9.99 -> `plan lookup failed (...)`.
- What catches a wrong accept of a not-clean cut landed through --review: (a) no proof is written, so commit-msg's
  clean-proof admission (`recut_proof check --staged`) refuses (`config/recut_proof.json not staged`, or HEAD's proof
  `proof is for another config/delink_cut.sha256`); the control asserts no proof and check() refusing; (b) the lock
  files then commit only under a `review: yes` task (commit-msg), which the developer closes; (c) `recut_proof rebind`
  refuses until the gate is clean and its record is refused as a proof (`rebind record is not a proof`); (d) the gate.
  Limit: in the fake tree check() also refuses on `other lock-list files staged: config/units_text.txt`, so the check()
  assertion alone does not discriminate; the `PROOF not in state` assertion is the one that bites.

## 4. Not-judged checks
- binding() before the cut: no false refusal. recut.py's R2 (T7.c3) calls `binding([], wdc, hdc, HEAD proof, None, ())`
  and keeps only `head-proof-stale`. Live tree (live_probe): reasons `['delink-pair-missing']` (expected with no pairs,
  filtered), head-proof-stale none, so no refusal; control `R2 head-proof-stale` (planted stale bound) refuses and the
  good case (bound) passes. Nothing missing.
- Gate FAIL lines under D46: allowed. They are gate.py's own stdout lines, printed to the same console on every gate
  run; recut_proof writes them to stdout only (the proof JSON still holds count line / relink only). Read in gate.py:
  per-function `FAIL <sym>: <check> <verdict>` (verdicts are words, `fuzzy <pct>`, `<bv> (masked N)` with bv a word,
  sha1/sha256 hashes), global `FAIL <key>: fail: ...` (counts, names, file:line, `REFUSED <reason>`), `FAIL lock:`. No
  line formats byte values. Residual: a few verdicts embed a child's error tail or exception text (gate.py:359, :547,
  :876); those are tool messages, not dumps, and are printed by gate.py itself already. Kept: FAIL lines, not last-line
  only. recut.py:40 D46 line updated to say the steps' own output passes through.

## Order / lock (R1439, spec :42)
- recut_cmp.py, recut_proof.py and recut.py committed together (T9.1.c5). HEAD's config/recut_proof.json now reads
  `tool hash stale: recut_cmp.py or recut_proof.py changed since the proof`: expected, read only by commit-msg; the next
  recut.py writes a fresh one.

## Doc lines left for the docs coder
- docs/ops/tools.md Index (now :104-106, spec's :115/:116 stale): recut row usage `[--adds OBJ ...] [--tag NAME]
  [--review T<id>]` plus one clause (kept not-clean cut, follow-up commit / rebind / gate); recut_cmp row: controls 25 bad
  / 19 good, the named `old relocation changed` reason; recut_proof row: `--control` (30 / 5) and the not-clean gate's
  FAIL / REFUSED lines (first 20) and last line.
- HOW_WE_WORK.md:71 Re-cut line: add `[--review T<id>]`, "a not-clean cut lands only through --review (kept, then commit
  under the review task, `recut_proof.py rebind`, gate)".
- cookbook C0518: the check it describes is now printed by recut_cmp (field, targets, `field bytes equal`, no VA) and the
  failed cut is kept (T7): retire candidate; known-bad shown: `added-old-changed-named`.
- cookbook C0569:7 ("write rc 1" line): now: without --review it restores (failed cut in failed/, reasons command);
  with `--review T<id>` a not-clean verdict is kept; the gate's FAIL lines are printed. Retire/trim candidate.
- cookbook C0131: the 8.2 T10 bullet's hand chain is what `--review` now prints as its follow-up.
