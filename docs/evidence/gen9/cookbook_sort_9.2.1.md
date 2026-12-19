# Cookbook sort, Gen 8-9 (9.2.1 T5, 2026-12-18)

Scope: the 96 cookbook entries C0480-C0575, every entry file read whole by the task's expert. Log readings by
retriever-digest: R9.2.1-008 (8.1), R9.2.1-010 (8.2), R9.2.1-011 (8.3), R9.2.1-012 (8.5), R9.2.1-009 (9.1 part);
the 8.4 and second 9.1 readings were returned as text only and are kept in this task's log (9.2.1 logs/T5.md).
Names and counts only (D46).

## 1. The developer's question, answered

"Why so many new cookbook entries? Are some caused by coders getting confused?"

Short answer: most of the 96 are real knowledge, and 11 of them are not new at all. About a quarter are tool
traps, and of those, confusion on the agent's side explains 7 fully and 10 partly. So agent confusion touches
17 of 96 entries at most, and is the whole story for 7.

Terms used here:
- Cookbook entry: one short file (cookbook/C<nnnn>.md) recording a technique a later task can look up.
- Knowledge: how the compiler or linker behaves, what source form gives the retail bytes, or a way of working
  that a later task will reuse. Kept.
- Matching knowledge: the part of knowledge about the compiler, the linker and the game's code.
- Working method: the part of knowledge about how to do a job (build a control, run a census, clean up).
- Tool trap: one of our tools did something surprising, or accepted something it should have refused. Kept
  until the tool (or its help text) is fixed, then retired in the task that fixes it.
- Misread: the tool did what its help, docs or message said; the agent used it another way. The fix is in the
  docs, the help text, the message or the brief.
- Misbehaved: the tool did something its help does not state, failed without saying so, or should have refused.
  The fix is in the tool.
- One-off: tied to one finished job, or fully replaced by a later entry. Dropped (archived, not deleted),
  unless a live document still cites it: rule M44 bars archiving a cited entry.
- Merge: an entry made in 8.1 or 8.2 by folding several older entries into one by subject.

Counts by class:

| Class | Entries | Note |
|---|---|---|
| Matching knowledge | 47 | 11 are merges holding 83 older entries (Gen 3-7); 36 are new in Gen 8-9 |
| Working method | 21 | controls, censuses, pin trials, cleanups |
| Tool trap | 24 | 7 misread, 7 misbehaved, 10 both |
| One-off | 4 | 2 archived by this task; 2 stay because a live page cites them (M44) |
| Total | 96 | |

Counts by phase (knowledge = matching + method):

| Phase | Entries | Matching | Method | Tool trap | One-off |
|---|---|---|---|---|---|
| 8.1 | 20 | 10 | 5 | 4 | 1 |
| 8.2 | 12 | 2 | 5 | 3 | 2 |
| 8.3 | 20 | 11 | 4 | 4 | 1 |
| 8.4 | 28 | 22 | 3 | 3 | 0 |
| 8.5 | 4 | 0 | 2 | 2 | 0 |
| 9.1 | 12 | 2 | 2 | 8 | 0 |
| Total | 96 | 47 | 21 | 24 | 4 |

Why the count is high, in four points:
1. 11 entries are bookkeeping, not new lessons. The 8.1 and 8.2 tidy-ups folded 83 older entries into 11 by
   subject (C0480-C0489, C0501). They carry a Gen 8 date and number, so they look new.
2. 8.3 and 8.4 were the hard matching phases (near rows, walls, the K38 and K39 questions). They produced 33 of
   the 36 new matching entries. This is the knowledge the cookbook exists for.
3. Gen 8-9 built and changed many tools (re-cut checks, pin routes, censuses, cleanup, line endings). Each new
   tool produced working methods (21) and exposed traps (24).
4. 9.1 has the worst ratio: 8 of its 12 entries are tool traps, most from one pin pass and one close (name_sites,
   units_seed, recut, public_walk, pool_buckets). That is the clearest sign the tools, not the coders, need work.

What traces to what, among the 24 tool traps:
- 7 trace to an agent misreading a tool: C0497, C0499, C0506, C0507, C0524, C0531, C0558.
- 7 trace to a tool misbehaving: C0491, C0493, C0500, C0518, C0560, C0570, C0575.
- 10 hold both kinds in one entry: C0519, C0532, C0557, C0563, C0564, C0567, C0568, C0569, C0572, C0573.
- 47 entries are compiler and matching knowledge; none of those is an agent's confusion.

Two findings the counts hide:
- Some misreads are repeats of lessons already banked. The 8.3 coders rediscovered three match_one and
  llvm-objdump traps that older entries held (R9.2.1-011). The `match_one --task T<n>.c<k>` refusal recurs in
  six 8.4 logs although the help states the form. A cookbook line does not stop a repeat; a clearer message
  or the brief does.
- Three of the 24 traps are wholly about Project Architect's own tools (C0491, C0493, C0500) and two more in
  part (C0497, C0532). The project may not patch those (R1326); the route is docs/ops/pa3_issues.md.

## 2. Every entry and its class

Matching knowledge (47): C0480-C0489 and C0501 (merges); C0509, C0513, C0517, C0520, C0521, C0522, C0523, C0525,
C0526, C0528, C0529, C0530, C0533-C0550, C0552, C0553, C0555, C0556, C0571, C0574.

Working method (21): C0490, C0492, C0495, C0496, C0498, C0503, C0504, C0508, C0510, C0511, C0512, C0514, C0515,
C0516, C0551, C0554, C0559, C0561, C0562, C0565, C0566.

Tool trap (24): C0491, C0493, C0497, C0499, C0500, C0506, C0507, C0518, C0519, C0524, C0531, C0532, C0557, C0558,
C0560, C0563, C0564, C0567, C0568, C0569, C0570, C0572, C0573, C0575.

One-off (4). Two are archived to cookbook/gen8/ with a stub left at the old path; two stay live under M44:
- C0494 (which entry a reused id means): the recovery from the 8.1 id reuse; stubs stop the reuse. Stays:
  docs/ops/pa3_issues.md:21 and :232 cite it.
- C0502 (recut_cmp T17 control plants): its plant recipe was replaced by C0503's third trap; the rest is the
  history of one finished tool change. Stays: docs/ops/validation/gen8.md:21 cites it.
- cookbook/gen8/C0505 (D140 (iv) sweep): a one-time sweep; the check itself went into pin_rows at 8.5 T6 (R1436).
- cookbook/gen8/C0527 (string-concat arguments): every line is carried by C0538, C0482, C0543 or C0486.

Considered and kept: C0522 (its first reading was corrected by C0553, but config/pool_notes.toml names it as the
label of a live wall) and C0508 (pool notes and the 9.1 record cite it).

## 3. The trap list (input for T6)

One block per entry: tool; behaviour; verdict; fix it needs; log pointer; status. "PA" marks a Project
Architect tool (no patch here, R1326: a pa3_issues.md line). Log paths are under phase-ends/phase-<P>/logs/.

Misbehaved (the tool needs the fix):
- C0491 | commit_task.sh (PA), curate.py (PA) | a staged deletion passed by path is refused "no such path" after
  a demote staged renames | misbehaved | pa3_issues line; skill commit-precheck already carries the workaround |
  8.1 T1.md:5, T2.md:9-11 | open
- C0493 | cookbook_add.sh (PA), curate.py (PA) | an archived id is handed out again; demote writes no stub;
  demote of a stubbed id returns 0 while git mv fails | misbehaved | pa3_issues line (three behaviours) |
  8.1 T3.c1.md:8, :14 | open, stubs are the workaround
- C0500 | rules_add.py (PA) | `add --force` resets `added:` and `group:`; mixed line endings after it (cause not
  verified: the code writes LF) | misbehaved | pa3_issues line; `--force` and `--group` have no help text |
  8.2 T1.c1.md:8, :71 | open
- C0518 | recut_cmp.py | a target renamed by the delinker's xbsymdb fallback reads "old relocation changed";
  the message hides that the name could not be resolved | misbehaved | message names the unresolved target and
  says rename-by-fallback when the field bytes are equal (recut_cmp.py:525; release-listed, review task) |
  8.3 T10.c3.md:14, T11.b1.md:5 | open
- C0560 | gate self-test (lane-recs-shared, lane-proc-dead) | two controls print DID NOT FAIL whenever the live
  pins layer is red, for an unrelated reason | misbehaved | the fixture gate should not depend on live pins, or
  the self-test should name the coupling when the pins layer is red (gate_controls; LISTED) |
  8.5 T6.c1.md:24-31 | open; symptom cleared at 8.5 T21
- C0570 | recut.py, units_seed.py, name_sites.py | no restore after a refused cut; near-pin edge dropped
  retail-only procs; replant drops a site-only pin that pin_rows passes; delink_reason text never refreshed |
  misbehaved | first two fixed (9.2.1 T4.1; 9.1 T11); name_sites.py:1287 replant and the delink_reason refresh
  remain | 9.1 T4.c3.md:6-7, T4.b1.md:8-9 | half fixed: trim the entry when T6 rules the rest
- C0575 | public_walk.py figures | a stale relink object count in SETUP and the facts file passes `figures`;
  only the 12-minute walk catches it | misbehaved | `figures` checks the count (public_walk.py:1402 has the
  rule; the gap is the text it reads; release-listed, review task) | 9.1 T7.c2.md:7-12, T13.c1.md:4 | open

Misread (docs, help, message or brief need the fix):
- C0497 | commit-msg hook, cited_ids.py, export_public.py | release-list edit refused outside a review task;
  untracked files not scanned; `--author` required | misread (hook and tool messages were exact; the plan
  skipped the check); the mixed-EOL INDEX row is a weak misbehaved | planner check of release_list.txt per
  file (now R1482, R1488); the removal-only path landed at 9.2.1 T4.1 | 8.1 T4.c1.md:14, :25-27 | mostly settled
- C0499 | eol_fix.py | 1,115 stale ` M` rows after `--apply` | misread, help gap | `--apply` prints the
  `git add --renormalize` follow-up, or runs it (eol_fix.py:24-26, :265) | 8.1 T11.md:11-17 | open
- C0506 | pin_rows.py | `hand-stale ... unused` when a pin_hand line has no symbols_pin row | misread class;
  the log shows no failure (the coder knew the rule from pin_rows.py:12-13 and tools.md:331) | message names
  the missing symbols_pin.txt row (pin_rows.py:1718; LISTED) | 8.2 T8.c1.md:6-10 | open, low value
- C0507 | name_sites.py --ambiguous fold-alias | a planned pin was never proposed | misread of the plan (the
  docstring states the scope, name_sites.py:93-96) | dry run prints "not in the ambiguous pool" for a VA asked
  for | 8.2 T8.c1.md:24-26 | open
- C0524 | annotations layer, provenance_lint.py | a guard with no body fails one of two checks | misread; the
  passing form is not in CONVENTIONS.md (:68-70 has the rule only) | add the guard form to CONVENTIONS.md |
  8.3 T14.c8.md:39-40 | open
- C0531 | provenance_lint.py, precheck.py | typedef fails `members`; a NAME tag binds to the next declaration |
  misread (CONVENTIONS.md:70, :88); the silent NAME binding is partly the tool's | CONVENTIONS.md line on NAME
  binding; lint message names the declaration it bound to | 8.3 T14.c10.md:4-13 | open
- C0558 | match_one.py, flag_census.py, readability_census.py | `--table` exit 1 after a rename; `--task` form;
  `--out` needed; a census appended to a tracked doc | misread, all four (help states each) | close recipe in
  gen8.md:112, :230 gains `--out` and a `--table` re-check after a re-cut; readability_census defaults to
  scratch | 8.4 T17.c1.md:9-17, :22 | open

Both (split by line):
- C0519 | match_one.py, llvm-objdump | compile failure shown as cl codes only (misbehaved); passing run wipes
  the workdir and the LAB_ stop (misread, documented at match_one.py:16) | match_one prints cl's text on a
  failed build | 8.3 T13.c6.md:21, :42 | open; rediscovered, banked since 6.4
- C0532 | tidy_8.2_leave_set.py, rules_add.py (PA) | `--help` writes a file named `--help` (misread of the usage
  line; the script accepts a dash argument as a path); `--force` resets `added:` (misbehaved, PA) | the script
  refuses an argument starting with `-`; pa3_issues line | 8.4 T1.md:23, T1.c2.md:4-6 | open
- C0557 | naming_levers.py --census | unmapped buckets leave keys unsorted (misread, fixed at 8.4 T16); a stale
  residue.jsonl is read without a check (misbehaved) | census refuses or rebuilds when residue.jsonl is older
  than the pin files (naming_levers.py:352) | 8.4 T16.md:6-9 | half fixed
- C0563 | function_map.py, inclone.py | `--check` refused before a gate run (misread; the message names the
  file, not the remedy); inclone buffers output so pa_guard sees no PROGRESS (misbehaved, low) | message names
  `gate.py`; inclone streams its output (inclone.py:81-84) | 8.5 T17.c1.md:10-19 | open
- C0564 | agents' copies of captured output; public_walk.py | 29 evidence files CRLF on disk (misread: no
  project tool wrote them); public_walk makes `.run/<PHASE>/public_walk/walk` at import (misbehaved,
  public_walk.py:102-103) | a pre-commit guard for `i/lf w/crlf` (T6 hooks section, R1492); move the mkdir
  out of import | 9.1 T1.md:14-15, T7.md:4-5 | open
- C0567 | name_sites.py --check-cut, pool_buckets.py --offpool | 145 FAIL after a new lane (misread: by
  design until a pin pass); stale residue inflated it to 433 (misbehaved); `--offpool` without `--flag-census`
  drops a section of a tracked doc and exits 0 (both) | staleness check on residue.jsonl; `--offpool` keeps
  the section or refuses | 9.1 T3.c2.md:23-24, :39 | open
- C0568 | name_sites.py, pin_rows.py | a dry run rewrites derived/name_sites/ (misbehaved, not in the help);
  fixed `.run/<phase>/t3|t9` paths (misread, the help states them, but they breach the card's scratch rule);
  pin_hand line on a fold-alias row (misread) | dry means no write; scratch path as an option |
  9.1 T4.c1.md:12-18 | open
- C0569 | name_sites.py --near, pin_rows.py, recut.py | `--near --apply` wrote 8 lines pin_rows refuses, which
  cost a 6-minute cut (misbehaved: the two tools disagree on pin-row callers; misread: no pin_rows trial
  before the cut); `recut_proof write rc 1` read as a failed cut (misread) | `--near` uses pin_rows' site
  rule, or runs pin_rows before writing | 9.1 T4.c2.md:16, :26-31 | open; recut.py's message fixed at T4.1
- C0572 | pool_buckets.py, naming_levers.py, name_sites.py | `--offpool` drops the flag section (misbehaved);
  census writes a fixed path (misread; needs an `--out`); pending sites not entered before the close (misread)
  | as C0567; `naming_levers --census --out` | 9.1 T7.c1.md:6, :25, :28 | open
- C0573 | Python text mode on Windows | about 9 agent inline scripts wrote CRLF (misread); one project tool
  did (misbehaved, fixed at 9.1 T10); older gen7 scripts still would | the same pre-commit guard as C0564;
  fix the latent scripts when next run | 9.1 T10.md:11-36; docs/evidence/gen9/eol_writers_9.1.md:36-50 | part fixed

Fix themes for T6, largest first:
1. Stale derived inputs read without a check (C0557, C0567, C0568): name_sites' residue and the censuses.
2. A dry or default run that writes a tracked or derived file (C0568, C0572, C0567, C0558).
3. Two tools that disagree on one rule (C0569 name_sites --near against pin_rows; C0575 figures against the walk).
4. Messages that name the symptom, not the remedy (C0499, C0506, C0518, C0519, C0563).
5. Line endings (C0564, C0573): one pre-commit guard would retire both.
6. Project Architect tools (C0491, C0493, C0500, C0532): pa3_issues lines only.

## 4. Trap lines inside kept knowledge entries (not traced to logs)

These entries stay as knowledge; one line in each names a tool behaviour T6 may want with the list above.
- C0492: cookbook_add.sh (PA) ignores PA_PROJECT_ROOT.
- C0490: cited_ids.py skips both tokens of `Cxxxx/Cyyyy` and never reads config/ or phase-ends/.
- C0511: `name_sites --check-cut` cannot show a new pin; candidates.compute accepts a pin pin_rows refuses.
- C0520, C0541, C0555: probe_form and match_one need MSYS_NO_PATHCONV=1 under Git Bash (three entries repeat it).
- C0527 (archived), C0486: match_one on a guarded row writes a REFUSED ledger row.
- C0536, C0542, C0548: probe_form `--flip` refusals; `match_one --src` with a partial tree fails C1083 and
  still counts as an attempt.
- C0539: a shell loop feeding match_one's stdin writes null ledger rows.
- C0540, C0484, C0486: provenance_lint reads only a few lines after a NAME tag (window stated as 7 and 8 lines
  in different entries).
- C0546, C0551, C0558: `match_one --task` refuses `T<n>.c<k>`; precheck's first argument is a file.
- C0571: match_one passes a row the gate refuses (trailing jump table extent; site-corr callee pin);
  match_finish_batch cannot guard a K&R body.

## 5. After this task

- cookbook/INDEX.md: 378 lines before, 377 after: two rows left and the new gen8 folder added one link row.
  The plan asked for under 375. That is not reachable by this sort alone: the 24 traps stay until their fixes
  land, M44 keeps the two cited one-offs, and no other entry is a one-off. Each trap entry retired with its
  tool fix frees a line; three retirements bring the index under 375.
- The 24 trap entries stay live until their fixes land; the task that lands a fix retires the entry.
