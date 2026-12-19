# decompathon-xbox against our pipeline (deep-thinker, 2026-12-18)

Condensed by Claude from the deep-thinker's answer (pa-thinker [effort deep]); estimates are the thinker's, not measured.
Repo: https://github.com/andrewnakas/decompathon-xbox (v0.1.0, commits 2026-12-11..17, GPL-3.0-or-later, single
author; read via retriever-web summaries, not verbatim; nothing cloned or run).

## Verdict
Adopt no tool. One file per address, no delinking, no symbol import, a Python placer instead of LINK; where the
pipelines overlap ours is stricter. GPL: borrow ideas and compiler facts only, never code (consideration, not legal advice).
Our remainder is naming-bound: of 4,517 attempted, 4,194 matched; about 90 rows codegen-stuck (72 thinker-walled + 18
attempted-open); the rest waits on names (168 reloc, 75 vtable, ambiguous residue 2,159 of which 1,110 no evidence
class). Their search machinery aims at the ~90 rows. Their own figures: search re-found 21 of 60 already-matched
functions at ~90 s each; single mutators improved a parent 0.9-3% of the time.

## Borrow (cheapest first)
1. Stale-guard sweep (their xbx/gates/matchgate.py): re-score every NON_MATCHING body, flag drift of `// best:`
   lines (about 300; 370 `#ifdef NON_MATCHING` in 136 files) and guards that now reach bytes. Ours writes best once
   (match_finish_batch.py:220), never re-checks. Outside the gate; a flip is a lead, the claim still goes through
   match_one and the gate (D123); never writes the attempt ledger. Fit: 9.2.2, one measuring run before the first
   batch; a screen.py row only if it finds flips or drift.
2. MSVC 7.1 technique list (docs/WORKBENCH.md, xbx/workbench/levers.py, mutators.py: 46 techniques, 23 rewrites,
   13 mutators; callee-saved register ranking, scratch rotation, stack-cell order). Compare item by item with the
   cookbook; bank only what our compiler confirms (probe_form). Helper, alias or reference-temp forms are !FAKE or
   refused (D78, D116, D117). Fit: the 9.2.2 peer-knowledge task, and 9.3 before K38 (temp-slot lever).
3. Exemplar lookup (xbx exemplars, xbx idiom): search our 4,194 matched functions by instruction pattern of a
   stuck function's differing region. Index under derived/, print only (D46); a sibling's source is a lead on form,
   never evidence (D78). Fit: a later generation, with known-good and no-hit controls.
4. One-time probes: entry-register probe (ltcg_probe.py: direct call targets reading eax/ebx/esi/edi before
   writing; evidence for /GL, files non-standard-entry rows as walls); stray-address census (4-byte image-range
   values with no relocation in matched functions; expect zero); unmarked steering forms (self-assignment, bare
   expression statements, do{}while(0), if(1)) grep of src/ without !FAKE. Fit: 9.3 recount, next readability stage.
5. Generated variants for probe_form (xbx search: beam search over ordinary-form rewrites with equivalence
   filter). Trial only: hand-write specs from their lever list for 5-10 walled rows; build a generator only if
   at least 2 reach bytes. Fit: later.
6. Names from what our own objects emit (covers.py, rider rule): unanimous site-implied address plus own-bytes
   equality for extras with no row. New naming class (D78, D118 ruling needed). Fit: later; scratch census, then a
   thinker question on soundness; no yield claimed.

## Skip
Whole kit, matcher, build gate, inventory and split gate, toolcheck, progress report, bisim tier (a second kind of
claim beside D123/D127), variant ledger and mining, diagnosis views, steward/claims/lanes, agent rule files (same
lessons we hold; no hooks or permission settings), XBE/disc parsing.

## Blind spots shown
- 52.81% mixes "cannot reproduce bytes" with "cannot yet name": the 9.3 plateau call reports them separately.
  Whether a function may count under a placeholder name is the developer's rules question (CONVENTIONS.md:87-88,
  D114, D118); the thinker does not recommend their address-only model.
- Guards rot silently (borrow 1). No retrieval over our own matched corpus (borrow 3).
- One source for the function table: nothing reads C++ EH tables or checks no branch lands mid-function; a cheap
  second opinion on the 7,942 denominator at the 9.3 recount.
- Their doc: about half of late matches needed an edit outside the function (callee declaration, header inline,
  calling convention); check whether the 72 walled rows' consultations covered those.

## Not verified
Docs read as summaries; the 46 techniques by group only. Their benchmarks ran on jsrf-decomp, VC 7.0 (13.00.9466);
the technique list is described as MSVC 7.1 "from another project" (likely halo2-decompiled). Our pool docs do not
reconcile exactly to 3,748 (ambiguous-lane 3,643 vs 1,774). All yields are estimates.
