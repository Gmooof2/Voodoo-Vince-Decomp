# prep-7.c2 codegen tests (scratch; no tracked edits, no commits)
Method: tools/probe_form.py with --spec replacements (src never written); match_one on scratch src roots (mkroot.py = copy src/ + probe_form.apply/flip), --ledger ledger.jsonl here, --task T0, --workdir cgt (removed after). Logs: logs/cgt_*.log.
harness: Git Bash rewrites `--opt "/O1 ..."` / `--control "/O1 ..."` into `C:/Program Files/Git/O1`; prefix MSYS_NO_PATHCONV=1 MSYS2_ARG_CONV_EXCL='*'.
harness: probe_form --at must exist in the ORIGINAL text and survive the replacement (apply() re-finds it).
harness: match_one bytes layer refuses a static C function (class 3): "is not a function (class 3 type 0x20)"; objdiff layer still runs.

## T-a PlaySound 0x000BA510 (ta/)
- spec.py: in-unit minimal std::deque (empty() inline, back() const decl only; members per PDB deque<SwampScript*>: _Map 0x4, _Mapsize 0x8, _Myoff 0xC, _Mysize 0x10) + std::stack (c; empty/top inline); SwampSceneNode gets field_24 pad + `_scripts` at 0x90 (PDB member name/type); GetScript in-class. Tags ternary / iform.
- GetScript own body (iform: `if (_scripts.empty()) return 0; return _scripts.top();`): va_dis obj vs 0x00017B2F rc 0, byte-equal (26 B). ternary form: 24 B, `xor eax,eax; cmp [ecx+0xa0],eax; je` (differs).
- PlaySound: base/ternary/iform identical: GetScript still called out of line (retail too); late je after `call GetScript` -> +0x63 (ours) vs +0x6D (retail); then `add esp,0x1c` / `mov eax,[ebp-4]` swapped. match_one iform root: objdiff 94.87805, bytes mismatch +0x35 (= existing best 94.88).
- Result: changed nothing. P2 wrong for PlaySound.

## T-b Roach FrameTick 0x00132414 (tb/) + FreeFall 0x00129063 (tb_ff/)
- ops: 4 VinceSwing.cpp:34-37 operators after Roach.cpp Vector3; hand form -> `Vector3 tovince = v0->GetWorldPosition() - _node->GetWorldPosition();`. Also ops_direct (direct-init) and ops_ptrs (`*v1 - *p`, stand-in pointers kept).
- All three: prologue `sub esp,0x30` (= retail) but operator- NOT inlined: `call ??G@YA?AUVector3@@ABU0@0@Z` at +0x58; first diff +0x13 push edi/mov edi,ecx vs retail push ebx/mov ebx,ecx (register allocation shifted by the call). base: only diff sub esp 0x24 vs 0x30. match_one ops root: objdiff 52.735634, bytes mismatch +0x13 (best was 81.57).
- Out-of-line COMDATs (coff_info): Roach ops.obj defines ??G@YA?AUVector3@@ABU0@0@Z (called); Roach base.obj none. FreeFall (flip 2) obj defines all four (??D@YA..ABU0@M@Z, ??D@YA..MABU0@@Z, ??H@YA, ??G@YA; 0x24/0x24/0x25/0x25 B, COMDAT, no .text reloc to them: FreeFall inlines all uses).
- comdat_search.py: those four bodies (no relocs) have 0 exact hits in retail default.xbe and prototype default.exe. derived/pdb_info/default/publics.json: no ??[DHG]@YA?AUVector3 (157 Vector3 entries, none free operators).
- FreeFall flip 2: va_dis rc 0; match_one scratch root: objdiff 100.0, bytes match (masked 0), flags /O1 /Oy; ledger src_sha256 = scratch file (1ba26e58...), not tracked (21635424...).

## T-c minizip 0x000388BB (tc/, tc5/)
- Retail: static register conventions: callee file in eax; getLong/getShort (0x3877D/0x38743) file eax, pX ebx; getByte (0x38711) file esi; DosDateToTmuDate (0x38874) ulDosDate edx, ptm ecx.
- draft.c = minizip 0.15 getByte/getShort/getLong/DosDateToTmuDate/GetCurrentFileInfoInternal, all `static`, ANSI defs, UNZ_BADZIPFILE -103; replaces the declaration at unzip.c:137-141. Build --all (guards on).
- Build attempts: (1) draft, unit opt: compiles; cl gives the static the retail convention (mov edi,eax ...); first diff +0x14 jmp target, cause DosDateToTmuDate inlined at +0xB6 (retail calls 0x38874); 743 vs 682 B. The 3 callers: va_dis rc 0 all. (2) noinl (diagnostic __declspec(noinline) on DosDate): callee 682 B va_dis rc 0. (3) kr (K&R DosDate def): still inlined, as (1). (4) --opt "/O1 /Oy /Ob1" mangled by Git Bash (invalid). (5) same with MSYS_NO_PATHCONV: va_dis rc 0 for callee, DosDate, getByte, getShort, getLong, 3 callers, and matched unzLocateFile/unzReadCurrentFile/unzCloseCurrentFile/unzClose.
- match_one root_uz: callers _unzGetCurrentFileInfo/_unzGoToFirstFile/_unzGoToNextFile PASS objdiff 100 + bytes match at unit opt AND at --control "/O1 /Oy /Ob1". Callee: objdiff 100.0 with /Ob1, 89.15686 at unit opt; bytes layer REFUSED (static symbol).
- Unit opt candidate: "/O1 /Oy /Ob1" (cl 7.1 /O1 auto-inlines; retail did not). Not changed in units.toml.
