# 9.1 T10: writers of the recurring CRLF working copies (2026-12-18)

Method: case file lists from research R9.1-012 (tidy_8.3.md:37-40, tidy_8.4.md:18-20, tidy_8.5.md:14-17,
tidy_9.1.md:16-19) and today's `PY tools/eol_fix.py` dry run; each file's writing tool calls found in the Claude Code
transcripts (`~/.claude/projects/J--Projects-Voodoo-Vince-Decompile/**/*.jsonl`, tool_use inputs naming the path,
scan scripts `eol_writers_9.1/transcript_{grep,writers}.py`); probes of each candidate writer (scratch, not kept) with
`\r` bytes counted.

## Probes (9.1 T10, Windows, Python 3.15.0)
- Claude Code Write, new file: CR 0. Edit on an LF file: CR 0. (Edit keeps a file's existing endings: a carrier,
  never a source.)
- `python x.py > f`: CR 2 of 2 lines. `bash tools/run.sh n -- python x.py`: log CR 2 of 2; its stdout copied by `>`
  is mixed (run.sh's own `exit=` line LF, tail lines CRLF).
- Inline `open(p).read()` then `open(p, "w")` / `write_text(s, encoding=...)`: CRLF on every line (T6.progress.md
  today: 62 of 62 lines).

## Writers
- W1 agents' inline Python read-modify-write, no `newline=` (outside the project's code; agents' habit):
  logs/T6.progress.md 9.1 (expert, 2026-12-18T10:26:19Z, `python - <<EOF ... open(p,'w')`); ctx_audit.py 8.5
  (partner, 2026-12-17T21:28:55Z, scratchpad, then `cp`'d); 8.3 sources WheelOfMystery.cpp (2026-12-16T15:51-15:59Z),
  SwampLight.cpp (15:58-15:59Z), inftrees.c (03:40Z, 15:53Z); docs/ops/tools.md (2026-12-14T17:56Z, 12-15T21:40Z);
  phase-8.2 tasks/T8.md (2026-12-15T23:25Z); packs.py (12-13, 12-16T23:51Z, 23:54Z); wall_classes_8.4.py
  (12-16T23:50Z ... 12-17T00:54Z); config/pool_notes.toml (12-10T23:54Z, 12-11T02:00Z). Some calls hit scratch copies
  of the same names; the class holds for every case with a found write.
- W2 Python stdout captured to a file, then copied into the repo: boot_8.5 t18/t19 `.log` (crlf, run.sh logs) and
  `.out` (mixed, `>` of run.sh's tail), `cp`'d by 8.5 T20 (2026-12-17T22:52:16Z); partner_turns.txt (mixed, `>` of
  partner_turns.py, `cp`'d 2026-12-17T22:54:53Z). run.sh is PA3's (`~/.claude/pa3-src/.../tools/run.sh`).
- W3 a tracked project script writing a tracked file in text mode: docs/evidence/gen8/wall_classes_8.4.py:480 writes
  wall_classes_8.4.md (8.5-start case). Patched to `newline="\n"`; control below.
- W4 PA3 `rules_add.py add --force` (8.2, seven rule files mixed; pa3_issues.md 8.2 entry).
- W5 8.1's 1,126: git checkout under `core.autocrlf=true` (cleanup_8.1.md:173); fixed by `* text=auto eol=lf`
  (8.1 T11), not seen since.
- No writer found in the transcripts: crc32.c, packet_8.3/name_form.md and .py, phase-8.2 logs/T14.progress.md,
  phase-8.4 logs/T7.progress.md, wall_classes_8.4.md's own last write (W3 or W1).

## Control (W3)
`PY docs/evidence/gen9/eol_writers_9.1/wall_classes_ctl.py`: loads the script, OUT_MD into scratch, probe inputs
stubbed empty, real main(); counts `\r`. Old code: exit 1, `CR 37: FAIL` (wall_classes_ctl_red.txt). Patched: exit 0,
`CR 0: PASS` (wall_classes_ctl_green.txt). The tracked .md is not touched.

## Latent, not patched (no case seen; frozen closed-generation evidence)
Text writes into their own tracked folder with no `newline=`: docs/evidence/gen7/class_proofs_7.2/*,
class_proofs_7.4/probe.py, naming_7.4/{folds,slots,t16_pins}.py, stop_packs_7.4/packs.py (`--out`). A re-run writes
CRLF; C0573 applies.

## Guards for the developer
- Existing: the tidy-up's `PY tools/eol_fix.py` dry run (docs/ops/INDEX.md "Tidy-up") finds them each phase.
- Cheap, not built: githooks/pre-commit refuses a staged path whose `git ls-files --eol` reads `i/lf w/crlf`, so the
  writer fixes its own file at its own commit. githooks/pre-commit is LISTED (verifier_lock.py:41): an M47 stop.
  Same check in commit_task.sh is PA3's (R1326; pa3_issues.md 2026-12-18 entry).
- R1483 (4), for 9.2: agents may run `eol_fix --apply` in the safe case.
