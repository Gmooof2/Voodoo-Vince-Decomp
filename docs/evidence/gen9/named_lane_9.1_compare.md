# T3.c2 after-compare (phase 9.1)

after/capture.sh = before/capture.sh with B=after, logs t3a_*. before = state before T3.c1 (no named lane).
Diff line counts = `diff before/X after/X | grep -c '^[<>]'`.

- candidates_check.out: changed (10 lines added): the 10 `named excluded ...` / `named pool 106 of 8294` lines (c1's lane). rc 0 both.
- name_sites_check_cut.out: CHANGED rc 0 -> 1. Pool rows 1259 -> 1346 (+87 = unmatched named rows). FAIL 0 -> 433: named
  rows' unresolved sites absent from gitignored derived/name_sites/residue.jsonl (written 13:27, before c1).
  After `PY tools/name_sites.py` (no --apply; refreshes the gitignored outputs only): FAIL 145 (142 on named rows, 17 rows;
  3 on near rows 0x5D0CB, 0x654AE -> 0xF82DF and 0x1291BE -> 0x1D564C). Those 2 targets are now named by name_sites
  itself (derived/name_sites/pins.txt: site-corr) because named rows joined its pool, so they left residue; they reach
  symbols_pin.txt only via `name_sites --apply`. Named-lane effect; NOT fixed (out of c2 scope); gate does not run
  check-cut. Expert decision: apply the site-corr pins, or keep the named lane out of name_sites' pool.
- name_sites_near_callee_planted.out: unchanged.
- literal_content.out: unchanged.
- family_census.out: unchanged. family_census.md (scratch copy): only the input line (candidates.jsonl sha, 5416 -> 5522
  rows = +106 named). Tracked docs/matching/family_census.md not rewritten (capture restores it; its rows unchanged).
- pool_buckets.out: changed: every bucket line gains ` named N`; new sum `named pool 106 = buckets 87 + matched 19: OK`;
  wrote-line adds `named 87 in 7 buckets`. Identical/near counts unchanged.
- pool_buckets.md: changed: header input lines (candidates sha + `+ 106 named rows`; matched_set `+ 19 named`), the
  named sum line, and the new `## Named lane` section (lines 561-795). Nothing else.
- ambiguous_residue.md: header input sha of candidates.jsonl only.
- pool_buckets_offpool.out: changed: the named sum line; output path. Census rows 3098 both.
- offpool_census.md: header input sha only (non-O6 census unchanged). Tracked doc: a plain --offpool run drops the
  committed V7.1-O6 section (needs --flag-census DIR from flag_census.py, a 4-way compile census); tracked
  offpool_census.md left at HEAD (restored from before/committed_offpool_census.md, verified == HEAD).
- naming_levers_needs.out: changed: no-lane pins 1214 -> 1107 (-107 = the 106 named VAs; 0x000F36DE has 2 func pins,
  fold alias MonsterMain/VinceBlowBack::InvalidateScript). pins_no_lane.md: 107 rows gone, 0 new, all at named VAs, every
  named VA gone (checked by a T3.c2 scratch script). Held rows 410 + 228 unchanged.
- needs.md (tracked, written by --needs --write): diff is pre-existing staleness (committed at e7fdae166 with pool 414,
  keys 850, bucket `large`; inputs since moved to 410/846/wall-vtable-relink and 8.4 notes); needs reads identical+near
  only, no named effect. Regenerated = fixed.
- wave_rows_help.out: changed: `--lane {identical,ambiguous,near,named}`.
- Double counts: offpool_census o6 first-rule-wins, named VA -> one class; naming_levers no_lane set of VAs over every
  lane; gate_controls _ms_near: 1 row at NEAR_VA 0x105BA2 (self-test ms-near-* failed as expected). No edit needed.
