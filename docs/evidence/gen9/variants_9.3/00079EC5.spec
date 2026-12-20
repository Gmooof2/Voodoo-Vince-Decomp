{
 'base': [],
 'merge_plain_ctor': [
  ('        {\n            Vector3 pos;\n            pos.x = GetCritter()->GetLocation().x;\n            // !FAKE: c2 scheduling; neutral stand-in local; y sum before the z copy, stored after it, lifts the z load ahead of y\'s fld (match_one 94.20 -> 97.10)\n            float v1 = GetCritter()->GetLocation().y + 0.1f;\n            pos.z = GetCritter()->GetLocation().z;\n            pos.y = v1;\n            GetCritter()->SetLocation(pos);\n        }\n',
   '        GetCritter()->SetLocation(Vector3(GetCritter()->GetLocation().x, GetCritter()->GetLocation().y + 0.1f, GetCritter()->GetLocation().z));\n')],
 'merge_y_after_z': [
  ('            float v1 = GetCritter()->GetLocation().y + 0.1f;\n', ''),
  ('            pos.y = v1;\n', '            pos.y = GetCritter()->GetLocation().y + 0.1f;\n')],
 'merge_y_before_z': [
  ('            float v1 = GetCritter()->GetLocation().y + 0.1f;\n', '            pos.y = GetCritter()->GetLocation().y + 0.1f;\n'),
  ('            pos.y = v1;\n', '')],
 'split_y_add': [
  ('            float v1 = GetCritter()->GetLocation().y + 0.1f;\n', '            float v1 = GetCritter()->GetLocation().y;\n            v1 += 0.1f;\n')],
 'split_D39_no_block': [
  ('        {\n            Vector3 pos;\n', '            Vector3 pos;\n'),
  ('            GetCritter()->SetLocation(pos);\n        }\n', '            GetCritter()->SetLocation(pos);\n')],
 'case_onscale_first': [
  ('    case STATE_NOTINWORLD:\n        GetCritter()->SetOption(SwampSceneNode::DontDraw, true, false);\n        break;\n', ''),
  ('            GetCritter()->SetLocation(pos);\n        }\n        break;\n', '            GetCritter()->SetLocation(pos);\n        }\n        break;\n    case STATE_NOTINWORLD:\n        GetCritter()->SetOption(SwampSceneNode::DontDraw, true, false);\n        break;\n')],
}
