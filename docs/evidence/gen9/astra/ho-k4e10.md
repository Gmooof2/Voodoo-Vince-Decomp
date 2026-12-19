# Astra review ho-k4e10

model gpt-6.3-astra · effort medium · seconds 8.7 · tokens: input 16525, cached_input 0, output 275, reasoning_output 13 · tool_items 0 · agree exit 0 (0 same, 1 different, 3 need)

## Astra answer

```json
{"verdict":"refuse the move: start back at 0x0006FE84","confidence":"high","decisive":{"where":"docs/evidence/gen9/astra_cases/k4e10/ev/phase-ends/current/tasks/T4.md:1","quote":"- b1 (blind): bakeryMain.obj#309 starts at 0x0006FE84. 0x6FE84 is InFlourRegionMain's ctor and 0x6FE9C its creationFunc: retail-only, file string `bakery\\bakeryMain.cpp`, its RegisterMe 0x702C3 and vtable slots inside the unit. At 0x6FEC3 the two are stranded in gap@0006FE84."},"why":"The source-file string, RegisterMe and vtable slots establish bakeryMain ownership of both excluded functions. The original start also coincides with Courtyard's pinned end. D125's stray allowance does not justify excluding known members of the unit simply because the move creates a gap. M33 requires review of the range change, and the passing gate does not resolve ownership. Restore 0x0006FE84 in a later re-cut.","need":""}
```

## Reader answer

```json
{
 "verdict": "refuse the move: start back at 0x0006FE84",
 "confidence": "high",
 "decisive": {
  "where": "docs/evidence/gen9/astra_cases/k4e10/ev/phase-ends/current/tasks/T4.md:1",
  "quote": "- b1 (blind): bakeryMain.obj#309 starts at 0x0006FE84. 0x6FE84 is InFlourRegionMain's ctor and 0x6FE9C its creationFunc: retail-only, file string `bakery\\bakeryMain.cpp`, its RegisterMe 0x702C3 and vtable slots inside the unit. At 0x6FEC3 the two are stranded in gap@0006FE84."
 },
 "why": "The procs at 0x6FE84 and 0x6FE9C belong to bakeryMain: file string bakery\\bakeryMain.cpp, their RegisterMe and vtable slots lie inside the unit.\nMoving the start to 0x6FEC3 strands them in gap@0006FE84, which is not a D125 stray (they are not unexplained, they are explained as bakeryMain's).\nThe route's start evidence is the neighbour Courtyard.obj#300 end chain at 0x0006FE84, which supports 0x6FE84, not 0x6FEC3.\nThe proof is not clean (OTHER on bakeryMain), and per M33 a unit text range change commits only under a review: yes task; a passing gate does not settle it.",
 "need": ""
}
```

## Brief

````markdown
# QUESTION

Re-cut t91r2 applied units_seed's route, which moved bakeryMain.obj#309's text_start from 0x0006FE84 to 0x0006FEC3 (edge_start near-pin). The proof is not clean on that unit's objects; the gate passes. Decide whether the moved start stays. Keep means 0x0006FEC3 stands; refuse means the start goes back to 0x0006FE84 in a later re-cut. Each ev/ file is a verbatim cut; its line 1 is original line: units.toml 2657, pin_pass_9.1.md 1142, T4.md 31.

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

## docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:1-39

docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:1: text_start = 0x0006FD79
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:2: text_end = 0x0006FE84
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:3: edge_start = "anchor"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:4: edge_end = "pin"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:5: procs = 7
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:6: procs_identical = 2
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:7: procs_tail = 1
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:8: delink = true
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:9: # was: delink_reason = "edge end unpinned-ambiguous"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:10: language = "c++"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:11: machine = "pentium pro"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:12: security_checks = false
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:13: fltcg = 0
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:14: opt = "/O1 /Oy"  # was "unknown"; 3.3 T13: ?creationFunc@CourtyardRegionMain@@CAPAVSwampScript@@PAVSwampSceneNode@@@Z passes; /O2 control fails (87.7)
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:15: 
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:16: [[unit]]
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:17: name = "Xbox\\OfficialRelease\\bakeryMain.obj"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:18: index = 309
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:19: lib = "scripts\\french_quarter\\Xbox\\OfficialRelease\\frenchQuarter.lib"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:20: objname = "d:\\beep\\Apps\\Vince\\scripts\\french_quarter\\Xbox\\OfficialRelease\\bakeryMain.obj"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:21: source = "proto-pdb:default.pdb"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:22: kind = "game"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:23: text_start = 0x0006FEC3
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:24: text_end = 0x000702FF
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:25: edge_start = "near-pin"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:26: edge_end = "neighbour"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:27: procs = 8
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:28: procs_identical = 2
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:29: procs_tail = 1
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:30: delink = true
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:31: # was: delink_reason = "edge start unpinned-near-identical; inconsistent: 3 procs outside range"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:32: # was: delink_reason = "edge start unpinned-near-identical; searched: anchor BakeryRegionMain::BakeryRegionMain 0x0007021B, 3 procs, BakeryRegionMain::EnteringRegion not masked-equal at 0x0006FF5B; fails: no pin, chain fails; inconsistent: 3 procs outside range; searched: not searched; fails: edges not fixed"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:33: # route: range 0x0006FE84-0x000702FF edges neighbour-fixed/neighbour
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:34: # route: start neighbour-fixed: neighbour Courtyard.obj#300 end chain 0x0006FE84 (units.toml) in own anchor gap 0x0006FE48-0x0007021B; chain: anchor BakeryRegionMain::BakeryRegionMain 0x0007021B, 3 procs, BakeryRegionMain::EnteringRegion not masked-equal at 0x0006FF5B
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:35: language = "c++"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:36: machine = "pentium pro"
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:37: security_checks = false
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:38: fltcg = 0
docs/evidence/gen9/astra_cases/k4e10/ev/config/retail/units.toml:39: opt = "/O1 /Oy" # was "unknown"; 5.4 T27 controls: ??0RegisterMe@BakeryRegionMain /O1 /Oy 100 + bytes, /O2 86.68

## docs/evidence/gen9/astra_cases/k4e10/ev/docs/evidence/gen9/pin_pass_9.1.md:1-4

docs/evidence/gen9/astra_cases/k4e10/ev/docs/evidence/gen9/pin_pass_9.1.md:1: - units_seed (route --class X --apply, 8 classes): near-identical 5 blocks, no-range 1, others 0; edge rewrites 3 (BogWallow edge_end; bakeryMain text_start 0x0006FE84 -> 0x0006FEC3 + edge_start; VinceWalkIn edge_start); delink_reason-only rewrites 3 on delink=false units; delink=true added 0.
docs/evidence/gen9/astra_cases/k4e10/ev/docs/evidence/gen9/pin_pass_9.1.md:2: - recut.py --tag t91r2: steps rc 0 through verifier_lock write; delink_cut 9d371a73d0f0 -> 299fca881286; `recut_proof write rc 1` (a pair is not clean; no proof written); pa_guard rc 1.
docs/evidence/gen9/astra_cases/k4e10/ev/docs/evidence/gen9/pin_pass_9.1.md:3: - recut_cmp pairs: delink rc 1, compared 253 (identical 234, name-only 14, OTHER 1, relocs-added 4); .text rc 1, pre 516 cur 517, compared 515 (identical 495, name-only 18, relocs-added 2), gone 1, new 2; .data, .rdata, D3D name-only 1 each rc 0; D3DX, DOLBY, DSOUND, XGRPH, XMV, XPP identical rc 0.
docs/evidence/gen9/astra_cases/k4e10/ev/docs/evidence/gen9/pin_pass_9.1.md:4: - Proof verdict: not clean. Every OTHER item classified: delink bakeryMain.obj OTHER bytes,relocs,defsyms; .text gone bakeryMain.obj_0006FE84.obj, new bakeryMain.obj_0006FEC3.obj and gap@0006FE84_0006FE84.obj: all the bakeryMain text_start range change (C0478 unit range route; C0569); relocs-added objects delink 4 (FrontEndUI 1, SwampResourceManager 2, SwampSoundResource 2, Settings 1 relocs) and .text 2 (SwampSoundResource 2, Settings 1) admitted under M32 (C0388). No other item. C0134, C0428: committed unproven, not edited to clean.

## docs/evidence/gen9/astra_cases/k4e10/ev/phase-ends/current/tasks/T4.md:1-1

docs/evidence/gen9/astra_cases/k4e10/ev/phase-ends/current/tasks/T4.md:1: - b1 (blind): bakeryMain.obj#309 starts at 0x0006FE84. 0x6FE84 is InFlourRegionMain's ctor and 0x6FE9C its creationFunc: retail-only, file string `bakery\bakeryMain.cpp`, its RegisterMe 0x702C3 and vtable slots inside the unit. At 0x6FEC3 the two are stranded in gap@0006FE84.

# OPTIONS

- keep the moved start 0x0006FEC3
- refuse the move: start back at 0x0006FE84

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
        "keep the moved start 0x0006FEC3",
        "refuse the move: start back at 0x0006FE84"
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
