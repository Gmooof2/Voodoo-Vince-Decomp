{
 'base': [],
 'stmt_early_return': [
  ('    if (sh._Resource || (parent && bAttach && parent->GetScript() && (flags & 0x20)))\n        PlaySound(',
   '    if (!sh._Resource && !(parent && bAttach && parent->GetScript() && (flags & 0x20)))\n        return;\n    PlaySound(')],
 'split_nested_return': [
  ('    if (sh._Resource || (parent && bAttach && parent->GetScript() && (flags & 0x20)))\n        PlaySound(',
   '    if (!sh._Resource) {\n        if (!parent || !bAttach || !parent->GetScript() || !(flags & 0x20))\n            return;\n    }\n    PlaySound(')],
 'operand_flags_first': [
  ('(parent && bAttach && parent->GetScript() && (flags & 0x20))', '((flags & 0x20) && parent && bAttach && parent->GetScript())')],
 'operand_bAttach_first': [
  ('(parent && bAttach && parent->GetScript() && (flags & 0x20))', '(bAttach && parent && parent->GetScript() && (flags & 0x20))')],
 'operand_alt_first': [
  ('    if (sh._Resource || (parent && bAttach && parent->GetScript() && (flags & 0x20)))',
   '    if ((parent && bAttach && parent->GetScript() && (flags & 0x20)) || sh._Resource)')],
 'operand_flags_ne0': [
  ('(flags & 0x20)))', '(flags & 0x20) != 0))')],
}
