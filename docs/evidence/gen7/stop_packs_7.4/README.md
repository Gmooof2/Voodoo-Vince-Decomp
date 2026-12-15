# Stop packs, 7.4 (C0053)

Moved from `.run/7.4/stop/` at 7.4 T22. `packs.py` writes one side-by-side pack per at-stop row plus `INDEX.tsv`
(7.4 T20.c1; T20's 29 rows in `ROWS`, its hand-written untried forms in `EXPERIMENTS`: edit both for a new round).

Run: `PY docs/evidence/gen7/stop_packs_7.4/packs.py --out .run/<phase>/stop [VA ...]`. Packs hold game bytes (D46):
`--out` outside `.run/` is refused, and packs are never committed. Scratch unit copies go to `<out>/work/` and are deleted.
Checked at T22 from this folder: `--out docs/x` refused; 0x000B3964 pack byte-identical to T20's, 0x00079EC5 and
0x0002A7C6 differ only by T20's later drafts and ledger rows.

Cited by: `cookbook/C0053.md`; the `// need:` guard notes of Hannah FrameTick 0x0002A7C6 (Hannah.cpp) and FlourSack Load
0x00079EC5 (FlourSack.cpp).

## Draft kept from scratch: RootNode::GetFogShaderParameters 0x000B3964

Not in src: SwampScene's unit opt is unknown in `config/retail/units.toml`, so the build refuses it (7.4 T20,
validation.md V7.4-T9). Free probe at `/O1 /Oy` (7.4 T20.c4): 49 B vs 54 B, equal but the g_swamp reload before the
renderer read (one load kept; camera in edx not eax). WALL D116 (both thinker models): the reload needs the barred
volatile read. Goes to src, under `#ifdef NON_MATCHING` with this header, once the unit's opt is set.
RootNode (0xB0): `_fogColor` 0xA4 (unsigned long), `_fogDistance` 0xA8, `_fogDensity` 0xAC (float).

```cpp
// FUNCTION: USA 0x000B3964
// NAME: proto-pdb:default.pdb
void RootNode::GetFogShaderParameters(float* densityMultiplier, float* distanceAdjustment) const
{
    // !FAKE: x87 operand order; stand-in local; the PDB records no local for the shared quotient (st(0) in retail)
    float d = _fogDensity / g_swamp->GetCamera()->GetFarPlane();
    *densityMultiplier = d / g_swamp->GetRenderer().GetProjectionScaleFactor();
    *distanceAdjustment = d * _fogDistance;
}
```
