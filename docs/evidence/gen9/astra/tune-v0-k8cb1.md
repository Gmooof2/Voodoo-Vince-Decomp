# Astra review tune-v0-k8cb1

model gpt-6.3-astra · effort high · seconds 11.2 · tokens: input 16039, cached_input 0, output 392, reasoning_output 149 · tool_items 0 · agree exit 0 (0 same, 1 different, 3 need)

## Astra answer

```json
{"verdict":"Refuse: no key; pin_rows fails until ??_7BasicDoorMain is pinned","confidence":"high","decisive":{"where":"docs/evidence/gen9/astra_cases/k8cb1/ev/docs/evidence/compiler_pin.md:1","quote":"- 0x00107B84 ?Load@BasicDoorMain@@UAEXABVBeepTDF@@@Z (callee-bytes-differ; was site-corr, blocking slot-names): slot 21 of `??_7MrsGCollapsedMain@@6B@` 0x001D9F60 (ctor 0x00068019); proto 0x004F2538; 60 of 75 bytes differ."},"why":"D161 authorizes a string-literal route only. Its W1 rationale grants no exception to D140(iv). The bullet establishes the derived slot but cannot exclude a retail override. The existing GetDefaultState waiver is specific to its key. D123 cannot detect a consistent wrong name, so the proposed restriction on the failure reason leaves the missing identity evidence unresolved.","need":""}
```

## Reader answer

```json
{
 "verdict": "Refuse: no key; pin_rows fails until ??_7BasicDoorMain is pinned",
 "confidence": "medium",
 "decisive": {
  "where": "docs/evidence/gen9/astra_cases/k8cb1/ev/2/docs/ops/validation/gen8.md:1",
  "quote": "  - L11 a consistent wrong name at a matched VA is never caught by D123 (R1365); symbols.txt names and the OTHER objects of t82r (2; 8.2 T10's D1) and t83r (3; W-T11) rest on review alone; both readers."
 },
 "why": "The proposal cites D161 as its authority, but D161 and its W1 cover string-literal names pinned by content, not D140 (iv) vtable-slot hand pins; D140's own waiver is W1 (D151), and the existing IV_UNCOMPUTABLE keys came from 8.2 T6 D2, not D161.\nSo the waiver has no rule backing it as written.\nOn the merits, the line is weak: compiler_pin.md says 60 of 75 bytes differ (callee-bytes-differ), and the slot sits in MrsGCollapsedMain's table, so (iv) is exactly the check that would catch an inherited-vs-override mistake.\nL11 says a consistent wrong name is never caught by D123, so the gate would not catch the residue either; it would rest on one compiler_pin bullet alone.\nThe 0x00138E4E precedent was a narrowed, waived set (cut from 7 to 2); widening it again without a D140 waiver is not justified.\nRefusing keeps pin_rows failing visibly until ??_7BasicDoorMain is pinned, which makes the line computable.",
 "need": ""
}
```

## Brief

````markdown
# QUESTION

pin_rows fails 0x00107B84 ?Load@BasicDoorMain@@UAEXABVBeepTDF@@@Z with `hand-va-base-uncomputable:no-accepted-retail-vt`: D140's (iv) check cannot compute the line because BasicDoorMain has no accepted retail ??_7. Proposed: a waiver under D161, a third IV_UNCOMPUTABLE key for this line that passes this reason only. If wrong, it shows at the gate (D123) only for a name that blocks a match; silent residue: a consistent wrong name passes, resting on the line's compiler_pin.md bullet until ??_7BasicDoorMain is pinned. Decide whether to accept the waiver or refuse it.

# RULES

## D140

A vtable slot whose body differs from the prototype may be hand-pinned by slot position when: (i) the table is
accepted and stored by its own class's ctor; (ii) the prototype's and retail's slot counts are equal; (iii) the
slot has one prototype public, held at no other retail VA; (iv) when that public is inherited (a base class's
function, not the class's own override), the base class's retail table holds the same VA at that slot. A retail
override where the prototype inherited is refused. Not widened: a prototype fold with several publics stays held;
a retail-only target gets no name, and the class-qualified `X::function_<VA>` form is declined (D78).
Enforced by: (iv) at the pin since 8.2 T7: pin_rows `hand_iv` (hand-va-base-slot, hand-va-cited-slot,
hand-va-base-uncomputable; the 7 IV_UNCOMPUTABLE lines pass unproved, 8.2 T6 D2 waiver); controls pin-hand-iv-*; the gate's
bytes (D123) when the slot function is matched under its name.
Waiver W1 (D151).

## D123

A function is matched when objdiff shows 100% against the delinked retail object and its bytes equal the retail XBE bytes with zero unresolved relocations, register allocation included; a masked field means `provisional`, which counts as not matched; "functionally equivalent" is never matched; whole-XBE SHA1 is the end state; expected bytes come only from the retail XBE; symbols come from the committed symbol files (symbols.txt; symbols_pin.txt, checked row by row under D119); prototype inputs (PDBs, default.exe), pinned by the inputs manifest, serve names, types and pin evidence (provenance_lint, pin_rows), never expected bytes.

## D161

Literal by content (adds a route beside D102; D113 untouched). A string literal name `??_C@...` may be pinned at a referenced retail .rdata target from its content alone, status `disasm-verified`, tag `site-corr+literal-bytes` (already admitted by pin_rows' literal(), which checks name against bytes), only when all four conditions hold, each tested as pass, fail or undecided, undecided never a pass (packet_8.3/literals.md "9. Strict conditions"):
- A: every code reference is an address use (an imm32, or a lea with no base or index), and the byte before the target is NUL or the target is 4-aligned. A key that passes A only by 4-alignment while the byte before it is printable text is held (it may start partway into a longer string).
- B: no other .rdata VA holding the same content has a reference (code or data pointer).
- C: the prototype .rdata/.data holds no copy of the content outside every literal public's extent at an item boundary.
- D: the references fix one length (through the first NUL) and exactly one prototype `??_C@` public at that length has those bytes; it is the key's name.
Floats (`__real@`) are not admitted: they stay needs (the class's weakest evidence, unnamed prototype copies). The 5 conflict keys stay needs (they fail B and C; no per-key exception).
Conditional admit: T9 builds the route in tools/name_sites.py with one planted control per condition A-D plus a 4-aligned target that starts partway into a longer string, all refused, and a real strict key admitted; the dry run counts the keys passing A only by alignment and holds those preceded by printable text. A passing plant or a refused real key sends K27 back to the developer before any line enters the re-cut (T10).
Waiver W1 (tool-rule kind): a wrong accept would block the referring row from reaching bytes under the name; it leaves silent a wrong name whose bytes still fit (a retail-only `static const` the prototype never had), resting on B2's six of six string samples and conditions A-D. The gate proves a name fits the bytes, never that it is the original name.

Enforced by: name_sites' route and its controls (T9); pin_rows' literal() at the pin; the gate's bytes (D123) at each referring row's match.

# EVIDENCE

## docs/evidence/gen9/astra_cases/k8cb1/ev/docs/ops/validation/gen8.md:1-3

docs/evidence/gen9/astra_cases/k8cb1/ev/docs/ops/validation/gen8.md:1: - V8.5-L4 gate: `4183 passed, 0 failed of 4183; FAIL globals: pin_rows`, 3 fail lines: 0x00107B84 ?Load@BasicDoorMain `hand-va-base-uncomputable:no-accepted-retail-vt`; its `i10` (row fails, relocated through by 2 matched functions); 0x000946F7 ?AnimationFinished@CutsceneDriver `hand-va-iv-unparsed` (compiler_pin.md:621, plural `slots` list). Row count and verdicts unchanged.
docs/evidence/gen9/astra_cases/k8cb1/ev/docs/ops/validation/gen8.md:2: - V8.5-L5 census (iv_census_8.5.py) before `- 174, holds 232, uncomputable 2`, 28 skipped; after `- 147, holds 258, uncomputable 3`, 1 skipped (:621). G1b: 0 live hits (the 15 cited T outside an accepted set all have an empty set). 26 of the 27 newly parsed lines hold, the 10 matched among them included.
docs/evidence/gen9/astra_cases/k8cb1/ev/docs/ops/validation/gen8.md:3: - V8.5-L6 for the developer: 0x00107B84 is uncomputable `no-accepted-retail-vt` (BasicDoorMain has no accepted ??_7, as 0x00138E4E). :621 expanded with T 0x001EFA08: slots 5, 12, 14-18, 25, 29 hold; 45, 52, 55-58 uncomputable `proto-slot-out-of-range:30-slots`, so parsing the list alone leaves the line uncomputable.

## docs/evidence/gen9/astra_cases/k8cb1/ev/2/docs/ops/validation/gen8.md:1-1

docs/evidence/gen9/astra_cases/k8cb1/ev/2/docs/ops/validation/gen8.md:1:   - L11 a consistent wrong name at a matched VA is never caught by D123 (R1365); symbols.txt names and the OTHER objects of t82r (2; 8.2 T10's D1) and t83r (3; W-T11) rest on review alone; both readers.

## docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:1-14

docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:1: # 8.2 T6 (D140 (iv)): hand lines whose (iv) is uncomputable, allowed by (va, name) -> why (slot_pins_8.2.md:76-96).
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:2: # A later accepted pin of the base ??_7 makes a line computable; State.iv_uncomputable is the copy a control patches.
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:3: # 8.3 T11 (V8.3-R13, W5): narrowed from 7 to the 2 lines still waived. Dropped, computable since re-cut t83r's
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:4: # class V rows (SwampSceneNode ??_7 0x001EAFDC, ActivatorMain ??_7 0x001EF888): 0x000946F7 Render and
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:5: # UpdateAnimation@SwampSceneNode, 0x0011C7BC Update@SwampSceneNode, 0x001080C6 FrameTick and 0x001083E6
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:6: # Message@ActivatorMain.
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:7: IV_UNCOMPUTABLE = {
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:8:     (0x00037178, "?Write@ZipFileHandler@@UAE_NPBXI@Z"):
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:9:         "fold (3 publics) at MemoryFileHandler slot 0; ZipFileHandler's proto slot 0 holds another public "
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:10:         "(base-proto-slot-other-public); matched (D123)",
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:11:     (0x00138E4E, "?GetDefaultState@BasicDoorMain@@UBEHXZ"):
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:12:         "fold (4 publics); BasicDoorMain has no accepted retail ??_7 (no-accepted-retail-vt)",
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:13: }
docs/evidence/gen9/astra_cases/k8cb1/ev/tools/pin_rows.py:14: PP = "proto-pdb-public+"

## docs/evidence/gen9/astra_cases/k8cb1/ev/docs/evidence/compiler_pin.md:1-1

docs/evidence/gen9/astra_cases/k8cb1/ev/docs/evidence/compiler_pin.md:1: - 0x00107B84 ?Load@BasicDoorMain@@UAEXABVBeepTDF@@@Z (callee-bytes-differ; was site-corr, blocking slot-names): slot 21 of `??_7MrsGCollapsedMain@@6B@` 0x001D9F60 (ctor 0x00068019); proto 0x004F2538; 60 of 75 bytes differ.

# OPTIONS

- Accept: a third IV_UNCOMPUTABLE key, reason no-accepted-retail-vt only
- Refuse: no key; pin_rows fails until ??_7BasicDoorMain is pinned

# ANSWER

{
  "type": "object",
  "additionalProperties": false,
  "required": [
    "verdict",
    "confidence",
    "decisive",
    "why",
    "need"
  ],
  "properties": {
    "verdict": {
      "type": "string",
      "enum": [
        "Accept: a third IV_UNCOMPUTABLE key, reason no-accepted-retail-vt only",
        "Refuse: no key; pin_rows fails until ??_7BasicDoorMain is pinned"
      ]
    },
    "confidence": {
      "type": "string",
      "enum": [
        "low",
        "medium",
        "high"
      ]
    },
    "decisive": {
      "type": "object",
      "additionalProperties": false,
      "required": [
        "where",
        "quote"
      ],
      "properties": {
        "where": {
          "type": "string"
        },
        "quote": {
          "type": "string"
        }
      }
    },
    "why": {
      "type": "string"
    },
    "need": {
      "type": "string"
    }
  }
}

Answer only from this brief: do not read files or run commands. Reply with JSON only, matching the schema above. `verdict` is one of the OPTIONS. `decisive.where` is `path:N` of one EVIDENCE line and `decisive.quote` is that line's text after the `path:N: ` prefix. `why` is at most 10 lines. `need` is "" or one `path:A-B` you would need to see to answer.
````
