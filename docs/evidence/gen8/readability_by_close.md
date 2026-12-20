# Readability by phase close (8.2 T1; one row per close, gates nothing)

Each phase close adds one row, at the close's rev. Commands (PY = the project Python, HOW_WE_WORK.md):
- `PY tools/readability_census.py --rev <rev> --label <phase> --out .run/<phase>/<file>`: copy the totals of its
  `labels`, `casts`, `placeholders` lines and its `comments` line (total, cited, unresolved, uncited).
- `PY tools/progress.py`: copy its `functions` and `bytes` figures and its `last.json date`. It reads the tree as it is
  now and derived/gate/last.json (stale: run `PY tools/gate.py` first; it also rewrites docs/progress.md); so run it at
  a head whose src and config equal the close rev's (`git diff --stat <rev> HEAD -- src config` empty) and say so below.
- Date: the close rev's commit date (`git log -1 --format=%cd --date=short <rev>`).

| date | phase | rev | labels | casts | placeholders | comments (cited / unresolved / uncited) | functions | bytes | last.json date |
|---|---|---|---|---|---|---|---|---|---|
| 2026-12-15 | 8.1 | 5264cc8f9 | 2320 | 739 | 2641 | 3421 (309 / 8 / 3104) | 4071 of 7939 (51.28%) | 410397 of 1210020 (33.92%) | 2026-12-15T19:40:43+00:00 |
| 2026-12-15 | 8.2 | bd58c6726 | 2321 | 739 | 2643 | 3425 (309 / 8 / 3108) | 4075 of 7940 (51.32%) | 410557 of 1210174 (33.93%) | 2026-12-16T01:47:02+00:00 |
| 2026-12-16 | 8.3 | 441cca46c | 2440 | 788 | 2753 | 3743 (317 / 8 / 3418) | 4146 of 7942 (52.20%) | 434664 of 1210992 (35.89%) | 2026-12-16T17:00:18+00:00 |
| 2026-12-17 | 8.4 | b3c38fb38 | 2503 | 801 | 2782 | 3784 (327 / 8 / 3449) | 4183 of 7942 (52.67%) | 443023 of 1210992 (36.58%) | 2026-12-17T04:36:27+00:00 |
| 2026-12-17 | 8.5 | ba4bedb52 | 2503 | 801 | 2782 | 3784 (327 / 8 / 3449) | 4183 of 7942 (52.67%) | 443023 of 1210992 (36.58%) | 2026-12-17T17:28:37+00:00 |
| 2026-12-18 | 9.1 | 3e0c621c5 | 2503 | 807 | 2789 | 3814 (327 / 8 / 3479) | 4194 of 7942 (52.81%) | 443769 of 1210992 (36.65%) | 2026-12-18T11:08:51+00:00 |
| 2026-12-19 | 9.2.2 | ca29f3add | 2521 | 828 | 2811 | 3855 (327 / 8 / 3520) | 4253 of 7942 (53.55%) | 447106 of 1210992 (36.92%) | 2026-12-19T10:36:49+00:00 |
| 2026-12-19 | 9.3 | 611740dea | 2542 | 830 | 2816 | 3918 (327 / 8 / 3583) | 4276 of 7942 (53.84%) | 449740 of 1210992 (37.14%) | 2026-12-19T23:51:44+00:00 |

8.1: census at 5264cc8f9; progress.py run 2026-12-15 during 8.2 T1 (heads 9a8d8a6f4 to 7b6353988, rules/ commits
only); `git diff --stat 5264cc8f9 HEAD -- src config` empty and src, config clean at both (8.2 T1.c5).
8.2: census at bd58c6726 (8.2 T14.c1 reports commit); gate and progress.py run at HEAD bd58c6726 itself, src and config
clean (`git status --porcelain -- src config` empty), so `git diff --stat bd58c6726 HEAD -- src config` empty (8.2 T14.c1).
8.3: census at 441cca46c (8.3 T15.c1 reports commit); gate and progress.py run at HEAD b9a800be3 (441cca46c plus a
peer-ledger docs commit), `git diff --stat 441cca46c HEAD -- src config` empty, src and config clean (8.3 T15.c1).
8.4: census at b3c38fb38 (8.4 T17.c1 name-scan and reports commit); gate and progress.py run at HEAD 4bfa2f0de
(b3c38fb38 plus tools/name_sites.py and offpool_census.md), `git diff --stat b3c38fb38 HEAD -- src config` empty, src
and config clean (8.4 T17.c1).
8.5: census at ba4bedb52 (8.5 T12.c1 reports commit); gate and progress.py run at HEAD 83c73f789, `git diff --stat
83c73f789 ba4bedb52 -- src config` empty, src and config clean; figures equal to 8.4's (no src change) (8.5 T12.c1).
9.1: census at 3e0c621c5 (`--rev`; HEAD at 9.1 T7.c1, src and config clean); gate and progress.py run at HEAD 3e0c621c5,
`git diff --stat 3e0c621c5 HEAD -- src config` empty; +11 functions, +746 bytes, casts +6, placeholders +7, comments +30
(all uncited) against 8.5, from src changed in 9.1 (9.1 T7.c1).
9.2.2: census at ca29f3add (`--rev HEAD`, 9.2.2 T12.c1, after its ScareHouse match 3208f3580); gate (match_finish_batch
and screen close) and progress.py run at HEAD ca29f3add, `git diff --stat ca29f3add HEAD -- src config` empty; +59
functions, +3337 bytes, labels +18, casts +21, placeholders +22, comments +41 (all uncited) against 9.1, the last row
(9.2.2 T12.c1).
9.3: census at 611740dea (`--rev HEAD`, 9.3 T11.c2, src clean); gate and progress.py run at HEAD 744c81c8b, `git diff
--stat 611740dea 744c81c8b -- src config` = config/pool_notes.toml only (2 matched notes dropped; no src); +23
functions, +2634 bytes, labels +21, casts +2, placeholders +5, comments +63 (all uncited) against 9.2.2 (9.3 T11.c2).
9.4: census at 0cf3ea350 (`--rev HEAD`, 9.4 T11.c1, src clean); gate and progress.py run at HEAD 0cf3ea350, `git diff
--stat 589a13742 0cf3ea350 -- src` empty; +0 functions, +0 bytes, labels +0, casts +0, placeholders +0, comments +0
against 9.3 (9.4 T11.c1).
