// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Apps/Vince/scripts/Sewers/SearchlightBeam.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Libs/Swamp/include/SwampGatorNode.h"

// FUNCTION: USA 0x000AB4F9
SearchlightBeam::SearchlightBeam(int parentBone, const Quaternion& baseRotation)
    : FogZone(g_swamp->GetModelManager().Load("suspendedLight_base"), Vector3(0.8f, 1.0f, 0.5f), 1.25f),
      _parentBone(parentBone), _baseRotation(baseRotation)
{
    _destAlphaBlend = 1;
    _Type = UI;
}

// FUNCTION: USA 0x000AB463
// PROTOTYPE: PREVIEW 0x00496285 identical
void SearchlightBeam::Update()
{
    if (_parentBone >= 0) {
        Vector3 pos;
        Quaternion rot;
        static_cast<GatorNode*>(GetParent())->GetBoneOrientation(_parentBone, rot, pos);
        // !FAKE: inliner; long-hand Quaternion product; no operator* in the PDB, five other forms tried (best 98.61)
        // Stands in for: SetRotation(rot * _baseRotation);   no operator* in the PDB; v0 and v1 are our names.
        Quaternion v1;
        {
            Quaternion v0 = rot;
            v0 *= _baseRotation;
            v1 = v0;
        }
        SetRotation(v1);
        SetLocation(pos);
    }
}
