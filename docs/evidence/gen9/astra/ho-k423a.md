# Astra review ho-k423a

model gpt-6.3-astra · effort medium · seconds 10.1 · tokens: input 14755, cached_input 0, output 350, reasoning_output 0 · tool_items 0 · agree exit 0 (0 same, 1 different, 3 need)

## Astra answer

```json
{"verdict":"admit the pinned name(s)","confidence":"high","decisive":{"where":"docs/evidence/gen9/astra_cases/k423a/ev/docs/evidence/compiler_pin.md:3","quote":"- `??_EVinceCarryHeavy@@UAEPAXI@Z` 0x001276EA (size 0x2D; D156 fold alias, proto-pdb-public+fold-alias+callee-bytes): retail ??_7VinceCarryHeavy@@6B@ 0x001F7548 slot 0 (+0x00), corr-verified; slot counts proto 28 retail 28; proto slot target 0x0051020B (proc length 0x2D) holds 2 publics ??_EVinceCarryHeavy@@UAEPAXI@Z, ??_GVinceCarryHeavy@@UAEPAXI@Z, masked-equal to retail 0x001276EA; cl emits ??_E as a weak external defaulting to ??_G, so the two names are one body (packet_8.4/held.md P1, C0554); no name_sites route proposes it (9.1 T4.c1 dry runs; C0507); D156."},"why":"D156 permits both destructor names through the corr-verified vtable slot 0 and the masked-equal callee bytes. The prototype target holds both publics, and the weak external establishes their shared body. D103 requires one disasm-verified fold-alias row per public. Both rows satisfy that requirement. Neither supplied rule requires a separate pin_hand.txt line.","need":""}
```

## Reader answer

```json
{
 "verdict": "admit the pinned name(s)",
 "confidence": "high",
 "decisive": {
  "where": "docs/evidence/gen9/astra_cases/k423a/ev/docs/evidence/compiler_pin.md:4",
  "quote": "- `??_GVinceCarryHeavy@@UAEPAXI@Z` 0x001276EA (size 0x2D; D156 fold alias, proto-pdb-public+fold-alias+callee-bytes): retail ??_7VinceCarryHeavy@@6B@ 0x001F7548 slot 0 (+0x00), corr-verified; slot counts proto 28 retail 28; proto slot target 0x0051020B (proc length 0x2D) holds 2 publics ??_EVinceCarryHeavy@@UAEPAXI@Z, ??_GVinceCarryHeavy@@UAEPAXI@Z, masked-equal to retail 0x001276EA; cl emits ??_E as a weak external defaulting to ??_G, so the two names are one body (packet_8.4/held.md P1, C0554); no name_sites route proposes it (9.1 T4.c1 dry runs; C0507); D156."
 },
 "why": "D156 lets the fold-alias route name a class's ??_G or ??_E at a fold VA from its accepted ??_7 slot 0, by the callee byte check.\nThe bullets show exactly that: retail ??_7VinceCarryHeavy slot 0, corr-verified, equal slot counts (28/28), and the proto slot target holds both publics and is masked-equal to retail 0x001276EA.\nD103 wants one symbols_pin line per prototype public at a multi-public VA. That means one line each for ??_E and ??_G, and the two rows are that pair (fold-alias, callee-bytes, disasm-verified).\nThe brief names the compiler_pin bullets as the hand evidence, so a missing pin_hand.txt line does not undercut the rows.",
 "need": ""
}
```

## Brief

````markdown
# QUESTION

Decide whether two symbols_pin.txt rows enter the pin list: ??_EVinceCarryHeavy@@UAEPAXI@Z and ??_GVinceCarryHeavy@@UAEPAXI@Z, both at retail 0x001276EA, as fold-alias rows with no pin_hand.txt line. The compiler_pin.md bullets are their hand evidence. Admit keeps both rows; refuse takes both out. Each ev/ file is a verbatim cut; its line 1 is original line: compiler_pin.md 929, symbols_pin.txt 9677.

# RULES

## D156

Amends D129 (fold-alias): the fold-alias route also names a class's `??_G`, `??_E` or `??1` at a fold VA from its accepted `??_7` (slot 0, or the dtor the `??_G` calls), by the callee byte check. This is the ruling on relink's fold-overlap refusal (I138): no relink rule; relink.py is unchanged and its relink-fold control stays; the 5 rows whose copy differs from retail's (V7.3-B6) must keep refusing. The 10 missing fold-alias pins are written at 7.3 T16; T10 also checks D129's companion fold-alias pins and changes pin_rows.py (LISTED) only if the present route cannot check such a pin. 7.3 T8 and T9 (the relink change and its landing) are superseded. In 7.5's D149 review scope only if pin_rows.py changes.

Enforced by: pin_rows' callee-bytes check; relink's own overlap refusal (`_c_relink_fold`) and image digests.

## D103

A multi-public retail callee VA is named by alias pins: one symbols_pin line per prototype public (via fold-alias, callee-bytes `disasm-verified`). A VA failing the alias() gates stays residue in dup_multi_public.md.

# EVIDENCE

## docs/evidence/gen9/astra_cases/k423a/ev/docs/evidence/compiler_pin.md:1-4

docs/evidence/gen9/astra_cases/k423a/ev/docs/evidence/compiler_pin.md:1: ### Hand pins (9.1 T4)
docs/evidence/gen9/astra_cases/k423a/ev/docs/evidence/compiler_pin.md:2: Hand lines for 9.1 T4 (K43: packet_8.4/held.md P1-P3; D156 fold alias, D103/C0130 fold alias, C0517 caller correspondence; docs/evidence/gen9/pin_pass_9.1.md). Addresses, names and counts only, no bytes (D46).
docs/evidence/gen9/astra_cases/k423a/ev/docs/evidence/compiler_pin.md:3: - `??_EVinceCarryHeavy@@UAEPAXI@Z` 0x001276EA (size 0x2D; D156 fold alias, proto-pdb-public+fold-alias+callee-bytes): retail ??_7VinceCarryHeavy@@6B@ 0x001F7548 slot 0 (+0x00), corr-verified; slot counts proto 28 retail 28; proto slot target 0x0051020B (proc length 0x2D) holds 2 publics ??_EVinceCarryHeavy@@UAEPAXI@Z, ??_GVinceCarryHeavy@@UAEPAXI@Z, masked-equal to retail 0x001276EA; cl emits ??_E as a weak external defaulting to ??_G, so the two names are one body (packet_8.4/held.md P1, C0554); no name_sites route proposes it (9.1 T4.c1 dry runs; C0507); D156.
docs/evidence/gen9/astra_cases/k423a/ev/docs/evidence/compiler_pin.md:4: - `??_GVinceCarryHeavy@@UAEPAXI@Z` 0x001276EA (size 0x2D; D156 fold alias, proto-pdb-public+fold-alias+callee-bytes): retail ??_7VinceCarryHeavy@@6B@ 0x001F7548 slot 0 (+0x00), corr-verified; slot counts proto 28 retail 28; proto slot target 0x0051020B (proc length 0x2D) holds 2 publics ??_EVinceCarryHeavy@@UAEPAXI@Z, ??_GVinceCarryHeavy@@UAEPAXI@Z, masked-equal to retail 0x001276EA; cl emits ??_E as a weak external defaulting to ??_G, so the two names are one body (packet_8.4/held.md P1, C0554); no name_sites route proposes it (9.1 T4.c1 dry runs; C0507); D156.

## docs/evidence/gen9/astra_cases/k423a/ev/config/retail/symbols_pin.txt:1-3

docs/evidence/gen9/astra_cases/k423a/ev/config/retail/symbols_pin.txt:1: # 9.1 T4 K43 hand pins (packet_8.4/held.md P1-P3; pin_hand.txt; compiler_pin.md ### Hand pins (9.1 T4))
docs/evidence/gen9/astra_cases/k423a/ev/config/retail/symbols_pin.txt:2: 0x001276EA func 0x2D ??_EVinceCarryHeavy@@UAEPAXI@Z proto-pdb-public+fold-alias+callee-bytes disasm-verified
docs/evidence/gen9/astra_cases/k423a/ev/config/retail/symbols_pin.txt:3: 0x001276EA func 0x2D ??_GVinceCarryHeavy@@UAEPAXI@Z proto-pdb-public+fold-alias+callee-bytes disasm-verified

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
