{
 'base': [],
 'decl_HL27_pct_first': [
  ('        const Vector3* v[3];\n', '        float pct = -3.402823466e+38f;\n        const Vector3* v[3];\n'),
  ('        float pct = -3.402823466e+38f;\n        bool bInside = true;\n', '        bool bInside = true;\n')],
 'decl_bInside_first': [
  ('        float pct = -3.402823466e+38f;\n        bool bInside = true;\n', '        bool bInside = true;\n        float pct = -3.402823466e+38f;\n')],
 'stmt_HL34_tag_early': [
  ('    float endY = v0.x * end.x + v0.y * end.y + v0.z * end.z + v0.w;\n    result.tag = 0;\n', '    float endY = v0.x * end.x + v0.y * end.y + v0.z * end.z + v0.w;\n'),
  ('    result.pct = 3.402823466e+38f;\n', '    result.pct = 3.402823466e+38f;\n    result.tag = 0;\n')],
 'stmt_HL34_v_after_pct': [
  ('        const Vector3* v[3];\n        for (unsigned int v1 = 0; v1 < 3; v1++)\n            v[v1] = &info.bsp._vertexList[tri.pt[v1]];\n        float pct = -3.402823466e+38f;\n        bool bInside = true;\n',
   '        float pct = -3.402823466e+38f;\n        bool bInside = true;\n        const Vector3* v[3];\n        for (unsigned int v1 = 0; v1 < 3; v1++)\n            v[v1] = &info.bsp._vertexList[tri.pt[v1]];\n')],
 'decl_pctEdge_top': [
  ('            float pctEdge;\n', ''),
  ('        for (unsigned int v1 = 0; v1 < 3; v1++) {\n', '        for (unsigned int v1 = 0; v1 < 3; v1++) {\n            float pctEdge;\n')],
 'decl_t_top': [
  ('    SphereHitResult result;\n', '    SphereHitResult result;\n    unsigned int t;\n'),
  ('    for (unsigned int t = 0; t < GetNumTris(); t++) {', '    for (t = 0; t < GetNumTris(); t++) {')],
 'split_D39_tail_block': [
  ('            continue;\n        {\n            if (!bInside) {', '            continue;\n            if (!bInside) {'),
  ('        }\n    }\n    return result;', '    }\n    return result;')],
 'loop_C0581': [
  ('    for (unsigned int t = 0; t < GetNumTris(); t++) {', '    if (GetNumTris() == 0)\n        return result;\n    for (unsigned int t = 0; t < GetNumTris(); t++) {')],
}
