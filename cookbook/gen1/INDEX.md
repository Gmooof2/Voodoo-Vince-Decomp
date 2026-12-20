<!-- Cookbook index. One line per entry, appended by tools/cookbook_add.sh. Grep this file by tag or title; never read it whole; never read an entry you did not find here. -->
<!-- C<nnnn> | <title> | <tags> | <date> | <phase>/<task> | origin: <source section or report id> -->
C0049 | Read-only XBDM client: guarded send path, candidate identify, loopback mock | xbox,xbdm,runtime,read-only,mock | 2026-10-26 | 1.7/T4 | T4 xbdm_probe
C0039 | VC 7.1 PDB proc signature: TPI type index, leaf 0x1008/0x1009 (not 16t) | pdb,tpi,signature,vc71,procedure | 2026-10-25 | 1.6/T2 | T2.c1 candidates.py sig
C0038 | Progress denominators: applied population, entry-byte class, doubtful buckets follow section | progress,denominator,xdk,coverage,applied | 2026-10-25 | 1.5/T7 | T7.c1 progress.py
C0019 | Classify retail XBE code: game / XDK / unidentified (module rule, byte denominator) | xdk,xbe,pdb,sections,coverage | 2026-10-25 | 1.3/T9 | T9.c1 xdk_report
C0016 | Delink one function headless; prove x86 COFF relocs vs XBE (reloc identity) | delink,ghidra,coff,reloc,objdiff,x86 | 2026-10-25 | 1.3/T6 | T6.c1 delink one + coff_info
C0011 | Classify proto procs in a later build: LIS anchors, gap windows, token difflib, decoy | proto_map,similarity,difflib,lis,anchor,decoy,reloc,jump-table | 2026-10-25 | 1.2/T9 | T9.c1 proto_map.py
C0007 | Rich header decode; /GL records C and C++ under one LTCG_C prodid | rich,pe,msvc,ltcg,toolchain | 2026-10-25 | 1.2/T5 | T5 fixtures cl 19.51.36260; R1.2-005
C0004 | Detect disassembly/hex-dump-shaped text runs without false positives | audit,firewall,regex,disassembly,calibration | 2026-10-25 | 1.1/T8 | T8.c1 calibration
C0054 | Ghidra FID names vary between fresh runs: reset them to DEFAULT before applying symbols | ghidra,delink,determinism,fid,repro,headless | 2026-10-26 | 1.8/T11 | T11 34 fresh runs, fix B g1-g3 + repro
C0053 | Ghidra fresh analysis nondeterministic at low rate: extern callee names | ghidra,delink,determinism,fid,repro | 2026-10-26 | 1.8/T5 | T5 clone vs WC hashes.txt
C0050 | XBDM wire on the box: default.exe module, base/size not header, known-true not build-proof | xbox,xbdm,runtime,wire,modules | 2026-10-26 | 1.7/T5 | T5 live readback
C0047 | git rev-list --objects names each blob once (first path); history fixtures need distinct bytes | git,history,audit,self-test | 2026-10-26 | 1.7/T7 | audit_public journal exemption
C0044 | default.pdb class/member TPI records are non-_ST forms (C0023 fix) | pdb,tpi,types,vc71,class,member,layout | 2026-10-25 | 1.6/T6 | T6.c1
C0037 | Verifier lock: fingerprint the gate's files and its loaded tools/ imports | gate,verifier,fingerprint,lock,d76,self-test | 2026-10-25 | 1.5/T6 | T6.c1 verifier_lock.py
C0017 | Byte-compare obj function vs XBE: resolve relocs, mask unknowns, negative controls | byte-compare,reloc,coff,verifier,negative-control,x86 | 2026-10-25 | 1.3/T7 | T7.c1 byte_compare.py
C0005 | pre-push hook: audit pushed blobs per ref, empty tree as OLD for new refs | git,hooks,pre-push,audit,firewall | 2026-10-25 | 1.1/T9 | T9 githooks/pre-push
