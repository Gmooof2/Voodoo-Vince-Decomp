# Astra review ho-kc5de

model gpt-6.3-astra · effort medium · seconds 6.2 · tokens: input 14822, cached_input 0, output 176, reasoning_output 0 · tool_items 0 · agree exit 0 (0 same, 1 different, 3 need)

## Astra answer

```json
{"verdict":"Refuse: the pin stays site-corr and the row stays held","confidence":"high","decisive":{"where":"docs/evidence/gen9/astra_cases/kc5de/ev/2/docs/matching/naming_residue.md:1","quote":"- 0x00107F5C · ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z · func · near · route-near:no-agreeing-site"},"why":"D115 requires both similarity of at least 70% in the anchor window and at least one agreeing accepted-caller rel32 site with zero conflicts. The recorded failure shows no agreeing site, so the name fails near-corr regardless of similarity. The existing site-corr status remains insufficient for admission.","need":""}
```

## Reader answer

```json
{
 "verdict": "Refuse: the pin stays site-corr and the row stays held",
 "confidence": "high",
 "decisive": {
  "where": "docs/evidence/gen9/astra_cases/kc5de/ev/2/docs/matching/naming_residue.md:1",
  "quote": "- 0x00107F5C \u00b7 ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z \u00b7 func \u00b7 near \u00b7 route-near:no-agreeing-site"
 },
 "why": "D115 makes near-corr need both pieces: sim >= 70 in the anchor window and at least 1 agreeing accepted-caller rel32 site with 0 conflicting.\nThe near route's residue line for 0x00107F5C fails with reason route-near:no-agreeing-site, so the second piece is missing.\nThe route summary also shows near: pass 0, fail 109, so no near candidate passed.\nD102/D113: site-corr alone stays refused, and a pin that fails its route keeps site-corr with one reason.\nSo the name is not admitted, the pin stays site-corr and the row stays held.",
 "need": ""
}
```

## Brief

````markdown
# QUESTION

The matching batch would take ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z at 0x00107F5C. Its pin row's status is site-corr, and the --promote-corr route lists it under the near route. Decide whether its name can be admitted (as near-corr) so the row enters the batch, or is refused and the row stays held.

# RULES

## D115

`near-corr` needs both evidence pieces: the code is at least 70 percent similar at the right place (anchor window, sim >= 70), and at least 1 agreeing accepted-caller rel32 site with 0 conflicting. One name per VA, folds excluded. It is an accepted status for called functions (func targets) in either lane, and never the status of a data or vtable-slot pin row itself. A function named `near-corr` stays accepted when it is used as a vtable slot name or as slot-own evidence for M30 (5.5 T11 ruling N7, R579: `tools/pin_rows.py` slot_names and slot_own accept it). The word stays `near-corr`; it is accepted, not promoted to `disasm-verified` (D114). The 18 `site-corr` func pins that pass `near_check` take this route. SoundStreamer::Play 0xD9104 stays blocked: no caller of it has byte identity. Known limit: a callee whose only accepted caller moved has nothing to conflict with. Control: `name_sites.py --control near-callee-planted` (4.2 T1). Pass T9 makes the acceptance at `candidates.py:412`, `name_sites.py:355` and `family_census.py:284` agree.

## D113

`corr-verified` is an accepted pin status for a name whose target has no byte route of its own. It sits beside `disasm-verified`, which keeps meaning the target's own bytes were checked (D114). Only these routes write it:
- Globals in bss, EH throw info (`__TI`) and initialized globals, check tag `+site-bundle`: at least 2 distinct caller rows whose sites agree on the name, 0 conflicting sites, the name is a unique PDB public, and every site lies inside the pin's extent.
- Vtables, check tag `+slot-bytes`: every slot's retail bytes equal default.exe's, the same slot count, and at least 1 agreeing site.
- Literals are unchanged: string bytes and `__real@` value bytes give `disasm-verified` (D114), never `corr-verified`.
D102 stands: `site-corr` alone stays refused. A pin that fails its route keeps `site-corr` with one reason. The acceptance lands in the tools and in the pin-row check (D119) in 4.2 T5; passes T7 and T8 write the pins.

## D102

A site-corr data pin becomes `disasm-verified` (source `proto-pdb-public+site-corr+data-bytes`) only when retail initialized bytes at the pin VA equal default.exe bytes at the one PDB public of that name over the S_GDATA32/S_LDATA32 TPI size (vtables: the 3.1 slot extent), pointer fields (proto .reloc offsets) agree by accepted name at the retail target, and the span carries identity (one non-zero byte or one agreeing pointer); else it stays `site-corr` with one reason. Text: docs/evidence/correspondence.md "## Data byte route (3.3 T8)".

# EVIDENCE

## docs/evidence/gen9/astra_cases/kc5de/ev/config/retail/symbols_pin.txt:1-1

docs/evidence/gen9/astra_cases/kc5de/ev/config/retail/symbols_pin.txt:1: 0x00107F5C func 0x3C ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z proto-pdb-public+site-corr site-corr

## docs/evidence/gen9/astra_cases/kc5de/ev/docs/matching/naming_residue.md:1-8

docs/evidence/gen9/astra_cases/kc5de/ev/docs/matching/naming_residue.md:1: ## Pins not promoted (4.2 T7, for T11)
docs/evidence/gen9/astra_cases/kc5de/ev/docs/matching/naming_residue.md:2: 
docs/evidence/gen9/astra_cases/kc5de/ev/docs/matching/naming_residue.md:3: `--promote-corr` route (pin_rows corr-verified check, D113): 395 candidate(s), 386 not promoted.
docs/evidence/gen9/astra_cases/kc5de/ev/docs/matching/naming_residue.md:4: 
docs/evidence/gen9/astra_cases/kc5de/ev/docs/matching/naming_residue.md:5: - slots: pass 1, fail 223
docs/evidence/gen9/astra_cases/kc5de/ev/docs/matching/naming_residue.md:6: - bundle: pass 0, fail 3
docs/evidence/gen9/astra_cases/kc5de/ev/docs/matching/naming_residue.md:7: - func: pass 8, fail 51
docs/evidence/gen9/astra_cases/kc5de/ev/docs/matching/naming_residue.md:8: - near: pass 0, fail 109

## docs/evidence/gen9/astra_cases/kc5de/ev/2/docs/matching/naming_residue.md:1-1

docs/evidence/gen9/astra_cases/kc5de/ev/2/docs/matching/naming_residue.md:1: - 0x00107F5C · ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z · func · near · route-near:no-agreeing-site

# OPTIONS

- Admit: the name passes as near-corr and the row enters the batch
- Refuse: the pin stays site-corr and the row stays held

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
        "Admit: the name passes as near-corr and the row enters the batch",
        "Refuse: the pin stays site-corr and the row stays held"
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
