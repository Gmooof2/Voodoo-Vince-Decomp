# Wall-thinker rows by recorded cause (7.5 T5)

Source: config/pool_notes.toml at be07559f9, every `["wall-thinker", ...]` entry (74 = pool_buckets.md:136 58 identical
+ :405 16 near). Class from the fixed list (R1250; x87 order, register choice, stack layout, merged tail, inlining,
rule wall, unknown), taken from the note's own words only; `unknown` where the note names no listed cause.
A row whose note names a barred lever (D78, D116, D117, D123) as the only route to 100 is `rule wall`.
Words: a short quote of the note that carries the class.

Counts: register choice 17, stack layout 14, rule wall 14, x87 order 11, unknown 10, inlining 6, merged tail 2 = 74.
Of the 10 unknown, 9 notes name an instruction schedule or block layout (lea/push hoist, store schedule, block
chaining, branch layout, pop placement), which the fixed list has no class for.

## rule wall (14)
- 0x000D69DF: "volatile g_swamp access cast on the first read (D116), 100 with it"
- 0x0006B425: "barred lever: volatile g_swamp cast (D116)"
- 0x001255DB: "barred lever: volatile g_swamp cast (D116) ... GetCamera test"
- 0x000D0973: "barred lever: volatile g_swamp cast (D116)"
- 0x000DC46C: "WALL compiler + D116 ... trial: WALL D116, match_one 95.4"
- 0x000AD679: "barred lever: dead __m128 _mm_setzero_ps() forcing and esp,-16 (D78)"
- 0x000D563B: "lever C fits but needs the guarded vector<ResourceBundle> copy ctor/dtor (4.3 T16 naming wall)"
- 0x000E13B7: "bytes+relocs equal (va_dis), objdiff 82.76: needs objdiff 100 (D123)"
- 0x000371D5: "100 with retail arity, declined (D78); needs an arity ruling"
- 0x000371F4: "same arity wall (WriteAsync 0x00037237)"
- 0x0007F27D: "retail inline-asm sqrt (rsqrtss/fcomip), D116 wall"
- 0x000D0C95: "trial: full plain draft 1622 vs 1609 B, no reload, WALL D116"
- 0x000D8682: "WALL D116 (two instances)"
- 0x000E6546: "opus: WALL D116; fable: WALL D116"

## register choice (17)
- 0x000C9AE6: "named local cannot pass as the call's eax"
- 0x000CA08B: "every order fix loses ebx to the cached 0"
- 0x0006D657: "zero register edi function-wide"
- 0x000B032F: "mov/test needs the handle reused before the next call; the only reusing form spills"
- 0x0013DD41: "coalescing vs cached 0"
- 0x000BD9A2: "SIB base/index order"
- 0x000B8EDE: "eax/ecx swapped function-wide"
- 0x000CD9FE: "ours keeps ls in esi, retail reloads _Myhead"
- 0x000D1A27: "+0x7 no push edi, zero stores and [m],0" (I150 lists it as a merged-tail hint; the note does not)
- 0x0013F331: "regalloc, retail spills min to the dead handle slot [ebp-4] and copies to ebx"
- 0x000614F6: "push ebx vs push esi: retail saves ebx only in case STATE_IDLE"
- 0x0007DE6D: "push esi vs push edi: retail saves esi only inside the if"
- 0x000DF42A: "6 byte accesses [ecx+ebx] vs retail [ebx+ecx]"
- 0x000EEACE: "lea edi (member) before lea esi (loc/rot), retail esi first"
- 0x0009CBA1: "cl builds a zero register (xor esi,esi) where retail pushes immediates"
- 0x0006A615: "regalloc (pManager spill slot)"
- 0x00136A17: "regalloc (eax vs ecx for carried object)"

## stack layout (14)
- 0x000C5257: "bit/child spill slots swapped; spill order follows allocator priority"
- 0x000C54D0: "six slot moves ... 4-byte frame diff"
- 0x000DF873: "slots follow address-taken order (c6b) plus x87 term +0x325"
- 0x000DE1FC: "frame from inlined by-value Apply temps"
- 0x0004AE71: "GetWorldRotation temp packing"
- 0x00137D6F: "slot order within sharing groups"
- 0x00034FE2: "frame 0x120 vs 0x110 (map insert temps)"
- 0x0008F1E9: "retail keeps Fetch's by-value temp in the dead arg slot [ebp+8]"
- 0x0010EB1A: "frame slot packing 0xf0 vs 0xe4 (rotation temp -0x84 vs -0x78) + esi/edi swap"
- 0x000ED493: "dir lands in vel's dead slot -0x18, retail and PDB in normal's -0xc"
- 0x0006AD77: "Set axis temp slot below the const float locals (retail -0x14 above)"
- 0x000D1C32: "dead samples/offset homes swapped 0x74/0x7C; slot choice ignores source form"
- 0x000A0470: "frame 0x3c vs 0x40: retail spills gate to [ebp-8], zero in ebx"
- 0x00064515: "retail keeps _node in dead param slot [ebp+8] across GetBoneIndex"

## x87 order (11)
- 0x0010A0EA: "schedule and spilled z product; x87 tie-breaks"
- 0x000DD4A5: "x87 tie-breaks: row 0 unmoved by order or scope"
- 0x000DDD76: "store order; ~350 probes; x87 tie-breaks"
- 0x000DE552: "x87 tie-breaks ... next: dead init of v6/v7 (C0399)"
- 0x0002E831: "texcoord.u fst stores hoisted above the 2nd pos copy (+0x511)"
- 0x0007FDA7: "newloc += v3 y/z fadd [mem] vs retail fld; fadd st(1)"
- 0x0006E30A: "y/z retail keeps fmod result on x87 (fcom; fst), ours stores/pops"
- 0x000D64A2: "mirror dot product y,x,z term order unreachable"
- 0x000ED200: "dot sum z,x,y unreachable (48 permutations)"
- 0x0006E12D: "retail keeps mn in memory [ebp+0xc] plus dead fld st(1);fstp st(2)"
- 0x00079EC5: "SetLocation arg order (z via eax around y fadd)"

## inlining (6)
- 0x00133F82: "cl keeps them [free Vector3 operators] out of line at /Ob2; __forceinline untried (D117)"
- 0x000DE0F6: "no 100 even with barred __forceinline (D117) ... WALL compiler"
- 0x00061379: "Quaternion(float,float,float) stays out of line (C0041)"
- 0x00132414: "retail inlines a Vector3 difference the PDB records no operator for"
- 0x000E6A70: "/O1 /Oy inlines SkullUI::RestartThrob 0x000E0E41 (retail calls it)"
- 0x0002A7C6: "vince-node subtraction out of line; this in ebx vs esi"

## merged tail (2)
- 0x0010F4FB: "retail keeps the first merged copy, ours the last"
- 0x0010F5BB: "same as 0x0010F4FB (block layout / tail merge)"

## unknown (10)
- 0x000DF5B7: "pop esi placement tied to the compare form"
- 0x0006F61F: "y=0 store across a call, lea/push schedule"
- 0x0006F7B1: "lea/push hoist; ~300 probes"
- 0x000573CD: "three-instruction schedule in the return copy"
- 0x001138D0: "block chaining; ~20 layouts"
- 0x000BA510: "false paths skip the handle dtor test ... address-taken handle loses its known zero at a call"
- 0x000DDC1E: "row[1]/row[2] store schedule tie at +0xDA"
- 0x000ED7EA: "branch layout, one jcc target +0x54 (jump threading through two known bools, C0400)"
- 0x000F3C8C: "lea esi,[ebp-0x38] one fmul earlier than retail"
- 0x000AF59D: "v store after the loop inc edi;cmp in retail, before in ours"
