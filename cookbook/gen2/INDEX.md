<!-- Cookbook index. One line per entry, appended by tools/cookbook_add.sh. Grep this file by tag or title; never read it whole; never read an entry you did not find here. -->
<!-- C<nnnn> | <title> | <tags> | <date> | <phase>/<task> | origin: <source section or report id> -->
C0035 | SUPERSEDED by C0058: delinked target: rel32 into its own section never gets a relocation | delink,relocation,objdiff,coff,rel32 | 2026-10-25 | 1.5/T12 | T12 relocscan residue
C0100 | Slow gate self-test: time each layer, scope costly globals to their own control | gate,self-test,wall-time,audit,relink,negative-control | 2026-10-27 | 2.6/T11 | T11 gate.py --self-test
C0081 | Attended XBDM write client: exact-form guard, pinned path, binary mock | xbox,xbdm,runtime,write,mock,guard | 2026-10-27 | 2.4/T2 | T2 xbdm_deploy
C0080 | Relink a C++-EH function: stub + .xdata$x VA by reloc site, $-group sorts last, rename next piece <group>~ | relink,eh,funcinfo,ehhandler,xdata,comdat,link,group,substitution,reloc | 2026-10-26 | 2.3/T7 | T7.c2 fixture _Uninit_fill_n
C0060 | Static check reads delinked target relocs; refuse stale cut; one-reloc-removed control | candidates,c0035,delink,relocation,rel32,negative-control | 2026-10-26 | 2.1/T5 | T5.c1 c0035 reads cut
C0099 | Clone commands through a config-value redacting wrapper (D46) | clone,d46,redact,audit,scratch,xbdm | 2026-10-27 | 2.6/T7 | T7.c1 inclone.py
C0095 | Probe a candidate's relink on a scratch matched list (gate._core), C++ EH case | relink,eh,probe,matched-set,c0080,gate | 2026-10-27 | 2.5/T10.1 | T10.1.c2 _Uninit_fill_n<Vector3>
