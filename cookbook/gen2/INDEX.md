<!-- Cookbook index. One line per entry, appended by tools/cookbook_add.sh. Grep this file by tag or title; never read it whole; never read an entry you did not find here. -->
<!-- C<nnnn> | <title> | <tags> | <date> | <phase>/<task> | origin: <source section or report id> -->
C0035 | SUPERSEDED by C0058: delinked target: rel32 into its own section never gets a relocation | delink,relocation,objdiff,coff,rel32 | 2026-10-25 | 1.5/T12 | T12 relocscan residue
C0100 | Slow gate self-test: time each layer, scope costly globals to their own control | gate,self-test,wall-time,audit,relink,negative-control | 2026-10-27 | 2.6/T11 | T11 gate.py --self-test
C0083 | XBDM file write: delete then sendfile (204, payload, final 200), prove by change time | xbox,xbdm,runtime,write,wire | 2026-10-27 | 2.4/T6 | T5.1/T6 live deploy and restore
C0081 | Attended XBDM write client: exact-form guard, pinned path, binary mock | xbox,xbdm,runtime,write,mock,guard | 2026-10-27 | 2.4/T2 | T2 xbdm_deploy
C0080 | Relink a C++-EH function: stub + .xdata$x VA by reloc site, $-group sorts last, rename next piece <group>~ | relink,eh,funcinfo,ehhandler,xdata,comdat,link,group,substitution,reloc | 2026-10-26 | 2.3/T7 | T7.c2 fixture _Uninit_fill_n
C0079 | Whole-image substitution: skip unreferenced data COMDATs, rename unreachable inline dups, pin CRT names | relink,substitution,comdat,inline,opt-ref,crt,fltused,verifier | 2026-10-26 | 2.3/T6 | T6.c1 check whole image
C0078 | Whole-image relink from originals: bss cover, REL32-outside LNK2016, pinned header region | link,relink,xbe,rel32,lnk2016,bss,absolute,header,coff | 2026-10-26 | 2.3/T5 | T5.c1 check --originals
C0077 | Substitute our objects into a relinked section: split at matched VA, /ORDER slot, data split, REF, .sxdata pin | relink,substitution,order,comdat,data,rdata,opt-ref,sxdata,seh,link | 2026-10-26 | 2.3/T4 | T4.c2 + expert: check --units Globals,Main
C0076 | Relink a section from range-cut originals as ordered COMDATs: /ORDER underscore, REF+INCLUDE, dup-name export | link,relink,order,comdat,opt-ref,include,delink,thunk,ghidra | 2026-10-26 | 2.3/T4 | T4.c1 .text+.rdata ordered link
C0075 | Link a lone retail section: filler objects not absolute stubs; /SUBSYSTEM:XBOX ignores /BASE /ALIGN | link,relink,coff,filler,stub,subsystem,xbe,pe,reloc | 2026-10-26 | 2.3/T3 | T3.c1 relink XGRPH
C0074 | Write an XBE from a LINK 7.10 PE like imagebld (layout, rebase, TLS, thunk) | xbe,pe,imagebld,writer,tls,rebase,relink | 2026-10-26 | 2.3/T2 | T2.c1 xbe_write.py
C0061 | Accept a leaked value in history: blob-id list plus line carry for growing files | git,audit,firewall,allowlist,history,journal | 2026-10-26 | 2.1/T7 | T7.c1 audit_public address class
C0060 | Static check reads delinked target relocs; refuse stale cut; one-reloc-removed control | candidates,c0035,delink,relocation,rel32,negative-control | 2026-10-26 | 2.1/T5 | T5.c1 c0035 reads cut
C0058 | delinker trims intra-unit rel32 relocs (Trim superfluous PC-relative); trim off over-relocates | delink,relocation,objdiff,coff,rel32,ghidra | 2026-10-26 | 2.1/T3 | T3.c1 trim-off trial
C0099 | Clone commands through a config-value redacting wrapper (D46) | clone,d46,redact,audit,scratch,xbdm | 2026-10-27 | 2.6/T7 | T7.c1 inclone.py
C0095 | Probe a candidate's relink on a scratch matched list (gate._core), C++ EH case | relink,eh,probe,matched-set,c0080,gate | 2026-10-27 | 2.5/T10.1 | T10.1.c2 _Uninit_fill_n<Vector3>
C0057 | Completeness marker: delete first, write last over a digest; readers refuse | delink,cut,marker,refusal,generated | 2026-10-26 | 2.1/T1 | T1 2.1 cut.complete
