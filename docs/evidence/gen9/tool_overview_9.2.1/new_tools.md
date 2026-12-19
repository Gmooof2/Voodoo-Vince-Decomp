# New-tool ideas (9.2.1 T6, 2026-12-18)

Repeated agent work that could run deterministically. Each idea: the three lines (H&R §3), the model time it would
save and its basis. Sources: R9.2.1-013 (repeated steps, Gen 8-9), R9.2.1-015 (per-task cost from the PhaseEnd agent
tables), docs/ops/INDEX.md:297-305 (the tidy-up checklist), docs/ops/validation/gen8.md and gen9.md (V-lines).
Cost basis: the PhaseEnd tables give $ and ctx per agent run, not per step (R9.2.1-015); no step-level token or minute
figure exists for any tidy, close or evidence step (R9.2.1-013). So every saving below is a task-level upper bound with
the share a script removes stated as an estimate, not a measurement. Rate from the rows: Fable expert about $0.031/1k
ctx, Opus coder about $0.014-0.018/1k ctx (R9.2.1-015).

## N1 tidy_check.py — the start-of-phase tidy screen, failures only (R1498 asks for it)
- What it does: one read-only command running the tidy-up list and the start figures in order: staged set empty
  (`git diff --cached --name-only`), `cited_ids.py` (dangling 0), `wc -l` of rules/ and cookbook/INDEX.md against the
  demote line, `card.py check`, `eol_fix.py` dry run (0 to rewrite; lists LISTED/DIFFERS files), no
  `derived/relink/retail-*/link/all=pre_*`, no `.run/<closed phase>/` folder, `run_cleanup.py --cites` missing count,
  the three session checks (`peer_canary.py`, `backup_check.py`, `pa3_hotfix/status.py`); optional `--gates` adds
  gate, self-test and `public_walk.py guard-ctl` with the bare-line match (D26: rc and the exact line). Prints only
  failures plus one count line per check for the validation page (counts only, D46); exit 0 all green, 1 any red.
- What the toolset does: every check exists as its own command (docs/ops/INDEX.md:297-305, :12-20 session checks;
  card Build/run/test); a Fable expert runs them one by one each phase, reads each output, and writes the V-lines and
  docs/evidence/gen<G>/tidy_<P>.md by hand (9.2.1: gen9.md:91-101, tidy_9.2.1.md, 50 lines).
- Delta: one command and one rc; a phase whose screen is green needs no tidy task (or a short one), and the V-line
  counts come out verbatim instead of retyped. Judgement stays model work: what to demote (M44 leave set), card trims,
  the eol_fix `--apply` safe case (R1493), deleting closed scratch.
- Saving and basis: tidy-up T1 tasks, 6 phases 8.1-9.1, cost $4.93, $12.50, $4.56, $13.62, $2.80, $4.37 = $42.77,
  mean $7.13 per phase (R9.2.1-015; 9.2.1 T1 not yet tabled). Upper bound: the whole task in a green phase. Estimate:
  about half of a task's cost is the mechanical screen and its write-up (unmeasured; the 8.2 and 8.4 tasks were large
  because of demotes and card work, which stay). So roughly $3-7 per phase, 4 more phases in Gen 9 (9.2.2-9.4).
- Risks: a script that skips a check quietly (H&R §6: a missing input stops with the rebuild command); the demote
  line drifts (docs/ops/INDEX.md:300 says 400 lines; the 9.2.1 plan's Context uses 375 and cites docs/ops/INDEX.md:276,
  which no longer says it; no 375 found in rules/M44.md, HOW_WE_WORK.md or docs/ops/): the script reads one source.

## N2 close_run.py — the fixed phase-close sequence as one guarded runner
- What it does: runs the close steps in their fixed order under pa_guard with `PROGRESS: steps k/n`: gate, self-test,
  regen of the generated reports (`progress.py`, `function_map.py`, the six docs/matching reports,
  `pool_buckets.py`), `cited_ids.py`, then stops before anything that needs a review or the developer (cut, walk,
  land, push); stops at the first red with the step's log name; writes nothing tracked except the regenerated reports
  (left uncommitted for the expert).
- What the toolset does: each step is a tool; `public_walk.py` already sequences the cut walk (25 steps, 620 s at
  9.1, gen9.md:85) and `phaseend_index.py` assembles the PhaseEnd; the close task's expert runs the rest by hand and
  records it (8.5 T15 close checks, phase-8.5/tasks/T15.md:4; 9.1 gen9.md:81, :89).
- Delta: the regen-and-check half becomes one command; the cut and walk keep their own tool and review stop.
- Saving and basis: close and cleanup tasks with tabled rows: 9.1 T7 $5.62, T14 $7.38; 8.5 T20 $5.50; 8.1 T13 $8.59
  (a partner row, still running when tabled); 8.2-8.4 close rows are missing from the tables (R9.2.1-015). The
  scripted share is an estimate, probably under a third (the close's cost is mostly the walk, the review stop and the
  judgement on red rows). Weaker case than N1.

## N3 vlines.py — validation V-line drafts from run.sh logs
- What it does: given run.sh log names (`.run/<phase>/logs/<name>.log`), prints one draft line each: name, `exit=`
  rc, the bare pass line (`N passed, 0 failed of N`, `controls: N failed as expected of N`, `guard-ctl: N ok of N`,
  `dangling ids: 0`, ...) and the timing line, in the validation page's form; counts only (D46); a log without its
  expected line prints `NO MATCH` (D26: never a guessed green).
- What the toolset does: run.sh writes the log and its `exit=<n>` line; agents grep it and hand-write the V-line.
  gen8.md has 248 V-lines and gen9.md 126; 176 of their lines carry an rc and 35 cite a gate or self-test log.
- Delta: copy-exact figures (no retyping error) and fewer reads of logs; the sentence around the figures stays the
  agent's.
- Saving and basis: unmeasured; no step-level cost exists (R9.2.1-013). Each V-line today costs a log grep plus a
  write in an expert's context; the 9.2.1 T1 record (11 V-lines) is the typical size. Smallest of the three; could
  live inside N1 and N2 as their output format instead of a separate tool.

## Considered, not proposed as tools
- Staged-set precheck before a commit (R1402, skill commit-precheck): a hook question, in hooks.md (candidates).
- Session checks wrapper: three commands; folded into N1.
- `match_one --task T<n>.c<k>` refused in six 8.4 logs (cookbook_sort_9.2.1.md, T5 line 26): a tool or help fix
  (matching.md), not a new tool.
- Evidence census pages (pilot, pin pass, named lane): each is one phase's one-off script under docs/evidence/; no
  repeat with the same commands across 3+ tasks was found (R9.2.1-013).
