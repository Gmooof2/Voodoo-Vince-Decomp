Paths are relative to <repo>. Nothing was run or edited; the verdicts rest on source read and six retriever lookups.

## 1. Verdicts
Format: tool | verdict | change | traps retired | lock | task

**Public route**
- export_public | fix | `--author` gets `required=True` (:495), help `required; "Name <email>"`; export()'s own check (:452-453) stays. tools.md:39 row adds `--author`, `--parent-repo`, `--parent`. | C0497, its `--author` clause only | release-list | T9.1; row T7
- public_walk | fix | Five changes, a-e below. | C0564 (its public_walk clause), C0575 | release-list | T9.1; doc lines T7
- pub_vv | fix (help only) | `--help` prints the full docstring and a help string per option (:264-268). tools.md:110 adds `--self-test`. | none | neither | T7
- audit_public | fix | SELFTEST_DIR (:68) becomes phase-free `.run/audit_selftest/`; help line :4, INDEX.md:194 and inputs.md:94,105 follow. tools.md:19 row adds `--paths`, `--range`, `--public-ci`, `--cache/--warm`. | none | LISTED | T9.1, in the same re-pin as the other LISTED fixes; row T7
- inclone | fix | do_run (:129) prints its own fixed heartbeat for each child `PROGRESS:` line; child text appears only in the masked output after the run (:133, unchanged). Control: a child printing `PROGRESS: <planted URL>` shows no plant live. tools.md:52 adds `--control`. | C0563, its inclone clause | neither | T9.1 (needs change d in public_walk); row T7
- backup_check | fix (help only) | `--help` prints the full docstring (:16). Docstring :1 `Read-only` becomes `writes nothing to the work tree; may fetch the backup branch (:36)`. | none | neither | T7

**Peers**
- peer_guard | keep | No code change, and no `--help`: a new argv path in a fail-closed stdin guard buys nothing. docs/ops/INDEX.md:70 names tools/peer_guard_shim.py as the hook command (it loads peer_guard.py). | none | neither (settings-denied) | T7, doc line
- peer_guard_shim | keep | No code change. One line at INDEX.md:120-127: `.run/peer_guard_lkg/` sits outside `.run/<phase>/` on purpose, because it must outlive phases. | none | neither (settings-denied) | T7, doc line
- peer_canary | fix (help only) | `--help` prints the full docstring (:485) with help strings for `--settings` and `--root` (:488-489). tools.md:85 names the bare quick run (the session check) and `--controls`. | none | neither | T7
- peer_doc | fix | SRC (:16) becomes `phase-ends/phase-6.1/research/R6.1-012.md`. OURS :37 takes the text of peer_protocol.md:26. main turns a missing or unreadable source and the bare `next()` failures (:50, :51, :78) into `peer_doc: refused: ...`, exit 2, naming `--src`. `--help` prints the full docstring. Done when `--check` prints `peer_doc: equal`. | none | neither | T7

**public_walk a-e**
- a. Import writes nothing: delete the mkdir at :103. Each writer under HERE/LOGS makes its folder first; run :173, walk_ctl :811 and ctl :639 have no mkdir today.
- b. HERE (:75) becomes `.run/<open phase>/public_walk`, with the phase read from the plan as inclone.py:262-269 does. PHASE keeps naming the `<game_dir>` sets and is not derived.
- c. C0575: `figures` gains a live rule, fed the way `last` is (:1370-1391). The last line of `relink.py cut` run here must match SETUP.md's promised line, using the walk's own regex (:687). Failure prints `FAIL stale relink_cut SETUP.md:<line> stated <text> source <live> (relink.py cut)`. It is on at cut and standalone, off at land's re-check. `figures --self-test` gains a sixth plant: a stale object count against a fixed live line.
- d. run() (:156-167): the caller may supply the text printed for a live `PROGRESS:` line; the default is unchanged.
- e. Text: docstring :3 points at `docs/ops/validation.md`. Line :70 reads `Logs under .run/<open phase>/public_walk/. Set PHASE (names the sets) and AUTHOR before the first cut of a release, never between a cut and its land.` The same rule goes into docs/ops/public_route.md, which has none. tools.md:111 lists every subcommand.

## Why
- **inclone:** bare `stream=True` prints child text through `red()` only (public_walk.py:165), skipping `mask()`, before d's remotes are read. 9.1 T2 reads them after the run on purpose (:133). Masking live lines fails too: a URL can be printed before it is a remote, and `remote_urls` is cached (:50), so a mid-run read leaves the final mask stale. A heartbeat with no child text cannot leak.
- **PHASE:** prune parses set names as two integers (:222) and plan ids can have three parts (9.2.1). EXP is rebuilt from PHASE (:78), so a change between cut and land strands the set.
- **C0575:** rule :1402 compares SETUP.md:111 with `relink_objects` in export/README.facts.md. Both are stored text and went stale together twice. No file stores the live count. Running the cut costs about 2 minutes (125 and 146 recorded), against a 12-minute walk.
- **audit_public:** it ships (allowlist:54) and the public tree has no plan, so the phase cannot be derived. The self-test deletes its folder but leaves an empty `.run/1.1/` each run, hand-deleted once (gen9.md:16).
- **peer_doc:** the default source moved when 6.1 closed and a default run crashes, so line 26 was edited by hand. Uncaught errors exit 1, the same code as "differs".

## Rejected
- inclone `stream=True` as the overview proposes: it weakens the 9.1 T2 mask.
- Deriving PHASE, or refusing a cut when PHASE differs from the open phase: a re-cut in a sub-phase would be blocked.
- Changing relink.py to record the count: a LISTED, shipped edit for a private-side check.
- audit_public deriving the phase: two behaviours in a firewall tool.
- A pre-commit `peer_doc --check`: one incident, and its cause is the broken default.
- `--help` on peer_guard.

## 2. Merges across areas
None recommended.
- export_public and name_scan: already one routine by import.
- public_walk, inclone and journal_blank: one redaction routine by import. No split into a new module; after change a the import costs nothing.
- audit_public, public_walk `values` and name_scan: no merge. name_scan hunts PDB symbol names, not config values, so the overlap line overstates. audit_public must stay self-contained: it is LISTED, ships, prints no values and uses blob accept lists.
- `.run/<phase>` helper (from Observations, not an overlap line): no merge. There are 12 copies with three failure behaviours. Two sit in LISTED, shipped files (build.py, byte_compare.py), and peer_canary must stand alone in PUB-VV.
- For the other briefs, so the scratch-path fixes agree: a shipped tool uses a phase-free `.run/<tool>_selftest/` and deletes it; an unshipped tool looks up the open phase. journal_blank (`.run/5.5/`, :17) belongs to its own area.

## 3. Not judged
- **pub_vv leak forms.** forms() (:54-57) builds `/`, `\` and `\\` only. Does `--self-test` with a planted Git Bash path (`/j/...`, `//j/...`) in a published file refuse? If not, add the form.
- **public_walk `values`.** It builds the lowercase `/x/` form only for the old drive (:846), while `_vals` does it for every drive (:124). Does a stem hit fail the cut or walk? If not, `values` should build its forms from V.
- **C0575 zero-cost source.** Is the per-section `cut.complete` `objects <n>` the object-file count, and does relink.gate_check refuse a cut that is stale for the current ranges? If both hold, sum the markers and skip the 2-minute run.
- **tests/peer_guard/shim_proof.py against the canary:** left to the hooks.md brief.

## 4. Order
1. public_walk a and b land first. Until then nobody runs `public_walk.py` or `inclone.py`, even `--help`: each run recreates `.run/9.1/public_walk/walk`. Delete the stray `.run/9.1/` after.
2. public_walk d lands before or with the inclone heartbeat.
3. The audit_public rename shares one re-pin with the other LISTED fixes.
4. peer_doc's four changes go in one commit, then `--check` equal.
5. After the peer_canary edit: `--cases` and `--controls` green, then the partner re-runs pub_vv.py, because the file is in FILES (:21-29).
6. If another area retires tools/pa3_hotfix/, keep its README.md or drop the FILES row in the same commit; pub_vv publishes it.
7. C0564 retires only with the pre-commit CRLF guard, C0563 only when function_map's message names gate.py, and C0497 only when its hook and cited_ids clauses are ruled.

## Would change my mind
- audit_public: if T9.1 has no other LISTED edit, keep it and add an exception line beside the LKG one.
- inclone: if no log shows pa_guard stalling on an inclone step, leave C0563 as a knowledge line.
- PHASE: if cuts never cross a phase and ids stay two-part, derive it and drop the hand step.
- peer_doc: a second hand edit justifies the hook.

## Facts and sources
- Read: public_walk.py:73-103, :146-171, :1532-1574; inclone.py:50-73, :115-134; export_public.py:449-503; backup_check.py:1-55.
- Retriever (public_walk uses): writers under HERE/LOGS; prune :222; cut :473 passes `--author`; guard-ctl never calls export or main; inclone.py:262-269, :333.
- Retriever (C0575): rule :1402 is facts-only; the walk's promise is :687; the self-test has five plants and none for objects (:1490-1505).
- Retriever (relink): the count is printed only (relink.py:495-522) and is not in gate last.json.
- Retriever (audit_public): :4, :68, :981, :1463-1464; allowlist:54; no phase-ends entry on the allowlist.
- Retriever (locks): release_list.txt:5-15; LISTED at verifier_lock.py:29-63; docs/ops and HOW_WE_WORK.md are unlocked; pub_vv FILES.
- Retriever (peer_doc): 15 of 16 OURS lines match; main catches only Refuse (:95-98); nothing runs `--check`.
- Retriever (value sources): audit_public VALUE_KEYS :73 is three hard-coded keys; the other tools walk every config key.

## Thin evidence
- Whether `cut` reaches `figures`: the docstring says so, but grep found the call only at :334. The coder reads :334 and :441-520 before wiring c.
- OURS :37: that "no hotfix since 2026-12-08" is true rests on the built file and README:38-39. Claude confirms before adopting.
- The Parser.error refusal path (:79-81) is taken from the overview.
- pa_guard's need for PROGRESS is taken from C0563.
- audit_public's commit-time value rules cover three named keys only; a new private config key is caught at cut time by `values`, not at commit. Noted, no change proposed.
