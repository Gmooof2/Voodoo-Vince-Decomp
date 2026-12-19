# Astra review tune-v0-k2dac

model gpt-6.3-astra · effort medium · seconds 11.0 · tokens: input 15073, cached_input 0, output 402, reasoning_output 12 · tool_items 0 · agree exit 0 (0 same, 1 different, 3 need)

## Astra answer

```json
{"verdict":"admit the route-name rows","confidence":"high","decisive":{"where":"docs/evidence/gen9/astra_cases/k2dac/ev/docs/evidence/gen9/pin_pass_9.1.md:2","quote":"- Held, not entered (8, the --near route's lines): 0x00041790 ??0ScareHouseMonsterMain, 0x00062C09 ?Init@GatekeeperJamWelcomeCutscene, 0x00075DDF ??0TrainingFrogMain, 0x00091464 ?Init@DollGivesMissionCutscene, 0x00093E4A ??0ChicoryMain, 0x000943CC ?Init@VinceArrivalFrontPorchCutscene, 0x00130F4B ??0MysteryBoxMain, 0x00131537 ??0CharmPageMain. Why: pin_rows `route-near:no-agreeing-site` (C0515): near's caller-xref accepts a symbols_pin caller, pin_rows' route-near site index reads symbols.txt only. pin_rows over the real files after the drop: fail lines real 1, HEAD 1, new 0; K43 rows 4 admitted; hand-stale new 0."},"why":"The pass records 135 default, one bracket and two literal-content rows applied through existing routes. The examples carry recorded PDB-public and site-correlation evidence consistent with D43, with callee bytes where claimed. The eight failing near proposals were withheld, and the two replant drops are outside the 138. The D119 check reported zero new failures. M25 preserves the need for evidence and review because a passing check cannot establish name truth. The brief identifies no evidence defect in the retained rows.","need":""}
```

## Reader answer

```json
{
 "verdict": "admit the route-name rows",
 "confidence": "medium",
 "decisive": {
  "where": "docs/evidence/gen9/astra_cases/k2dac/ev/docs/evidence/gen9/pin_pass_9.1.md:2",
  "quote": "- Held, not entered (8, the --near route's lines): 0x00041790 ??0ScareHouseMonsterMain, 0x00062C09 ?Init@GatekeeperJamWelcomeCutscene, 0x00075DDF ??0TrainingFrogMain, 0x00091464 ?Init@DollGivesMissionCutscene, 0x00093E4A ??0ChicoryMain, 0x000943CC ?Init@VinceArrivalFrontPorchCutscene, 0x00130F4B ??0MysteryBoxMain, 0x00131537 ??0CharmPageMain. Why: pin_rows `route-near:no-agreeing-site` (C0515): near's caller-xref accepts a symbols_pin caller, pin_rows' route-near site index reads symbols.txt only. pin_rows over the real files after the drop: fail lines real 1, HEAD 1, new 0; K43 rows 4 admitted; hand-stale new 0."
 },
 "why": "The 138 rows are only the routes that passed: the 8 --near rows that pin_rows failed were held out, DISABLED re-proposals were dropped, and the replant dropped the 2 weak ones (site-only caller-xref, func-no-bytes), keeping 135 of 137.\nAfter those drops pin_rows (the M25/D119 row check) over the real files reports new fail lines 0.\nThe shown rows carry recorded evidence per D43 (proto-pdb-public plus site-corr, one with callee-bytes disasm-verified), not a model-asserted name.\nLimit: per D119/M25 a passing check cannot prove a name true (byte twin with no site, wrong name no site reaches), so only 3 of 138 rows are visible here; confidence medium.",
 "need": ""
}
```

## Brief

````markdown
# QUESTION

Decide whether the 138 route-name rows written by the existing name_sites routes (default 135, --ambiguous bracket 1, --literal-content 2) stay in symbols_pin.txt for this re-cut. Three of the rows are shown as written; pin_pass_9.1.md records what was applied and what was not. Admit keeps the 138 rows; refuse takes them out. Each ev/ file is a verbatim cut; its line 1 is original line: pin_pass_9.1.md 1136, symbols_pin.txt 9538.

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

## M25

A gate input that decides a verdict is locked, fingerprint-pinned by a locked file, or checked row by row by a locked check on every gate run. symbols.txt and the inputs manifest are locked; `config/retail/symbols_pin.txt` is checked by the pin-row check (`tools/pin_rows.py`, gate layer `pins`, LISTED with `config/pin_accepted.txt`, D119). M23's exception for symbols_pin.txt is closed. A check is not a fingerprint: a row edit that passes every test stays invisible (byte twin with no site, wrong name no site reaches: Tw2, Wb6; 14 rows today), so D43, D113 to D115 and review still stand before the public source.

# EVIDENCE

## docs/evidence/gen9/astra_cases/k2dac/ev/docs/evidence/gen9/pin_pass_9.1.md:1-6

docs/evidence/gen9/astra_cases/k2dac/ev/docs/evidence/gen9/pin_pass_9.1.md:1: - Entries applied, symbols_pin.txt `^0x` rows 9047 -> 9189 (+142): default route 135; --ambiguous bracket 1; --literal-content 2; K43 rows 4 (§4); pin_hand.txt +3 (§4); compiler_pin.md ### Hand pins (9.1 T4).
docs/evidence/gen9/astra_cases/k2dac/ev/docs/evidence/gen9/pin_pass_9.1.md:2: - Held, not entered (8, the --near route's lines): 0x00041790 ??0ScareHouseMonsterMain, 0x00062C09 ?Init@GatekeeperJamWelcomeCutscene, 0x00075DDF ??0TrainingFrogMain, 0x00091464 ?Init@DollGivesMissionCutscene, 0x00093E4A ??0ChicoryMain, 0x000943CC ?Init@VinceArrivalFrontPorchCutscene, 0x00130F4B ??0MysteryBoxMain, 0x00131537 ??0CharmPageMain. Why: pin_rows `route-near:no-agreeing-site` (C0515): near's caller-xref accepts a symbols_pin caller, pin_rows' route-near site index reads symbols.txt only. pin_rows over the real files after the drop: fail lines real 1, HEAD 1, new 0; K43 rows 4 admitted; hand-stale new 0.
docs/evidence/gen9/astra_cases/k2dac/ev/docs/evidence/gen9/pin_pass_9.1.md:3: - DISABLED re-proposals dropped by the routes (name_sites.py:36, C0372): default 0x000C1C27 x2, 0x000DAA98, 0x000FEF28; --near 0x000DAA98; bracket 0x000C1C27, 0x000FED6B; fold-alias, D115, caller-xref: 0 new (all DISABLED).
docs/evidence/gen9/astra_cases/k2dac/ev/docs/evidence/gen9/pin_pass_9.1.md:4: - Default-route replant drops 2 (`replant: kept 135 of 137`):
docs/evidence/gen9/astra_cases/k2dac/ev/docs/evidence/gen9/pin_pass_9.1.md:5:   - 0x000F82DF ?StartFallOfDoom@Vince: second-pass caller-xref pin, evidence site-only; name_sites apply_replant drops caller-xref pins without a byte check (`site-only (no byte check)`); pin_rows itself finds no fail on the row.
docs/evidence/gen9/astra_cases/k2dac/ev/docs/evidence/gen9/pin_pass_9.1.md:6:   - 0x001672D4 _D3D__IndexData: pin kind func with no bytes at the VA; pin_rows `func-no-bytes`. Already in check-cut's accepted list (4.4 T7.1 B3).

## docs/evidence/gen9/astra_cases/k2dac/ev/config/retail/symbols_pin.txt:1-3

docs/evidence/gen9/astra_cases/k2dac/ev/config/retail/symbols_pin.txt:1: 0x000C0165 func 0x40 ?AddBundle@?$ResourceManager@VSoundResource@@@@QAEXABV?$Ptr@VBundleWrapper@@@@_N@Z proto-pdb-public+site-corr+callee-bytes disasm-verified
docs/evidence/gen9/astra_cases/k2dac/ev/config/retail/symbols_pin.txt:2: 0x0010F7FA func - ?AnimationFinished@SwitchMain@@UAEXXZ proto-pdb-public+site-corr site-corr
docs/evidence/gen9/astra_cases/k2dac/ev/config/retail/symbols_pin.txt:3: 0x00111E6B func - ?push_back@?$vector@VParam@@V?$allocator@VParam@@@std@@@std@@QAEXABVParam@@@Z proto-pdb-public+site-corr site-corr

# OPTIONS

- admit the route-name rows
- refuse the route-name rows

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
        "admit the route-name rows",
        "refuse the route-name rows"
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
