# Rule merges proposed for the 8.2 approval (8.1 T2, 2026-12-15)

Drafts only. Nothing here is superseded, retired or reworded in `rules/` by 8.1 T2; every rule named below is still
live with its row and file unchanged. Each group is a set of live rules that say the same thing, or one rule and a
short amendment whose whole standing content fits in one clause of the base rule. Read at head 9aa1c50e9
(`rules/INDEX.md` 189 live rows: active 177, rewritten 10, candidate 2).

For each group: the id kept, the ids absorbed, the proposed merged text, and after each clause the line of the rule
it carries (`rules/<id>.md:<line>`). A clause with no source line is marked "new wording" and is a choice for the
approval.

Seven groups, 18 rows in, 7 rows out: 11 rows fewer.

## How a merge would be filed (for 8.2, not done here)

- The kept id keeps its row; its file text is replaced by the merged text (`rules_add.py add --id <kept> --force`
  replaces a row in place; the approval's own filing refuses an existing id, R1314, so this is a task step, not a
  rule card).
- Each absorbed id: `rules_add.py supersede <id> --by <kept>`, then `curate.py rules --demote <id> --gen 8`
  (dry run first). The absorbed file moves whole to `rules/gen8/`, so its history, evidence and source lines stay
  on record there; the merged text carries only what still binds.
- Citations of an absorbed id keep resolving to one row (`rules/gen8/INDEX.md`); `PY tools/cited_ids.py` checks it.
- A merge changes no rule's meaning. Where two texts differ in wording, the difference is listed under "Choice".

## G1. Reading the live plan: keep M38, absorb M13

Absorbed: M13 (status candidate, never ratified on its own; M38 is the same rule, filed at the 6.1 plan).

Merged text (M38):
> Claude and experts read the live plan only through `PY tools/plan_edit.py show --task T<n>` and
> `show --section <name>`, never `PHASE_PLAN.md` whole.

Carries:
- "Claude and experts read the live plan only through `plan_edit.py show`, never the whole plan file": rules/M38.md:1
- "through `PY tools/plan_edit.py show --task T<n>` and `show --section <name>`, never PHASE_PLAN.md whole":
  rules/M13.md:1

Dropped: M13's "(the plan is over the whole-read threshold, 35k)" and its "from:" audit note (rules/M13.md:1). The
figure is stale (the guard's threshold is now 20,000 characters) and is a reason, not a term.

## G2. Reading tool source: keep M28, absorb M14 and M39

Absorbed: M39 (expert side), M14 (coder side, status candidate). The three rules are one rule said once per role;
M39's own headline says "as rule M28 already requires of the thinker", and M28's body lists M14 as its coder side
(rules/M28.md:8).

Merged text (M28):
> Tool source is read by span, in every role; any further source question goes to `retriever-code`.
> - Coder: learns a project tool's call surface from `<tool> --help` and the brief's `path:line-range` pointers;
>   reads a tool's source whole only when the brief has it editing that file.
> - Expert: reads a project tool's source only in the parts its task edits or reviews.
> - Thinker: a brief about a tool under review names in `POINTERS` the `path:line-range` spans to read; the thinker
>   reads nothing of the tool's source outside those spans.
> - Writer's side: Claude cites spans it or a retriever already located; a whole-file pointer to a tool is not a span.
> - Scope: tool source (`tools/`, `githooks/`, `config/` read by a tool). Documents, logs and reports keep the
>   existing route (retriever-digest).

Carries:
- the opening line: new wording, from rules/M28.md:4 ("any further source question ... goes to `retriever-code`")
  and rules/M39.md:1 ("sends other source questions to a lookup helper")
- Coder: rules/M14.md:1
- Expert: rules/M39.md:1
- Thinker: rules/M28.md:1, rules/M28.md:4
- Writer's side: rules/M28.md:6
- Scope: rules/M28.md:7

Kept in the file below the text, unchanged: M28's "Why" and "Accepted at" lines (rules/M28.md:5, :9).

Choice: M14 is a candidate the developer never ratified by itself. Absorbing it into a ratified rule ratifies the
coder clause. Recommended: yes; the coder brief contract already works this way (project-architect section 1,
"POINTERS (path:line-range read already)"). The alternative is to merge M39 only and retire M14.

Not in this group: M43 (ask retriever-code all questions about one tool file in one brief) is about how lookups are
batched, a different rule; M24 (research bodies and spilled results) is about documents, not tool source.

## G3. A clean re-cut: keep M33, absorb M35, M36 and M37

Absorbed: M35, M36, M37. Each is one line, "M33 amendment, so ...", and M33's own text already summarises all
three (rules/M33.md:11).

Merged text (M33):
> A re-cut passes D125's guard (no old object changes except as listed) when each old object's only changes are:
> - relocations added at a newly pinned target;
> - relocations added at a new pin's body in the same object;
> - relocations added at an already-named target from a site inside a new sized pin's extent;
> - relocations lost only at R8-disabled pin targets;
> - relocations added and bytes changed only inside a new sized row-end pin's body;
> - an object name changed only by a newly pinned name, or by a unit's re-route renaming its object;
> - a defsyms change that is only static to external at a newly pinned address, with the pinned name (name-only).
>
> Bytes are equal outside those fields, and no change falls inside a matched function. Anything else is OTHER and
> the re-cut ends at a review task. A clean proof commits without review. A re-cut that changes unit text ranges
> commits only under a `review: yes` task (R600 ruling 4).

Carries:
- the first sentence and bullets 1-4: rules/M33.md:6-10
- bullet 5: rules/M37.md:1
- bullet 6: rules/M35.md:1
- bullet 7: rules/M36.md:1
- the closing paragraph: rules/M33.md:11

Kept in the file below the text, unchanged: the Implementation line (rules/M33.md:12) and Source (rules/M33.md:16).

Choice: M33 says "Bytes are equal outside those relocation fields" (rules/M33.md:11) while M37 allows changed bytes
inside a new sized row-end pin's body. The merged text says "outside those fields", with M37's body listed as one of
the fields. That is how the two already read together; it is the one sentence whose wording moves.

Not in this group: T17 (recut_cmp could admit a shared-data OTHER) describes a tool change not yet built, not a
term of the proof in force.

## G4. Wall cause classes: keep M41, absorb T5

Absorbed: T5 (one line: add `schedule/block layout` to M41's list).

Merged text (M41):
> Every new wall note in `config/pool_notes.toml` carries one cause class from this fixed list: x87 order, register
> choice, stack layout, merged tail, inlining, schedule/block layout, rule wall, unknown. Existing notes are not
> rewritten by this rule. Purpose: the next round of hard functions can be chosen by cause.

Carries:
- everything but the added class: rules/M41.md:6
- "schedule/block layout": rules/T5.md:1

Choice: where the new class sits in the list (here before "rule wall"); the order carries no meaning.

## G5. What a locked tool may import: keep D92, absorb D100 and D142

Absorbed: D100 (the gate's in-process import of the provenance lint; its text ends "see D92"), D142 (a locked tool
carries its own copy instead of importing an unlocked module).

Merged text (D92):
> A locked tool imports no unlocked `tools/` module on any path the gate reaches (lazy imports only on non-gate
> paths, e.g. relink cut -> delink); `PY tools/verifier_lock.py write` (closure) is the check. Where a locked tool
> needs an unlocked module's code for evidence, it carries its own copy of that code and proves the copy gives the
> same answers. The gate imports the provenance lint in-process; every module it pulls in is LISTED in
> `tools/verifier_lock.py` (the `lock-imports` layer checks it).

Carries:
- first sentence: rules/D92.md:6
- second sentence: rules/D142.md:1
- third sentence: rules/D100.md:6

## G6. What counts as an attempt: keep D89, absorb D159

Absorbed: D159 ("amends D89"; its text ends "D89's ledger definitions stand otherwise").

Merged text (D89):
> Attempt row = `kind` attempt with `rc` 0 or 1 (refusals excluded); matched = in `config/matched_set.toml`;
> attempts to first pass = attempt rows up to the first rc 0; null insns go to an `unknown` bucket; stated in the
> table header. A matched symbol is ledgered iff the ledger has >= 1 row `kind` attempt, `rc` 0 for it. A table
> command refuses rather than undercounts. A compile run that also writes an assembly listing counts as an attempt;
> a probe (a scratch test compile, e.g. `probe_form.py`) never counts and is never a verdict on a row; no tool runs
> a listing unprompted. M17 (the 20-attempt stop and its one pa-thinker consultation) is unchanged.
> Enforced by: nothing mechanical for the listing and probe clauses (the ledger counts the rows tools write).

Carries:
- through "refuses rather than undercounts": rules/D89.md:6
- the listing, probe and M17 sentences: rules/D159.md:6
- Enforced by: rules/D159.md:8

Dropped from the binding text, kept in the archived file: D89's bracketed reason "(any-row would miss symbols whose
rows hold no passing attempt)" and D159's "This writes down current practice; no tool changes."

## G7. Hand-pinning a vtable slot by position: keep D140, absorb D158

Absorbed: D158 ("amends D140"; its text restates D140's three conditions and adds the fourth).

Merged text (D140):
> A vtable slot whose body differs from the prototype may be hand-pinned by slot position when: (i) the table is
> accepted and stored by its own class's ctor; (ii) the prototype's and retail's slot counts are equal; (iii) the
> slot has one prototype public, held at no other retail VA; (iv) when that public is inherited (a base class's
> function, not the class's own override), the base class's retail table holds the same VA at that slot. A retail
> override where the prototype inherited is refused. Not widened: a prototype fold with several publics stays held;
> a retail-only target gets no name, and the class-qualified `X::function_<VA>` form is declined (D78).
> Enforced by: nothing at the pin; the gate's bytes (D123) when the slot function is matched under its name.
> Waiver W1 (D151).

Carries:
- the opening clause: rules/D140.md:1
- conditions (i)-(iii) as D158 restates them, and condition (iv), the refusal and "Not widened": rules/D158.md:6
- Enforced by: rules/D158.md:8

Choice: D140's headline and D158's restatement word the first three conditions differently ("the vtable is the one
its constructor installs (ctor vptr store)" against "the table is accepted and stored by its own class's ctor"; "the
slot's prototype public is unique" against "one prototype public, held at no other retail VA"). The draft takes
D158's wording, the later ruling (7.4 T12 sitting, K13/W1). D158's application record (the 153 targets, T16's
checks) stays in the archived file.

## Looked at, not proposed

Rule and amendment pairs where the amendment is a ruling of its own, with its own conditions, controls, enforcement
note or waiver. They do not say the same thing, each is already linked by an `amended-by:` tag in the index, and a
merged text would have to restate gate terms. Left as they are:

- D113 with M30, D153, D154 (corr-verified and its three added routes).
- D115 with D155 (near-corr, and its admission from any lane).
- D129 with D156 (fold-alias, and the destructor names at a fold VA).
- D117 with D157 (inlined calls, and the one tagged Vector3 operator form).
- D116 with D138 (no codegen steering, and the two ruled pragma and attribute forms).
- D147 with D150 (the readability standard, and its stage-1 amendments).
- M27 with D131 (edge procs for a cut, and the settled ambiguous edge).
- D60 with D109 (outward text, and the one README exception).
- D42 with D144 (D144 amends D42 and D108 together).

Related, but different rules:

- D133 and D137 (RegisterMe rows; creationFunc twins): two pin classes with different statuses.
- D134 and D135 (abs-site naming; a push imm32 as gap-function start evidence): different outputs.
- D14, D81 and the second half of D57 (similarity scores): three claims (not closeness, not match evidence, not a
  shape oracle).
- D19 and D47 (derived, never typed): one is about checks, one about the audit's forbidden set.
- D149 and D141 (the gate review): D141 still names "a D126 gate review"; D126 was superseded by D149 and is now
  archived (`rules/gen7/D126.md`). A wording repair for 8.2 to consider, not a merge.
- M38 and M24, M43: see G1 and G2.
