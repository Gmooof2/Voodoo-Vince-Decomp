# Astra review ho-k6a3a

model gpt-6.3-astra · effort medium · seconds 7.0 · tokens: input 14467, cached_input 0, output 188, reasoning_output 19 · tool_items 0 · agree exit 1 (0 same, 1 different, 3 need)

## Astra answer

```json
{"verdict":"refuse the re-cut landing","confidence":"high","decisive":{"where":"docs/evidence/gen9/astra_cases/k6a3a/ev/phase-ends/current/logs/T11.c1.md:2","quote":"  - delink: `Xbox__OfficialRelease__bakeryMain.obj: OTHER bytes,relocs,defsyms (names)`; identical 251, OTHER 2."},"why":"The delink comparison reports two OTHER objects but identifies only bakeryMain.obj. The second difference remains unexplained, so the evidence cannot establish that only bakeryMain's range changed. Passing relink and selftests does not establish D125's old-object guard. Review cannot approve the landing on this evidence.","need":""}
```

## Reader answer

```json
{
 "verdict": "accept the re-cut landing",
 "confidence": "medium",
 "decisive": {
  "where": "docs/evidence/gen9/astra_cases/k6a3a/ev/phase-ends/current/logs/T11.c1.md:4",
  "quote": "  - all other cut pairs rc 0 identical. OTHER names only bakeryMain.obj."
 },
 "why": "M33: a re-cut that changes unit text ranges commits only under a review: yes task; it is landing on review, so the not-clean proof is expected, not disqualifying.\nThe OTHER is confined to bakeryMain.obj, the one unit whose range was meant to change (lines 2-3: its 0x6FEC3 cut and the gap@0x6FE84 cut gone, one new cut at 0x6FE84).\nEvery other cut pair and 251 delink objects are identical, so nothing outside the intended unit moved.\nGate passes 4194/4194 with relink PASS and selftest controls all fail as expected.\nResidual doubt: the evidence does not show whether any bakeryMain change falls inside a matched function.",
 "need": ""
}
```

## Brief

````markdown
# QUESTION

Re-cut t91r3 sets bakeryMain.obj#309's text_start back from 0x0006FEC3 to 0x0006FE84; it is meant to change that unit's range and nothing else. Its proof is not clean, so it lands only on review. Decide whether the re-cut lands. Each ev/ file is a verbatim cut; its line 1 is original line: T11.c1.md 21.

# RULES

## M33

A re-cut passes D125's guard (no old object changes except as listed) when each old object's only changes are:
- relocations added at a newly pinned target;
- relocations added at a new pin's body in the same object;
- relocations added at an already-named target from a site inside a new sized pin's extent;
- relocations lost only at R8-disabled pin targets;
- relocations added and bytes changed only inside a new sized row-end pin's body;
- an object name changed only by a newly pinned name, or by a unit's re-route renaming its object;
- a defsyms change that is only static to external at a newly pinned address, with the pinned name (name-only).

Bytes are equal outside those fields, and no change falls inside a matched function. Anything else is OTHER and
the re-cut ends at a review task. A clean proof commits without review. A re-cut that changes unit text ranges
commits only under a `review: yes` task (R600 ruling 4).
Implementation: `tools/recut_proof.py` check over `tools/recut_cmp.py` (relocs_added, compare); control: `recut_proof.py` `control()` and `recut_cmp.py --control`. No gate_controls entry (R5.5-017).

## D125

D121 stands with clause 1's stray wording made exact. A unit with both edges fixed by D120's evidence is cut when every unexplained outside proc is `stray` (single retail copy in a gap between unit ranges, or bracketed by two other units), whatever their count. Each stray is left out of the unit being cut (its range and ownership); this is not "outside every cut": a stray may lie inside a neighbouring unit's live delink range and be exported with it (HouseOfMirrors creationFunc 0x00070263 in bakeryMain's range). Each stray's VA, original unit, what was searched and its containing cut, if any, are recorded beside the unit in config/retail/units.toml. Any other unexplained outside proc still keeps the unit uncut. Clause 2 (the re-cut guard, name-only changes proven against pre-cut copies) and the yield guard are unchanged from D121.

# EVIDENCE

## docs/evidence/gen9/astra_cases/k6a3a/ev/phase-ends/current/logs/T11.c1.md:1-6

docs/evidence/gen9/astra_cases/k6a3a/ev/phase-ends/current/logs/T11.c1.md:1: - proof detail (run.sh t11_cmp_delink, t11_cmp_text, recut_cmp on the recut pairs):
docs/evidence/gen9/astra_cases/k6a3a/ev/phase-ends/current/logs/T11.c1.md:2:   - delink: `Xbox__OfficialRelease__bakeryMain.obj: OTHER bytes,relocs,defsyms (names)`; identical 251, OTHER 2.
docs/evidence/gen9/astra_cases/k6a3a/ev/phase-ends/current/logs/T11.c1.md:3:   - cut/.text: `gone: Xbox__OfficialRelease__bakeryMain.obj_0006FEC3.obj`, `gone: gap@0006FE84_0006FE84.obj`, `new: Xbox__OfficialRelease__bakeryMain.obj_0006FE84.obj`; identical 515.
docs/evidence/gen9/astra_cases/k6a3a/ev/phase-ends/current/logs/T11.c1.md:4:   - all other cut pairs rc 0 identical. OTHER names only bakeryMain.obj.
docs/evidence/gen9/astra_cases/k6a3a/ev/phase-ends/current/logs/T11.c1.md:5: - run.sh t11_gate exit 0, `4194 passed, 0 failed of 4194`, PASS relink.
docs/evidence/gen9/astra_cases/k6a3a/ev/phase-ends/current/logs/T11.c1.md:6: - run.sh t11_selftest exit 0, `controls: 295 failed as expected of 295`.

# OPTIONS

- accept the re-cut landing
- refuse the re-cut landing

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
        "accept the re-cut landing",
        "refuse the re-cut landing"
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
