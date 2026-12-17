# 8.4 T11.c2 stack-layout levers: results

Specs: `docs/evidence/gen8/wall_specs_8.4/<VA>_<lever>.spec` (base first). Tool: probe_form (free; never attempts), outputs in
scratch only (D46). Fields: normdiff base->tag | hidden total base->tag (kinds) | size ours/retail base->tag | frame base->tag
(retail frame) | moved toward retail | match_one runs, best | keep.
Moved = normdiff below base, or equal normdiff with fewer hidden, and size no farther from retail.
match_one only for a byte-equal tag (normdiff 0, hidden 0, retail size): none reached it, so 0 runs everywhere.
pdb_types locals ran on all 9 siblings (scratch only, never committed); offsets below cite it as "PDB".

## 0x000BD419 ModelResource::ModelResource (exemplar; retail frame 0x30)
- assign (Opus L1): assign, assignarg: nd 6->6 | hidden 5->5 (ebp) | 364/364 | 0x34->0x34 | n (both: ours listing = base
  : inert) | 0 | probe-only
- shared (Opus L2): shared, shared_inl, shared_top: nd 6->15 each | hidden 5->5 | 364/364 | 0x34->0x34 | n | 0 | probe-only
- reuse (Fable L1): reuse2 nd 6->14, hidden 5->0, 364/364, 0x34->0x30; reuse3 same as reuse2; reuse1 nd 15, hidden 5,
  0x34; reserve probes reuse2_noff (v0 replaces offset) and reuse2_outer (v0 declared before the loop): same as reuse2 |
  n (by rule: nd 14 > 6) | 0 | probe-only (form class needs a T12 ruling to keep)
  - reuse2/3 is the first form with retail's frame 0x30, per-arm stores and identical instructions; left: a 3-slot
    permutation (ours v0 on the dead param home bp+8, b -8, bones induction pointer -4; retail v0 -8, b -4, induction
    bp+8). Fable's else-arm store position is already right; the reserve went to the permutation and did not move it.
  - PDB (expert fact): no BSP* local, offset is unsigned int at bp-8: Opus's levers dropped to ~10%; both inert or worse.

## 0x000C9AE6 RegionTrigger::Save (retail frame 0x38; PDB typeStrings bp-0x18)
- assign: typeStrings split into declaration + 6 element stores: nd 14->14 | 16->16 (ebp) | 546/546 | 0x34->0x34 |
  n (ours listing = base) | 0 | probe-only
- shared: assigned SwampString v0 = Save() result: nd 14->170 | 16->1 | 546->579/546 | 0x34->0x50 | n | 0 | probe-only
- reuse: n/a: the shared-slot pair is typeStrings (const char*[6]) and a SwampString temp; no one-symbol form without an
  invented type

## 0x000DF873 BSPnode::SphereHitTag (retail frame 0xd4)
- assign: pct, bInside split: nd 0->0 | 32->32 (ebp) | 1163/1163 | 0xd4->0xd4 | n (ours listing = base) | 0 | probe-only
- shared: assigned v12 for the GetPlaneEquation sum temp (v2's last read): nd 0->323 | 32->17 | 1163->1172 | 0xd4->0xe0 |
  n | 0 | probe-only
- reuse: v2 itself holds the sum (componentwise +=): nd 0->40 | 32->56 | 1163/1163 | 0xd4->0xc8 | n | 0 | probe-only

## 0x000DE1FC TransformPlane (retail frame 0x40; PDB normalPt1 and normal1 both bp-0x24)
- assign: normal1 split: nd 13->34 | 7->14 | 230->238/230 | 0x4c->0x4c | n | 0 | probe-only
- shared: assigned v2 for the Normalize argument: nd 13->39 | 7->7 | 230->239 | 0x4c->0x58 | n | 0 | probe-only
- reuse: normalPt1 holds the difference at its last read: nd 13->39 | 7->16 | 230->239 | 0x4c->0x4c | n | 0 | probe-only

## 0x00137D6F DebugCam::Update (retail frame 0xa0; PDB turn 0x70)
- assign: turn split: nd 28->192 | 40->9 | 728->739/728 | 0xa0->0xa0 | n | 0 | probe-only
- shared: assigned Vector3 v10 replaces the ref-bound temp (v9's last read): nd 28->104 | 40->23 | 728->743 | 0xa0 | n | 0 |
  probe-only
- reuse: v9 scaled in place, `delta += v9`: nd 28->28 | 40->61 | 728/728 | 0xa0 | n (more hidden) | 0 | probe-only

## 0x0010EB1A CarriedObjectMain::Message (retail frame 0xe4)
- assign: dest split: nd 30->30 | 74->74 (ebp 53, target 21) | 1166/1163 | 0xf0->0xf0 | n (ours listing = base) | 0 | probe-only
- shared: assigned v12 = v2 for the copy temp: nd 30->30 | 74->74 | 1166/1163 | 0xf0 | n (ours listing = base) | 0 | probe-only
- reuse: `&v2` for the `&Vector3(v2)` copy temp: nd 30->226 | 74->30 | 1166->1154/1163 | 0xf0->0xe4 | n (size farther) |
  0 | probe-only; note: frame reaches retail's 0xe4, the code around it changes

## 0x00132414 RoachMain::FrameTick (retail frame 0x30; PDB alert floats bp-4/-8/-0xc, tovince -0x18)
- assign: three alert floats split: nd 1->1 | 2->2 | 177/177 | 0x24->0x24 | n (ours listing = base) | 0 | probe-only
- shared: n/a: retail keeps the GetWorldPosition temps apart from tovince (ours shares); no local+temp shared slot
- reuse: n/a: same reason

## 0x000D1C32 RumbleResource::GenSamples (retail frame 0xa8)
- assign: attackt, decayt, sustaint, releaset split in place: nd 20->20 | 20->20 | 2824/2824 | 0xa8 | n (ours listing = base) |
  0 | probe-only
- shared: n/a: the slot question is which dead param home (samples vs offset) the adsr floats take; no by-ref temp there
- reuse: n/a: same reason

## 0x000ED200 Critter::GetAngleDiff (retail frame 0x24; PDB mypos and cross both bp-0x24)
- assign: mypos, facing split: nd 9->82 | 2->0 | 206->226/210 | 0x24->0x30 | n | 0 | probe-only
- shared: n/a: retail's shared slot is two named locals (mypos, cross); no by-ref temp at a last read
- reuse: n/a: same reason

## 0x00029B3D WindyBits::Render (retail frame 0x194)
- assign: viewproj split (Opus named `view`; in this draft view is already uninitialised): nd 14->14 | 0->0 | 866/866 |
  0x194 | n (ours listing = base) | 0 | probe-only
- shared: n/a: no by-ref temp in a statement that last reads a named local
- reuse: viewproj receives the product directly (v0 dropped): nd 14->183 | 0->1 (target) | 866->847/866 | 0x194->0x154 |
  n | 0 | probe-only

## Counts
Rows tried 10 (exemplar + 9 siblings); probe tags 29 (exemplar 10, siblings 19); levers n/a 8; match_one attempts 0;
matched 0; moved toward retail 0; thinker runs 0 for siblings.
Init-vs-assign (Opus's rule): inert on 7 of 10 rows (ours listing = base on BD419, C9AE6, DF873, 10EB1A, 132414,
D1C32, 29B3D), worse on DE1FC, 137D6F, ED200. The reuse lever is the only one that reached retail's frame (BD419 0x30,
10EB1A 0xe4).
