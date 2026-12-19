- A file-scope static the prototype PDB holds only as a non-public record (D162, 8.3): declared `static` under the
  record's name N (`NAME: proto-pdb:default.pdb`); its pin and gate name is the emitted `_N`, never the record name as
  written. Not for shared names, `$S` guards, function-local statics or C++ static functions (D78).
