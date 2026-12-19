Paths are relative to `<repo>\`. Verdict is about the tool file: keep = file untouched (a doc line may still change). Lock as matching.md says. Nothing was run; all facts are from reading.

**H (help form):** `--help` shows invocation forms, exit codes, files written (tracked ones named) and refusal triggers, in at most 40 lines (the card's run.sh limit). Use `ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)` (tools/name_scan.py:674) where the docstring fits; otherwise an epilog.
**Acceptance, every new refusal:** one known-bad run (rc 2, message) and one known-good run, recorded in docs/ops/validation/gen9.md. Trim the trap line only after that.

## 1. Verdicts
`tool | verdict | change | traps retired | lock | task`

match_one | fix | ten changes a-j | (per line) | neither | T7
- a. `--task` (:575-576): accept agent ids, regex `T\d+(\.\d+)*(\.[cb]\d+)?`, stored as given; refusal lists both forms; docstring :3, help :555, START_HERE.md:36 updated. | C0546, C0551, C0558 (task parts)
- b. :297: pass `size` to `byte_compare.compare` as gate.py:868 does (skip when None): same `extent of S != listed size` refusal as the gate, plus hint "trailing jump table in the cut symbol (C0070)". | C0571 (extent line)
- c. :316 last line: "not a match claim: pin_rows and relink are not run here; the gate decides (coders: precheck first)". Today it says run gate.py, against START_HERE.md:79. | C0571 site-corr line stays as knowledge
- d. :258: also print `f['text']` (cl's output, already on the exception), last 15 lines. | C0519
- e. BuildFailed with C1083 in `codes`: rc 2 "REFUSED build: C1083: --src must be a full copy of src/ (headers too); not counted, the same source may be re-run". | C0536/C0542/C0548 (match_one line)
- f. `--control` value not starting with `/` or `-`: rc 2, no row: "Git Bash rewrote the flags: prefix this command with MSYS_NO_PATHCONV=1". | C0520/C0541/C0555 (match_one part)
- g. main start: point fd 0 at os.devnull (cl at msvc71.py:33 inherits stdin). Reproduce first with a three-symbol `while read` loop. | C0539
- h. :298: when the Refuse text has "not defined in", add "row still under #ifdef NON_MATCHING? un-guard it in a --src copy". | C0527, C0486 (line)
- i. `--table`: docstring :35-36 becomes "exit 0; 1 a matched symbol has no passing attempt row; 2 refused inputs"; message :448-450 adds "after a re-cut rename: match_one --symbol <new name> --task T<n> per name listed". | C0558 (table part)
- j. H (epilog; W wiped on pass, kept with --listing; resubmission refusal); `help=` on --symbol, --src, --config. `--help` must stay rc 0 (public_walk.py:672).

match_finish.sh | retire | delete; START_HERE.md:75-76 sh bullet removed (batch form :77-81 with one `--symbol` is the one-row finish); docs/ops/tools.md:58 row removed; mentions updated at match_finish_batch.py:2,34,250 and docs/ops/validation.md:301; cookbook C0104/C0135/C0136 re-pointed. | none | neither | T7 (export/allowlist.txt:9 comment names it: reword under T9.1, not a blocker)

match_finish_batch | fix | docstring (already the help text) gains: gate runs with `--warm-audit`; listed_clean refusal (rc 1, restore). Message :363 adds "commit or revert those LISTED files, then re-run". Guard failure :393-394 on "; before any {" adds "K&R body: guard by hand (FUNCTION/NAME outside #ifdef NON_MATCHING, body inside), re-run without this row". docs/ops/tools.md:59 adds `--symbols-from FILE`. | C0571 (K&R line) | neither | T7

match_finish_controls | fix | drop the four sh-* cases (:83-108, :185-188); add `batch-listed-dirty`: real listed_clean (no stub, :155) on a planted last.json; `tree.listed_dirty` non-empty gives rc 1, key absent gives rc 1. | none | neither | T7

matched_set | keep | tool untouched. docs/ops/tools.md:62 and :246 add the required `--list P` to `add`. Top-level help left: not worth a LISTED re-lock alone. | none | LISTED | T7 (doc lines only)

candidates | fix (docstring only) | :3 `--control member|library` becomes the parser's nine cases (:1303); one line: "pins are accepted by status only (:125-129); pin_rows' refusals are not applied: trial a pin with pin_rows first"; docs/ops/tools.md:421-422 duplicate "library:" bullet removed. | none (C0511 stays knowledge) | neither | T7

wave_rows | fix | H (full docstring; `help=` on the six options); docstring :6 adds lane `named`; stale refusal :85-88: every cause names its refresh, in order `candidates.py --write` then `pool_buckets.py` (today only the :69 causes do). | none | neither | T7

precheck | fix | after :94, SYMS not a file: rc 2 "precheck: REFUSED SYMS '<arg>' is not a file: SYMS is a file of symbols, one per line; --baseline TAG takes none" (today a FileNotFoundError traceback at :106). Docstring :24-25 names the first layer (adds + list). START_HERE.md:82-84 lists all seven; docs/ops/tools.md:104 adds the TAG-lock refusal. | C0546 (precheck line) | neither | T7

precheck_controls | fix | :200 H (full docstring). | none | neither | T7

probe_form | fix | `--opt` value (:184, :212) not starting with `/` or `-`: rc 2, same message as match_one f (today D4024 and a silent /Od build). Refusals :165, :167 each name the right form (spec replacement with `--flip 0`; `--all` only when the file has no other guard). H (epilog: spec format, deletes stray `src/**/*.probe<digits>.*` at start, exit 2); `help=` on the nine options lacking it. | C0520/C0541/C0555 (probe_form part), C0536/C0542/C0548 (flip lines) | neither | T7

probe_form_controls | fix | one case: a rewritten `--opt` value gives rc 2. | none | neither | T7

pool_buckets | fix | `--offpool` without `--flag-census`, when the offpool_census.md it would write (beside `--out`) has section V7.1-O6: rc 2 "would drop section V7.1-O6 of <path>: pass --flag-census DIR (census.tsv from `PY tools/flag_census.py --flag /Ob1 --out .run/<phase>/flag_census`, about 10 min under pa_guard), or --out a scratch path to preview". H: exit codes, `--out` default, "a plain run rewrites tracked docs/matching/pool_buckets.md and ambiguous_residue.md". Imports unchanged (export_public.py:63-65). | C0567, C0572 (pool_buckets parts) | neither | T7

pool_sizing | keep | none | none | neither | none

offpool_census | fix (docstring only) | :313 "None (the O6 section says not run)" becomes "None: the O6 section is omitted (:440)". | via pool_buckets | neither | T7

family_census | keep | tool untouched (help already prints population and the tracked write). docs/ops/tools.md:40 becomes "unmatched identical-lane rows by method family". Named lane not added. | none | neither | T7 (doc line only)

flag_census | keep | none: `--out` is required (:147); a path outside .run/ is refused by name (:152-153). | C0558 (`--out` part, already fixed) | neither | none

dup_report | fix | main :90: `ArgumentParser(description=__doc__, formatter_class=RawDescriptionHelpFormatter).parse_args()`, no options, so `--help` prints the contract and a stray argument exits 2 (today `--help` runs the report). :272 summary.json written with `newline="\n"` like the four .jsonl writes. | none | neither | T7

gap_scan | fix | :34 H (full docstring: exits 0/1/2, "run after any pin pass"). T7 runs it once and records rc. | none | neither | T7

## 2. Merges across areas
None ruled. One candidate: gap_scan's check called from name_sites `--check-cut` (its overlap line), only if the T7 run exits 1. Not progress.py (release-listed; public_walk.py:809-811 hides config/gap_functions.toml in the clone). probe_form, match_one `--control`, flag_census, va_dis `obj`: no merge, different grain.

## 3. Not judged
- precheck_controls drift: does `PY tests/precheck_controls.py` pass today with live derived/ against the pinned revs (:7)?
- gap_scan runner: does `PY tools/gap_scan.py` exit 0 today? Last recorded run is gen5; no other tool checks the condition.
- probe_form_controls: does it pass today?

## 4. Order
1. One commit: match_finish.sh deletion, sh-* cases, START_HERE.md:75-76, tools.md:58 (the controls run the script at :106).
2. match_finish_batch messages, then `batch-listed-dirty`, then match_finish_controls green.
3. match_one a before any doc line telling coders to pass their own id.
4. match_one b: known-good first (a listed function still rc 0), then known-bad (`_inflate` 0x0003932A refuses).
5. After T7: one public walk (match_one, candidates, pool_buckets, dup_report are exported; public_walk.py :653, :660, :672).
6. Trap lines trimmed last.

## Reasoning that decides
- a accepts instead of refusing better. The refusal already names the form and recurred in six logs; C0551 shows agents answering it with `T11.1`, a false id the regex accepts. No reader parses `task`.
- b: match_one omits the one argument the gate passes; it can only refuse more.
- e needs the developer's nod: it changes what the ledger counts. An rc 1 row blocks re-running the same source, so a tree mistake locks out a valid attempt; no object was built.
- sh: batch covers every step; hash, restore and staged stay covered by batch cases; sh's pin filter is an older, narrower copy of matched_set's rule; not exported.
- `--offpool` refuses, not carries forward: O6 joins census rows to current off-pool rows; a carried section mixes two states with only a sha256[:12] to show it.
- C0511: no code. It bites only in a pin trial before the gate; not traced to logs.

## Rejected
- Stripping the coder id to the plan task: more code, loses the true id.
- A stub for match_finish.sh: a new file to keep.
- K&R support in `_closing_brace`: cannot tell a prototype from a K&R head, could guard the wrong body. Refusing K&R rows early: green ones commit fine.
- pin_rows inside match_one: needs a list and full build (precheck layer 7).
- `--write` flags for pool_buckets/family_census: no trap, breaks START_HERE.md:81.
- msvc71.py:33 `stdin=DEVNULL` as the primary C0539 route: LISTED. It is the root cause; take it if T9.1 opens msvc71.
- Splitting candidates or `lane_sizing`: no trap.

## Would change my mind
- A reader keyed on `task`, or a 5.4 T2 record excluding coder ids on purpose.
- b's known-good control failing: drop b, keep c.
- Developer wants every failed compile counted: e becomes message only.
- gap_scan exits 1 today: it needs a runner.
- A caller of match_finish.sh outside tools/, tests/, rules/, config/, .claude/.

## Thin evidence
- C0539 mechanism is the cookbook's framing. Whether replacing fd 0 reaches cl on Windows is settled by the repro; if not, msvc71.py:33 under T9.1.
- Flip message-to-case mapping not verified: coder reads C0536/C0542/C0548.
- `--help` line counts not measured; candidates.fresh() cause texts not read.
- audit_public may object to "precheck" in exported match_one's last line: drop the parenthesis if so.

## Sources
- Read: matching.md; README.md:1-39; cookbook_sort_9.2.1.md:100-215; tools/precheck.py:1-29, :78-135; tools/match_one.py:1-44.
- retriever-code: match_one.py (:124, :227, :250-266, :297-298, :316, :426-497, :553-577); build.py:56-59, :178; msvc71.py:29-37; byte_compare.py:101-127; gate.py:861-871; verifier_lock.py:28-64; match_finish_batch.py (:160-226, :279-305, :355-363, :382-395, :488-490); match_finish_controls.py (:43, :83-108, :121-173, :155); precheck.py:179-272; probe_form.py (:155-226); wave_rows.py:54-88; pool_buckets.py (:667-677, :782-809); offpool_census.py (:305, :313, :440); family_census.py:1-12, :614-615; flag_census.py:147-153; dup_report.py:90, :263-272; candidates.py (:3, :125-129, :1303); export/allowlist.txt (:9, :24, :77, :82, :92, :93); export_public.py:142-151; githooks/commit-msg:77-150; START_HERE.md:36, :75-86; gap_scan references (tools.md:42, C0326.md:7, rules/D135.md).
- retriever-digest: cookbook C0486, C0511, C0519, C0520, C0527 (gen8), C0531, C0536, C0539, C0541, C0542, C0546, C0548, C0551, C0555, C0558, C0567, C0571, C0572.
