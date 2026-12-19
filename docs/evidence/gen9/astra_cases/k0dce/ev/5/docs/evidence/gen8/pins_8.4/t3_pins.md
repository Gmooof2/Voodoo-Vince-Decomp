## Fold-alias line (D103, C0130)
- name: `?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ` 0x00051F8C; proto public 0x00460492 (18 publics), proc length 0x3, masked-equal; retail ??_7PotionOfKnowledgeMain@@6B@ 0x001F7F90 slot 1 (+0x04)
- pin_hand line: `0x00051F8C	?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ	func	proto-pdb-public+retail-disasm	evidence-found	compiler_pin.md:927 ### Hand pins (8.4 T3)`
- compiler_pin.md:927:
  - `?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ` 0x00051F8C (size 0x3; D103 fold alias, C0130): retail ??_7PotionOfKnowledgeMain@@6B@ 0x001F7F90 slot 1 (+0x04); proto PDB public at proto 0x00460492 (18 publics incl. this one, proc length 0x3), that proto body masked-equal to retail 0x00051F8C; the same fold as the 4 alias lines of ### Hand pins (7.4 T16); no name_sites route proposes it (8.4 T3.c1 dry runs); row inserted before ?TestActivate@RidesCannonMain@@UBE_NXZ so that name stays the cut label (C0199); D103/C0130.
- symbols_pin row: `0x00051F8C func 0x3 ?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ proto-pdb-public+retail-disasm disasm-verified`; inserted before ?TestActivate@RidesCannonMain@@UBE_NXZ (symbols_pin.txt:9096 after insertion), which stays last
