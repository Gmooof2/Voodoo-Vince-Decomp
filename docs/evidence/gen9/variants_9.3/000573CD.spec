{
 'base': [],
 'decl_row3_first': [
  ('    Vector3 row3;\n', ''),
  ('    Matrix matView;\n', '    Vector3 row3;\n    Matrix matView;\n')],
 'decl_matView_last': [
  ('    Matrix matView;\n', ''),
  ('    Vector3 row3;\n', '    Vector3 row3;\n    Matrix matView;\n')],
 'decl_q_first': [
  ('    Matrix matView;\n    Quaternion q = GetWorldRotation();\n', '    Quaternion q = GetWorldRotation();\n    Matrix matView;\n')],
 'split_D39_block1_merged': [
  ('    {\n        const Vector3* p = &GetWorldPosition();\n        Vector3 v0;\n        qinv.Apply(*p, v0);\n        row3 = v0;\n    }\n',
   '    const Vector3* p = &GetWorldPosition();\n    Vector3 v0;\n    qinv.Apply(*p, v0);\n    row3 = v0;\n')],
 'split_D39_block2_merged': [
  ('    {\n        // !FAKE: inliner; hand form of the Vector4 ctor (dropped above); no before/after recorded\n        Vector4 v1;\n        v1.x = -row3.x;\n        v1.y = -row3.y;\n        v1.z = -row3.z;\n        v1.w = 1.0f;\n        matView[3] = v1;\n    }\n',
   '    Vector4 v1;\n    v1.x = -row3.x;\n    v1.y = -row3.y;\n    v1.z = -row3.z;\n    v1.w = 1.0f;\n    matView[3] = v1;\n')],
 'stmt_HL34_matrix_late': [
  ('    qinv.Matrix(matView);\n', ''),
  ('    {\n        // !FAKE: inliner; hand form of the Vector4 ctor', '    qinv.Matrix(matView);\n    {\n        // !FAKE: inliner; hand form of the Vector4 ctor')],
}
