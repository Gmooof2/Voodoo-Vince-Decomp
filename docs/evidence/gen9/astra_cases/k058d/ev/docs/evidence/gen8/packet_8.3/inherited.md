## 1. ??0ActivatorMain 0x00107F5C (symbols_pin.txt:5526, site-corr)

No existing route raises it (V1.1-V1.5):
- `--promote-corr`: route near, `route-near:no-agreeing-site` (as 8.2 T12 saw).
- `--promote-class`, `--promote-data`: no entry (data rows only).
- `--near`: reason `already` (sim 92.86, 3 agreeing sites in near_check); a sized site-corr line is never rewritten,
  so no near-corr line is written.
- Retag on a copy: `+site-corr+callee-bytes` and `+proto-neighbour+retail-bytes` -> `route-func:callee-bytes-differ`
  (proto proc length 53, retail size 60); `+anchor-window+caller-xref` -> `route-near:no-agreeing-site`;
  `+retail-xref` and `+retail-disasm` -> `hand-row-not-listed` (both need a pin_hand line).
- Why no site: pin_rows' site index is built from symbols.txt functions only. The one corresponding caller,
  ?creationFunc@ActivatorMain 0x00107F98, is a pin row (disasm-verified, fail-free) masked-equal to proto 0x004F292B;
  its rel32 at +0x1F reaches proto 0x004F28F6 (3 publics, a fold: the ctor's name and two others) and retail 0x00107F5C (V1.6).

Proposed hand line (V1.8-V1.11), replanted: passes, other rows moved 0:
- symbols_pin.txt:5526 retag in place: `0x00107F5C func 0x3C ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z proto-pdb-public+retail-disasm disasm-verified`
- pin_hand.txt: `0x00107F5C<TAB>??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z<TAB>func<TAB>proto-pdb-public+retail-disasm<TAB>evidence-found<TAB>compiler_pin.md:866 ### Hand pins (8.3 T2)`
- compiler_pin.md: a new `### Hand pins (8.3 T2)` heading after line 862 (line 864), one intro line, then the
  bullet at line 866, as V1.11 prints it. The line numbers hold only if compiler_pin.md still ends at line 862
  when this is applied.
- It would be wrong if 0x00107F5C were another class's ctor that the creationFunc call reaches through a fold or
  thunk. The evidence makes that unlikely: the caller is masked-equal and its proto call has a single public, and
  both ctors store the vptr at the same offset. pin_rows checks only that the name and VA appear in the bullet
  (`hand-va-not-in-evidence`), so it would not catch a wrong name. Only the D123 gate on a draft of the ctor
  would (objdiff and bytes against retail).

