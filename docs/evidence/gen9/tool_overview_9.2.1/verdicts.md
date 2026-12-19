# Verdicts, 9.2.1 T6 part f (2026-12-18)

Source: 8 pa-thinker [deep] answers (part e, Claude's step; no Astra reading, Astra off, R1504), kept word for word in
`thinker/` (only the repo root path is written `<repo>`; line count unchanged). The verdict text is adopted as written:
each item below cites its line, `th/<file>:<line>`, and does not restate it. The thinker's "T9" means T9.1 (T9 is
superseded). Coordinator rulings on the thinkers' open points (2026-12-18):
- R-a demote line is 375; the screen runner's constant is the one source; docs/ops/INDEX.md:302 points at it.
- R-b eol_fix text follows R1493: agents may `--apply` in the safe case.
- R-c tools/pa3_hotfix/README.md stays when its scripts are retired (pub_vv publishes it).
- R-d self-test scratch paths: open, T9.1 decides (below, "Open").
- R-e not-judged checks: answered here where cheap, else the fix task's first step (below).

## Conditional (pending the developer; answers come as plan Changes lines)
- C1 match_one e: a C1083 incomplete-copy build not counted as an attempt — th/matching.md:14, :74.
- C2 .claude/settings.json PreToolUse timeout 10 -> 60 — th/hooks.md:23 (developer applies).
- C3 RUN-PIPE refusal inside peer_guard, as a proposal file for the developer to apply — th/hooks.md:68-77.
- C4 a route for a reviewed not-clean re-cut after T4.1 (recut.py has none) — th/cut_relink.md:87. No task holds it.

## T7 — tools neither LISTED nor release-listed (and unlocked doc lines)
Rules for every item: help form H and the acceptance rule th/matching.md:3-4; a trap entry retires only after its
known-bad case is shown (th/pins_naming.md:66, th/ops_hygiene.md:41).
- matching (order th/matching.md:63-69): match_one a-d, f-j th/matching.md:9-19 (e is C1); match_finish.sh retire
  :21; match_finish_batch :23; match_finish_controls :25; matched_set doc lines :27; candidates :29; wave_rows :31;
  precheck :33; precheck_controls :35; probe_form :37; probe_form_controls :39; pool_buckets :41; offpool_census :45;
  family_census doc :47; dup_report :51; gap_scan help :53. Keep: pool_sizing :43, flag_census :49.
- pins_naming (order th/pins_naming.md:61-66): name_scan doc :9; name_sites a-i :11-22; name_sites_controls :24;
  naming_levers :26-33; literal_content doc :35; units_seed :37-42; units_seed_controls :44; proto_map :48;
  rule alignments :52-53 (candidates defers to pin_rows; family_census calls name_sites.fresh()).
  Keep: pin_size :7, symbol_statuses :46.
- cut_relink (order th/cut_relink.md:40-45): delink :7; relink doc (HOW_WE_WORK.md card) :9; recut R1-R3, undo,
  control :10, :23-28; xbe_write doc :13; manifest :14; gen_creationfunc doc :15; gen_stl :17; registerme/classify
  retire :18; registerme/litpins :19; DelinkRanges/RenameDuplicates doc :21; C0569.md:9
  correction :45. Keep: build :8, gen_registerme :16, java scripts :20.
- runtime_box (order th/runtime_box.md:37-42): check_env doc :8; xbe_pristine run, record, retire :9; compiler_pin
  run, record, help :10; msvc_fixtures doc line :12; va_dis :14; pdb_info and pdb_types doc lines :16-17.
  Keep: msvc71 :11.
- ops_hygiene (order th/ops_hygiene.md:35-41): gate_golden retire :8; eol_fix :13 (R-b); journal_blank argparse
  :14 (its SCRATCH part waits for R-d); timing doc :15; astra_review doc :16; pa3_hotfix six scripts retire :17-22
  (R-c: README kept, recipe replaced); pa3_hotfix/status move to tools/pa3_update_check.py :23.
  Keep: control_only :9, verifier_lock :10, annotations :12.
- public_route_peers (order th/public_route_peers.md:56-63): Index rows for export_public :7, public_walk doc lines
  :8, audit_public :10, inclone :11; pub_vv help :9; backup_check :12; peer_guard doc :15; peer_guard_shim doc :16;
  peer_canary :17; peer_doc :18.
- evidence_census (order th/evidence_census_new_tools.md:69-76): progress doc :5; function_map known-bad run :6;
  cited_ids :7; readability_census :8; md2html :10; plan_squares :11; plan_fields, plan_split, plan_samewords
  retire :12-14. Keep: xdk_report :9.

## T8 — new tools approved
- N1 BUILD as `tools/screen.py <group>...` (name free: no tools/screen.py) — th/evidence_census_new_tools.md:20-34;
  demote line per R-a; `gates` ships gate and self-test, guard-ctl row added by T9.1 with the public_walk fix (:74).
- N2 not as proposed: only its `close` group in the same runner — :36-42.
- N3 not built — :44-48.
- Needs from T7 first: cited_ids fix, eol_fix, pa3_hotfix/status move (:72-73).

## T9.1 — LISTED or release-listed tools and git hooks (one review; one verifier_lock re-pin)
- matching: export/allowlist.txt:9 comment reword — th/matching.md:21.
- pins_naming: pin_rows a-b — th/pins_naming.md:5.
- cut_relink: recut_cmp :525 message and a control — th/cut_relink.md:11, :30; recut_proof gate_run output :12;
  both after T7's recut R1 (:41-43).
- runtime_box: xbdm_probe :6 and xbdm_deploy :7 (both added to export/release_list.txt); byte_compare help :13;
  coff_info :19; vv_inputs CLI :20; pdb_types help :17. Self-test scratch moves (byte_compare helper, pe_info,
  pdb_info, xbe_info, msvc_fixtures switch :12-18) follow R-d.
- ops_hygiene: gate docstring :6; gate_controls message :7; provenance_lint and CONVENTIONS.md :11 (order :39).
- public_route: export_public `--author` required :7; public_walk a-e :20-25 (a and b first, :57); audit_public
  SELFTEST_DIR :10 (follows R-d); inclone heartbeat :11 (after public_walk d).
- hooks: commit-msg (a) release-list probe with its three controls — th/hooks.md:9-12 (R1508); exact-revert
  admission not added :13-18; pre-commit timed once :21; denymatch_9.2.1.py and hooks.md:141 ":*" word-boundary
  correction :24; P3 added to Session checks :28; candidate 2 reproduced in a scratch clone and the pa3_issues
  entry corrected :47-57; RUN-PIPE proposal file plus tests/peer_guard/cases.jsonl lines (C3) :68-77.
- After the LISTED edits: one `verifier_lock.py write`, gate, self-test; refresh public_walk's vv_inputs step
  (th/runtime_box.md:40). T9.1.c7: nothing stores or compares that step's output hash (each walk record holds its own;
  `land` checks step names only), so there is nothing to refresh; the stale text was SETUP's "prints every value".

## For the developer (settings.json and peer_guard proposals; never edited by agents)
- C2 timeout 10 -> 60 (th/hooks.md:23); first check peer_canary's launcher control does not pin 10 (T9.1 step).
- C3 RUN-PIPE in tools/peer_guard.py (th/hooks.md:68-77); fallback a separate hook with onFailure continue (:77).
- If probe P1 shows the PowerShell tool runs `git clean -n`: 12 PowerShell(...) deny twins (th/hooks.md:80).
- If probe P2 shows sequencer verbs skip the hooks: deny revert, cherry-pick, rebase, merge, am (th/hooks.md:81).
- Deny rules otherwise kept as they are (th/hooks.md:24-35).
- Harness (pa3_issues.md, R1326): candidate 2 (AUTO areas staged wholesale) and candidate 3 (index.lock wait and
  retry) lines — th/hooks.md:52, :63.
T9.1 results (docs/evidence/gen9/fixes_b_9.2.1/):
- C3 RUN-PIPE: proposal docs/evidence/gen9/fixes_b_9.2.1/run_pipe_proposal.md (a `git apply`-able diff of
  tools/peer_guard.py and tests/peer_guard/cases.jsonl, 26 new cases). Check after applying: `PY tools/peer_canary.py
  --cases` -> `peer_canary: 814 passed, 0 failed of 814`; `PY tools/peer_canary.py --controls` -> `controls: 5 failed
  as expected of 5; baseline ok`. As written it refuses a piped tools/run.sh or tools/run.ps1 only, not a piped
  `PY tools/pa_guard.py ...` (its first word is the Python); three coders of this task piped run.sh or pa_guard
  (T9.1 expert note), so a pa_guard twin is worth adding at apply time.
- C2 timeout 10 -> 60: needs no canary change. peer_canary reads only `matcher` and `command` (tools/peer_canary.py:121-127),
  runs the hook with its own `timeout=60` (:132), and control c-launcher swaps only `command` (:424-428).
- P2 (scratch clone, git 2.55.0.windows.3; hooks_probes.md): `revert`, `cherry-pick`, `rebase` and `am` run neither
  pre-commit nor commit-msg, and a LISTED change landed through each; `merge` runs commit-msg only (it refused).
  Proposed deny rules (settings.json, developer), plain and `-C .`: `Bash(git revert:*)`, `Bash(git cherry-pick:*)`,
  `Bash(git rebase:*)`, `Bash(git am:*)`, `Bash(git merge:*)`, `Bash(git -C . revert:*)`, `Bash(git -C . cherry-pick:*)`,
  `Bash(git -C . rebase:*)`, `Bash(git -C . am:*)`, `Bash(git -C . merge:*)`; a tripwire only (a verb wrapped in
  `bash tools/run.sh x -- git revert ...` is not matched).
- Proposed for a later `review: yes` batch: pin githooks/commit-msg and export/release_list.txt (in verifier_lock.LISTED
  or a check_env sha layer); today a bypassed landing that changes either one is caught by nothing.

## Not-judged checks (R-e)
Answered in T6:
- gap_scan: `PY tools/gap_scan.py` rc 0, `0 unlisted` (run.sh log t6_gapscan) — no runner or merge needed
  (th/matching.md:60, :92).
- naming_levers (3): needs_controls (:1929) does not call pred_render; its only caller is :2624 — remove both
  (th/pins_naming.md:59).
- name_sites c: no control, public_walk step, skill or doc recipe passes `--check-cut` with `--pins`; only
  docs/ops/validation/gen8.md:106 records the limit — refuse, as written (th/pins_naming.md:57).
- astra_review and the release list: release_set (tools/astra_review.py:514-519) feeds only `landings` (:560);
  no Codex call keys on membership — the xbdm release-list move stands (th/runtime_box.md:61, :77).
- existing runner: no skill chains 3+ of the screen's rows (only rules-demote-order runs cited_ids)
  (th/evidence_census_new_tools.md:61); eol_fix dry run and pa3_hotfix/status.py pass with rc 0 (V9.2.1-O3) (:62).
- skill shell commands: none (the one `!` in .claude/skills/pa-external-agents/SKILL.md:29 is prose) (th/hooks.md:87).
- eol_fix current text: R1493 (R-b); R1489 is superseded by R1493 (th/hooks.md:86, th/ops_hygiene.md:75).
- demote line: 375 (R-a) (th/evidence_census_new_tools.md:58).
- V9.2.1-S1: 83b5592d0 carried docs/PHASE_HISTORY.md with three rules files (`git show --stat`); whether it was
  named is not in the commit — T9.1's candidate-2 reproduction settles it (th/hooks.md:85).
First step of the fix task:
- T7: precheck_controls and probe_form_controls pass today (th/matching.md:59, :61); units_seed (2) stale units
  still in the routed class (th/pins_naming.md:58); `delink one` on today's snapshot (th/cut_relink.md:37); recut R3
  wall time (:85); xbe_pristine final run and compiler_pin run (th/runtime_box.md:35); pub_vv Git Bash path forms
  (th/public_route_peers.md:51); function_map known-bad run (th/evidence_census_new_tools.md:6); cited_ids slash
  pairs count (:59).
- T9.1: public_walk `values` lowercase forms (th/public_route_peers.md:52); C0575 marker source (:53); `cut` reaches
  `figures` (:82); shim_proof vs canary (:54); recut_proof binding code callable before the cut, and gate FAIL lines
  under D46 (th/cut_relink.md:86, :88); P2 in a scratch clone (th/hooks.md:81); peer_canary timeout pin (:23);
  hook-bypassed landings, design only (:90); run.sh `[ -p /dev/stdout ]` (:89).
- Claude (live probes, docs/ops/INDEX.md:19): P1 PowerShell, P3 Edit covers Write, case on the deny-only root,
  R1403 identity (user or plugin hooks with onFailure block), LSP and Artifact path tools (th/hooks.md:80-88).

## Open
- O1 (R-d) self-test scratch: one `vv_inputs.phase_run_dir()` helper (th/runtime_box.md:23) or a phase-free
  `.run/<tool>_selftest/` for shipped tools (th/public_route_peers.md:48). Constraints: the card keeps scratch under
  `.run/<phase>/`; the public tree has no plan. T9.1 decides; a question if neither works. Settled (T9.1.c1,
  9c06920a3): one helper `vv_inputs.phase_run_dir()` (`.run/<phase>` of the open plan, else `.run`); no plan gives
  `.run/<tool>_selftest`; byte_compare._phase_run_dir is its alias (fixes_b_9.2.1/runtime_box.md).
- O2 name_scan `--label` writes a tracked doc with no `--out` (tools/name_scan.py:689-693;
  th/evidence_census_new_tools.md:60): no thinker gave it a verdict (pins_naming gave name_scan doc lines only).

## Beyond T7-T9.1 (for Claude to split, R1488)
- A public walk after T7 and T9.1 change exported tools (th/matching.md:68); 9.2.1 makes no cut (R1494).
- Plan Interfaces corrections through plan_edit: commit-msg line map, recut.py spans, release_list.txt:8, PHASE_PLAN
  :42, :70 (th/hooks.md:19, th/cut_relink.md:45).
- gen_creationfunc default overwrite: decided at M6's one-unit proof in 9.2.2 (th/cut_relink.md:38).
- C4 and the developer items above; Claude's live probes.
- T7 is large (about 60 changes over 7 areas). A split by area with deps: name_sites a-b before naming_levers (1)
  and family_census; recut R1 before T9.1's recut_cmp/recut_proof; xbe_pristine retired before any help sweep;
  T7's cited_ids, eol_fix and status move before T8; T9.1's public_walk a-b before T8's guard-ctl row.
