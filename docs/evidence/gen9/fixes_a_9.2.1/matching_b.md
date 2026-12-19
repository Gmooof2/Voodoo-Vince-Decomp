# 9.2.1 T7 fixes A, matching part b (T7.c2)
Source: docs/evidence/gen9/tool_overview_9.2.1/thinker/matching.md:27-53 (keeps :43, :49 untouched). PY = repo Python.

## First step (verdicts.md:100)
- probe_form_controls, old code: `PY tests/probe_form_controls.py` rc 0, `21 passed, 0 failed of 21`.

## probe_form (:37), probe_form_controls (:39)
- control first: case `--opt rewritten by Git Bash refused` added (c_opt_rewritten; --opt "C:/Program Files/Git/O1 /Oy").
- red, old probe_form: rc 1 overall, `opt: rc 1, MSYS_NO_PATHCONV line absent`, `21 passed, 1 failed of 22`.
- green, new probe_form: rc 0, `opt: rc 2, MSYS_NO_PATHCONV line present`, `22 passed, 0 failed of 22`
  (message: `probe_form: REFUSED Git Bash rewrote the flags: prefix this command with MSYS_NO_PATHCONV=1`).
- known-good: same run, live control (no --opt) `main rc 0`; flip refusals keep `line N` (control `flip refuses foreign guard` PASS), now end with FLIP_FORMS.
- `PY tools/probe_form.py --help` rc 0, 34 lines (H: epilog spec format, stray delete, writes, exit codes; help= on 9 options).
- traps trimmed: C0520 (MSYS half of the probe_form line), C0541 (probe_form --opt line), C0555 (probe_form dropped from the Harness line; match_one part left for c1), C0536, C0542 (flip lines), C0548 (flip half of the Trap line).
- precheck_controls, old code: `PY tests/precheck_controls.py` (pa_guard) rc 1: `controls: 11 failed as expected of 11; known-good 0 ok of 3`.
  All three known-good cases (good-batch, baseline, link-cleanup) fail at `gate_check rc 2` (gc.txt: 12 lines, `ours: <obj> .text ... in retail .text from reloc site ...`): the pinned revs 1d0ba1b6a/9eb282e34 drift against live derived/ (th/matching.md:59 answered: no). Not fixed here (needs new pinned revs); for the expert.

## precheck (:33), precheck_controls (:35)
- control first: case `syms-not-file` (a symbol passed where SYMS goes; want rc 2, `REFUSED SYMS .* is not a file`).
- red, `PY tests/precheck_controls.py --rev HEAD --cases syms-not-file,empty`: syms-not-file rc 1, `DID NOT FAIL as expected` (last: `OSError: [Errno 22] Invalid argument: '?NoSuchSymbolForControl@@YAXXZ'`).
- green, `--cases syms-not-file,empty`: rc 2, `precheck: REFUSED SYMS '?NoSuchSymbolForControl@@YAXXZ' is not a file: SYMS is a file of symbols, one per line; --baseline TAG takes none`; `2 failed as expected of 2`.
- known-good (a real SYMS file passes the new check): `--cases duplicate,already-listed-R1,add-fails` `3 failed as expected of 3` (add-fails reaches the add layer, rc 1 ADD FAIL).
- `PY tools/precheck.py --help` rc 0, 30 lines (docstring names layer 1 adds + list). `PY tests/precheck_controls.py --help` rc 0, 26 lines (H: full docstring, exit 0/1/2, help= on 3 options).
- docs: START_HERE.md precheck bullet lists the seven layers; tools.md precheck row adds SYMS-not-file, list-differs and TAG-lock refusals.
- trap: C0546 precheck line (c1 trimmed its match_one half in the same line; see report).

## matched_set (:27, doc only)
- `PY tools/matched_set.py add --help`: `--list LIST` required (also remove, check). tools.md row and `## matched_set` add bullet name `--list P`.

## wave_rows (:31)
- `PY tools/wave_rows.py --help` rc 0, 34 lines (full docstring; lane named; help= on 6 options).
- stale causes: candidates causes first, each `(re-run PY tools/candidates.py --write, then PY tools/pool_buckets.py)`; header causes keep `(re-run PY tools/pool_buckets.py)`. Live run `PY tools/wave_rows.py --lane identical` rc 2: `wave_rows: REFUSED stale input: input config/retail/units.toml changed since --write (re-run PY tools/candidates.py --write, then PY tools/pool_buckets.py); input derived/delink/retail-2953b782/hashes.txt changed since --write (re-run ...)` (live candidates.jsonl is stale today; old text had no refresh named). Scratch check with fresh() patched: the stamp-absent cause becomes `(run PY tools/candidates.py --write, then PY tools/pool_buckets.py)`.

## pool_buckets (:41), offpool_census (:45)
- Finding: tracked docs/matching/offpool_census.md already holds the `not run:` stub under the O6 heading (since d457ab884; filled at 4bfa2f0de). offpool_census.census() writes that stub when o6res is None (:445-447), so the docstring `None (the O6 section says not run)` is right: offpool_census item SKIPPED (verdict text would make it wrong). The refusal keys on a FILLED O6 section (heading not followed by `not run:`); a heading-only check would refuse every run today.
- runs via scratch harness docs/evidence/gen9/fixes_a_9.2.1/scripts/pb_harness.py (candidates.fresh() patched to []: live candidates.jsonl is stale; outputs under scratch --out only):
  - red, old code, --out beside a copy of 4bfa2f0de's filled offpool_census.md: rc 0, rewrote it to the `not run:` stub (768-row O6 section dropped).
  - known-bad, new code, same filled copy: rc 2 `pool_buckets: REFUSED would drop section V7.1-O6 of <path>: pass --flag-census DIR (census.tsv from ...), or --out a scratch path to preview`.
  - known-good, new code, --out beside a copy of today's stub doc: rc 0, `wrote ...offpool_census.md: 3097 rows`, all sums OK.
- `PY tools/pool_buckets.py --help` rc 0, 21 lines (epilog: exit codes, refusals, tracked writes, --out default).
- traps trimmed: C0567 (offpool bullet), C0572 (pool_buckets --offpool bullet).

## candidates (:29, docstring only)
- docstring CLI line lists the nine --control cases and the pin line (`accepted()` named instead of :125-129, which shift). tools.md `## candidates`: dangling duplicate `library:` removed.
- `PY tools/candidates.py --help` rc 0, 79 lines (was 76; over 40 before and after: verdict is docstring only, not H).

## family_census (:47, doc only)
- tools.md row: "unmatched identical-lane rows by method family".

## dup_report (:51)
- red, HEAD copy via docs/evidence/gen9/fixes_a_9.2.1/scripts/run_old.py: `dup_report.py --help` rc 0 and ran the report (`dup_report: retail sha1 ...`); summary.json had 24 CR bytes.
- new: `--help` rc 0, 22 lines (full docstring); `PY tools/dup_report.py stray` rc 2 `unrecognized arguments: stray`; plain run rc 0, sums ok, summary.json 0 CR bytes.

## gap_scan (:53)
- `PY tools/gap_scan.py --help` rc 0, 21 lines (full docstring: exits 0/1/2, run after any pin pass).
- run once: `PY tools/gap_scan.py` rc 0: `9803 func lines read, 7190 func VAs in game sections`; `0 unlisted (0 scanned, 0 listed, 0 boundary_)`. `--control` rc 0: `control PASS: hidden 0x00011000 seen as unlisted`. No runner needed (th/matching.md:92).

## Checks
- `PY tools/cited_ids.py` rc 0 (1252 files). gate_controls.py calls none of the changed tools (only matched_set, untouched).
