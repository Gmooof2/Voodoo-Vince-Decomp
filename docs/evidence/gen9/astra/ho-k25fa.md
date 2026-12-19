# Astra review ho-k25fa

model gpt-6.3-astra · effort medium · seconds 12.3 · tokens: input 14445, cached_input 0, output 315, reasoning_output 0 · tool_items 0 · agree exit 0 (0 same, 1 different, 3 need)

## Astra answer

```json
{"verdict":"refuse the pinned name(s)","confidence":"high","decisive":{"where":"docs/evidence/gen9/astra_cases/k25fa/ev/docs/evidence/compiler_pin.md:1","quote":"- `?TestActivate@ActivatorMain@@UBE_NXZ` 0x00051F8C (size 0x3; D103 fold alias, C0130): retail ??_7ActivatorMain@@6B@ 0x001EF888 slot 1 (+0x04); proto PDB public at proto 0x00460492 (18 publics, not this one, proc length 0x3), that proto body masked-equal to retail 0x00051F8C; the same fold as ?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ (### Hand pins (8.4 T3)); no name_sites route proposes it (9.1 T4.c1 dry runs); row inserted before ?TestActivate@RidesCannonMain@@UBE_NXZ so that name stays the cut label (C0199); D103/C0130."},"why":"The evidence explicitly excludes ActivatorMain from the 18 prototype publics at 0x00460492. D103 requires a prototype public for each alias. The retail vtable slot and masked-equal body establish the shared implementation but do not establish this exact public name under D43. Remove both the symbols_pin row and the pin_hand line.","need":""}
```

## Reader answer

```json
{
 "verdict": "refuse the pinned name(s)",
 "confidence": "medium",
 "decisive": {
  "where": "docs/evidence/gen9/astra_cases/k25fa/ev/docs/evidence/compiler_pin.md:1",
  "quote": "- `?TestActivate@ActivatorMain@@UBE_NXZ` 0x00051F8C (size 0x3; D103 fold alias, C0130): retail ??_7ActivatorMain@@6B@ 0x001EF888 slot 1 (+0x04); proto PDB public at proto 0x00460492 (18 publics, not this one, proc length 0x3), that proto body masked-equal to retail 0x00051F8C; the same fold as ?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ (### Hand pins (8.4 T3)); no name_sites route proposes it (9.1 T4.c1 dry runs); row inserted before ?TestActivate@RidesCannonMain@@UBE_NXZ so that name stays the cut label (C0199); D103/C0130."
 },
 "why": "D103 admits alias rows only one per prototype public at the folded body. The bullet itself says the proto body at 0x00460492 carries 18 publics, 'not this one': ActivatorMain::TestActivate is not a prototype public there.\nSo the row's provenance 'proto-pdb-public+retail-disasm' and the hand line's 'proto-pdb-public' claim a source the evidence denies.\nThe remaining support is a retail vtable slot under ??_7ActivatorMain@@6B@, whose own naming source is not shown, and no name_sites route proposes it.\nUnder D43 a name needs recorded evidence; the shown evidence does not establish this one via the D103 alias path. Refuse both the row and the hand line.\nConfidence is medium: if the vtable name is independently proven, a cross-reference-chain pin (not a D103 alias with proto-pdb-public provenance) might be defensible.",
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

## docs/evidence/gen9/astra_cases/k25fa/ev/docs/evidence/compiler_pin.md:1-1

docs/evidence/gen9/astra_cases/k25fa/ev/docs/evidence/compiler_pin.md:1: - `?TestActivate@ActivatorMain@@UBE_NXZ` 0x00051F8C (size 0x3; D103 fold alias, C0130): retail ??_7ActivatorMain@@6B@ 0x001EF888 slot 1 (+0x04); proto PDB public at proto 0x00460492 (18 publics, not this one, proc length 0x3), that proto body masked-equal to retail 0x00051F8C; the same fold as ?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ (### Hand pins (8.4 T3)); no name_sites route proposes it (9.1 T4.c1 dry runs); row inserted before ?TestActivate@RidesCannonMain@@UBE_NXZ so that name stays the cut label (C0199); D103/C0130.

## docs/evidence/gen9/astra_cases/k25fa/ev/config/retail/symbols_pin.txt:1-6

docs/evidence/gen9/astra_cases/k25fa/ev/config/retail/symbols_pin.txt:1: 0x00051F8C func 0x3 ?TestActivate@CaptainBrusqueMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified
docs/evidence/gen9/astra_cases/k25fa/ev/config/retail/symbols_pin.txt:2: 0x00051F8C func 0x3 ?TestActivate@DollyMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified
docs/evidence/gen9/astra_cases/k25fa/ev/config/retail/symbols_pin.txt:3: 0x00051F8C func 0x3 ?TestActivate@GeneratorMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified
docs/evidence/gen9/astra_cases/k25fa/ev/config/retail/symbols_pin.txt:4: 0x00051F8C func 0x3 ?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified
docs/evidence/gen9/astra_cases/k25fa/ev/config/retail/symbols_pin.txt:5: 0x00051F8C func 0x3 ?TestActivate@ActivatorMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified
docs/evidence/gen9/astra_cases/k25fa/ev/config/retail/symbols_pin.txt:6: 0x00051F8C func 0x3 ?TestActivate@RidesCannonMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified

## docs/evidence/gen9/astra_cases/k25fa/ev/config/pin_hand.txt:1-1

docs/evidence/gen9/astra_cases/k25fa/ev/config/pin_hand.txt:1: 0x00051F8C	?TestActivate@ActivatorMain@@UBE_NXZ	func	proto-pdb-public+retail-disasm	evidence-found	compiler_pin.md:933 ### Hand pins (9.1 T4)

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
