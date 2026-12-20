{
 'base': [],
 'stmt_HL34_turnadj_first': [
  ('                    _wanderDir = dir;\n                    _wanderTurnAdjusting = true;\n', '                    _wanderTurnAdjusting = true;\n                    _wanderDir = dir;\n')],
 'operand_vel_dot_swap': [
  ('if (vel.y * normal.y + vel.z * normal.z + vel.x * normal.x < 0.0f)', 'if (normal.y * vel.y + normal.z * vel.z + normal.x * vel.x < 0.0f)')],
 'split_dir_scalar_group': [
  ('Vector3 dir = v0 - normal * 2.0f * dot;', 'Vector3 dir = v0 - normal * (2.0f * dot);')],
 'operand_dir_dot_first': [
  ('Vector3 dir = v0 - normal * 2.0f * dot;', 'Vector3 dir = v0 - normal * dot * 2.0f;')],
 'operand_wandermode_swap': [
  ('if ((_wanderMode == WANDER_PATROL || _wanderMode == WANDER_CHASE) && pManager', 'if ((_wanderMode == WANDER_CHASE || _wanderMode == WANDER_PATROL) && pManager')],
}
