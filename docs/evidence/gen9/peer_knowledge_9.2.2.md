# Peer MSVC 7.1 knowledge vs our cookbook, with probe reproductions (9.2.2 T2)

Phase 9.2.2 T2.c1, 2026-12-18. Toolchain under test: cl 13.10 (our pinned msvc71), each row's own unit flags.

Sources (paraphrased; dates are the sources' last commits as reported):
- (a) kirklandsig/halo2-decompiled `docs/C2_ORDER_RULES.md` (H-C, 2026-12-13) and `docs/MATCHING_WITH_LANES.md`
  (H-L, 2026-11-19, 13.10.3077 /GL); shohamc1/rbr `AGENTS.md` + `analysis/notes.md` (R, PC, 2026-11-22);
  jdhinman/jade-empire-decomp `CONTRIBUTING.md` (J, 2026-11-27); danpowell88/rvs-decomp-toolchain README (V,
  toolchain identity only). Read 2026-12-18 by retriever-web hand-backs (no report file).
- (b) decompathon-xbox WORKBENCH, items D1-D46: report R9.2.2-003 (source date there).
- (c) jsrf MATCHING_GUIDE MG1-137 and LESSONS LS1-11: report R9.2.2-005 (source date there).

D132 note: every source was read through retriever-web paraphrase only; no peer repository was cloned or run, no
peer code or text was copied; the forms below are our own source forms on our own rows.

Classes: `known Cnnnn` (an entry states the same; `partial` = covers part), `new` (no entry found by the greps run;
not exhaustive), `contradicted Cnnnn` (our entry says otherwise), `n/a` (process, policy, SSE, PC-only or flags).
Classification method: grep of cookbook/INDEX.md and entry bodies (T2 scratch); "known"/"contradicted" counts are a
floor, "new" a ceiling.

## Source (a): halo2-decompiled C2/LANES docs, rbr notes, jade-empire, rvs-toolchain

- H-C1 | commutative ADD/MUL operands sorted by rank, highest first | new
- H-C2 | symbol ids from first appearance in IL, not declaration | known C0399 (x87 product order follows first definition)
- H-C3 | member first named inside inlined helper gets late id | new
- H-C4 | early initializer read later gets early id | new
- H-C5 | variable ids allocated in chunks of 32 | new
- H-C6 | float load class from address symbol id (offset-0 pointer id&7) | new
- H-C7 | temp ids shift 0x20 with IL size, 1-3 with expr count | new
- H-C8 | address CSE'd earlier gets lower id; early pointer naming | new
- H-C9 | product: higher-ranked operand loads first; sum of products order | known C0141 (partial: sibling add order is pair-local)
- H-C10 | decl order, spelling, = vs +=, naming pointer change ids | known C0548 (partial: decl order inert for slots)
- H-C11 | members in shared inline helper not steerable per caller | new
- H-C12 | colouring tie: earliest definition coloured first; decl swap no effect | known C0399 + C0548 (partial)
- H-C13 | integer candidates: ids do not break colouring ties | new
- H-C14 | each IL reference to stack object counts 1, no loop weighting | new (near C0054: refs drive slot layout)
- H-C15 | frame packing: size ascending, then reference count descending | new (near C0054, C0480 liveness)
- H-C16 | object joins most recent non-interfering slot, else new slot | known C0214 (partial: slot shared at lifetime end)
- H-C17 | interference recorded one-sided at definition points | new
- H-C18 | frames <=0x80 keep creation order; larger sort by density | new
- H-C19 | slot pair flips only if object joins a different slot | new
- H-C20..24 | per-function forced-decision scores (halo-specific) | n/a
- H-L1..15 | process (scoring, lanes, metrics, caching, scripts) | n/a
- H-L16 | reference bound to local stops folding (reference barrier) | known C0335, C0354, C0480
- H-L17 | separating 4-byte key sub-expressions avoids folded shift chain | new
- H-L18 | SSE intrinsic operand order picks dest reg | n/a (SSE intrinsic)
- H-L19 | named local keeps pointer chain in one register | new (near C0191, C0480)
- H-L20 | named local stops two inlined lookups merging | new
- H-L21 | folding rule does not stop strength reduction of loop counter | new (C0484 covers strength reduction; body unread)
- H-L22 | callee-saved regs by weighted use count, order esi edi ebx ebp | known C0545 (web weight; partial)
- H-L23 | redundant loop guard emits no code but changes reg assignment | new: reproduced, banked C0581
- H-L24 | scratch regs eax ecx edx rotate skipping busy ones | new
- H-L25 | trivial accessor/setter shifts scratch rotation, no code | new
- H-L26 | XMM lowest free reg; _mm_set_ss constant; decl order of XMM consts | n/a (SSE)
- H-L27 | 4-byte stack cells at bottom, aggregates by size; {} blocks share/split | new (near C0214)
- H-L28 | one-byte struct via inline member as aggregate; spills reuse dead params | known C0487 (partial: spill into dead param slot)
- H-L29 | member addr then read; dec in place via ref local; fdivr+fmulp named reciprocal | new
- H-L30 | shared loop step per branch; xor via inline literal member; base class | new
- H-L31 | loaded values before folded sum: ctor param order; cmp [mem] via accessor | new (near C0223, open)
- H-L32 | missing call/EH state: empty dtor defined in another file | new (near C0029)
- H-L33 | permuter produced almost nothing | n/a
- H-L34 | reordering stmts does not fix regs; duplicate if guards no move, loop guards do | new (with H-L23)
- H-L35 | /G5 /G6 /G7 /O1 /Oa /Ow fold the same way | n/a (flag set)
- H-L36 | limits of evidence | n/a
- R1..12 | process (pin compiler, build flags, intrinsic before asm, rename check) | n/a
- R13 | Wine link 7.10.3077 fails on second input | n/a (PC link)
- R14 | lld-link ignores 7.1 CodeView subsections | n/a (PC linker)
- R16 | 7.1 folds import addr into edi; call [imm] | n/a (PC import thunk)
- R17 | /O2 copies to xmm2, spills vs rotating xmm0 | n/a (SSE)
- R18 | SSE rsqrt/shuffle shapes at 7.1 /O2 | n/a (SSE)
- R19 | FISTP m32 vs /QIfist vintage | n/a (vintage/flags)
- R20 | 7.1 allocates XMM in reverse definition order | n/a (SSE)
- R21 | index local declared before pointer local swaps xor/lea in scan loops | new
- R22 | while (--count >= 0) gives dec/js guard | new: reproduced, banked C0582
- R23 | binding a subobject as C++ reference fixes store/load/test order | known C0335, C0354 (reference barrier)
- R24 | trailing clear in unlink duplicated into exits + cross-jump | new (near C0549, C0547)
- R25 | void* volatile out params block CSE | n/a (volatile banned by our rules)
- R26 | __declspec(dllimport) placement before return type | n/a (CRT thunk, PC)
- R27 | sparse switch SUB/DEC JE; || gives CMP/CMP; unsigned JB; do-while | new (near C0485 switch form)
- R28 | p->~Class() avoids ??_G COMDAT; naming any dtor emits local ??_G | contradicted C0486 (p->~T() calls ??_G(0); p->T::~T() calls ??1)
- R29 | __m128 without align(16) avoids EBP realign frame | n/a (SSE; see C0211)
- R30 | /Oy- restores EBP frames; (unsigned char) casts give movzx | known C0065 (partial: /Oy- control); movzx part new
- R31 | /O2 implies /Oi; atan expands inline to fld1/fpatan | new (near C0087, C0089)
- R32 | float literal memory-forced per use; constant from st(n) = named const | known C0064 (partial: fld1/fldz literal idioms)
- R33 | float-to-int truncation calls __ftol2 | known C0125 (partial: cvttss2si/__ftol2 split)
- R34 | /GS cookie needs /GS | n/a (flag)
- R35 | size-optimised region needs optimize("s") | n/a (pragma)
- R36 | 7.1 has no static_assert: typedef-array asserts | known C0042
- R37 | __RTC_Initialize needs __try/__except(1) | n/a (RTC)
- R38 | #pragma pack(2) stops dword copy | n/a (pragma)
- R39 | returning ignored value changes whole-body reg alloc; getter return type fixes eax | new
- R40 | mov eax,ecx prologue: ctor needing ??0; setter is return this | new
- R41 | cdecl aliasing preserves ecx when aliased call first; virtual slot decl = indirect call | new
- R42 | ternary emitted as lea hoist in basic_string getters | new
- J1..J4 | verifier, merge rules, one fn per file, no inline asm/pragma | n/a (process)
- V | toolchain identity only | n/a

## Source (b): decompathon-xbox WORKBENCH (R9.2.2-003), D1-D46

- D1 | retail dec [reg+N] in place; ours load/change/store; fix reference local | new
- D2 | member passed by ref to inline helper; arg eval order | new
- D3 | reciprocal then multiply (fdivr/fmulp) vs one divide; named reciprocal | new
- D4 | call args read into locals; sweep where declared | new
- D5 | shared loop step written once merges into first branch | new (same as H-L30)
- D6 | single-element loop helper with different operand order = separate helper | new
- D7 | base pointer read once per pass (lea operand order) | new
- D8 | zeroing constructor gives one zero register | new
- D9 | no movsx in retail; local should be long, not short | new
- D10 | mixed spellings (bare {} temps, const locals, SSE round trips) | new
- D11 | early base+K binding; position among opening statements | new
- D12 | style transplant from matched same-shape fn | n/a (process)
- D13 | loop-entry guard 0<count emits no code | new (same as H-L23): reproduced, banked C0581
- D14 | reference/pointer binding keeps subexpressions apart, holds regs | known C0335, C0354, C0480 (reference barrier)
- D15 | removing unneeded barriers can fix assignment | known C0335 (partial)
- D16 | reading float bits through reference fixes early float store | known C0354 (partial: const float& keeps x87 value)
- D17 | trivial accessors shift scratch rotation without code | new (same as H-L25)
- D18 | loop bound via trivial const-ref accessor swapped scratch regs | new (same as H-L25/H-L31)
- D19 | accessor for loop bound gives mov/cmp vs cmp [mem] | new (same as H-L31)
- D20 | table-entry call scheduling fixed by fetching via accessor | known C0482 (partial: accessor vs direct member)
- D21 | inline helper parameter order sets caller arg register order | new
- D22 | ctor body vs initializer list gives store order | known C0152 (title: ctor mem-init order)
- D23 | derived struct ctor parameter order matters | new
- D24 | derived-to-base conversion explains member address register | new
- D25 | __forceinline member returning literal gives xor reg,reg | n/a (__forceinline out of scope; see C0125, C0191)
- D26 | reference-bound copy-ctor source moves arg load by one scratch reg | new
- D27 | global via inline accessor loads earlier than direct read | known C0482 (inline accessor loads early)
- D28 | second source read of same element; write via original expr | new
- D29 | moving final return inside endless loop moves shared return block | new
- D30 | do/goto/while rewritten as nested if/for fixes loop-bottom order | new
- D31 | failure break with one if after loop places failure block | new
- D32 | splitting x=(float)a-b moves integer op placement | new
- D33 | float sum in one expr reordered; splitting keeps source order | known C0226 (title: float reassociation; partial)
- D34 | operand order of commutative float ops changes code; flipping compare did | known C0141 (partial)
- D35 | SSE store/load round trip replaced by plain assignment | n/a (SSE)
- D36 | field-wise struct fill then whole-struct assign gives lea, [reg+4] | new: reproduced, banked C0583 (!FAKE stand-in, D117)
- D37 | byte-load OR chain order follows base offset; x ^= key gives Horner | new
- D38 | shift count via mov ecx,eax vs mov cl,al; keep byte as byte var | new
- D39 | per-group block scopes move stack slots | known C0214 (inner block ends temp, slot reuse)
- D40 | commutative x87 operand swap depended on count of initialized locals | known C0399 (dead init flips order; partial)
- D41 | by-ref assigns in if/else arms decide which word takes dead arg's home | new (near C0487)
- D42 | retail reloads pointers after every store; ours caches (callee other TU) | known C0222 (partial: visible callee body keeps reg)
- D43 | eax/ebx args with caller cleanup point to static fn, callers in TU | known C0249 (partial)
- D44 | store to address-taken local stays ahead of pointer loads unless callees visible | known C0245
- D45 | user-written dtor (even empty) stores vtable; implicit does not | known C0029 (partial)
- D46 | in /GX code, throw() on callee decl can fix stack home | n/a (/GX EH flag)
- Strategies (6, unitemised) | callee param order, narrow params, inline, globals, stack layout | n/a (process)

## Source (c): jsrf MATCHING_GUIDE MG1-137 and LESSONS LS1-11 (R9.2.2-005)

Format: `id | item | class | transfer word (H/M/L/POL from the report)`.

- MG1 | cleanup form (ret/ret N/ecx,edx) gives convention | new | H
- MG2 | return regs eax, edx:eax, st(0) | new | H
- MG3 | ebx esi edi ebp preserved; eax ecx edx not | new | H
- MG4 | no stack args => plain ret under all conventions | new | H
- MG5 | VC7 has no __thiscall keyword | new | H
- MG6 | member callee declared as member; class name in decorated name | new | H
- MG7 | vcall slot order = declaration order | contradicted C0479 (MSVC lays out overloaded virtuals reverse declaration order) | H
- MG8 | vtable-pointer offset must match class placement | new | H
- MG9 | unit storing a vtable: matcher places it, compared slot by slot | new | M
- MG10 | linker-folded identical fns as _N aliases | known C0130 (partial: folded alias pins) | M
- MG11 | override via sym: line in every unit carrying that vtable | n/a (pin process) | H
- MG12 | implicit dtor; empty declared dtor adds vtable store retail lacks | known C0029 (partial; wording differs from D45) | H
- MG13 | retail-inlined fn as inline helper; COMDAT dropped by linker | new | M
- MG14 | special members (?? names) mapped with sym: lines | n/a (process) | H
- MG15 | image-range numeric constants need const lines | n/a (POL) | POL
- MG16 | string literals byte-for-byte incl. escapes | new | H
- MG17 | float/double literal digits must give same bits | known C0126 (partial: float literal-value tell) | H
- MG18 | switch tables: every entry lands on same offset | new | M
- MG19 | EH stubs/funclets are compiler-generated eh rows | known C0072 (EH class: __ehhandler$ stub) | M
- MG20 | custom reg convention only file-local static, callers in same unit | known C0249 | M
- MG21 | skip such fns and any fn calling one | n/a (POL) | POL
- MG22 | stop after ~15/~25 compiles before nonmatching | n/a (POL) | POL
- MG23 | fuzzy score ranks unfinished work | n/a (POL) | POL
- MG24 | unused-result statement only if its instructions exist | n/a (ruling) | POL
- MG25 | steering forms banned; order/scope/loop forms allowed | n/a (ruling) | POL
- MG26 | banned forms list (bare exprs, alias temps, volatile reloads, flags) | n/a (ruling) | POL
- MG27 | callee signatures follow callee code and call sites | n/a (ruling) | POL
- MG28 | empty case only when binary pins its value | n/a (ruling) | POL
- MG29 | file-static data used by one unit with evidence | n/a (ruling; near C0513) | POL
- MG30 | static with address never taken lets compiler reorder loads/stores | new (near C0522) | L
- MG31 | rider (callee body) only if callee has matched identical unit | n/a (ruling) | POL
- MG32 | rider bytes earn no credit for caller unit | n/a (ruling) | POL
- MG33 | returning class by value reuses dead arg slot if chain visible | new (near C0487) | L
- MG34 | wrong field type (float as int calling __ftol2) changes code | new | M
- MG35 | lea/mov ecx/xor eax/rep stosd = zeroing loop, not memset | known C0273 (title: zero-fill loop vs memset) | M
- MG36 | eight unrolled mov pairs = element assigns; 32-byte struct = rep movsd | known C0489 (struct copy = push N/pop ecx/rep movsd) | M
- MG37 | order of constant stores decides immediate reuse for return | new | L
- MG38 | list walk via parameter gives je/jmp; copy local changes addressing | new | L
- MG39 | delete on class with virtual dtor in while: no null check | new (near C0486) | M
- MG40 | if(a&&b) return 1; return 0 stays branchy; single cond gives setne | new (near C0483) | L
- MG41 | return p->x==0 gives mov/xor/test/sete | contradicted C0483 (plain return x==0 gives mov/test, no xor) | L
- MG42 | constant stored in both arms hoisted above branch | new | L
- MG43 | dword vs byte compare after mask depends on arm structure | new | L
- MG44 | jb vs jl depends on callee param signedness | new | M
- MG45 | js/jns after test = top-bit test; x>=0 gives jl/jge | new | L
- MG46 | if(state<3 && x) state=3 loads 3 once and reuses | new | L
- MG47 | switch without default keeps unreachable pointer load | new | L
- MG48 | only one nested-if shape matched; early returns changed regs | new | L
- MG49 | if(k==1){A} else if(k==2){A} compare chain, not || | new | L
- MG50 | flag routing back-out inline matched; ~20 spellings did not | new | L
- MG51 | bool with compound condition keeps first arm inline | new | L
- MG52 | break-to-return after switch vs return per case | new | L
- MG53 | if(a&&b) last test compares memory directly | new | L
- MG54 | compare that cannot fail = condition tests twice | new | L
- MG55 | goto to shared tail gives cross-jumped store | new | L
- MG56 | repeated expression vs named local give different regs | new (near C0480) | L
- MG57 | ternary via member pointer keeps index in ecx; if/else puts in edx | new (near C0483) | L
- MG58 | finding object before pushing args differs from combined expr | new | L
- MG59 | result set 0 then conditionally assigned gives xor and tail jmp | new (near C0549) | L
- MG60 | operand order of float sums/compound assigns sets fld/fadd order | known C0399 (partial) | L
- MG61 | array pointer from address-taken local reloaded; copy stops it | known C0245 (partial) | L
- MG62 | parentheses and compound-assign forms in float exprs change code | known C0226 (partial) | L
- MG63 | x87 stack slots follow use frequency, not declaration order | contradicted C0489 (x87 load order follows local declaration order) | L
- MG64 | quad drawers match with sums repeated inline, not locals | new | L
- MG65 | equality test on memory field not threaded; on a local it is | new | L
- MG66 | jump table entries mid-block from fall-through cases | new | L
- MG67 | float !(a<b) and a>=b give test ah with jnp/jne | new | L
- MG68 | two calls differing by constant arg merge shared work | new | L
- MG69 | switch case bodies laid out in source order | known C0028 (title: /O1 lays blocks in source order) | M
- MG70 | identical case bodies merge; grouped labels give range compare | new | L
- MG71 | size = size+(a+b) keeps order; += reassociated | known C0226 (partial: reassociation) | L
- MG72 | identical tails cross-jumped only when each arm has full copy | new (near C0547, C0549) | L
- MG73 | float after call stays on x87 stack across loop passes | known C0543 (partial: dead init keeps float on FPU stack) | L
- MG74 | read whole byte map before naming switch cases | new | M
- MG75 | small constant-count loops unroll for some counts | new | L
- MG76 | struct copies in both arms merged via shared pointer | new | L
- MG77 | constant folding x*45.0f*182.04445f merges unless inline helper | new | L
- MG78 | walking-pointer copies match where indexed keep base reg | new | L
- MG79 | derived pointer before base gives lea and regs | new | L
- MG80 | inline helper arg evaluated inside loop; computing first once | new | L
- MG81 | return f()!=0 vs if(f()) return 1; return 0 | new | L
- MG82 | same call per switch case vs one shared copy | new | L
- MG83 | conditional expression in one store moves strength-reduced base | new | L
- MG84 | float literal digits must round to retail bits | known C0126 (partial; same as MG17) | H
- MG85 | struct copy after stores retail does first | new | L
- MG86 | loop vs unrolled element copies schedule differently | new | L
- MG87 | pointer local to array element computes address once | new | L
- MG88 | member pointer to fwd-declared class: 16-byte form plus thunk | new | M
- MG89 | functions never reading ecx called with object match as members | new | M
- MG90 | single result var set per path changes block order | new (near C0547) | L
- MG91 | forwarding inline helper around D3D/DSound call changes rotation | new | L
- MG92 | value kept in ecx across call means callee visible | known C0222 (partial: visible body keeps callee-saved reg) | M
- MG93 | returned iterator stored in param slot needs rider plus copy helper | new | L
- MG94 | inlining stops when budget spent | new | L
- MG95 | inliner spends budget in source order | new | L
- MG96 | order static callee registers load in reveals param order | new | L
- MG97 | VC7 does not move store above load that may alias it | new | M
- MG98 | struct by value to inline member loses copy | new | L
- MG99 | sub r,N vs add r,-N depends on unsigned-ness | new | L
- MG100 | unsigned short compare with constant stays 16-bit | new | L
- MG101 | unscaled index base/index swap depends on operand kind | new | L
- MG102 | large fns: swap follows parity of memory refs | new | L
- MG103 | disjoint-scope locals may share slot; function-scope never | known C0214 (partial: inner block reuse) | L
- MG104 | later local reuses freed slot only if >= half its size | new | L
- MG105 | EH turns off slot sharing after first EH construct | new | L
- MG106 | slot order by static reference count; scalars before aggregates | known C0054 (partial: ref counts set slots) | L
- MG107 | __declspec(align(32)) local takes slot 0x20 larger | n/a (declspec) | L
- MG108 | dead variable reused for second value shares slot only if same var | new | L
- MG109 | use counts: 3 straight-line = reg, 2 immediate; across calls 5/3/4 | new | L
- MG110 | uses only in sibling switch cases never cached | new | L
- MG111 | push args never use cached reg; live zero supplies equal push arg | new | L
- MG112 | named constant locals copy-propagated and count as uses | new | L
- MG113 | once 0 cached, if(mem) compares against reg | new | L
- MG114 | float stores to address-taken locals never cached | new | L
- MG115 | large fns: constants compete with vars for callee-saved regs | new | L
- MG116 | flat early returns stop pushes moving past them | new | L
- MG117 | return inside guarded block keeps pushes at entry | new (near C0108) | L
- MG118 | single result var + one return lets pushes move | new | L
- MG119 | early test vs 0 can pin pushes via cached zero | new | L
- MG120 | why edi pushed at entry unexplained | n/a (open) | L
- MG121 | one result var + one return: epilogue duplicated per constant path | known C0547 (title: tail duplication placement; partial) | L
- MG122 | break out of loop then test keeps pushes at entry | new | L
- MG123 | identical tails merge only with same store order | new | L
- MG124 | call tails merge into fn's own final statement | new | L
- MG125 | flag set per arm, tested once: shared test/je | new | L
- MG126 | failing path placed last matches tail arrangement | new | L
- MG127 | one store after if/else-if beats early exit with goto | new | L
- MG128 | locals declared in using block get retail's slots | new | L
- MG129 | equal vectors at consecutive offsets are an array | new | L
- MG130 | unsigned flag word via movzx, shr, and | new | L
- MG131 | statements common to both arms move before branch | new | L
- MG132 | step on arrival in inline helper called from each arm | new | L
- MG133 | one return per answer differs from conditional operator | new | L
- MG134 | block repeated with different args as helper | new | L
- MG135 | zero-store run shared by class fns, placed before copy | new | L
- MG136 | per-arm length computation replaced by shared helper | new | L
- MG137 | guide: not a cure-all | n/a (POL) | POL
- LS1 | pin compiler and flags before matching | n/a (process) | H
- LS2 | never mask relocations; resolve vs retail bytes | n/a (process) | H
- LS3 | nonmatching tier from day one | n/a (POL) | POL
- LS4 | compiles under memgate | n/a (POL) | POL
- LS5 | never pipe gate through tail | n/a (POL) | POL
- LS6 | Wine timeouts/kill tree/retry | n/a (POL) | POL
- LS7 | function names carry address | n/a (POL) | POL
- LS8 | first compile in idle Wine prefix slow | n/a (POL) | POL
- LS9 | compiler output to file | n/a (POL) | POL
- LS10 | ~300 KB .text is library code | n/a | H
- LS11 | identical functions folded: [names] folded aliases | known C0130 | M

## Refresh 9.3 T16 (R9.3-009 part 1; sources fetched 2026-12-19 per R9.3-005)
Classed as lines 16-19 (cookbook/INDEX.md greps, T16.c1). MG ids in this record are our sequential ordinals from
R9.2.2-005 (lines 25-179), not jsrf numbers (the guide has headings only): MG30, MG34 under "File-static data and
riders", MG44 under "Conditions and branches", MG109 under "Constants in registers". jsrf's own 9.3 finding numbers
(12, 13) are a different scheme: they are not MG12/MG13.
- H-C1 (changed scope) | halo2 C2_ORDER_RULES §1 says commutative FLOAT operand order by symbol-id rank; line 23's
  generic ADD/MUL and "highest first" are wider than the source | new (C0399, C0141 near) | probed below
- H-L22 (changed detail) | MATCHING_WITH_LANES (967fef2): register priority weight 2 per loop level; the order esi edi
  ebx ebp is stated by no report (R9.3-009) | known C0545 (partial) | probed below
- jsrf finding 12 (new) | reload order can come from declarations above the function: unused externs prepended shift
  reload order with period 64 (VC 7.0, cl 13.00.9466, flags not stated) | new (near C0353, C0256 global reload)
- jsrf finding 12 (narrowed) | values from an earlier inline helper | new
- jsrf finding 13 (new) | a store through the full path keeps a later load behind it; write the first store through
  the local's source path | new (near C0216 store paths)
- jsrf LESSONS LS12-14 | upstream has 14 lessons, record LS1-11; content not given by any report | unclassified
- Unchanged: halo2 C2_ORDER_RULES otherwise (82d29d8), decompathon WORKBENCH (items 13, 16, 43, 46 = D13, D16, D43,
  D46), rbr, rvs-toolchain, jade-empire; no decomp.me / permuter / objdiff / reccmp change for MSVC 7.x.

Shortlist rule (9.3 T16): the nine items the developer named stay: H-C1, H-C15, H-C16, H-L22, H-L24, MG30, MG34,
MG44, MG109. Each was kept because it is classed `new` or `partial`, is a codegen rule that a source form can test
at our flags (no /GL, no SSE needed), and was not probed before. A refreshed item enters the probes only where it
changes a named item's statement: H-C1 is float-only, H-L22's weight is 2 per loop level. The other refreshed items
(jsrf findings 12 and 13, LESSONS 12-14) are classed above and stay untried leads for a later round. halo2 items were
observed under /GL (LTCG), ours is not; jsrf items are VC 7.0.

## Reproductions

Command form (Git Bash, repo root; `PY` = the card's Python): `PY tools/probe_form.py <src> --symbol '<sym>' --va <VA>
--at "<def start>" --out .run/9.2.2/t2/c1/<item> --spec docs/evidence/gen9/peer_knowledge_9.2.2/<VA>_<item>.spec
[--flip 0]` (`--flip 0` on matched rows; default flip on NON_MATCHING drafts). normdiff = probe_form's count of
differing normalised lines vs retail; a matched row's nonzero base (2-4) is its `push 0 || push A` data-relocation
lines, identical in every form. 13 probe_form runs, no match_one, tracked src untouched.

### H-L23 / D13 / H-L34 redundant loop guard: reproduced
- Row: `ZoneNode::RemapBogMaterial` 0x000C4C0A (matched), `?RemapBogMaterial@ZoneNode@@IAEXPAUBogNode@@AAV?$map@IIU?$less@I@std@@V?$allocator@U?$pair@$$CBII@std@@@2@@std@@@Z`.
- Spec `000C4C0A_H-L23.spec`, `--flip 0`. base (`if (triCount == 0) return;` before `for (i < triCount)`) nd 0;
  `no_guard` nd 58 (173 B vs retail 171 B; ours `sub esp,0x18`, triCount in ebx, node in edi; retail `sub esp,0x1c`,
  this in ebx, triCount spilled); `if_wrap` (`if (triCount != 0) for ...`) nd 0.
- Retail carries one `je` for guard plus loop entry: the guard adds no test, it moves the allocation and frame.
- Control: `FloatyBits::FloatyBits` 0x00150876 (`00150876_H-L23.spec`): adding `if (numBits > 0)` around its
  unsigned loop is inert (nd 3 -> 3). Not every loop reacts.

### R22 `while (--count >= 0)` dec/js: reproduced
- Row: `BeepLib::StripDigits` 0x00035954 (matched), `?StripDigits@BeepLib@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@@Z`.
- Spec `00035954_R22.spec`, `--flip 0`. base `while (--i >= 0)` nd 0: retail `jmp` to a bottom `dec esi; jns`;
  `for_dec` (`for (i = i - 1; i >= 0; i--)`) nd 0 (same rotated loop); `postdec_gt0` (up-index `while (i > 0)`,
  `s[i - 1]`, `i--`) nd 32 (top `test esi,esi; jle`, no dec/jns).
- The shape follows a signed `>= 0` test on the decremented counter; both spellings give it.

### D36 field-wise fill then whole-struct assign: reproduced
- Row: `ClockFigureMain::SetState` 0x00084BD6 (matched), `?SetState@ClockFigureMain@@QAEXH@Z`.
- Spec `00084BD6_D36.spec`, `--flip 0`. base (`Vector3 v1; v1.x = ..; v1.y = ..; v1.z = ..; _orbitVector = v1;`)
  nd 2 (reloc lines only); `direct_fields` (`_orbitVector.x = ..` etc., no v1) nd 73 (294 B vs 303 B, frame 0x38 vs
  retail 0x44, retail's `lea edi,[ebx+0x58]` copy destination and temp slot lost).

### H-L29 / D3 named reciprocal (fdivr + fmulp): not reproduced
- Row: `LightBeam::LightBeam` 0x0006B0A9 (matched), `??0LightBeam@@QAE@XZ`; spec `0006B0A9_H-L29.spec`, `--flip 0`.
  base (`float tmp = 1.0f / max; p->x *= tmp; ..`) nd 4; `divide` (`tmp = max; p->x /= tmp; ..`) nd 4, same
  `fdivrp st(1)` + three `fmul`; `recip_mul_order` (`tmp * p->x`) nd 4. cl 13.10 turns repeated division by one
  value into reciprocal-multiply itself; naming the reciprocal is inert here.
- Tried also: `FanBoatWake::Update` 0x0002E831 draft (`0002E831_H-L29.spec`, one divide in place of
  `recipWakeLife`): the flipped draft fails to compile (C2676 Vector3 operator- / operator+), both tags; not usable.

### H-L31 / D19 accessor loop bound, mov/cmp vs cmp [mem]: not reproduced (shape is callee visibility)
- Row: `BSPnode::HitTag` 0x000DF7BC (draft, 100 only with PointInTriangle above), `?HitTag@BSPnode@@IBEIABUVector3@@ABUCheckInfo@1@@Z`;
  spec `000DF7BC_H-L31.spec`, `--flip 0` (guards flipped by spec pairs).
- Retail has the peer shape (`movzx ecx, word ptr [edi]` then compare; ours without the callee `cmp word ptr [edx],0`).
  `GetNumTris()` vs `_numTris`: callee visible nd 0 / 0; callee guarded nd 61 / 61. The accessor is inert; the shape
  follows callee visibility (known C0249, C0222).

### H-L25 / D17 trivial accessor shifts scratch rotation: not reproduced
- Accessor -> direct member read, inert on three rows: `BeadMain::SetupVelocity` 0x00126140 `?SetupVelocity@BeadMain@@IAEXXZ`
  (`00126140_H-L25.spec`, nd 0 -> 0), `BeadMain::GetBeadValue` 0x00126234 `?GetBeadValue@BeadMain@@SAHH@Z`
  (`00126234_MG47.spec` tag `member_reads`, 0 -> 0), HitTag above (0/0, 61/61).

### MG47 switch without default: not reproduced
- `default: break;` added to two matched no-default switches: SetupVelocity 0x00126140 (`00126140_MG47.spec`, 0 -> 0),
  GetBeadValue 0x00126234 (`00126234_MG47.spec`, 0 -> 0). Neither row has a pointer loaded before the switch and
  used only in cases; no row with that exact shape was searched further.

### H-C18 frames > 0x80 sorted by density: not reproduced
- Declaration swaps inert in large frames: `WindyBits::Render` 0x00029B3D (draft, frame 0x194,
  `?Render@WindyBits@@MBEXABUMatrix@@@Z`, `00029B3D_H-C18.spec`): `view_first` (Matrix crapola/view swap) nd 14 -> 14;
  `HealthUI::Render` 0x000E15BA (matched, frame 0xb4, `?Render@HealthUI@@UBEXABUMatrix@@@Z`, `000E15BA_H-C18.spec`):
  v11 / v13 hoisted out of their blocks nd 0 -> 0.
- Small-frame control inert too: `TransformPlane` 0x000DE1FC (draft, retail frame 0x40,
  `?TransformPlane@@YA?AUVector4@@ABUMatrix@@ABU1@@Z`, `000DE1FC_H-C18.spec`): planePt1/normalPt1 swap nd 13 -> 13.
- So the < / > 0x80 split does not show through declaration order (consistent with C0548). The peer's creation order is
  first IL appearance, which a declaration swap does not move; WindyBits `v2_first` (initializer order) changed code
  (nd 134, 876 B), not only slots, so it is no layout test.

### Optional R28 (C0486), MG63 (C0489): not run.

9.3 T16.c1 rounds below: same command form, `--out .run/9.3/t16/c1/<item>`, all `--flip 0` on matched rows (unit
flags `/O1 /Oy`). Slot maps from `--opt "/O1 /Oy /FAs /Fa<tag>.asm"` (cl writes the listing into --out); "refs" =
static `name$[esp..]` operands in that listing, not cl's IL counts. Predictions were written before each run. The halo2
rules were observed under /GL; a result may hinge on it wherever cross-module ranking or allocation is involved.

### H-C1 commutative float operands by symbol-id rank (spelling inert): not reproduced
- Prediction: swapping `a + b` / `a * b` spelling is inert; moving which operand is first defined flips fld/fmul.
- `ClockPlatformMain::FrameTick` 0x000859BE (matched, `?FrameTick@ClockPlatformMain@@UAEXXZ`, `000859BE_H-C1.spec`):
  base nd 0; four swaps (`dtime * _turnRate`, `decel * _turnRate`, `gSettings.. * dtime`, the `tod` sum) nd 0 each:
  inert, but every pair is a scalar local vs a member or global, where the memory operand is folded anyway.
- `RegionTrigger::TestLineSegmentCollision` 0x000C9045 (matched,
  `?TestLineSegmentCollision@RegionTrigger@@QBEXPAVSwampSceneNode@@ABUVector3@@1_N@Z`, `000C9045_H-C1.spec`): base nd 0;
  `swap_add` (`moverel.y + startrel.y`, two fields of Vector3 locals) nd 4: our load order flips to follow the spelling
  (left operand loaded first), so spelling is not inert here; `swap_mul` (`v2 * moverel.x`) nd 0; `v2_early` (dead
  `float v2 = 0.0f;` before startrel, C0399's lever) nd 0.
- FrameTick `def_late` (dtime defined inside the if, after `_turnRate` is read) nd 70: the code moved, dtime still
  loaded first; no flip seen.
- 2 rows. The rank half did not show; the spelling half fails for two aggregate fields (as C0399's Rocket note says).

### H-C15 frame packing size ascending, ties by reference count descending: reproduced
- Prediction: moving a 4-byte local's ref count past a neighbour's moves its slot past that neighbour.
- `HealthUI::Render` 0x000E15BA (matched, frame 0xb4, `?Render@HealthUI@@UBEXABUMatrix@@@Z`, `000E15BA_H-C15.spec`):
  base slots from the bottom renderer 8 refs, lefttodraw 6, x 6, midy 5, health 4, totalbags 4, wasDepth (bool) 2, v
  (112 B) 56 at the top. `renderer_less` (3 uses read through `g_swamp->GetRenderer()`, nd 324): renderer at 5 refs
  moves up to beside midy (5); `totalbags_more` (2 more compares, nd 149): totalbags at 6 moves down beside lefttodraw (6).
- `HelpUI::Render` 0x000E6234 (matched, frame 0x48, `?Render@HelpUI@@UBEXABUMatrix@@@Z`, `000E6234_H-C15.spec`): base
  nd 6 (its 6 `push 0 || push A` reloc lines); slots from the top y 10, x 5, HELP_Y 5, x2 4, str (28 B) lowest.
  `x2_more` (2 DrawText calls use x2 for x, nd 14): x2 at 6 moves above HELP_Y (5); x, now dead before y is born, shares y's slot.
- Read only: `SkullUI::Render` 0x000E1EC9 (frame 0xa4) bottom-up x 6, lefttodraw 5, midy 5, bool, v; `LivesUI::Render`
  0x000E2A7B (frame 0x58) top-down LIVES_Y 2, LIVES_X 2, bool 2, m2 (64 B).
- 4 rows read, 3 variants on 2 rows moved as predicted. Frames over 0x80 fill from the bottom, frames under from the
  top; a bool takes one 4-byte cell. The "<= 0x80 keep creation order" clause (H-C18) did not hold: HelpUI's y,
  created last, has the top slot. Ties (6/6, 5/5) not explained. Banked C0667.

### H-C16 object joins the most recent non-interfering slot, else a new slot: not reproduced
- Prediction: disjoint lifetimes share a slot, overlapping ones get a new one; a third disjoint local joins the most
  recently created non-interfering slot.
- HelpUI::Render (above; `000E6234_H-C16.spec`; `x2_more` in `000E6234_H-C15.spec`): base x and y overlap, separate
  slots, frame 0x48; `x2_more` ends x before y is defined: x and y share -4, frame 0x44. That half holds.
- `split_y` (second-half y renamed y2, nd 11): at y2's definition x, y and HELP_Y are all dead; y2 joins HELP_Y's slot
  (HELP_Y's last use is y2's initializer), not y's, the most recently created. `split_y_overlap` (y kept live past y2,
  nd 14): y2 still joins HELP_Y's slot, frame unchanged. Fits a "most recently freed" reading, untested.
- `HealthUI::Render` (`000E15BA_H-C16.spec`): `v9_outer` (v9 out of its inner block) nd 0, inert; `v9_overlap` (v9
  used in the later loop, nd 165) changed allocation and hoisted the conversion, no layout reading. Base: v9 and v13
  share [esp+0x1c], v11 sits at [esp+0x48].
- 2 rows. The share-when-disjoint half is C0346's liveness packing.

### H-L22 callee-saved registers by weighted use count, esi edi ebx ebp: not reproduced
- Prediction: when v0's weighted use count passes p's, v0 takes edi and p takes ebx.
- `LivesUI::Render` 0x000E2A7B (matched, `?Render@LivesUI@@UBEXABUMatrix@@@Z`, `000E2A7B_H-L22.spec`): base this esi,
  p (renderer) edi, v0 (alpha) ebx, nd 0. `v0_plus2` / `v0_plus4` / `v0_plus8` (2/4/8 more `SetRenderState(.., v0)`
  calls; disassembly lines naming ebx 5 -> 13 vs edi 10; nd 28 / 34 / 45), `v0_loop1` / `v0_loop2` / `v0_loop4` (1/2/4 uses inside a loop, nd 32 / 36 / 42):
  v0 stays ebx in all six. `p_less2_v0_plus4` (3 p uses read through g_swamp, v0 +4, nd 67): still p edi, v0 ebx.
  `p_less` (p's last use removed, nd 79): p dies before v0, and v0 reuses edi.
- 1 row, 8 variants. Allocation here follows definition order (this, p, v0 -> esi, edi, ebx), not counts; the halo2
  weights may hinge on /GL. C0545's single-use diagnostics flipped other webs; this pair did not cross.

### H-L24 scratch registers eax ecx edx rotate, skipping busy ones: not reproduced
- Prediction: an extra short-lived temporary early shifts the later temporaries one register along.
- LivesUI::Render (`000E2A7B_H-L24.spec`): base temps eax (safe-area sum), ecx (`_heart`), then eax again for
  `lea eax,[ebp-0x18]` while edx was free (rotation would give edx). `early_temp` (an `and`/`cmp` test in eax before
  LIVES_X, nd 86) and `early_temp2` (two temps eax, ecx, nd 89): the later temps stay eax, ecx, eax.
- 1 row, 2 variants plus the base reading. Lowest free scratch register fits; rotation does not.

Round 2 (9.3 T16.c2: jsrf MG30, MG34, MG44, MG109; the class-layout switch). Command form as above, `--flip 0` on
every run (draft guards flipped by a spec pair). The MG rules were observed on VC 7.0 (cl 13.00.9466); every result
below is ours on cl 13.10.3077 /O1, unit flags. 11 probe_form runs (1 refused for an unflipped guard and rerun; 2
failed to compile: see MG34 dead ends), no match_one, tracked src untouched.

### MG30 file-static, address never taken, load/store order free: reproduced (1 row)
- Row: `HottieBundle::GetFileInfo` 0x000DF2B5 (matched),
  `?GetFileInfo@HottieBundle@@QBEPBUHottieFile@@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z`;
  file-static `searchMe` (D162 `_searchMe`), written `= this` before the `lower_bound` call and `= 0` after it.
- Spec `000DF2B5_MG30.spec`. Prediction: without an address-take, moving `searchMe = this;` inside its call-free span
  is inert; with `&searchMe` taken elsewhere in the unit (an added `SearchMeAddr()` returning it), the same move
  changes code.
- base (store after `hf.locName = ..`) nd 0, store sunk to just before the `lower_bound` pushes; `late` (moved in source
  to just before `lower_bound`) nd 0, same code. `addr` (address-take, store in base position) nd 7: the store
  rises to right after the `locName` subtraction, ahead of the `hf.locName` stack store; `addr_late` nd 0.
  So with the address taken the two source positions give two codes; without it, one.
- Not strict source order on our compiler: with the address taken the static store lands one stack store earlier
  than its source position. `top` / `addr_top` (moved above the external `MakeLower` call): nd 19 both, store stays
  above the call either way; the freedom is within a call-free span, not across an external call.
- Search for a second row: non-const file-scope statics in src/ are 4 (`g_CurrentFont` xbfont.cpp, read once;
  `readErrorHandler` BeepFile.cpp, read only; `searchMe`; the const `wheelItems` table); only `searchMe` is
  written in a row. Near C0522 (that entry is section placement, not scheduling). Banked C0668.

### MG34 wrong field type changes code (`__ftol2` / int-float conversion): reproduced (2 rows)
- Rows (both matched): `RumbleResource::SamplesRequired` 0x000D1AE8 `?SamplesRequired@RumbleResource@@QBEIXZ`
  (`return (unsigned int)ceil(_rate * _duration);`), spec `000D1AE8_MG34.spec`; `RumbleResource::RumbleResource`
  0x000D1B35 `??0RumbleResource@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z`
  (`_duration = GetFloatRecord(..)`), spec `000D1B35_MG34.spec`. Scratch only; D78 stands: this proves nothing
  about a true type.
- SamplesRequired base nd 0 (38 B; unsigned `_rate` read via fild plus a sign test and an fadd fixup). `rate_float`
  nd 13 (23 B, fld, no fixup); `rate_int` nd 13 (23 B, fild, no fixup: signedness alone costs 15 B);
  `duration_int` nd 10 (42 B, integer imul then one fild of the product). The tail `jmp` to the final conversion
  stays in every tag (the result is a double either way).
- Ctor base nd 3 (253 B, `fstp` of the float result into the field); `duration_int` nd 53 (256 B): one `call
  __ftol2` added after `GetFloatRecord` and an integer store, later code shifted.
- Prediction (a type flip on one field changes the code, float read as int adds `__ftol2`): seen on both rows.
  Dead ends: `SwampSpookyRenderer::FinishRender` 0x000D64A2 and `TrolleyScreen::Update` 0x0012FA69 drafts fail to
  compile with only their own guard flipped (C2676 Vector3 operators; C2039 `Update` not a member): not usable.
  Banked C0669.

### MG44 unsigned vs signed jump follows the callee's return type: reproduced (2 rows)
- Rows: `SwitchMuseumMain::TimerEvent` 0x0008B638 (matched) `?TimerEvent@SwitchMuseumMain@@UAEXI@Z`,
  `if (p->GetHealth() > 0)` with inline `int GetHealth()`, spec `0008B638_MG44.spec`; `SignTrolleyMain::Activate`
  0x0012D503 (draft) `?Activate@SignTrolleyMain@@UAEXXZ`, `if (g_TrolleyManager->GetActiveStopCount() <= 1)` with
  inline `int GetActiveStopCount()` returning `size()`, spec `0012D503_MG44.spec`.
- Prediction: `unsigned int` on the getter's return type, or an `(unsigned int)` cast at the compare, flips the jump
  class and nothing else.
- TimerEvent: base nd 1 (reloc line) -> `ret_unsigned` nd 2, `cast_unsigned` nd 2; the one new line is `jbe` for
  retail's `jle`; size 150 B in all three. Activate: base nd 45 (draft) -> 46 both tags; the one new line is `ja`
  for retail's `jg`; size 150 B in all three.
- Retail has the signed jump on both rows, consistent with the `int` returns in source. The return type and a cast
  at the compare are interchangeable. Near C0028 (a `jbe` example, not the rule). Banked C0670.

### MG109 constant use counts, register vs immediate: reproduced for the constant 0, not reproduced for imm32 (2 rows)
- Rows (both matched): `KosmoJustDessertsCutscene::KosmoJustDessertsCutscene` 0x00056BC5
  `??0KosmoJustDessertsCutscene@@QAE@PAVSwampSceneNode@@@Z` (spec `00056BC5_MG109.spec`, base nd 1),
  `KosmobotPreludeCutscene::KosmobotPreludeCutscene` 0x0004FA56 `??0KosmobotPreludeCutscene@@QAE@PAVSwampSceneNode@@@Z`
  (spec `0004FA56_MG109.spec`, base nd 1). Tags replace the store block by N stores of one constant to GatorNode*
  members, before `Init()` (straight) or one before and N-1 after it (across the call); 0 and an imm32 (0x12345).
- Prediction (peer): straight line 3 uses -> register, 2 -> immediate; across calls 5/3/4.
- Ours, both rows the same where both were run: zero straight: 2 -> `and [m],0` x2, 3 and 4 -> `xor eax,eax` + stores.
  Zero across the call: 2, 3, 4 -> immediates, 5 -> `xor edi,edi` (callee-saved, pushed). imm32 straight: 1 ->
  `mov [m],imm32`, 2 already -> `mov eax,imm32` + stores. imm32 across the call: 2 -> immediates, 3 -> `mov edi,imm32`.
- The vptr store (`mov [esi], ??_7..`) is not counted. Matched bases agree: 11 zero stores straight -> `xor eax,eax`;
  16 zeros with a bool zero after the call -> `xor ebx,ebx`.
- Verdict: the count-threshold shape holds; zero's thresholds (3 straight, 5 across a call) equal the peer's 3 and
  its first across-call number; imm32 differs (2 straight, 3 across a call), so the peer's thresholds do not hold
  exactly. Which peer number maps to which case is not stated in the source. Banked C0671 with our numbers.

### /d1reportSingleClassLayout on cl 13.10.3077 (R1616; lead from R9.3-008): not reproduced
- cl run directly on `src/Apps/Vince/core/Bead.cpp` with the unit flags (`/O1 /Oy` + include roots, as probe_form)
  plus `/d1reportSingleClassLayoutBeadMain`: `c1xx : fatal error C1007: unrecognized flag
  '-reportSingleClassLayoutBeadMain' in 'c1xx'`. Second spelling `/d1reportAllClassLayout`: `c1xx : fatal error
  C1007: unrecognized flag '-reportAllClassLayout' in 'c1xx'`. Control (no switch): exit 0.
- The switch is rejected, so no offsets were compared with the PDB TPI layout (`pdb_types class`; the prototype's
  PDB, reference only). Stopped after two spellings. For a class layout from our compiler, a `/FAs` listing or the
  PDB types remain the routes.

## Tools and services recheck
Rechecked 2026-12-18 from the tools' own sources through retriever-web (R9.2.2-004, R9.2.2-006); nothing installed,
cloned or run. The local permuter run the plan allowed was not made: the README already rules out x86 and MSVC, so
a run could not confirm support (GENERATION_PLAN.md:94; the hand-variant trial is 9.3's, R1535).
- decomp.me: decompme/compilers `values.yaml` defines `id: msvc7.1`, `platform: win32` (its download names the
  msvc7.0 archive: id/URL mismatch upstream); file last changed 2026-12-18 (HEAD 112dc06f90), line add date not
  found. No `13.10`/`3077` string, no original-Xbox preset; open issue #2168 (7.1 cannot find windows.h, 2026-10-23).
  The public site stays out (D46).
- decomp-permuter (simonlindholm): README lists MIPS (IDO, maybe GCC), PowerPC, ARM32; not native Windows (WSL
  works); last commits 2026-11-10; no x86 fork found. No MSVC x86 support. halo2 H-L33 also found it gave almost
  nothing.
- Community tools we lack: docs/ops/tools.md "Community tools we lack" (coddog, reccmp, permuter, decomp.me, others),
  three lines each, none built.

## Outcome
- Items marked: 269 (sources a-c); reproduced 3 of 8 probed and banked C0581-C0583, each with its transfers-when line
  (M42); 5 not reproduced (H-L29, H-L31, H-L25, MG47, H-C18) stay as `new, not reproduced` with the probe above.
- Contradicted: R28 (C0486), MG7 (C0479), MG41 (C0483), MG63 (C0489); recorded, not probed. MG items are VC 7.0.
- H-L29 negative result worth knowing: cl 13.10 /O1 already turns repeated division by one value into one reciprocal
  plus `fmul` without a named local (LightBeam ctor 0x0006B0A9, three spellings nd 4 -> 4).
- 9.3 T16 round (2026-12-19; the nine shortlisted items, leads only, nothing landed at the gate):
  reproduced H-C15 (C0667), MG30 (C0668), MG34 (C0669), MG44 (C0670); MG109 reproduced for the constant 0 and not
  for imm32 (C0671, our numbers); not reproduced H-C1, H-C16, H-L22, H-L24. None not applicable. Each banked entry
  carries its transfers-when line (M42). MG items are VC 7.0; halo2 items were observed with /GL, ours has none.
- Negative results worth knowing: callee-saved registers on LivesUI::Render 0x000E2A7B follow definition order, not
  use counts (H-L22, 1 row); scratch temporaries take the lowest free register, no rotation (H-L24, 1 row); float
  operand load order can follow spelling (H-C1, RegionTrigger 0x000C9045; C0399); a third disjoint local joins the
  slot freed at its own definition, not the latest slot (H-C16, HelpUI::Render 0x000E6234).
- `/d1reportSingleClassLayout` (R1616): cl 13.10.3077 rejects it with C1007; not reproduced, nothing banked.
- Totals now: 17 of 269 items probed (8 in 9.2.2, 9 here); 7 reproduced, 1 in part, 9 not reproduced.
