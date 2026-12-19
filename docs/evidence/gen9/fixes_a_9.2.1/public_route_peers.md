# 9.2.1 T7 fixes A, public_route_peers (T7.c6)
Source: docs/evidence/gen9/tool_overview_9.2.1/thinker/public_route_peers.md:7-18 (T7 parts only). PY = repo Python.

## First step (verdicts.md:103): pub_vv Git Bash path forms (thinker :51)
- control first: `--self-test` control 3 plants the home path in Git Bash form (`/<drive>/...`) in a published file;
  positive gains a labelled path in Git Bash form (ROOT-X count 2 -> 3).
- red, old forms(): `PY tools/pub_vv.py --self-test` rc 1, `controls: 2 failed as expected of 3; positives 0 passed of 1`
  (the planted file was written, not refused).
- fix: forms() adds `/d/...` and `//d/...` for a drive path (label replacement and leak needles share it).
- green: `--self-test` rc 0, `controls: 3 failed as expected of 3; positives 1 passed of 1`.
- known-good on real HEAD (scratch --pub and a copy of the local file; PUB-VV untouched): rc 0, `wrote 7 files`.
- help (:9): `--help` rc 0, 27 lines, full docstring + a help string per option.

## backup_check (:12)
- docstring line 1 `Read-only` -> `Writes nothing to the work tree; may fetch the backup branch ...`; help full docstring.
- `PY tools/backup_check.py --help` rc 0, 17 lines.

## peer_doc (:18), one commit
- red, old code: `PY tools/peer_doc.py --check` rc 1, FileNotFoundError traceback (default SRC moved at the 6.1 close);
  a scratch source with markers and stated hashes but no `## ` line: rc 1, StopIteration traceback;
  `--check --src phase-ends/phase-6.1/research/R6.1-012.md` rc 1, `peer_doc: differs` (OURS hotfix line).
- fix: SRC -> phase-6.1 path; OURS hotfix line = docs/ops/peer_protocol.md:26; missing/unreadable source and the three
  bare next() -> Refuse; every refusal ends `(--src <path>)`; help full docstring.
- green: missing source rc 2 `peer_doc: refused: source missing or unreadable (FileNotFoundError) (--src ...)`;
  no `## ` line rc 2 `peer_doc: refused: no `## ` line (--src ...)`; default `--check` rc 0 `peer_doc: equal`.
- `--help` rc 0, 21 lines.

## peer_canary (:17), help only
- docstring is 39 lines, over the 40-line H limit with options: description = line 1, H epilog (forms, exit, prints,
  writes; as match_one), help strings for `--settings`, `--root`. `--help` rc 0, 22 lines.
- after: `PY tools/peer_canary.py` rc 0 `17 passed, 0 failed of 17`; `--cases` rc 0 `788 passed, 0 failed of 788`;
  `--controls` rc 0 `controls: 5 failed as expected of 5; baseline ok`.

## Doc lines
- docs/ops/tools.md rows: export_public (:7) `--author`, `--parent-repo`, `--parent`; audit_public (:10) `--paths`,
  `--range`, `--public-ci`, `--cache`/`--warm`; inclone (:11) `--control`; pub_vv `--self-test`; backup_check wording;
  peer_canary bare quick run and `--controls`; public_walk (:8e) every subcommand.
- docs/ops/public_route.md: PHASE/AUTHOR cut rule (:8e).
- docs/ops/INDEX.md: hook command is peer_guard_shim.py, which loads peer_guard.py (:15); peer_guard's last-known-good folder outside
  `.run/<phase>/` on purpose (:16).
- Not mine (T9.1): export_public `--author` required; public_walk a-e code and docstring :3, :70; audit_public SELFTEST_DIR
  with its help :4, INDEX.md:194, inputs.md:94,105; inclone heartbeat.

## Checks
- `PY tools/cited_ids.py` rc 0. No changed tool is called by tools/gate_controls.py (grep: none).
