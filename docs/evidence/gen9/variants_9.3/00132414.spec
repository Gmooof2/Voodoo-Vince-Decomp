{
 'base': [],
 'decl_v1_first': [
  ('            const Vector3* p = &_node->GetWorldPosition();\n', ''),
  ('            Vector3 tovince(', '            const Vector3* p = &_node->GetWorldPosition();\n            Vector3 tovince(')],
 'decl_value_locals': [
  ('            const Vector3* p = &_node->GetWorldPosition();\n', '            Vector3 p = _node->GetWorldPosition();\n'),
  ('            const Vector3* v1 = &v0->GetWorldPosition();\n', '            Vector3 v1 = v0->GetWorldPosition();\n'),
  ('Vector3 tovince(v1->x - p->x, v1->y - p->y, v1->z - p->z);', 'Vector3 tovince(v1.x - p.x, v1.y - p.y, v1.z - p.z);')],
 'decl_value_locals_v1_first': [
  ('            const Vector3* p = &_node->GetWorldPosition();\n', ''),
  ('            const Vector3* v1 = &v0->GetWorldPosition();\n', '            Vector3 v1 = v0->GetWorldPosition();\n            Vector3 p = _node->GetWorldPosition();\n'),
  ('Vector3 tovince(v1->x - p->x, v1->y - p->y, v1->z - p->z);', 'Vector3 tovince(v1.x - p.x, v1.y - p.y, v1.z - p.z);')],
 'operand_xz_order': [
  ('tovince.z * tovince.z + tovince.x * tovince.x < alertRange * alertRange', 'tovince.x * tovince.x + tovince.z * tovince.z < alertRange * alertRange')],
 'split_cond_nested': [
  ('            if (tovince.y > alertCylBottom && tovince.y < alertCylTop\n                && tovince.z',
   '            if (tovince.y > alertCylBottom && tovince.y < alertCylTop)\n                if (tovince.z')],
}
