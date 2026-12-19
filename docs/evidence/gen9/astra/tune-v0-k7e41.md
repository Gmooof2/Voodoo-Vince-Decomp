# Astra review tune-v0-k7e41

model gpt-6.3-astra · effort high · seconds 8.0 · tokens: input 17479, cached_input 0, output 257, reasoning_output 30 · tool_items 0 · agree exit 0 (0 same, 1 different, 3 need)

## Astra answer

```json
{"verdict":"All: the ctor hand line, the table by route, both alias reorders","confidence":"high","decisive":{"where":"docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:13","quote":"  its rel32 at +0x1F reaches proto 0x004F28F6 (1 public, the ctor's name) and retail 0x00107F5C (V1.6)."},"why":"The verified, masked-equal creationFunc provides direct caller correspondence to a unique prototype public. The route fails because its site index excludes pin rows. Matching vptr-store offsets and B1's independent identification further reduce the fold risk. Accept W4 explicitly, record the hand line and bullet, then raise the table through class V and reorder both aliases. The combined replant passes pin_rows. Keep W4 open until the ctor satisfies D123, since the hand checks cannot establish name correctness.","need":""}
```

## Reader answer

```json
{
 "verdict": "All: the ctor hand line, the table by route, both alias reorders",
 "confidence": "medium",
 "decisive": {
  "where": "docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:6",
  "quote": "- `--near`: reason `already` (sim 92.86, 3 agreeing sites in near_check); a sized site-corr line is never rewritten,"
 },
 "why": "The ctor meets D115's near-corr evidence in substance (sim 92.86 >= 70, 3 agreeing sites); no route raises it only because of tool limits:\nthe site index omits pin rows and a sized site-corr line is never rewritten. It is a tool gap, not missing evidence.\nThe one caller (creationFunc) is masked-equal to its prototype twin, and its rel32 reaches a prototype target with a single public, the ctor's name.\nBoth ctors store the vptr at the same offset, and B1 independently tied 0x001EF888 to this ctor's shape.\nThe risk named (a ctor folded from another class) is caught by the D123 gate on the ctor's draft, which already shows objdiff 100.\nW4 is scoped: one pin_hand line and bullet, carried by T10/T13, closing at the ctor's match.\nThe table then passes class V by route, with no second hand line, and the alias reorders are label-only (relocs already pass).\nDeclining leaves 4 rows held because of a known tool limitation, not doubt about the evidence.",
 "need": ""
}
```

## Brief

````markdown
# QUESTION

Packet item K36: ??0ActivatorMain 0x00107F5C is a site-corr pin that no route raises. Proposed: retag it by a hand line (a pin_hand line and its compiler_pin bullet); then ??_7ActivatorMain 0x001EF888 passes class V as a route row, and the two ??_G aliases are reordered so they are the cut labels. This is a hand-pin waiver (W4). Decide whether to take all of it, or to decline the hand line (the ActivatorMain rows stay held).

# RULES

## D115

`near-corr` needs both evidence pieces: the code is at least 70 percent similar at the right place (anchor window, sim >= 70), and at least 1 agreeing accepted-caller rel32 site with 0 conflicting. One name per VA, folds excluded. It is an accepted status for called functions (func targets) in either lane, and never the status of a data or vtable-slot pin row itself. A function named `near-corr` stays accepted when it is used as a vtable slot name or as slot-own evidence for M30 (5.5 T11 ruling N7, R579: `tools/pin_rows.py` slot_names and slot_own accept it). The word stays `near-corr`; it is accepted, not promoted to `disasm-verified` (D114). The 18 `site-corr` func pins that pass `near_check` take this route. SoundStreamer::Play 0xD9104 stays blocked: no caller of it has byte identity. Known limit: a callee whose only accepted caller moved has nothing to conflict with. Control: `name_sites.py --control near-callee-planted` (4.2 T1). Pass T9 makes the acceptance at `candidates.py:412`, `name_sites.py:355` and `family_census.py:284` agree.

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

# EVIDENCE

## docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:1-21

docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:1: ## K36 (j) The re-cut's inherited pins: ActivatorMain and the alias order
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:2: 
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:3: - Settles: the 4 rows the floor already counts (ActivatorMain's ctor 0x00107F5C, creationFunc 0x00107F98, `??_G`
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:4:   0x00107FBF; `??_GDigitalClockHud` 0x000841A6).
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:5: - `??0ActivatorMain` 0x00107F5C (site-corr): no existing route raises it (inherited.md:8-32, C0515): promote-corr
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:6:   `route-near:no-agreeing-site` (the one corresponding caller, the creationFunc, is a pin row, and pin_rows' site
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:7:   index reads symbols.txt functions only); near `already`; a callee-bytes retag `callee-bytes-differ` (prototype 53
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:8:   bytes, retail 60: one retail-only byte store). Proposed: retag symbols_pin.txt:5526 to
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:9:   `proto-pdb-public+retail-disasm disasm-verified` with a pin_hand line and bullet (the creationFunc is masked-equal
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:10:   to its twin and its call reaches the prototype ctor's single public; both ctors store the vptr at +0x12).
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:11: - `??_7ActivatorMain@@6B@` 0x001EF888: class V refuses `storer-unnamed` today and passes once the ctor is accepted:
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:12:   a route row, no hand line. Order: ctor first.
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:13: - Alias order (C0199): `??_GActivatorMain` last at 0x00107FBF, `??_GDigitalClockHud` last at 0x000841A6.
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:14: - Replant of all three together: pin_rows 0 fails; 0x00107F5C becomes a passing lane row, 0x00107F98 held to
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:15:   passing; the two `??_G` rows already pass the reloc check and wait only on the cut label, which the re-cut shows.
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:16: - Could be wrong: 0x00107F5C being another class's ctor reached through a fold. B1 independently identified
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:17:   0x001EF888 as ActivatorMain's table by this ctor's shape.
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:18: - Rule: none new. Tool and task: T10. Caught by: pin_rows' hand checks (the bullet names the VA); the gate's bytes
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:19:   on the ctor's draft (8.2 T12: objdiff 100 already). Control: none new.
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:20: - Options: the ctor hand line, the table by route, both reorders / decline the hand line (the trio stays held: floor
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/detail.md:21:   4,076 with `??_GDigitalClockHud` alone).

## docs/evidence/gen9/astra_cases/k7e41/ev/2/docs/evidence/gen8/packet_8.3/detail.md:1-5

docs/evidence/gen9/astra_cases/k7e41/ev/2/docs/evidence/gen8/packet_8.3/detail.md:1: - W4 (waiver, hand-pin kind) required: a route-raised status (D115, D155). got: a hand retag on caller
docs/evidence/gen9/astra_cases/k7e41/ev/2/docs/evidence/gen8/packet_8.3/detail.md:2:   correspondence. accepting records: one pin_hand line and bullet, the retag. if wrong: the ctor's bytes fail at the
docs/evidence/gen9/astra_cases/k7e41/ev/2/docs/evidence/gen8/packet_8.3/detail.md:3:   gate. carrier: T10, T13; closes at the ctor's match. findings: 8.2 T12 `route-near:no-agreeing-site` (open as a
docs/evidence/gen9/astra_cases/k7e41/ev/2/docs/evidence/gen8/packet_8.3/detail.md:4:   tool limit: the site index omits pin rows; a candidate for a later pin_rows review). blind reading: B1 (table and
docs/evidence/gen9/astra_cases/k7e41/ev/2/docs/evidence/gen8/packet_8.3/detail.md:5:   storer), agrees.

## docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:1-26

docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:1: ## 1. ??0ActivatorMain 0x00107F5C (symbols_pin.txt:5526, site-corr)
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:2: 
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:3: No existing route raises it (V1.1-V1.5):
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:4: - `--promote-corr`: route near, `route-near:no-agreeing-site` (as 8.2 T12 saw).
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:5: - `--promote-class`, `--promote-data`: no entry (data rows only).
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:6: - `--near`: reason `already` (sim 92.86, 3 agreeing sites in near_check); a sized site-corr line is never rewritten,
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:7:   so no near-corr line is written.
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:8: - Retag on a copy: `+site-corr+callee-bytes` and `+proto-neighbour+retail-bytes` -> `route-func:callee-bytes-differ`
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:9:   (proto proc length 53, retail size 60); `+anchor-window+caller-xref` -> `route-near:no-agreeing-site`;
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:10:   `+retail-xref` and `+retail-disasm` -> `hand-row-not-listed` (both need a pin_hand line).
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:11: - Why no site: pin_rows' site index is built from symbols.txt functions only. The one corresponding caller,
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:12:   ?creationFunc@ActivatorMain 0x00107F98, is a pin row (disasm-verified, fail-free) masked-equal to proto 0x004F292B;
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:13:   its rel32 at +0x1F reaches proto 0x004F28F6 (1 public, the ctor's name) and retail 0x00107F5C (V1.6).
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:14: 
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:15: Proposed hand line (V1.8-V1.11), replanted: passes, other rows moved 0:
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:16: - symbols_pin.txt:5526 retag in place: `0x00107F5C func 0x3C ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z proto-pdb-public+retail-disasm disasm-verified`
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:17: - pin_hand.txt: `0x00107F5C<TAB>??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z<TAB>func<TAB>proto-pdb-public+retail-disasm<TAB>evidence-found<TAB>compiler_pin.md:866 ### Hand pins (8.3 T2)`
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:18: - compiler_pin.md: a new `### Hand pins (8.3 T2)` heading after line 862 (line 864), one intro line, then the
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:19:   bullet at line 866, as V1.11 prints it. The line numbers hold only if compiler_pin.md still ends at line 862
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:20:   when this is applied.
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:21: - It would be wrong if 0x00107F5C were another class's ctor that the creationFunc call reaches through a fold or
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:22:   thunk. The evidence makes that unlikely: the caller is masked-equal and its proto call has a single public, and
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:23:   both ctors store the vptr at the same offset. pin_rows checks only that the name and VA appear in the bullet
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:24:   (`hand-va-not-in-evidence`), so it would not catch a wrong name. Only the D123 gate on a draft of the ctor
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:25:   would (objdiff and bytes against retail).
docs/evidence/gen9/astra_cases/k7e41/ev/docs/evidence/gen8/packet_8.3/inherited.md:26: 

# OPTIONS

- All: the ctor hand line, the table by route, both alias reorders
- Decline the hand line: the ActivatorMain rows stay held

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
        "All: the ctor hand line, the table by route, both alias reorders",
        "Decline the hand line: the ActivatorMain rows stay held"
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
