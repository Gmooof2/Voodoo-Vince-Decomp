# 8.4 T11.c3 results: x87-order class levers (probe_form; specs beside this file)

Probe: `tools/probe_form.py <src> --spec <VA>_<lever>.spec` on the tracked draft (read only), own guard flipped.
Columns per tag: normdiff / hidden / size (B) / first differing offset. Retail sizes: DE552 416, DE0F6 177, DF5B7 378,
10A0EA 436, DD4A5 348, DDD76 229. "moved": normdiff below base, or equal with fewer hidden, size no farther from retail.
match_one only for a byte-equal tag (normdiff 0, hidden 0, retail size): none qualified, so 0 attempts everywhere.
PDB locals (free check, `pdb_types.py locals "Frustum::TrimFrustum"`): only rotVec, projPt named; v6/v7 are unnamed
temporaries in the prototype, so the thinker stand-ins were kept as written.

## 0x000DE552 Frustum::TrimFrustum (exemplar)
- base: 2 / 0 / 416 / +0x11A
- ref1 (Opus L1 + Fable L2), `000DE552_ref1.spec`:
  - ref7: 97 / 4 / 418 / +0x48. +0x11A fixed (v7.y loaded first), +0x11F ok, but +0x12A flipped (v7.y-side load first
    where retail keeps st(1) first) and +0x136 differs; loop dot-product swap at +0x48/+0x70 as T15.c2. Opus's reading
    "+0x11A fixed but +0x12A flipped" -> products coupled. moved n.
  - ref6: 95 / 4 / 418 / +0x48. +0x11A unchanged; +0x11D worse. moved n.
  - ref7p (`p.` in v7): ours text identical to ref7. moved n.
  - r3 (both bound, textbook order): 8 / 0 / 416 / +0x48. Whole rotVec region exact (+0x112..+0x14C equal retail);
    the 8 rows left are operand order in the loop dot products (+0x48, +0x4A, +0x81, +0x84, +0x9F, +0xA5, +0xA9,
    +0xAF). moved n (8 > 2), but the first form that makes the cross exact at retail size.
  - r3p (r3 with `p.` in v7; Opus t3 applied to r3): 10 / 0 / 416 / +0x48. moved n.
  - match_one 0; keep: probe-only.
- deadinit (Opus L2), `000DE552_deadinit.spec`:
  - mstore (control), dead7, dead7y: identical ours text, 51 / 3 / 420 / +0x11A (member stores alone cost 4 B and
    shift the rotVec block; the dead init adds nothing over the control). Opus's prediction "age is not the key" holds.
    moved n.
  - match_one 0; keep: probe-only.
- scalar (Fable L1), `000DE552_scalar.spec`:
  - s1: 43 / 3 / 420 / +0x12A. +0x11A and +0x11F fixed; +0x12A/+0x136 now load v7's slot first (Fable's s2 trigger),
    frame stays 0x6c.
  - s2 (scalar dead inits), s3 (v11 scalar for v7.x), s4 (textbook order): ours text identical to s1 for all three.
  - moved n; match_one 0; keep: probe-only.
- Read: both rank rules half-hold. Offset-then-age (Fable) predicts s1's +0x11A fix but not the +0x12A flip; the dead
  init is inert. Only both-bound + textbook order (r3) reproduces the cross; its cost moves to the dot products that
  T12.c24 tuned by the m/p/t reference mix. Next free probe (not run, lever cap 5): re-sweep the m/p/t mix of the
  first test and v4 on top of r3.

## 0x000DE0F6 GetPlaneEquation (thinker-named transfer)
- base: 11 / 0 / 177 / +0x4F
- ref1 `ref1v1` (binding moved to v1, v2 named): 26 / 0 / 177 / +0x3B; same ours text as dead2. moved n. probe-only.
- deadinit `dead2` (v2 named, dead-initialised before v1, member stores): 26 / 0 / 177 / +0x3B. moved n. probe-only.
- scalar `s1v1` (v1 as scalars v3..v5, v2 ref kept): 13 / 0 / 177 / +0x4F. moved n. probe-only.
- match_one 0. Untried and worth one probe: r3's form here (both ref-bound with textbook cross order; the guard's
  both-ref trial used the draft order).

## 0x000DF5B7 BSPnode::PointInTriangle
- base: 24 / 0 / 378 / +0x8A (pop esi schedule; the x87 rows follow from it)
- ref1 `ref3` (first block's v3 ref-bound): ours text identical to base. moved n. probe-only.
- deadinit `dead3` (v3 dead-initialised before v4, member stores): ours text identical to base. moved n. probe-only.
- scalar `s3` (v3 as scalars v7..v9): 90 / 5 / 366 / +0x8A. moved n. probe-only.
- match_one 0.

## 0x0010A0EA CameraManager::GetBlendedCamera
- base: 15 / 4 / 438 / +0x26 (the +0x26 string-literal push row is in base and every tag)
- ref1 `refq` (second block's pointer p as reference q): 24 / 11 / 439 / +0x03. moved n. probe-only.
- deadinit: n/a: no named Vector3 local is a product operand (temp is a copy target; products are pct x p->).
- scalar `s2` (the += operand's three products as scalars v2..v4): 3 / 0 / 436 / +0x26. moved y: retail size, the
  z-product spill gone, hidden 4 -> 0; left: the +0x26 row and the movsd vs vtable-load order at +0x106/+0x109 (the
  guard's first issue). Not byte-equal, so no match_one (brief rule). keep: landable (scalar stand-in, `// !FAKE:`),
  needs a match_one measure before landing.

## 0x000DD4A5 Matrix::AffineMultiply
- Fable's diagnostic, base ours vs retail (eax = m, ecx = this; 35 of 36 products parsed, the first at +0x04 is split
  by a mov): per product, first-loaded operand vs the other's field offset in its Vector4.
  - ours: 35/35 load the higher field offset first or a tie (24 higher, 11 tie, 0 lower): Fable's offset rule fits.
  - retail: 15 higher, 11 tie, 9 lower (products 4, 6, 7, 22, 23, 24, 29, 33, 34); every lower case loads an x
    component first (this.row[k].x against m.row[0].z, or m.row[j].x against this.row[k].y|z). The rule fits retail
    26/35.
  - 18 products differ: 3 are operand swaps of the same pair (4, 16, 29: this.row[k].x x m.row[0].z twice, one x*x
    tie), 15 are product-order differences inside a sum (row 0 v1, row 1 v3, row 2 v1..v3, row 3 v1).
  - definition order: both roots are parameters (this before m); ties go m first in 8 of 11 ours, 9 of 11 retail; no
    single root wins ties on either side.
- base: 36 / 0 / 348 / +0x2B
- ref1 `refr0` (this->row[0] ref-bound in block 0 only): 58 / 0 / 348 / +0x04. moved n. probe-only.
- deadinit: n/a: no named local root among the product operands (this->row, m.row); d is a store target.
- scalar `s0` (this->row[0] components as scalars in block 0): 141 / 0 / 368 / +0x00. moved n. probe-only.
- match_one 0.

## 0x000DDD76 Matrix::Orient
- base: 39 / 0 / 225 / +0x72
- ref1 `refv1` (scale stand-in v1 ref-bound): ours text identical to base. moved n. probe-only.
- deadinit `deadyb` (yb dead-initialised before v1): ours text identical to base. moved n. probe-only.
- scalar `sv1` (v1 as scalars v4..v6): 68 / 1 / 209 / +0x03. moved n. probe-only.
- match_one 0.

## 0x000DDC1E Matrix::View (thinker-named transfer)
- ref1, deadinit, scalar: n/a: every x87 op already matches retail; first diff +0xDA is a store vs fldz schedule (stop
  pack); the draft also depends on the inline-operator helper guard (barred from probing, D116/D117).

## Counts
rows tried 6 (DE552, DE0F6, DF5B7, 10A0EA, DD4A5, DDD76; DDC1E n/a); tags probed 25 (exemplar 12, siblings 13);
match_one attempts 0; matched 0; moved toward retail 1 (10A0EA s2); thinker runs 0 for siblings.

## 0x0010A0EA follow-up (T11.c5, on top of s2; columns nd / hidden / B)
- aim: +0x106 movsd (temp = *v1) vs call #2's vtable load (mov eax,[ecx]); +0x26 push row is in base too.
- s3 (p bound before temp): 21 / 6 / 436; frame 0x60 vs 0x54. moved n.
- s4 (temp default-built, then assigned): 3 / 0 / 436, identical to s2. moved n.
- s5 (GetWorldPosition bound to a ref, p = &q): 11 / 4 / 437. moved n.
- s6 (s2 minus the inliner comment line): 3 / 0 / 436, identical to s2. moved n.
- s7 (_oldCamCopy to a local before temp): 3 / 0 / 436, identical to s2. moved n.
- no byte-equal tag; match_one 0; not landed. best stays s2 (nd 3, 436 B = retail).
- x87 totals after follow-up: tags probed 30; match_one attempts 0; matched 0.
