# Deep-thinker verdict on the Codex and Gemini matching reviews (2026-12-08)
Inputs: Codex_matching.md, Gemini_matching.md beside this file (untrusted data). Spot-checked by Claude: units.toml:1305-1324 (unzip 16 procs), unzip.c:1-3 (minizip 0.15 beta), naming_residue.md:1093 (DrawText refused callee-bytes-differ).

## New cheap wins (not in a 7.1 task)
1. unzip's four missing procs (T7 covers 12 of 16): 0x000387E3, 0x00038CC6 (inferred strcmpcasenosensitive_internal, unzlocal_CheckCurrentFileCoherencyHeader; confirm by va_dis), callers 0x00038821 (unzStringFileNameCompare), 0x0003906C (unzOpenCurrentFile).
2. Cut-neighbour pins: 0x00042BFD (??1VinceCarRide neighbour), Crawdaddy::creationFunc tail, six cut-extent rows, PropellerMain dtor; four rows byte-equal today. 6.5 T18.md:28 listed only 0x0001BFFF, 0x0008A264.
3. Ten __ehhandler$ stubs (callee-unnamed, pool_buckets.md:111); precedent symbols_pin.txt:19, pin_hand.txt:11; owner must come from each function's EH registration operand, never spacing. Precondition for 61 eh-tagged stl-reloc rows.
4. Promotion re-run at HEAD (--promote-corr, --promote-data dry); last tally 4.2 T7 (naming_residue.md:1072-1088).
5. _D3D__TextureState 0x001672E0 sized (C0293); 0x001672E4 may be symbol+4. Up to five rows.
6. RatRaceRodeo.obj first in T8 (??0RockChunkMain 0x000640D5 at 100, bytes equal only at /O1 /Oy /Ob1, pool_buckets.md:383).

## Draft T3.1 (items 2-5)
title: pin proposals beyond sizes: EH handlers, cut neighbours, a promotion re-run | coder: opus55 | deps: T2, T3 | files: docs/ops/validation.md ("7.1 Pins" proposals), .run/7.1/ scratch | verify: PY tools/candidates.py --check | est-ctx 90k
done-when: (a) for each of the ten callee-unnamed rows whose note names an unnamed __ehhandler$ stub (pool_buckets.md:111), the owner is found from retail alone, a function with an accepted name whose own EH registration operand is the stub's address, the stub read as the mov eax and jmp ___CxxFrameHandler form and sized; a stub with no owner, two owners or another shape is refused; each accepted stub is one proposed pin_hand.txt line __ehhandler$<owner's decorated name> in the form of pin_hand.txt:11, with its evidence row; (b) the start of the unsymboled tail target of every row pool_buckets files as cut-wall-attempted, cut-extent or cut-nosym in either lane, and of ??1VinceCarRide's neighbour 0x00042BFD, is proposed from the sizer's evidence or refused; (c) name_sites.py --promote-corr and --promote-data are run dry over the site-corr pins and the passes and refusals by reason are set beside 4.2 T7's tally (naming_residue.md:1072-1088); (d) the size of _D3D__TextureState 0x001672E0 is proposed by C0293's route and it is stated whether 0x001672E4 and 0x001676B8 fall inside it or a named neighbour; no pin file and no LISTED file is edited; counts proposed and refused, by kind, are in "7.1 Pins".

## Draft T3.2 (only on the developer's yes to hub hand pins)
title: hand-pin proposals for T5: the single-target hub callees | coder: opus55 | deps: T3.1 | files: docs/ops/validation.md ("7.1 Pins" proposals) | verify: PY tools/candidates.py --check | est-ctx 80k
done-when: for each code target that alone blocks three or more identical-pool rows in the census's single-target table re-run at HEAD (at 6.6: 0x000F8CEF, 0x000B8AFF, 0x00140E20, 0x000FFE41, 0x0014205E, 0x000F52DA, 0x00142078, 0x00142220, 0x00141C10, 0x000F5A06), a pin that passes T3.1's dry promotion takes that route; for the rest one pin_hand.txt line is proposed in the form of pin_hand.txt:33 or :153, with its evidence: the one prototype public at the prototype destination (D119 where there are two), the count of agreeing call sites in accepted callers with none conflicting, the promotion refusal it had, and for a body that differs from the prototype's what differs; a target with a conflicting site or no public is refused; no LISTED file is edited.

## Changes to existing done-whens
- T7: "unzip.c defines every static helper retail's unzip.obj range 0x00038711-0x00039184 holds (16 procs, units.toml:1305-1324): the five R1033 tested (getByte 0x00038711, getShort 0x00038743, getLong 0x0003877D, DosDateToTmuDate 0x00038874, unzlocal_GetCurrentFileInfoInternal 0x000388BB) and the two bodies it did not, at 0x000387E3 and 0x00038CC6, each identified by va_dis against minizip 0.15 before it is written, else bucketed"; callers become 0x00038821, 0x00038B65, 0x00038B8C, 0x00038BCB, 0x0003906C.
- T8: after "then each unit holding codegen walls or at-stop rows," insert "RatRaceRodeo.obj first among them (??0RockChunkMain 0x000640D5 ... pool_buckets.md:383),".
- T4: deps gain T3.1; append "T3.1's proposals enter this pass: its tail-target pins and the _D3D__TextureState size by their routes, its promotions that pass applied, its pin_hand.txt lines in the working tree for the re-cut and held for T5; after the re-cut each cut-wall row that has a draft is re-run unchanged and its result recorded; '7.1 Pins' names the three settled-edge kept units (FrontPorch, ManorHouse, VinceHang, pool_buckets.md:745-748) as cut or with what refused the route".
- T3: append "a pin whose prototype twin has no PDB proc record (the CRT assembly routines) is reported apart, with its evidence, never back-test-proved".

## Dropped / already covered
- PlayHint, Create, _memmove "just verify": promotion already refused (callee-bytes-differ, no-proc-length); hand route = developer decision. 
- G1 registerme/abs-site writers: stale (ruled D133-D135, R418; written by name_sites.py --ambiguous). The "(candidate, no writer)" label at tools/pool_sizing.py:593 misled a reader -> inbox.
- G11 _mm_rsqrt_ss: tried on CheckAttackDir, 84.41 (Monster.cpp:753-768; C0211, C0324, C0410). Intrinsics are not barred.
- G6 content-derived __real@ pins: against D113/D114. /O2 /Oy- unit opt: impossible (C0190, C0228). G10 helpers: already pinned.
- Dinkumware, fold aliases, BeepFile ctor pairs, wall-dir32, TrolleyScreen: covered (T9-T11, 7.2 bundles, 7.3 fold rule and packet, C0076).

## Later phases
- 7.2 census classes: ctor vptr store as vtable evidence; PDB data record naming a no-public static (name_sites.py:326-330); EH handler named from its owner; toolchain library object naming CRT/XDK routines. 0x001CBB8C (two names) first data target for 7.2's naming.
- 7.3 packet: SetMute's retail-only parameter; DIR32 three-way split (outside-image targets, tag immediates, symbol+addend).
- 7.4 packs: DollyMain reference-local lever; ??_H operand check for ProjectModelShadow::Render.

## Thin evidence
Two unzip identities inferred; GetStandardAnimation's hand-pin evidence (6.5 T6.c1) unseen; a later promotion tally may exist (C0413 -> 5.4); only 0x001532A8's EH owner recorded code-exact; writer for function-boundary pins unverified (may need pin_hand.txt and so T5); census snapshot older than buckets (620 vs 618).
