# Astra review ho-kb3c7

model gpt-6.3-astra · effort medium · seconds 9.2 · tokens: input 14436, cached_input 0, output 327, reasoning_output 0 · tool_items 0 · agree exit 1 (0 same, 1 different, 3 need)

## Astra answer

```json
{"verdict":"refuse the pinned name(s)","confidence":"high","decisive":{"where":"docs/evidence/gen9/astra_cases/kb3c7/ev/docs/evidence/compiler_pin.md:1","quote":"- `?capacity@?$vector@USlot@LevelLoader@@V?$allocator@USlot@LevelLoader@@@std@@@std@@QBEIXZ` 0x00100618 (size 0x18, pin_size; caller correspondence, C0517): proto fold 0x005157FC of 2 publics (Slot, MapInfo), masked-equal to the MapInfo copy 0x0012CDE0 (y) and to this body (n): retail split the fold, so bytes do not pick the name; direct calls 2 from the bodies 0x00105679, 0x00105B62; the element stride (C0517) names the MapInfo instance (packet_8.4/held.md P3); the form of the Slot _Buy line 0x001030F8 under ### Hand pins (8.3 T10)."},"why":"The prototype fold establishes both candidate names. The recorded stride identifies MapInfo, but neither listed caller is shown to use Slot. The existing MapInfo pin alone does not prove that the remaining retail body is Slot. D119 permits fold membership to pass verification, but D43 still requires recorded evidence tying Slot to this address. Remove both the row and the hand line.","need":""}
```

## Reader answer

```json
{
 "verdict": "admit the pinned name(s)",
 "confidence": "medium",
 "decisive": {
  "where": "docs/evidence/gen9/astra_cases/kb3c7/ev/docs/evidence/compiler_pin.md:1",
  "quote": "- `?capacity@?$vector@USlot@LevelLoader@@V?$allocator@USlot@LevelLoader@@@std@@@std@@QBEIXZ` 0x00100618 (size 0x18, pin_size; caller correspondence, C0517): proto fold 0x005157FC of 2 publics (Slot, MapInfo), masked-equal to the MapInfo copy 0x0012CDE0 (y) and to this body (n): retail split the fold, so bytes do not pick the name; direct calls 2 from the bodies 0x00105679, 0x00105B62; the element stride (C0517) names the MapInfo instance (packet_8.4/held.md P3); the form of the Slot _Buy line 0x001030F8 under ### Hand pins (8.3 T10)."
 },
 "why": "The Slot name is a real prototype PDB public: the proto fold 0x005157FC carries exactly two publics, Slot and MapInfo.\nRetail split that fold into two 0x18 bodies. The MapInfo one is already pinned at 0x0012CDE0 (symbols_pin.txt:1), and the element stride (C0517) ties it to MapInfo.\nThat leaves 0x00100618 as the only other split body, so it gets the only other public, Slot. Its two direct callers (0x00105679, 0x00105B62) give the caller-correspondence chain D43 accepts.\nThe bullet admits that bytes alone do not pick the name. The name rests on the stride, elimination and the callers, which is recorded cross-reference evidence and not a guess from the model.\nThis follows the accepted pattern of the Slot _Buy hand pin at 0x001030F8.\nConfidence is medium because the excerpt never says the two callers are LevelLoader/Slot code. The bullet only asserts the correspondence.",
 "need": ""
}
```

## Brief

````markdown
# QUESTION

Decide whether ?capacity@?$vector@USlot@LevelLoader@@V?$allocator@USlot@LevelLoader@@@std@@@std@@QBEIXZ enters at retail 0x00100618 as a hand-pinned row (pin_hand.txt line, compiler_pin.md bullet as its evidence). The MapInfo instance of the same template is already pinned. Admit keeps the row and the hand line; refuse takes both out. Each ev/ file is a verbatim cut; its line 1 is original line: compiler_pin.md 934, symbols_pin.txt 4988, pin_hand.txt 425.

# RULES

## D43

Name a symbol only on recorded evidence (prototype PDB, a printed string, a cross-reference chain, a live read, a sourced community label); a model may propose a name, never assert one; widths and signedness are proven by the bytes; otherwise the address placeholder stays

## D119

The pin-row check is a new gate module, LISTED in `verifier_lock.py`. It imports `provenance_lint.inputs` and reads no `derived/`. Per row of `symbols_pin.txt` it checks grammar, status against tag, PDB public, VA, section, duplicates, byte route and the site test. It also checks that every pin a matched function relocates through has a status and its evidence. Day-one dispositions:
- Fold case: a proto dest with 2+ publics agrees when the name is one of them (160 rows; `name_sites` :362 the same).
- An undecorated library name equal to the table's counts as one name (10).
- Literal copies: a LISTED list with a reason per row (6).
- `?InvalidateScript` 0x000F36DE (2): examined in T5.
- The 2 singles: repaired in T5.
- `?beepState` 0x00235778 is set to `corr-verified` under D113 in T5, as a repair.
Limits: it misses a byte twin with no site and a wrong name no site reaches (14 rows today); a pass cannot prove a name true. M23's `symbols_pin.txt` exception closes in 4.2 T5 when the module lands.

# EVIDENCE

## docs/evidence/gen9/astra_cases/kb3c7/ev/docs/evidence/compiler_pin.md:1-1

docs/evidence/gen9/astra_cases/kb3c7/ev/docs/evidence/compiler_pin.md:1: - `?capacity@?$vector@USlot@LevelLoader@@V?$allocator@USlot@LevelLoader@@@std@@@std@@QBEIXZ` 0x00100618 (size 0x18, pin_size; caller correspondence, C0517): proto fold 0x005157FC of 2 publics (Slot, MapInfo), masked-equal to the MapInfo copy 0x0012CDE0 (y) and to this body (n): retail split the fold, so bytes do not pick the name; direct calls 2 from the bodies 0x00105679, 0x00105B62; the element stride (C0517) names the MapInfo instance (packet_8.4/held.md P3); the form of the Slot _Buy line 0x001030F8 under ### Hand pins (8.3 T10).

## docs/evidence/gen9/astra_cases/kb3c7/ev/config/retail/symbols_pin.txt:1-1

docs/evidence/gen9/astra_cases/kb3c7/ev/config/retail/symbols_pin.txt:1: 0x0012CDE0 func 0x18 ?capacity@?$vector@UMapInfo@TrolleyScreen@@V?$allocator@UMapInfo@TrolleyScreen@@@std@@@std@@QBEIXZ proto-pdb-public+fold-alias+callee-bytes disasm-verified

## docs/evidence/gen9/astra_cases/kb3c7/ev/config/pin_hand.txt:1-1

docs/evidence/gen9/astra_cases/kb3c7/ev/config/pin_hand.txt:1: 0x00100618	?capacity@?$vector@USlot@LevelLoader@@V?$allocator@USlot@LevelLoader@@@std@@@std@@QBEIXZ	func	proto-pdb-public+retail-disasm	evidence-found	compiler_pin.md:934 ### Hand pins (9.1 T4)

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
