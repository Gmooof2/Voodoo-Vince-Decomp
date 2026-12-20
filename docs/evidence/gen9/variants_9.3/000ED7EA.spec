{
 'base': [],
 'operand_dust_first': [
  ('    if ((v2 || v1) && _CritterType == CRITTER_TYPE_DUST)', '    if (_CritterType == CRITTER_TYPE_DUST && (v2 || v1))')],
 'operand_v1_or_v2': [
  ('    if ((v2 || v1) && _CritterType == CRITTER_TYPE_DUST)', '    if ((v1 || v2) && _CritterType == CRITTER_TYPE_DUST)')],
 'operand_delta_last': [
  ('    if (delta.y != 0.0f && !v2 && !v1)', '    if (!v2 && !v1 && delta.y != 0.0f)')],
 'operand_not_v1_first': [
  ('    if (delta.y != 0.0f && !v2 && !v1)', '    if (delta.y != 0.0f && !v1 && !v2)')],
 'merge_v2_inline': [
  ('    bool v2 = jorgeNode == v0;\n', ''),
  ('    if (delta.y != 0.0f && !v2 && !v1)', '    if (delta.y != 0.0f && jorgeNode != v0 && !v1)'),
  ('    if ((v2 || v1) && _CritterType == CRITTER_TYPE_DUST)', '    if ((jorgeNode == v0 || v1) && _CritterType == CRITTER_TYPE_DUST)'),
  ('    bool v4 = v2 && ', '    bool v4 = jorgeNode == v0 && ')],
 'stmt_HL34_v2_first': [
  ('    bool v2 = jorgeNode == v0;\n', ''),
  ('    bool v1 = _CritterType', '    bool v2 = jorgeNode == v0;\n    bool v1 = _CritterType')],
}
