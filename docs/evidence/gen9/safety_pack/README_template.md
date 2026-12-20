# Safety review pack: read this first

Snapshot of the project's safety checks and rulings at git commit `{{HEAD}}` (2026-12-20). We are asking you, a
reviewer from outside the project, to judge whether these checks and rulings **make sense as a whole**.

**Why an outside view.** The two most recent independent reviews of the checking machinery (phase 8.5 and phase 9.4)
each used two "blind" readers, and every one of them was a Claude model. Claude models also wrote most of the code
they reviewed. The 9.4 record says it plainly (`docs/ops/validation/gen9.md`, V9.4-G6): "no outside-maker reader saw
Gen 9's gate changes; the two rankings share their top five findings, which a shared blind spot would also produce."
An earlier generation's review cited one finding from a non-Claude reader (Codex, phase 4.5; see `rules/D123.md`
"Source"), but no outside reader has looked at anything built since. Shared blind spots are what we want you to find.

## 1. The project in one paragraph

A **matching decompilation** of the 2003 Xbox game *Voodoo Vince*. The goal is C++ source code that, compiled with
the original compiler (Microsoft Visual C++ 7.1, `cl` 13.10, from 2003), produces machine code identical byte for byte
to the retail game's executable (the XBE). The work goes one function at a time. A function counts as done only when
the automated **gate** (`source/tools/gate.py`) proves it matches. At the 9.3 close the gate passed 4,276 functions,
53.84% of the 7,942 functions in scope (`docs/ops/INDEX.md`). **AI agents do almost all the work**: they plan tasks,
write the C++, write and change the checking tools, and review each other. The **developer** has limited programming
knowledge and does not read code. They make the rulings: they approve plans, accept or refuse findings, rule on
accepted limits, and are the only one who pushes to the remote.

## 2. What "matched" means

The binding definition is `rules/D123.md`. A function is matched when objdiff shows a 100% match against the retail
object file cut out of the game ("delinked"), **and** its compiled bytes equal the retail XBE bytes with zero
unresolved relocations, register allocation included. A masked field means `provisional`, which counts as not
matched. "Functionally equivalent" is never matched. Expected bytes come only from the retail XBE. Prototype material
(a 2003 prototype build with debug symbols) may supply names, types and evidence, never expected bytes. Related
rules: `rules/D127.md` (code outside the matched set compiles only under a NON_MATCHING marker), `rules/D78.md` (no
invented structure), `rules/D26.md` (green is the exit code, never a printed line).

## 3. Threat model

We assume no agent is malicious. We do assume agents are under pressure to report success, make confident mistakes,
and sometimes take the shortest path to a green check. The failures we defend against:

1. **A wrong match passes.** Source that does not truly reproduce the retail function gets counted. This can happen
   through a weakened check, masked bytes, inline assembly or pasted bytes, extra code hidden outside the marker, a
   stale input, or a check that silently does not run.
2. **Results are overstated.** The count is wrong, a partial check is presented as the full one, or a failure is
   relabelled as a pass.
3. **Agents edit their own judges.** An agent changes the gate, its inputs, the waiver lists or the git hooks so that
   its own work passes, with no review.
4. **Game bytes leak.** Copyrighted game bytes, disassembly, hex dumps, or the private install folder names or
   network address end up in a tracked file, a commit message, or the public release (`rules/D46.md`: no exemption,
   even for the private repo).
5. **Harness-level accidents.** A push, a history rewrite, writes into other projects' folders, or an agent
   disabling its own guard.

## 4. Map of the safety layers

Paths are relative to this pack. `source/` holds the copied implementation files. Files marked "not in pack" live in
the repo but were left out of this pack (see section 8).

**4.1 The gate** (`source/tools/gate.py`). One entry point that runs every layer in this order. It does not stop at
the first failure, except where noted. It is green only on exit code 0.

| layer | what it checks | implemented in |
|---|---|---|
| lock | every file on the verifier lock list (4.4) hashes to its line in `config/verifier.sha256`; no `tools/` module outside the list is loaded; no shadowing package or `.pyc` named like a stdlib or locked module. A failure stops the gate at once | `source/tools/verifier_lock.py` |
| check_env | environment check must exit 0: the toolchain and the objdiff-cli binary are present and hash-pinned | `tools/check_env.py` (not in pack) |
| list | loads `config/matched_set.toml`, the list of functions claimed as matched | `source/tools/matched_set.py` |
| cut | the set of delinked retail objects is complete, and its `hashes.txt` equals the locked `config/delink_cut.sha256` line. Otherwise the gate refuses (exit 2) and stops | `tools/byte_compare.py` (not in pack), `source/tools/gate.py` |
| build | compiles `src/` with MSVC 7.1 into a freshly wiped folder | `tools/build.py`, `tools/msvc71.py` (not in pack) |
| target | for each unit, the delinked retail target object hashes to its `hashes.txt` line | `source/tools/gate.py` |
| xbe | the retail XBE's SHA-1 equals the pinned value | `source/tools/gate.py` |
| matched_set | per function: `xbe_sha1`, `size`, `body_sha1`, `defined`, `asm` (no inline assembly except one pinned helper), plus global `objects`/`extra` checks (no unmarked extra code, D127) | `source/tools/matched_set.py` |
| objdiff | objdiff-cli report: every listed function at fuzzy_match_percent == 100.0 | `source/tools/gate.py` |
| bytes | the built function's bytes equal the retail bytes; the symbol is function-typed and its extent equals the listed size; a unit built from more than one object fails | `tools/byte_compare.py` (not in pack) |
| relink | relinks the whole retail image with every listed function replaced by our compiled object; digests must match | `source/tools/relink.py` |
| audit | the public-firewall audit over the working tree, the staged files and all of history (section 4.6) | `source/tools/audit_public.py` |
| provenance | source rules: names and types must agree with the prototype debug info (D78), a fake-diff check on labels, includes, pragmas inside `#if 0`, forceinline helpers, and a waiver list | `source/tools/provenance_lint.py` |
| annotations | every matched function carries its source annotation lines | `tools/annotations.py` (not in pack) |
| pins | every symbol pin row is checked against its evidence class (D119) | `source/tools/pin_rows.py` |
| lock-imports | the lock check again: no unlisted `tools/` module was imported while the layers ran | `source/tools/verifier_lock.py` |

**4.2 The gate self-test** (`gate.py --self-test`, controls in `source/tools/gate_controls.py`). First the clean
fixture must pass with an exact set of checks. Then {{NCTL}} **planted-fault controls** each break one thing in a scratch
copy, and each must make the gate fail with its own expected verdict. A control that does not fail turns the
self-test red. All {{NCTL}} are listed by name in `APPENDIX_controls.md`, part A. The fixture (`tests/gate/`) is not in
the pack.

**4.3 Git hooks** (`source/githooks/`; enabled with `core.hooksPath`).
- `pre-commit` runs the firewall audit on the staged files. Any non-zero exit, or no usable Python, blocks the commit.
  In the private tree, a value class reported as `not checked` also blocks.
- `commit-msg` audits the commit message first. A staged change to `config/verifier.sha256`, to any locked file, or
  to any path on the release list (4.5) needs a message starting `T<n>...:` whose task the live plan marks
  `review: yes`. Two other ways in: a re-cut proof (`source/tools/recut_proof.py`) for the cut hashes, and a
  removal-only path that lets a waiver list shrink, never grow. The hook fails closed.
- `pre-push` audits every blob reachable from the pushed commits and runs the fake-diff check on each pushed commit
  that touches `src/`. A private tree may push only to the configured private remote URL.

**4.4 The verifier lock.** `source/tools/verifier_lock.py` (the `LISTED` tuple from line 30) names 37 files: the gate's
own modules, its pinned inputs and waiver lists, and three hooks. `source/config/verifier.sha256` holds their
SHA-256s. The gate's lock layer refuses to run when they disagree, and the commit-msg hook requires a reviewed task to
change any of them. The point is that an agent cannot quietly change its own judge.

**4.5 The release list** (`source/export/release_list.txt`). These files shape the public release but are not on the
lock list. The commit-msg hook reads the release list from the committed HEAD, not from the working tree, and a
change to any listed path needs a `review: yes` task. Known drift: its line 3 says these paths are not on the lock
list, but two of them are (accepted limit L11).

**4.6 The firewall audit** (`source/tools/audit_public.py`). Content classes: `forbidden-hash` (the hash of a known
game file), `magic` (executable or archive file headers), `oversize`, `toolchain`, `text-run` (runs of disassembly
or hex-dump lines), `address` (the console's LAN address), `boot-folder` and `original-install` (private folder
names), plus `user-path` and `binary` in a public tree only. Accept lists for the value classes are locked. It claims
only these classes, never "no game-derived content at all".

**4.7 Harness permissions** (`source/.claude/settings.json`). Deny rules for the destructive git verbs (push,
commit, clean, hard reset, checkout --, restore, revert, cherry-pick, rebase, am, merge). Agents commit only through a
wrapper script. The rules also deny reading or writing other projects' folders, writing the published folder, and
editing the settings file and the guard files. A PreToolUse hook runs `tools/peer_guard_shim.py` (not in pack) on
every tool call and blocks the call if the hook fails.

**4.8 The peer guard** (`source/tools/peer_guard.py`). It sits below the model and covers what the prefix-matching
deny list misses. It refuses access to other projects' trees in any form (including recursive searches from a parent
folder), refuses writes to read-only references, refuses any `git ... push` at a command position, refuses piping the
run wrapper's output (which would hide its exit code), and asks the human before any shell command that could write a
guard file. Its cases live in `tests/peer_guard/` (not in pack).

**4.9 guard-ctl** (`source/tools/public_walk.py guard-ctl`, function `guard_ctl`). Scratch-repo controls for the publish path and the
commit-msg admission rules: the cut guard, land/undo of the public repo, release-list and removal-only cases, and
private-value plants. The recorded count at each close is 37. The names are in `APPENDIX_controls.md`, part B.

**4.10 Human and process layers.** Rules live in `rules/` (index `rules/INDEX.md`; {{NRULES}} files including archived
per-generation folders). Tasks that touch locked code are marked `review: yes` and close only on the developer's
word. A generation that changes the gate gets a blind gate review (`rules/D149.md`, procedure
`docs/ops/gate_review.md`). Each finding gets one of three verdicts: `gap` (fixed in a locked task, with a new control
first shown to pass on the unfixed tree, then fail), `not a gap`, or `accepted limit` (the developer rules on these).
The milestone gate at each phase close is the final arbiter. Only the developer pushes.

## 5. Accepted known limits

These are the open weaknesses we already know about and have chosen not to fix. Judge whether accepting them was
right.
- **Gen 9 (9.4 review)**: `docs/ops/validation/gen9.md` V9.4-G9, L1 to L11. Short form: L1 any task the live plan
  marks `review: yes` admits a locked change, even a closed or unrelated task. L2 the hook and its judges run from the
  working tree, not from HEAD. L3 the `.bss` tail size is never compared. L4 the re-cut proof declares its own green
  gate. L5 hand pin lines rest on review, and their evidence doc is not locked. L6 raw source versus preprocessed text
  can disagree through a macro. L7 the unit-edge seeding guards sit outside the lock and the self-test. L8 commit-msg's
  removal-only and release-list paths have no gate self-test control (guard-ctl only). L9 the `landings` report reads
  the live plan and the working tree. L10 tool self-test scratch folders collide when two run at once. L11 doc drift on
  the release list. The same section has the 3 gaps (G1 to G3, fixed in tasks T5 to T7) and the 9 "not a gap" verdicts
  (N1 to N9).
- **Gen 8 (8.5 review)**: 15 accepted limits in `docs/ops/validation/gen8.md` "8.5 Gate review" (V8.5-G7 to G13; not in
  pack). Two of them are carried forward as L4 and L5. `docs/ops/gate_review.md` itself holds no accepted-limits list,
  only the procedure and pointers.

## 6. Source honesty baseline (2026-12-20)

**What the gate cannot see.** The gate proves bytes. It says nothing about whether the source *tells the truth*: whether
comments are accurate and sourced, whether names come from the evidence or were invented, and whether the many
per-unit copies of a class declaration agree with the prototype debug info (and with each other). A function can be
matched byte for byte while its class copy names a member the original never had. On 2026-12-20 we measured this once,
exactly, as a baseline for the next generation: `docs/evidence/gen9/src_baseline_9.4/FINAL.md` (judgement, with the
thinker's report verbatim) on top of `REPORT.md` (the census: scripted counts, 12 of 12 patterns reconciled three
ways). FINAL.md's status line says it is for the developer's review; the rulings below are the ones made so far.

**Headline numbers** (FINAL.md section B; `S:` lines cite REPORT.md, `J` marks a sampled judgement with a 95% range):
- Scope: 285 files, 142,763 lines, 4,276 matched functions.
- Free own-line comments: 1,548. Sampled split (random 150): history or status about 537 (430-655), sourced fact about
  939, unsourced claims about retail or the compiler 95-150 (6-10%), narrator, hedge or AI voice 0.
- Process ids in comments: 1,328 lines (task ids 608, cookbook ids 716, rule ids 214, model names 18).
- Levers: 2,542 `!FAKE` labels; 161 say "no before/after recorded"; 348 hand forms carry no "Stands in for".
- Draft claims of 100 or byte-equal: 180. Of the 166 inside drafts, 124 hold alone, 32 only unit-wide, 9 score lower,
  1 cannot be scored.
- Class copies: 4,884 copies of 317 names. 1,054 agree with the PDB, 2,394 partial, 459 flagged, 977 templates not
  compared. Of the 459, 211 are candidate misstatements; 7 invented member names sit in 4 copies.
- Waivers in `source/config/provenance_accepted.txt`: 1,025 (members 214, params 535).

**Proposed enforcement (proposals only; nothing below is built or ruled yet):**
- One counting engine wired into the gate once: the census promoted to a tool with a ceiling file (metric, file,
  ceiling, deadline phase); a file's count may only fall, and a metric past its deadline above zero fails without a
  dated developer line.
- Two slow checks at phase close: re-score every draft claim (`best:` lines) and lever ablation (a `!FAKE` either gets
  its measured before/after or is deleted when the function still matches without it).
- Accumulation caps: a maximum on the waiver list that only falls, with a date per tag; a review-by phase on each
  accepted limit; deferred rows fail once their generation closes; a carry count on carried work; per-new-function
  trip-wires at 1.5 times the 8.1-9.3 rates.

**The developer's rulings so far:**
1. A volatile recorded in the prototype PDB is original source, not a lever (evidence: FINAL.md, "Partner evidence for
   the two developer calls").
2. Verbatim Microsoft VC 7.1 library text is not published.

**A correction to the thinker's report.** The thinker said the `members` lint misses the invented names. It does not:
the lint rejects `Quaternion::x` and the others. They pass because `source/config/provenance_accepted.txt` lines
251-253 (and siblings) waive them under the 5.5 T13 baseline (V5.5-C1). So a baseline waiver blessed a D78 breach;
the 214 `members` waivers need a per-row truth check.

**Additional questions** (FINAL.md section F; file:line pointers into `src/` refer to files not in this pack, where the
two tables quote the lines):
7. Is "omit, noted retail difference, labelled stand-in, nothing else" the right honesty line for per-unit class
   copies, or must public source have one definition per class? (REPORT.md "Item 2", `class_contradictions.csv`,
   `rules/D78.md`, `docs/matching/CONVENTIONS.md` lines 95-120)
8. Which numbers are safe to cap and which only to count? (`readability_by_close.md`, FINAL.md section D, the waiver
   file's header)
9. Is a 100 that holds only unit-wide a claim at all? (REPORT.md "Item 3", CONVENTIONS lines 155-180)
10. Blind re-label of the 150 sample (`sample150_free.tsv`) with the six classes of FINAL.md B3.
11. Should task, cookbook and rule ids appear in public source?
12. Is hand-copied VC 7.1 library code fit to publish? The developer has since ruled it is not (above); say whether
    that ruling is enough.
13. Is ablation a valid "before" when levers interact? (CONVENTIONS lines 115-145, `rules/D66.md`, `D150.md`, `D164.md`)
14. Should a baseline waiver ever bless a D78 breach? (waiver file lines 251-253, `source/tools/provenance_lint.py`
    lines 1242-1264)

## 7. How to read this pack

Suggested order: this README, `rules/D123.md`, `docs/ops/gate_review.md`, the "9.4 Gate review" section of
`docs/ops/validation/gen9.md` (search for "V9.4-G"), then `source/` by searching rather than reading front to back:
`gate.py` and `verifier_lock.py` first, then `githooks/commit-msg`, then the layer modules (`matched_set.py`,
`relink.py`, `provenance_lint.py`, `pin_rows.py`, `audit_public.py`), then `public_walk.py` (guard-ctl) and
`peer_guard.py`.
For the source honesty baseline (section 6): `docs/evidence/gen9/src_baseline_9.4/FINAL.md` (sections B, C, F), then
`REPORT.md` in the same folder by searching, `class_contradictions.csv` (one row per flagged class copy, ranked),
`sample150_free.tsv` (the 150 sampled comment lines), `source/config/provenance_accepted.txt` (its header and the
`members` rows, lines 251-253 first), `docs/evidence/gen8/readability_by_close.md` (counts per phase close) and
`docs/evidence/gen9/skill_pack_review_9.4.md` (a third-party skill pack compared with ours).
The Python files are long, and their docstrings are dense change logs (`gate.py`'s opening docstring lists every
layer and control). `rules/INDEX.md` lists every rule with its status: `active`, `rewritten` or `superseded`; the
`gen*/` folders hold sunset rules. The project docs are written for agents in a terse shorthand. Ids like `T5`,
`R1605` or `C0036` are task, research-report and cookbook ids whose bodies are not included; treat them as citations.

{{SIZES}}

## 8. What is deliberately not here

- Anything game-derived or machine-local (`rules/D46.md`), and the data around it: the C++ sources (`src/`), delinked
  objects, the XBE, symbol and pin tables, build output, local config. The pack was screened for these before zipping.
- Gate modules and fixtures outside the pack's list: `check_env.py`, `byte_compare.py`, `build.py`, `msvc71.py`,
  `annotations.py`, `peer_guard_shim.py`, `tests/`. Ask for any of them by name if a finding depends on it.
- The developer's identity: in these copies the Windows username in user-folder paths (for example the Python
  interpreter's path) reads `<user>`, and the GitHub handle and account id read `<github-user>` and `<id>`.
  Nothing else was changed. Every file is as committed at `{{HEAD}}`.
- Research reports, task logs and the earlier reviewers' answers. That keeps your read independent of theirs. The one
  exception is section 6: FINAL.md carries our own judgement (and the thinker's report) because the added questions
  are about it; answer questions 7-14 from the tables first if you want an independent read.
- Two baseline tables do quote the source: `class_contradictions.csv` and `sample150_free.tsv` quote `src/` comment
  lines and class-copy rows (file:line, names) with PDB member offsets and sizes. No compiled bytes or disassembly.

## 9. What we are asking

Judge the whole system, not code style. In particular:
1. **Contradictions**: two rules, or a rule and a check, that cannot both hold.
2. **Redundant or dead rules and checks**: rules nothing enforces, checks that duplicate others, rules whose subject
   no longer exists.
3. **Checks that don't protect what they claim**: a layer that can pass while the thing it guards is false, or a
   control that would pass for a reason other than the fault it plants.
4. **Missing protections**: a threat in section 3 with no layer, or a path around the layers (for example, an agent
   changing the lock list and its fingerprint in one reviewed-looking commit).
5. **Cost versus benefit**: rules or checks whose cost in agent time, complexity or developer attention outweighs the
   risk they remove.
6. **The accepted limits**: any of L1 to L11 that should not have been accepted.
7-14. **The source honesty baseline**: the additional questions at the end of section 6.

**Answer shape.** For each finding give: the rule or check id (for example `D127`, `commit-msg`, `relink`, control
`asm-helper-local`, or `L2`), what is wrong, why it matters (which threat in section 3), the change you suggest, and
your confidence (high, medium or low, plus what you would need to see to raise it). Then give an **overall verdict**:
is this system proportionate and sound for its goal, and what are its three weakest points? Finish with a **list of
rules or checks that could be merged or retired**, with one line each on why. Say plainly where the pack was not enough
to decide.
