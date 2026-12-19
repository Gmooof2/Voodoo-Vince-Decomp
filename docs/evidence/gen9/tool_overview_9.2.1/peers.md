# Tool overview 9.2.1: peers
Tools (4): peer_guard, peer_guard_shim, peer_canary, peer_doc. 2026-12-18, T6.c2. Tool view only: the hook's planted and known-good tests are hooks.md's; the hook was not run here.
Gathered: `PY tools/peer_canary.py --help`, `PY tools/peer_doc.py --help` (rc kept in scratch); peer_guard and the shim not run (stdin readers, no --help); parsers read; callers by a word-boundary scan of tools/ tests/ githooks/ docs/ops/ docs/matching/ HOW_WE_WORK.md .claude/skills/ .claude/settings.json CLAUDE.md; docs/ops/tools.md Index :85-88; docs/ops/INDEX.md "Session checks" :10-20 and "Permissions" :43-155; docs/ops/peer_protocol.md:1-30; card slice expert; tools/verifier_lock.py:28-64; export/release_list.txt:5-13.
Counts: 4 tools; 2 `--help` rc 0, 2 no --help; LISTED 0; release-list 0; stale-doc findings 4; traps 0.

### peer_guard — `tools/peer_guard.py`
- purpose: PreToolUse hook body: refuses peer-root reads/writes, writes to read-only references, any `git ... push`, SendMessage outside the send rule; asks on shell writes to guard files; fails closed (peer_guard.py:1-124).
- in/out: hook JSON on stdin; exit 2 + stderr reason = refuse, exit 0 = allow, exit 0 + stdout `permissionDecision: ask` JSON = ask (:397-430); reads config/peer_local.json `labels`, config/local_paths.json fallback (:135-173); SendMessage branch before load_paths (:405-409); `SHIM` lets a crash escape to the shim (:122, :419-421).
- callers: hooks: .claude/settings.json:75-81 (matcher `Bash|PowerShell|Read|Grep|Glob|Edit|Write|MultiEdit|NotebookEdit|SendMessage`, runs the shim, timeout 10, onFailure block); tools: peer_guard_shim.py:14 (GUARD), peer_canary.py (cases, LKG), pub_vv.py:23 (copies it to PUB-VV); tests: tests/peer_guard/cases.jsonl (770 lines), shim_proof.py; settings deny Edit/Write on it (settings.json:59-69); docs: 25 hits in 6 files (INDEX.md:57-149; tools.md:87; peer_protocol.md:20; validation/gen6.md).
- overlaps: settings.json permissions.deny (file tools, literal `git push` prefixes; INDEX.md:57-68): the guard covers the shell forms the deny list cannot.
- traps: none in the T5 list.
- docs/help: no --help: reads stdin JSON at once (:400); run bare it would wait for input; stale: INDEX.md:70 says `hooks.PreToolUse → tools/peer_guard.py`, the hook command runs tools/peer_guard_shim.py (settings.json:79; INDEX.md:117 says so).
- lock: neither (file-tool denied by settings, not verifier-locked); copied to PUB-VV by pub_vv.py:23.
- spans: `tools/peer_guard.py:1-124` (docstring: classes, ask forms, slips-through list), `:135-173` (load_paths), `:228-271` (shell_check), `:271-318` (guard_file_ask), `:325-350` (file_check), `:350-389` (send_*), `:389-434` (check, main).
- notes: the docstring lists what slips through (:27-32); edits only via a scratch copy + canary (INDEX.md:139-142).

### peer_guard_shim — `tools/peer_guard_shim.py`
- purpose: hook launcher: loads the guard in-process; on load failure or a crash falls back to the last known good copy; with none usable asks for write-capable tools, allows reads; never exits 2 itself (peer_guard_shim.py:1-10).
- in/out: stdin hook JSON read once, replayed (:40, :28); returns the guard's rc (:41-44); LKG `<repo>/.run/peer_guard_lkg/peer_guard.py` (:15); ask JSON (:50-52, :60-61).
- callers: hooks: .claude/settings.json:79 (`"<PY>" -I -X utf8 ".../tools/peer_guard_shim.py" || exit 2`); tools: peer_canary.py:7,25,32,65 (launcher probes, scratch roots copy it); peer_guard.py:31,37,122 (SHIM contract); tests: shim_proof.py:4,26,39; cases.jsonl:754; docs: 5 hits in 3 files (INDEX.md:65,117,120; tools.md:88).
- overlaps: none.
- traps: none.
- docs/help: no --help: reads stdin (:40); stale: none found (INDEX.md:120-127 matches :1-10).
- lock: neither; settings deny Edit/Write on it (settings.json:60,63,66,69).
- spans: `tools/peer_guard_shim.py:1-18` (docstring, paths), `:20-37` (run), `:39-53` (shim), `:55-64` (entry).
- notes: the LKG path `.run/peer_guard_lkg/` sits outside `.run/<phase>/` (house rule §6: phase work only under `.run/<phase>/`); deliberate (must survive phases) but undocumented as an exception.

### peer_canary — `tools/peer_canary.py`
- purpose: session-start canary for the guard: runs tests/peer_guard/cases.jsonl (or the quick subset) through the real settings launcher, checks labels and deny rules, refreshes the LKG after a green run (peer_canary.py:1-41).
- in/out: bare = quick canary (QUICK_CASES :61, QUICK_PROBES :63); `--cases` full; `--controls` 5 broken variants + 1 copy; `--settings PATH --root DIR` (:484-490); writes `.run/peer_guard_lkg/peer_guard.py` only on a 0-failure default run (:17-19, :389-406), scratch `.run/<phase>/peer_canary` deleted after (:55, :495-497), probe roots peer-probe/<Probe Guard Only|Probe Deny Only> (:25); exit 0 iff 0 failed.
- callers: tools: pub_vv.py:26,195,239 (copied to PUB-VV); peer_doc.py:32 (OURS text); peer_guard.py:16, peer_guard_shim.py:5 (docstrings); tests: cases.jsonl:690,736; shim_proof.py:3; session check: card line 62 and docs/ops/INDEX.md:17-19 (bare run each session); docs: 37 hits in 8 files (validation/gen6.md 22; INDEX.md:134-146; setup.md:117; tools.md:85).
- overlaps: tests/peer_guard/shim_proof.py (run-time fallback, not in the canary: INDEX.md:145-146).
- traps: none.
- docs/help: `--help` rc 0; stale: --help prints docstring line 1 only (:485), `--settings`/`--root` have no help text (:488-489); the docstring :1-41 is the reference; tools.md:85 Index names `--cases` only, not the bare quick mode the session check runs.
- lock: neither; copied to PUB-VV (pub_vv.py:26).
- spans: `tools/peer_canary.py:1-66` (docstring, constants), `:71-172` (load_guard, render/expand cases, run_hook, decision, deny_expected), `:172-389` (cases_run), `:389-406` (refresh_lkg), `:406-484` (controls_run), `:484-501` (main).
- notes: the only writer of the LKG the shim trusts; the LKG is written from guard bytes read at run start (INDEX.md:125-127).

### peer_doc — `tools/peer_doc.py`
- purpose: builds docs/ops/peer_protocol.md from a retriever's verbatim copy of the peer protocol, checking its stated hashes and inserting our "(ours)" lines (peer_doc.py:1-11).
- in/out: `[--src REPORT] [--out FILE] [--check]` (:88-93); default src `phase-ends/current/research/R6.1-012.md` (:16), out docs/ops/peer_protocol.md (:17); exit 0 written/equal, 1 `--check` differs, 2 Refuse (:10, :94-106).
- callers: tools: none; docs: 4 hits in 4 files (INDEX.md:10 "never hand-edited (`--check` compares)"; peer_protocol.md:4; gate_marker.md:4; tools.md:86).
- overlaps: none.
- traps: none.
- docs/help: `--help` rc 0 (one-line description; options untexted; usage in docstring :9); stale: (1) default `--src` phase-ends/current/research/R6.1-012.md does not exist (the file is at phase-ends/phase-6.1/research/R6.1-012.md; `ls` this session); main catches only Refuse (:94-98), so a default run would end in an uncaught FileNotFoundError (read, not run); (2) OURS (:37) says "We carry one PA3 hotfix (A9.3): summaryLoop", peer_protocol.md:26 says "We carry no PA3 hotfix since 2026-12-08": the built file was edited by hand against INDEX.md:10 and peer_protocol.md:4-5 "never hand-edited", so `--check` would report differs (inferred, not run: brief allows `--help` only).
- lock: neither; not shipped.
- spans: `tools/peer_doc.py:1-22` (docstring, SRC/OUT/HEADER), `:23-40` (OURS: the local lines), `:48-85` (hashes, stated, build), `:88-110` (main).
- notes: no caller; runs only on a protocol change; needs its default src repointed and OURS brought in line with peer_protocol.md:26 (or the edit reverted).

## Observations
- peer_doc is stale twice (missing default source; OURS text vs the hand-edited built file); fix both in one task, then `peer_doc --check` equal.
- `--help` for peer_canary and peer_doc prints only the docstring's first line; same systemic gap as pins_naming.md.
- INDEX.md:70 names peer_guard.py as the hook command; the command is the shim (settings.json:79).
- The LKG path `.run/peer_guard_lkg/` is outside `.run/<phase>/`; worth a one-line documented exception in HOW_WE_WORK.md or docs/ops/INDEX.md.
- No merge or retirement candidates: guard, shim, canary are one designed chain (INDEX.md:116-149); peer_doc is a rare-use builder.
- No Project Architect tool defect seen in this area.
