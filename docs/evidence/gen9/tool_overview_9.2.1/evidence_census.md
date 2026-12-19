# Tool overview 9.2.1: evidence and census (T6.c4)
- Area: evidence and census. Tools (10): progress, function_map, cited_ids, readability_census, xdk_report, plan_draft/{md2html,
  plan_fields, plan_samewords, plan_split, plan_squares}. Date 2026-12-18.
- Gathered: `PY tools/<t>.py --help` for the five argparse tools (scratch script, rc + output); plan_draft helpers not run (no
  parser, below); `PY tools/cited_ids.py` run once (rc 0); callers by `grep -rnE "\b<t>(\.py)?\b"` over tools/ tests/ githooks/
  docs/ops/ docs/matching/ HOW_WE_WORK.md .claude/skills/ .claude/agents/ (progress searched as `progress\.py` / `import progress`,
  the bare word is noise); card `PY tools/card.py slice expert`; PA3 list .claude/pa3-managed.json. PY = the project Python.
- Counts: 10 blocks; `--help` run 5, not run 5; stale-doc findings 3; LISTED 0; release-list 1 (progress).

### progress — `tools/progress.py`
- purpose: matched functions and bytes against the counted game population; writes docs/progress.md, then the function map.
- in/out: `[--last P] [--self-test]` (help rc 0). Reads derived/gate/last.json (or P), derived/xdk/retail-<sha8>/{summary.json,
  functions.jsonl}, derived/delink/retail-<sha8>/report.json, config/gap_functions.toml, the src of last.json tree.head
  (extracted to `.run/<phase>/progress_src/`, removed after, :490-500). Default run exit 0 writes docs/progress.md (only when the
  body differs, :518-527) and runs function_map.write (:507-509); `--last` and `--self-test` write no doc. Exit 0/1 check
  failed/2 refusal.
- callers: tools: function_map.py:24 (import load/compute/render/last_current), gap_scan.py:23 (import), match_finish.sh:13 (step
  3), match_finish_batch.py:437, public_walk.py:658, :674 (walk steps `--self-test`), :1370-1381 (`--last` in figures);
  gate controls: gate_controls.py:4466 (lock-uncommitted runs `progress.py --last`); hooks: none; docs: tools.md:106, :493-497,
  card (Generated docs line), docs/ops INDEX.md, setup.md, contributor.md, public_route.md; 47 `progress.py` hits in docs/ops.
- overlaps: function_map (same last.json join, by import, one code path); readability_census (form/lever counts by import).
- traps: none in the T5 list.
- docs/help: `--help` rc 0. stale: (1) tools.md:106 row `PY tools/progress.py` names only docs/progress.md; a default run also
  rewrites docs/function_map.{md,svg} (:507-509) and the row omits `--last`/`--self-test`.
- lock: release-list (export/release_list.txt:11).
- spans: `tools/progress.py:1-42` (contract), `:82-182` (_counted, load_gaps, load), `:183-304` (compute, readability/lever lines,
  render, run), `:310-434` (self_test), `:435-467` (last_current), `:468-527` (main, write_doc).
- notes: refuses before any read unless delink.cut_check passes (:475-479).

### function_map — `tools/function_map.py`
- purpose: docs/function_map.{md,svg}: every delinked game function with VA, size, matched state; byte-identical reruns.
- in/out: `[--last P] [--check [--rev SHA]]` (help rc 0). Reads progress.load(last), config/retail/units.toml, report.json;
  writes the two docs only when bytes differ (:193-211); `--check` writes nothing, exit 1 naming stale files. Exit 0/1/2.
- callers: tools: progress.py:508-509 (default run), public_walk.py:466-470 (`--check --rev <cut sha>`, cut refuses 2),
  match_finish_batch.py:447 (commits the two files); hooks: none; gate controls: none; docs: tools.md:107, :499-504, card,
  HOW_WE_WORK.md (1); docs/ops 23 hits.
- overlaps: progress (writer of the same outputs; by import, not a copy).
- traps: C0563 (`--check` refused before a gate run, message named the file not the remedy; misread; open,
  cookbook_sort_9.2.1.md:165-167). The refusal text now comes from progress.load/last_current and names `PY tools/gate.py`
  (progress.py:150, :447-463); whether that closes the entry is unchecked.
- docs/help: `--help` rc 0. stale: none found (help, tools.md:107 and :499-504, docstring :1-15 and code agree).
- lock: neither.
- spans: `tools/function_map.py:1-15` (contract), `:38-77` (build: join, va check), `:89-179` (render md/svg, squarify),
  `:180-233` (generate, write, check), `:234-250` (main).
- notes: no timestamp in its outputs (docstring :11), so `--check` is exact; its only writers are itself and progress.

### cited_ids — `tools/cited_ids.py`
- purpose: read-only: rule and cookbook ids cited in the live docs, resolved against every index (gen folders included);
  dangling ids, unused not-a-citation entries, multi-row ids, next cookbook id.
- in/out: `[--root R] [--all] [--list] [--control]` (help rc 0; scan set and token forms in the epilog). Reads tracked files
  (`git ls-files`); writes only `--control` scratch under `.run/<phase>/cited_ids_ctl/` (phase from the plan, :358-367). Exit 0,
  1 dangling or unused exemption, 2 refusal. Run once: rc 0, `dangling ids: 0`, cited rule ids 177, cookbook ids 513,
  citations 12361, files scanned 1261, next cookbook id C0580.
- callers: tools: eol_fix.py:169 (comment only); hooks: none; gate controls: none; skills: .claude/skills/rules-demote-order/
  SKILL.md:27; docs: tools.md:27, docs/ops/INDEX.md:299; docs/ops 13 hits.
- overlaps: none.
- traps: C0497 (named with the commit-msg hook; misread; mostly settled, cookbook_sort_9.2.1.md:132-135); C0490 (kept entry:
  skips both tokens of `Cxxxx/Cyyyy`, never reads config/ or phase-ends/; cookbook_sort_9.2.1.md:203): by design per the
  epilog scan set.
- docs/help: `--help` rc 0. stale: none found.
- lock: neither.
- spans: `tools/cited_ids.py:60-89` (COLLIDING, NOT_CITATIONS, forms), `:103-209` (load_indexes, scan_files, c_comments),
  `:210-300` (scan, resolve, next_cookbook_id), `:301-357` (report), `:358-436` (phase_dir, control), `:437-460` (main).
- notes: the one tool here with an epilog that fully answers "what does it read".

### readability_census — `tools/readability_census.py`
- purpose: census of free-text comments (cited/unresolved/uncited), `!FAKE` levers by class, raw casts, placeholders; library
  for progress (form_counts, lever_counts, extract_src) and public_walk figures.
- in/out: `[--src DIR | --rev REV] [--label NAME] [--out P] [--self-test]` (help rc 0). Reads src (or REV's blobs extracted
  under `.run/<phase>/`), PDB/XBE via provenance_lint, config/matched_set.toml; `--label` writes its own section of
  docs/evidence/readability.md (`--out` default, :1129); no `--label`: stdout only. Holds the shared gate marker (:1133-1135).
  Exit 0/1 control/2 refusal.
- callers: tools: progress.py:57, :261-269, :491-496 (import); name_scan.py:54, :640, :690-693 (merge_section, DOC);
  public_walk.py:1356-1357 (lever_counts); hooks: none; gate controls: none; docs: tools.md:112; docs/ops 16 hits.
- overlaps: provenance_lint `--casts` (PDB-typed casts only, per the tool's own header :2-3); name_scan writes into the same doc
  through merge_section.
- traps: C0558 (misread; `--out` needed, a census appended to a tracked doc; fix "defaults to scratch" open,
  cookbook_sort_9.2.1.md:150-153): `--out` still defaults to docs/evidence/readability.md (:1129).
- docs/help: `--help` rc 0. stale: (2) `--help` description is the new-tool header line `does: ...` (:1, used as description at
  :1125), and `--label`, `--out`, `--self-test` carry no help text; the contract is in the docstring only; tools.md:112 omits
  every option.
- lock: neither.
- spans: `tools/readability_census.py:1-24` (contract), `:37-46` (imports, RUN from build.phase_id), `:366-531` (form_counts,
  label_kind, func_ranges, lever_counts), `:532-566` (extract_src), `:654-699` (census), `:745-824` (section, merge_section),
  `:933-1123` (self_test), `:1124-1188` (main, run).
- notes: 1,188 lines; three importers depend on its library functions, so a merge or retirement moves code, not just a CLI.

### xdk_report — `tools/xdk_report.py`
- purpose: XDK library identification: module classes, xdk procs to retail map, crosscheck, per-byte bucket of the population,
  section signal; stamps `ingestSha256` that progress and recut_proof check.
- in/out: `[--config P]` (help rc 0). Reads the pinned retail XBE, prototype default.exe/.pdb, derived/proto_map, derived/
  ghidra/retail-<pin8>/ (and applied/); writes derived/xdk/retail-<sha8>/ (cleared first): modules, xdk_procs, crosscheck,
  unidentified, functions .jsonl, summary.json. Exit 0/1 sum check/2 refusal.
- callers: tools: progress.py:58, :166 (ingest_sha256), recut_proof.py:297-305, recut.py:231 (chain step), public_walk.py:656
  (walk step), :816 (walk-ctl), gap_scan.py:45 (message); hooks: none; gate controls: none; docs: tools.md:141, :416;
  docs/ops 55 hits.
- overlaps: none (the only producer of derived/xdk/).
- traps: none.
- docs/help: `--help` rc 0. stale: none found.
- lock: neither.
- spans: `tools/xdk_report.py:1-26` (contract), `:49-117` (classes, classify, name_signal, ingest files), `:118-133`
  (ingest_sha256), `:134-433` (main: the five steps in one function).
- notes: main is ~300 lines in one function; reads `<game_dir>` inputs (not run beyond `--help`).

### plan_draft/md2html — `tools/plan_draft/md2html.py`
- purpose: render a plan draft's Markdown as one HTML page, the workaround for PA3 issues 3.32.9 (phone) and 3.32.12 (narrow
  pane can't scroll).
- in/out: `PY -I md2html.py IN.md OUT.html TITLE` (positional sys.argv, :5); writes OUT.html; prints `wrote ...`; no exit codes
  beyond Python's.
- callers: tools: none; hooks: none; gate controls: none; skills/agents: none; docs: docs/ops/pa3_issues.md:12, :122 (the live
  plan route: an iCloudDrive "Decomp reports" page), docs/ops/INDEX.md:308, tools.md:93. Called by Claude by hand.
- overlaps: none.
- traps: none.
- docs/help: no --help: no parser; `--help` becomes IN and argv[2] raises IndexError (:5); not run. stale: none found.
- lock: neither.
- spans: `tools/plan_draft/md2html.py:1-44` (whole).
- notes: docstring ties its life to pa3_issues 3.32.12 being open (:3); pa3_issues.md:12 still routes plans through it.

### plan_draft/plan_fields — `tools/plan_draft/plan_fields.py`
- purpose: each task line's fields and their lengths, longest task lines first (a draft-size diagnostic).
- in/out: `<plan.md> [n]` (positional, :8-9); stdout only.
- callers: tools: none; hooks: none; gate controls: none; skills/agents: none; docs: tools.md:94 only.
- overlaps: plan_squares (size view by line), plan_edit (PA3) lint.
- traps: none.
- docs/help: no --help: no parser, `--help` would be opened as a file (:8); not run. stale: none found.
- lock: neither.
- spans: `tools/plan_draft/plan_fields.py:1-16` (whole).
- notes: imports PA3's plan_edit.parse_task_line (:5-6; tools/plan_edit.py:178, PA3-managed) by `sys.path.insert(0, "tools")`,
  so it works only from the repo root.

### plan_draft/plan_samewords — `tools/plan_draft/plan_samewords.py`
- purpose: proves a plan redraft is format-only (word multisets equal after dropping plan_split's two labels).
- in/out: `<before.md> <after.md>` (:17); exit 0 `same words (N)`, 1 with the differing words.
- callers: tools: none; hooks: none; gate controls: none; skills/agents: none; docs: tools.md:95 only.
- overlaps: plan_split (its partner: the labels in LABELS :7 are plan_split's LABEL/CONT).
- traps: none.
- docs/help: no --help: no parser (:17); not run. stale: none found.
- lock: neither.
- spans: `tools/plan_draft/plan_samewords.py:1-24` (whole).
- notes: useful only together with plan_split; no use recorded after 5.4 in the files searched.

### plan_draft/plan_split — `tools/plan_draft/plan_split.py`
- purpose: (5.4) format-only redraft: splits each long task line's done-when onto `done-when (cont.):` lines, self-checked.
- in/out: `<before.md> <out.md> [--dry]` (:104-106); writes out.md unless `--dry`; assertion failure on a broken self-check.
- callers: tools: none; hooks: none; gate controls: none; skills/agents: none; docs: tools.md:96, pa3_issues.md:48 (cites
  its 1200 constant :15).
- overlaps: plan_samewords (proof), plan_squares (budget, same BUDGET constant :22).
- traps: none.
- docs/help: no --help: no parser; `--help` is read as the source path (:105); not run. stale: none found.
- lock: neither.
- spans: `tools/plan_draft/plan_split.py:1-30` (contract, caps), `:100-164` (main, self-check).
- notes: depends on PA3 plan_edit.parse and its Task fields (status, agent, fields, cont, index; :108-145); a PA3 plan_edit
  change can break it silently until next use. Written for one 5.4 redraft.

### plan_draft/plan_squares — `tools/plan_draft/plan_squares.py`
- purpose: the plan dialog's size budget (sum of squared UTF-16 line lengths vs 4*4096^2) and the longest lines.
- in/out: `<plan.md>` (:13); stdout only.
- callers: tools: none; hooks: none; gate controls: none; skills/agents: none; docs: tools.md:97, pa3_issues.md:122 (budget
  check named in the workaround).
- overlaps: plan_split computes the same share (:153, :156).
- traps: none.
- docs/help: no --help: no parser (:13); not run. stale: (3) docstring cites `planview.ts dialogFault, :180-196` (:1), pa3_issues.md:121
  cites `planview.ts:169-196` for the same limit (one is off; the PA3 source was not read here, unchecked which).
- lock: neither.
- spans: `tools/plan_draft/plan_squares.py:1-17` (whole).
- notes: the budget it mirrors lives in PA3's plan view, outside this repo's tools.

## Observations
- plan_draft: no tool, hook, skill or agent calls any of the five; only Claude by hand from pa3_issues.md:12/:122 and
  tools.md:92-97. md2html and plan_squares serve the live workaround (keep while 3.32.9/3.32.12 are open); plan_split,
  plan_samewords, plan_fields served the one 5.4 redraft: retirement candidates. plan_fields and plan_split import PA3's
  plan_edit internals and run only from the repo root.
- None of the five plan_draft helpers handles `--help` (positional argv): a reader cannot ask them their usage (not counted as stale:
  tools.md:93-97 rows are the only usage outside the docstrings; md2html, plan_fields, plan_split would misuse `--help` as a
  path).
- progress/function_map/readability_census are one library cluster (imports, not copies): no merge needed; tools.md:106 and
  :112 rows under-describe what a default run writes.
- readability_census C0558 fix (scratch default) not applied: `--out` still the tracked doc.
- No Project Architect tool defect seen in these tools' own code; PA3 plan_edit is a dependency of plan_fields/plan_split
  (tools/plan_edit.py:178, :207), not a caller.
