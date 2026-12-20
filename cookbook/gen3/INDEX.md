<!-- Cookbook index. One line per entry, appended by tools/cookbook_add.sh. Grep this file by tag or title; never read it whole; never read an entry you did not find here. -->
<!-- C<nnnn> | <title> | <tags> | <date> | <phase>/<task> | origin: <source section or report id> -->
C0164 | Counting comments: line-anchored greps miss trailing comments; scan with comment_spans | comments,census,readability,grep,provenance_lint | 2026-10-30 | 3.6/T5 | T5.c1 residue 1030 vs 3052
C0139 | name_sites --unit clobbered residue.jsonl (fixed 3.4 T1); full run before --check-cut | name_sites,residue,check-cut,naming,trap,crlf,windows | 2026-10-29 | 3.3/T19 | T19.c2 check-cut 634 FAIL
C0171 | A redacting wrapper over short config values also rewrites repo paths | d46,redact,audit,scratch | 2026-10-31 | 3.6/T12 | T12.c1 audit
C0116 | Body holes in created/split fns: fillHoles after createFn and splitAt | ghidra,delink,relocation,applysymbols,hole,body,name_sites | 2026-10-28 | 3.2/T10 | T10.c1 94b2eb11
C0114 | Route a seeded hand-edited TOML by in-place per-block edits | units,toml,seed,route,generated-doc | 2026-10-28 | 3.2/T8 | T8.c1 units_seed --route
C0107 | Split a merged Ghidra body at a pinned func; absorb a FUN_ fragment on grow | ghidra,applysymbols,split,body,grow,absorb,delink,pins,c0105,c0103 | 2026-10-27 | 3.2/T2 | T2.c1 split+absorb
C0105 | Grow a short Ghidra body to the pin size at ingest; refuse on overlap | ghidra,applysymbols,bodymax,body,delink,pins,candidates,d78 | 2026-10-27 | 3.1/T8 | T8.c1 grow pass
C0102 | Constant vs address at abs sites via proto .reloc; caller-xref second pass limits | naming,constants,reloc,proto_map,pool_buckets,site-corr,xref | 2026-10-27 | 3.1/T6 | T6.c1 name_sites constant rule
C0131 | Pin-only func rows need intra-unit REL32: delink _func_rows reads sized pins | delink,rel32,c0035,pins,check-cut,relocation | 2026-10-28 | 3.3/T9 | T9.c3 fold-alias pins
C0112 | MSVC typedef names are S_UDT records, not TPI names | pdb,tpi,s_udt,typedef,codeview,lint | 2026-10-28 | 3.2/T6 | T6.c1 cast census
C0108 | Ghidra no ref for pointer imm32/disp32: add USER_DEFINED DATA refs so the delinker relocates | ghidra,delink,relocation,applysymbols | 2026-10-27 | 3.2/T4 | T4.c1 9b742cd9
C0106 | Unit edges by byte chain (chain, chain-neighbour); outside procs as moved COMDATs | units,units.toml,delink,edge,chain,comdat,anchor,lis,proto_map,inconsistent | 2026-10-27 | 3.2/T1 | T1.c1 Init#7, Switch#331
