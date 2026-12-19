// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScript.h"
#include "Apps/Vince/core/CritterManager.h"

class CutsceneAnimationScript : public SwampScript { // NAME: proto-pdb:default.pdb
};

class CutsceneDriver : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual void AnimationFinished(unsigned int);                  // vtable+0x64
    virtual void AnimationTrigger(unsigned int, const SwampString&, float, float, unsigned int); // vtable+0x68
    static void BeginPlayback();
protected:
    virtual void Init();                                           // vtable+0x6C
    virtual void Cleanup();                                        // vtable+0x70
    virtual void SetState(int);                                    // vtable+0x74
    CutsceneAnimationScript* NewScript(SwampSceneNode* node, unsigned int id);

    char field_4C[0x78 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

class VinceArrivalFrontPorchCutscene : public CutsceneDriver { // NAME: proto-pdb:default.pdb
public:
    enum Ids { // NAME: proto-pdb:default.pdb
        ID_VINCE = 0x1
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_V_WALKSIN = 0x0,
        STATE_V_LOOKS = 0x1,
        STATE_LAST = 0x2
    };
protected:
    virtual void Init();
    virtual void Cleanup();
    virtual void SetState(int);

    Vince* _vince;                     // 0x78
    bool _wasWhammyReady;              // 0x7C
};
DECOMP_SIZE_ASSERT(VinceArrivalFrontPorchCutscene, 0x80);

// FUNCTION: USA 0x000943CC
void VinceArrivalFrontPorchCutscene::Init()
{
    CutsceneDriver::Init();
    _vince = pManager->GetVince();
    _vince->SetScript(NewScript(_vince, ID_VINCE));
    _vince->SetEdgeGlow(false);
    _vince->SetOption(SwampSceneNode::DontDraw, false, false);
    _wasWhammyReady = _vince->_whammyReady;
    _vince->SetWhammyReady(false);
    SetState(STATE_V_WALKSIN);
    BeginPlayback();
}
