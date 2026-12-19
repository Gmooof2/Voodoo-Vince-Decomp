# Tool overview 9.2.1, area: matching (T6.c1)
Tools (18): match_one, match_finish(.sh, _batch, _controls), matched_set, candidates, wave_rows, precheck(+_controls), probe_form(+_controls), pool_buckets, pool_sizing, offpool_census, family/flag_census, dup_report, gap_scan.
Date 2026-12-18. Gathered: `--help` of 15 + `matched_set.py add --help` (scratch script); 3 not run (2 libraries, dup_report);
callers `grep -rEc` over the spec's scope (pycache dropped);
`git log -1` dates; source at cited lines; tools.md Index + sections; card slice expert (area tools absent; card:31 points to the Index).
Counts: 18 blocks; `--help` rc 0 15/15; stale-doc findings 17; LISTED 1; release-list 0. Doc callers omit validation/gen*.md unless named.

### match_one — `tools/match_one.py`
- purpose: build one function's unit alone, run the gate's objdiff + bytes layers, append a ledger row; not a claim.
- in/out: `--symbol S --task T<n>[.<k>...] [--src D] [--config P] [--ledger P] [--control F] [--listing] [--workdir N]` | `--table`. Writes ledger `attempts-<phase>.jsonl` (every run past --task), `.run/<phase>/match_one[.NAME]/`, `match_one_src/`; `--table` writes tracked `docs/matching/attempts_by_size.md`. Exit 0 match, 1 fail, 2 refusal (:14-16).
- callers: tools: imported by candidates.py:81, pool_buckets.py:55, wave_rows.py:30, flag_census.py:33, pool_sizing.py:16; public_walk.py:672 runs `--help`. docs: START_HERE.md:24-39, CONVENTIONS.md (7), wave_coder_rules.md, HOW_WE_WORK.md (2), card:32; ~20 more.
- overlaps: probe_form (variant compile + va_dis, no ledger); precheck (gate layers on a scratch list); va_dis `obj`.
- traps: C0558 misread open (--table rc 1 after a rename; --task form); C0519 both open (cl codes only; pass wipes workdir); §4: C0520/C0541/C0555 MSYS_NO_PATHCONV; C0527/C0486 REFUSED row on a guarded row; C0536/C0542/C0548 partial `--src` C1083 counts as attempt; C0539 stdin loop null rows; C0546/C0551 `--task`; C0571 passes a row the gate refuses.
- docs/help: rc 0. stale: `--help` shows docstring line 1 only (:553); exits, ledger keys, resubmission refusal are docstring-only (:1-44). `--table` "exits 0" (:43) vs C0558's rc 1 (unchecked).
- lock: neither
- spans: `tools/match_one.py:1-44` (contract), `:552-592` (main, --task regex :575), `:201-319` (run), `:337-350` (ledger_paths/load_ledger), `:426-499` (table), `:500-550` (ledger append + workdir lock).
- notes: `--task` regex (:575) refuses coder ids `T<n>.c<k>` (C0546); `--workdir T6.c1` is legal (START_HERE.md:36). Five tools import it (ledger, BUCKETS): a library role too.

### match_finish.sh — `tools/match_finish.sh`
- purpose: one-row finish: matched_set add, gate, progress, commit, candidates --write/--check, commit.
- in/out: `bash tools/match_finish.sh <TaskId> <symbol> <paths...>`; writes config/matched_set.toml, docs/progress.md, next_candidates.md, two commits. Exit 0 green, 1 step failed, 2 refusal (:22).
- callers: tools: match_finish_controls.py (sh cases); calls commit_task.sh (PA) :78, :82. docs: START_HERE.md:75 (the only live doc), tools.md:58; validation gen3/gen6.
- overlaps: match_finish_batch with one `--symbol` does the same and more (journal, guard-on-red, listed_clean, --warm-audit).
- traps: none
- docs/help: rc 0. stale: START_HERE.md:75 gives it a coder id `T<n>.c<k>` while START_HERE.md:78-79 says coders never run the gate (this tool runs gate.py, :65).
- lock: neither
- spans: `tools/match_finish.sh:5-24` (usage), `:26-54` (args, precheck, helpers), `:55-84` (steps 1-7, gate :65, commits :78/:82).
- notes: no listed_clean, kill journal or `--warm-audit` (grep 0); listed_dirty still stops step 3 via progress.py:459 (gate.py:177). Last change 2026-11-13.

### match_finish_batch — `tools/match_finish_batch.py`
- purpose: expert's batch finish: adds, full gate, failed batch rows leave guarded and the gate re-runs, progress, commits, candidates.
- in/out: `<TaskId> (--symbol S ... | --symbols-from FILE) --paths P ...`. Writes the list, progress.md, guarded src, next_candidates.md, journal `.run/<phase>/finish/<TaskId>/`, timing; commits. Exit 0/1/2. PROGRESS lines (:320, :405-416); pa_guard (PA).
- callers: tools: match_finish_controls.py:134 (a copy); calls matched_set add :321, gate.py :331, candidates.py :460-461, commit_task.sh (PA) :453-468. docs: START_HERE.md:77-81, tools.md:59, gate_marker.md (2), INDEX.md; validation gen4-7.
- overlaps: match_finish.sh (subset); precheck (pre-gate scratch check).
- traps: §4 C0571: cannot guard a K&R body.
- docs/help: rc 0. stale: `--help` silent on the listed_clean refusal (:355-363, called :434) and that the gate runs `--warm-audit` (:331); tools.md:59 Index row omits `--symbols-from`.
- lock: neither
- spans: `tools/match_finish_batch.py:1-35` (contract), `:94-114` (recover), `:199-228` (guard_source), `:279-307` (precheck), `:325-363` (run_gate, failed_rows, listed_clean), `:398-476` (batch), `:487-530` (main).
- notes: listed_clean (plan Interfaces) reads derived/gate/last.json `tree.listed_dirty`; absent or non-empty -> Fail.

### match_finish_controls — `tools/match_finish_controls.py`
- purpose: planted-edit controls for both finishers' hash, provenance-restore and staged checks (8 cases).
- in/out: `[--rev REV]`; scratch `<.run/phase>/mf_controls/`, deleted; exit 0 iff all cases as expected.
- callers: tools: none (named in match_finish.sh:22, match_finish_batch.py help). gate controls: not in the gate self-test. docs: tools.md:60; validation gen6/gen7.
- overlaps: none
- traps: none
- docs/help: rc 0. stale: none found.
- lock: neither
- spans: `tools/match_finish_controls.py:83-110` (sh_case), `:121-175` (batch_case; stubs listed_clean), `:176-212` (main).
- notes: listed_clean is stubbed; no case plants a dirty LISTED file. Manual only.

### matched_set — `tools/matched_set.py`
- purpose: the matched-set list: add/remove rows, check listed functions against built objs + retail XBE (a gate layer).
- in/out: `add --list P (--symbol S... | --emitter S --unit U --reason T) [--config P]`; `remove --list P --emitter S [--src D]`; `check --list P --src D --objs D [--config P]` (:3-6). Exit 0/1/2 (tools.md:261-262).
- callers: tools: imported by gate.py:306, gate_controls.py:29, annotations.py:32, pin_rows.py:106, provenance_lint.py:123, progress.py:56, precheck.py:46, match_one.py:63, match_finish_batch.py:51, 5 more; run by match_finish.sh:58, match_finish_batch.py:321. gate controls: gate_controls.py. docs: START_HERE.md:18, tools.md:243-266, CONVENTIONS.md, gate_review.md.
- overlaps: none (the one writer of the list).
- traps: none
- docs/help: rc 0 (also `add --help` rc 0). stale: tools.md:62 Index `add --symbol S...` and tools.md:246 omit the required `--list` (add --help).
- lock: LISTED (tools/verifier_lock.py:51)
- spans: `tools/matched_set.py:1-37` (contract), `:192-229` (_func_row, _near_row), `:261-315` (add_function(s)), `:328-363` (remove_emitter), `:577-651` (check), `:673-735` (main).
- notes: change = its own `review: yes` task.

### candidates — `tools/candidates.py`
- purpose: candidate filter + idiom tags per lane (identical, near, ambiguous, named); next_candidates.md, delink_residue.md, candidates.jsonl + stamp.
- in/out: `[--write | --check | --control <9> | --preflight | --attempts] [--config P]`; --write writes derived/candidates/{candidates.jsonl,candidates.stamp.json}, docs/matching/{next_candidates,delink_residue}.md. Exit 0; 1 check differs/stale/EXPECT/control; 2 refusal (help).
- callers: tools: imported by pool_buckets.py:50, wave_rows.py:29, family_census.py:27, naming_levers.py:24, offpool_census.py:29, pool_sizing.py:14, name_sites.py:997, 3 more; run by match_finish.sh:79-80, match_finish_batch.py:460-461, public_walk.py:660. docs: START_HERE.md:100, tools.md:24, :419-424, setup.md (3).
- overlaps: matched_set add (preflight reuses its refusals, :1158-1192); pool_buckets (verdicts over the same rows).
- traps: §4 C0511: candidates.compute accepts a pin pin_rows refuses.
- docs/help: rc 0. stale: docstring CLI line names `--control member|library` (:3), the parser takes 9 (help usage); tools.md:421-422 "library:" then a "- library:" sub-bullet repeating it.
- lock: neither
- spans: `tools/candidates.py:1-61` (contract), `:125-152` (accepted), `:191-202` (fresh), `:288-374` (amb/named lanes), `:476-723` (compute), `:1158-1242` (add_reasons, preflight), `:1297-1421` (main).
- notes: 92,897 chars, the area's largest; `fresh()` is the staleness contract of pool_buckets and wave_rows.

### wave_rows — `tools/wave_rows.py`
- purpose: wave prep: select undone passing candidate rows by lane/size, group by unit, split into coder `.rows` files.
- in/out: `--lane {identical,ambiguous,near,named} [...] [--min-size N] [--max-size N] [--split G --task T --out D]`; reads candidates.jsonl, pool_buckets.md, ledgers; writes only D/c<k>.rows (--out under .run/). Exit 0, 2 refusal/stale (:14-18).
- callers: tools: none. docs: START_HERE.md:81, wave_coder_rules.md:4, tools.md:135, INDEX.md.
- overlaps: pool_buckets (ready ranks it reads).
- traps: none
- docs/help: rc 0. stale: `--help` prints docstring line 1 only (:74), no option help (:75-80): split syntax, refusals, exits not shown; docstring :6 lists lanes identical|ambiguous|near, LANES :33 adds named.
- lock: neither
- spans: `tools/wave_rows.py:1-18` (contract), `:36-72` (ready_ranks, stale_inputs), `:73-161` (main).
- notes: none

### precheck — `tools/precheck.py`
- purpose: a coder's wave through the gate's layers on a scratch list copy before the batch finish; never a claim.
- in/out: `SYMS TAG [FILE...]` | `--baseline TAG [FILE...]` | `--control <list-*>` (controls only). Writes `<.run/phase>/precheck/pre_<TAG>/`, relink `derived/relink/retail-<sha8>/link/all=pre_<TAG>/`, both removed unless PRECHECK_KEEP=1. Exit 0 all pass, 1 fail, 2 usage/REFUSED.
- callers: tools: tests/precheck_controls.py:164; eol_fix.py:169 (comment). docs: START_HERE.md:82-86, wave_coder_rules.md:21, tools.md:104, INDEX.md:302.
- overlaps: gate.py (same checks in-process), match_finish_batch's own precheck (:279, a different, row-admission check).
- traps: C0531 misread open (NAME tag binds to the next declaration); §4 C0546/C0558: first argument is a file.
- docs/help: rc 0 (docstring printed by hand, :88-90). stale: help says "all 7 layers pass" and names 6 (:24-25); START_HERE.md:82-84 lists 5 layers, no pin_rows; TAG lock refusal (:120-127) absent from `--help` and tools.md:104 (present at START_HERE.md:86).
- lock: neither
- spans: `tools/precheck.py:1-29` (contract), `:78-135` (main, HEAD-diff refusal, TAG lock), `:141-173` (_main_locked, link cleanup), `:174-275` (_run, layers).
- notes: none

### precheck_controls — `tests/precheck_controls.py`
- purpose: negative + known-good controls for precheck in a git worktree at pinned revs.
- in/out: `[--precheck PATH | --rev REV] [--cases NAMES]`; worktree, derived/ junction, plants restored. Exit per case table.
- callers: tools: none. gate controls: not in the self-test. docs: tools.md:104; validation gen7/gen8.
- overlaps: none
- traps: none
- docs/help: rc 0. stale: no parser description (:200): `--help` shows bare flags; usage only in the docstring (:1-12).
- lock: neither
- spans: `tests/precheck_controls.py:1-16` (contract, pinned revs :7), `:82-104` (cases), `:128-198` (setup, run_case), `:199-240` (main).
- notes: pinned revs 1d0ba1b6a/9eb282e34 (:7) with live derived/ junctioned in: drift risk as derived/ moves on (unchecked).

### probe_form — `tools/probe_form.py`
- purpose: compile source-form variants of one function on a copy, diff each against retail (va_dis obj).
- in/out: `SRC --symbol S --va HEX --at TEXT --out D [--spec F] [--tags T...] [--flip N | --all] [--opt O] [-n K]`; writes D/<tag>.obj/.dis; deletes stray `*.probe<digits>.*` under src/ at start (:10-11). Exit 2 refusal (help, docstring).
- callers: tools: imported by flag_census.py:35; tests/probe_form_controls.py:134; va_dis.py:21 (text). docs: CONVENTIONS.md, wave_coder_rules.md, tools.md:105.
- overlaps: match_one `--control`, flag_census (both compile a unit variant and compare).
- traps: §4 C0520/C0541/C0555 MSYS_NO_PATHCONV; C0536/C0542/C0548 `--flip` refusals.
- docs/help: rc 0. stale: `--help` = docstring paragraph 1 (:173); spec format, src/ deletion, exits not shown; 7 options lack help (:174-185).
- lock: neither
- spans: `tools/probe_form.py:1-57` (contract), `:70-131` (normdiff, hidden), `:143-171` (apply, flip), `:172-262` (main).
- notes: none

### probe_form_controls — `tests/probe_form_controls.py`
- purpose: controls for probe_form: `hidden` view, jump list, flip's foreign-guard refusal.
- in/out: `[--tool PATH]`; exit 0 iff all hold (unchecked beyond help).
- callers: tools: none. docs: tools.md:105; validation gen7.
- overlaps: none
- traps: none
- docs/help: rc 0. stale: none found.
- lock: neither
- spans: `tests/probe_form_controls.py:37-128` (cases), `:129-155` (main).
- notes: none

### pool_buckets — `tools/pool_buckets.py`
- purpose: bucket the unmatched pool by verdict and need; pool_buckets.md + ambiguous_residue.md; `--offpool` the off-pool census.
- in/out: `[--out P] [--offpool [--flag-census DIR]]`; default writes tracked docs/matching/pool_buckets.md (:886) and ambiguous_residue.md (:897); `--offpool` writes offpool_census.md only. Refuses missing inputs, stale candidates (:681-685), cut check.
- callers: tools: imported by wave_rows.py:31, naming_levers.py:28, offpool_census.py:32, pool_sizing.py:18, name_sites.py:1677/1922; export_public.py:63-65 (private-only import exemption). docs: START_HERE.md:81, tools.md:99-101, needs.md, wave_coder_rules.md, INDEX.md.
- overlaps: candidates (same rows), family_census (another pool census), naming_levers (reads its sums).
- traps: C0567 both open (`--offpool` without `--flag-census` drops a tracked-doc section, exit 0); C0572 both open (same).
- docs/help: rc 0. stale: `--help` gives no exit codes, `--out` has no help and hides its default (:667) and that a plain run rewrites two tracked docs.
- lock: neither
- spans: `tools/pool_buckets.py:1-32` (contract), `:47-48` (self-registration), `:164-234` (assign), `:665-700` (main head), `:770-800` (sizing + offpool), `:880-908` (writes).
- notes: none

### pool_sizing — `tools/pool_sizing.py`
- purpose: library: lane and near sizing sections for pool_buckets.
- in/out: `lane_sizing(...)` :23, `near_sizing(...)` :631; no CLI.
- callers: tools: pool_buckets.py:773-776 only. docs: tools.md:100.
- overlaps: none (split from pool_buckets, 6.3 T4).
- traps: none
- docs/help: no --help: library, no `__main__` (grep). stale: none found.
- lock: neither
- spans: `tools/pool_sizing.py:1-5` (contract), `:14-22` (imports), `:23-630` (lane_sizing), `:631-942` (near_sizing).
- notes: lane_sizing is one ~600-line function.

### offpool_census — `tools/offpool_census.py`
- purpose: library: one verdict per off-pool row (pin join, routes, evidence class) and the O6 flag-census section.
- in/out: `census(...)` :310, `o6(...)` :191, `o6_census_tsv(d)` :172; no CLI; run via `pool_buckets.py --offpool`.
- callers: tools: pool_buckets.py:678, :781; export_public.py:63-64 (private-only). docs: tools.md:101, offpool_census.md, INDEX.md.
- overlaps: pool_buckets' residue, naming_levers.
- traps: C0567, C0572 (via pool_buckets, both open).
- docs/help: no --help: library, no `__main__` (grep). stale: none found.
- lock: neither
- spans: `tools/offpool_census.py:1-20` (contract), `:34-66` (routes), `:123-147` (pin index/join), `:172-309` (O6), `:310-472` (census).
- notes: none

### family_census — `tools/family_census.py`
- purpose: unmatched proto-identical rows by method family, size, engine calls, name blockers.
- in/out: no args; writes tracked docs/matching/family_census.md (:606-607). Exit 0, 1 sum mismatch, 2 refused (help).
- callers: tools: imported by naming_levers.py:26. docs: tools.md:40, public_route.md, INDEX.md; validation gen4-9.
- overlaps: pool_buckets (pool census), naming_levers.
- traps: none
- docs/help: rc 0. stale: tools.md:40 "unmatched pool by method family" vs help: identical lane only (near/ambiguous/named lanes not counted).
- lock: neither
- spans: `tools/family_census.py:1-12` (contract), `:213-340` (load, populations), `:341-363` (check_sums), `:597-624` (run, main).
- notes: last change 2026-11-07, before the named lane (9.1 T3); a plain run rewrites a tracked doc.

### flag_census — `tools/flag_census.py`
- purpose: per unit, toggle one compiler flag in `opt`: rows gained/broken/lost via va_dis rc + normdiff.
- in/out: `--out D (under .run/) [--flag F] [--units N...]`; writes D/census.tsv, D/units.tsv; PROGRESS units. Exit 0, 1 none selected, 2 refusal.
- callers: tools: none import it; pool_buckets `--flag-census` reads its census.tsv; export_public.py:65. docs: tools.md:41, :101, offpool_census.md.
- overlaps: probe_form, match_one `--control` (one-flag control).
- traps: C0558 misread open (`--out` needed; now required, :147).
- docs/help: rc 0. stale: none found.
- lock: neither
- spans: `tools/flag_census.py:1-18` (contract), `:74-144` (set_b, alt_flags, va_dis, verdict), `:145-280` (main).
- notes: none

### dup_report — `tools/dup_report.py`
- purpose: duplicate bodies, retail folds, multi-name VAs over proto + retail functions.
- in/out: no args; writes derived/dup_report/{proto_groups,retail_groups,retail_folds,multi_name}.jsonl + summary.json (:265-272). Exit 0/1/2 (:17-18).
- callers: tools: public_walk.py:653 runs it; its retail_folds.jsonl read by candidates.py:91, name_sites.py:157, delink.py:519. docs: tools.md:38, setup.md, restore.md, public_route.md.
- overlaps: none
- traps: none
- docs/help: no --help: main() takes no argv (:90), would run the report; not run. stale: none found.
- lock: neither
- spans: `tools/dup_report.py:1-19` (contract), `:46-89` (body_key, check, group, breakdown), `:90-277` (main, writes :265-272).
- notes: summary.json `write_text` lacks `newline="\n"` (:272): CRLF on Windows (C0573 class).

### gap_scan — `tools/gap_scan.py`
- purpose: func pins at game-section VAs no functions.jsonl span covers (counted-population gaps).
- in/out: `[--gaps P] [--control]`; reads symbols_pin.txt, symbols.txt, xdk functions.jsonl, config/gap_functions.toml; writes nothing. Exit 0 none, 1 some, 2 refusal (:13).
- callers: tools: none (name_sites.py:111 names a gap_scan input). docs: tools.md:42; validation gen5.
- overlaps: name_sites `--check-cut` (pin coverage), progress.py (same xdk lookup).
- traps: none
- docs/help: rc 0. stale: `--help` = docstring paragraph 1 (:34): exit codes and "run after any pin pass (C0326)" (:9) not shown.
- lock: neither
- spans: `tools/gap_scan.py:1-14` (contract), `:33-103` (main).
- notes: no runner; relies on a pin-pass recipe naming it.

## Observations
- Help gap: 7 tools give argparse only docstring line/paragraph 1 or nothing (match_one, wave_rows, probe_form, gap_scan, pool_buckets, precheck_controls, matched_set top level); exits, writes, refusals sit in docstrings experts may not read (§2).
- Retire candidate: match_finish.sh, a subset of match_finish_batch (no journal, listed_clean, guard-on-red); one live doc line (START_HERE.md:75), contradicted by :78-79.
- The three control scripts are manual, none in the gate self-test; listed_clean has no control.
- Tracked-doc writers on a plain run: pool_buckets (2), family_census (fix theme 2).
- Stale lane coverage: family_census (identical only) and wave_rows' docstring predate the named lane (9.1 T3).
- Latent CRLF writer: dup_report.py:272 (C0573 class).
- match_one `--task` refuses `T<n>.c<k>` (:575, C0546): widen or say so in `--help`.
- PA tool defects seen: none. Harness: `rg` works in the interactive shell but not in a bash script (not on PATH); the spec's `rg` recipe returns nothing there, silently.
