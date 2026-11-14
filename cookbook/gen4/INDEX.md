<!-- Cookbook index. One line per entry, appended by tools/cookbook_add.sh. Grep this file by tag or title; never read it whole; never read an entry you did not find here. -->
<!-- C<nnnn> | <title> | <tags> | <date> | <phase>/<task> | origin: <source section or report id> -->
C0253 | Speed a locked linear scan (relink _link): bisect/sets, prove same link dir by hash | relink,performance,bisect,verifier_lock,gate,timing,self-test | 2026-11-04 | 4.4/T3 | T3.c1 relink speed-up
C0297 | Wrapper checks compare each rc with its want; prove by injected rcs on the old copy | walk,public,control,monkeypatch,rc,wrapper | 2026-11-06 | 4.5/T18.1 | T18.1.c1 public_walk G1
C0295 | bodies() extents run past the closing brace: test in-body by brace depth | provenance,lint,pragma,d116,body | 2026-11-05 | 4.5/T16.2 | T16.2.c2 G9 prov-pragma
C0292 | Control a git stream reader's short read (fake Popen) and audit gzip blobs decompressed with a cap | audit,control,negative-control,gzip,git,cat-file,d46,self-test | 2026-11-05 | 4.5/T16.1 | T16.1.c1 G7/G8
C0291 | Grade many reviewer citations against the code: dump the cited ranges into chunked scratch files, Read each whole | review,citations,outline,m24,gate-review,scratch | 2026-11-05 | 4.5/T15 | T15 merged D107 review
C0290 | Cast census diff by content; class rows by PDB base chain; pun dependence by trial | cast,census,pdb_types,base,hierarchy,pun,d117,trial | 2026-11-05 | 4.5/T14 | T14 + T14.c1
C0196 | Account for every row of a frozen set: generated doc, independent --check, drop/false-claim controls | naming,name_sites,provisional,residue,check,control,accounting | 2026-11-02 | 4.2/T11 | T11.c1 ede1913e
C0189 | Test a pin with no bytes: a pin-independent (proto dest, retail dest) site index | naming,pin,site-corr,bss,control,proto_map,check | 2026-11-01 | 4.2/T3 | T3.c2 pin-row check prototype
C0188 | Measure what a naming ruling frees: class blocker sites, rows that empty out | naming,blockers,census,pool_buckets,promote_route,hypothetical,control | 2026-11-01 | 4.2/T2 | T2.c1,c2 levers
C0186 | Comparing reloc symbols with table names: decoration reads as a mismatch | naming,symbols,decoration,control,xref | 2026-11-01 | 4.2/T1 | T1 near-callee-planted first draft
C0185 | Test what a wrong symbol name does: plant one pin, re-derive in a clone, source both ways | naming,pin,scratch,control,gate,provenance,name_scan | 2026-11-01 | 4.2/T1 | T1.c1 plants a, b1, b2, c
C0183 | Retail VA low nibble refutes /O2 /Ot: /Ot section align 16, /Os align 1 | msvc,opt,control,o2,os,ot,coff,section-align | 2026-11-01 | 4.1/T10 | T10 opt controls
C0175 | Land a speed route in a locked scanner: pin its assumptions from code objects, re-prove on the landed file | audit,verifier,lock,regex,python,plant,crlf,control | 2026-11-01 | 4.1/T3.1 | T3.1.c1 audit_public route
C0164 | Speed a per-line regex history scan without stored state: line memo, literal prefilter | audit,git,history,regex,timing,scratch | 2026-10-31 | 4.1/T1 | T1.c2 routes
C0287 | Find which output lines one input feeds: re-run main with that reader cut, diff | python,monkeypatch,ledger,naming_levers,trace,generated | 2026-11-05 | 4.5/T2 | T2 naming_levers ledger scratch
C0286 | Account for known check failures by exact site, with a stale check | check,accept-list,stale,name_sites,walk,public | 2026-11-05 | 4.4/T18 | T18.c2 name_sites check_cut
C0256 | Vtable slot pin pass: retail slot k vs our vtable slot k; remaining walls are access spelling, missing overrides, slot count | vtable,pins,relink,??_G,fold,swampscript,pin_rows,access,d78,audit | 2026-11-04 | 4.4/T4 | T4.c1
C0255 | Throw-info data names by a retail chain walk __TI->__CTA->__CT->??_R0; std::exception scope trap | rtti,throw,throw-info,pins,length_error,xlen,relink,pin_rows,stl | 2026-11-04 | 4.4/T4 | T4.c2
C0254 | Relink: same-name COMDAT rides a matched row; weak externals followed to default (C0215/C0217 lifted) | relink,comdat,weak,class105,tagindex,resourcehandle,vtable,control,wall | 2026-11-04 | 4.4/T3 | T3.c2
C0200 | Control for an accept path with no real instance yet: synthetic 1-byte COMDAT pair | relink,control,negative-control,self-test,comdat,fold | 2026-11-02 | 4.3/T3 | T3.c1 relink-fold control
C0198 | Fold-VA relink: several template copies at one folded address, by bytes and resolved relocs | relink,comdat,folded,fold-va,template,weak,resourcehandle,control | 2026-11-02 | 4.3/T2 | T2.c1 scratch prototype
C0195 | Caller-xref second pass --min-rows 1: pins free near rows; dry pass before --check-cut | naming,name_sites,caller-xref,proto-mismatch,residue,near-lane,pin,check-cut | 2026-11-02 | 4.2/T10 | T10.c1 f8e52a05
C0194 | Promote on evidence the locked checker lacks: writer filters, pin_rows replant decides | naming,pin,near-corr,pin_rows,replant,d115,symbols_pin | 2026-11-02 | 4.2/T9 | T9.c1 name_sites --promote-corr near route
C0193 | Promote pins with the locked checker as decider: pin_rows replant of a retagged copy | naming,pin,corr-verified,pin_rows,replant,d113,control,symbols_pin | 2026-11-02 | 4.2/T7 | T7.c1 name_sites --promote-corr
C0182 | Tell a call from a jump at a rel site: the opcode byte before the field | rel,call,jmp,opcode,sites,census,candidates | 2026-11-01 | 4.1/T9 | T9.c1 family census
C0178 | Concurrent JSONL append on Windows: open('a') tears rows; byte lock past EOF; race control staggers | windows,python,append,jsonl,ledger,lock,msvcrt,concurrency,match_one,parallel,workdir,control | 2026-11-01 | 4.1/T6 | T6 ledger stress
