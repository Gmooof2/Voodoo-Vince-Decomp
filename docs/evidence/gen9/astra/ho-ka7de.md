# Astra review ho-ka7de

model gpt-6.3-astra · effort medium · seconds 9.1 · tokens: input 14456, cached_input 0, output 319, reasoning_output 0 · tool_items 0 · agree exit 0 (0 same, 1 different, 3 need)

## Astra answer

```json
{"verdict":"admit the pinned name(s)","confidence":"high","decisive":{"where":"docs/evidence/gen9/astra_cases/ka7de/ev/docs/evidence/compiler_pin.md:1","quote":"- `?TestActivate@ActivatorMain@@UBE_NXZ` 0x00051F8C (size 0x3; D103 fold alias, C0130): retail ??_7ActivatorMain@@6B@ 0x001EF888 slot 1 (+0x04); proto PDB public at proto 0x00460492 (18 publics incl. this one, proc length 0x3), that proto body masked-equal to retail 0x00051F8C; the same fold as ?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ (### Hand pins (8.4 T3)); no name_sites route proposes it (9.1 T4.c1 dry runs); row inserted before ?TestActivate@RidesCannonMain@@UBE_NXZ so that name stays the cut label (C0199); D103/C0130."},"why":"The prototype PDB explicitly records the exact public, satisfying D43. The retail ActivatorMain vtable slot and masked-equal three-byte prototype body establish the alias at 0x00051F8C. D103 permits separate disasm-verified rows for folded publics. The symbols_pin row and hand line agree with the recorded evidence. Keep both.","need":""}
```

## Reader answer

```json
{
 "verdict": "admit the pinned name(s)",
 "confidence": "high",
 "decisive": {
  "where": "docs/evidence/gen9/astra_cases/ka7de/ev/docs/evidence/compiler_pin.md:1",
  "quote": "- `?TestActivate@ActivatorMain@@UBE_NXZ` 0x00051F8C (size 0x3; D103 fold alias, C0130): retail ??_7ActivatorMain@@6B@ 0x001EF888 slot 1 (+0x04); proto PDB public at proto 0x00460492 (18 publics incl. this one, proc length 0x3), that proto body masked-equal to retail 0x00051F8C; the same fold as ?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ (### Hand pins (8.4 T3)); no name_sites route proposes it (9.1 T4.c1 dry runs); row inserted before ?TestActivate@RidesCannonMain@@UBE_NXZ so that name stays the cut label (C0199); D103/C0130."
 },
 "why": "D103 allows one symbols_pin line per prototype public at a multi-public retail VA, as a fold alias with disasm-verified callee bytes.\nThe bullet records the name as a prototype PDB public (D43 recorded evidence) whose proto body (length 0x3) is masked-equal to retail 0x00051F8C.\nIt also ties the VA to the retail ActivatorMain vtable slot 1, an independent cross-reference.\nThe symbols_pin row (line 5) matches: func 0x3, proto-pdb-public+retail-disasm, disasm-verified, alongside the other ?TestActivate aliases at that VA.\nThe pin_hand line cites that compiler_pin bullet, so the row and the hand line agree.\nThe one gap: the brief shows the bullet's claims, not the alias() gate output.",
 "need": ""
}
```

## Brief

````markdown
# QUESTION

Decide whether ?TestActivate@ActivatorMain@@UBE_NXZ enters at retail 0x00051F8C as an alias row: one symbols_pin.txt row plus one pin_hand.txt line, with the compiler_pin.md bullet as its evidence. The VA already carries other ?TestActivate rows. Admit keeps the row and the hand line; refuse takes both out. Each ev/ file is a verbatim cut; its line 1 is original line: compiler_pin.md 933, symbols_pin.txt 9092, pin_hand.txt 424.

# RULES

## D103

A multi-public retail callee VA is named by alias pins: one symbols_pin line per prototype public (via fold-alias, callee-bytes `disasm-verified`). A VA failing the alias() gates stays residue in dup_multi_public.md.

## D43

Name a symbol only on recorded evidence (prototype PDB, a printed string, a cross-reference chain, a live read, a sourced community label); a model may propose a name, never assert one; widths and signedness are proven by the bytes; otherwise the address placeholder stays

# EVIDENCE

## docs/evidence/gen9/astra_cases/ka7de/ev/docs/evidence/compiler_pin.md:1-1

docs/evidence/gen9/astra_cases/ka7de/ev/docs/evidence/compiler_pin.md:1: - `?TestActivate@ActivatorMain@@UBE_NXZ` 0x00051F8C (size 0x3; D103 fold alias, C0130): retail ??_7ActivatorMain@@6B@ 0x001EF888 slot 1 (+0x04); proto PDB public at proto 0x00460492 (18 publics incl. this one, proc length 0x3), that proto body masked-equal to retail 0x00051F8C; the same fold as ?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ (### Hand pins (8.4 T3)); no name_sites route proposes it (9.1 T4.c1 dry runs); row inserted before ?TestActivate@RidesCannonMain@@UBE_NXZ so that name stays the cut label (C0199); D103/C0130.

## docs/evidence/gen9/astra_cases/ka7de/ev/config/retail/symbols_pin.txt:1-6

docs/evidence/gen9/astra_cases/ka7de/ev/config/retail/symbols_pin.txt:1: 0x00051F8C func 0x3 ?TestActivate@CaptainBrusqueMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified
docs/evidence/gen9/astra_cases/ka7de/ev/config/retail/symbols_pin.txt:2: 0x00051F8C func 0x3 ?TestActivate@DollyMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified
docs/evidence/gen9/astra_cases/ka7de/ev/config/retail/symbols_pin.txt:3: 0x00051F8C func 0x3 ?TestActivate@GeneratorMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified
docs/evidence/gen9/astra_cases/ka7de/ev/config/retail/symbols_pin.txt:4: 0x00051F8C func 0x3 ?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified
docs/evidence/gen9/astra_cases/ka7de/ev/config/retail/symbols_pin.txt:5: 0x00051F8C func 0x3 ?TestActivate@ActivatorMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified
docs/evidence/gen9/astra_cases/ka7de/ev/config/retail/symbols_pin.txt:6: 0x00051F8C func 0x3 ?TestActivate@RidesCannonMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified

## docs/evidence/gen9/astra_cases/ka7de/ev/config/pin_hand.txt:1-1

docs/evidence/gen9/astra_cases/ka7de/ev/config/pin_hand.txt:1: 0x00051F8C	?TestActivate@ActivatorMain@@UBE_NXZ	func	proto-pdb-public+retail-disasm	evidence-found	compiler_pin.md:933 ### Hand pins (9.1 T4)

# OPTIONS

- admit the pinned name(s)
- refuse the pinned name(s)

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
        "admit the pinned name(s)",
        "refuse the pinned name(s)"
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
