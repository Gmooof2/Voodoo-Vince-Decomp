// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScript.h"
#include "Libs/Swamp/include/SwampScriptManager.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Apps/Vince/core/CritterManager.h"

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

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
    void StateTransition(unsigned int id, int lastState);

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
    VinceArrivalFrontPorchCutscene(SwampSceneNode* node);
    virtual void AnimationFinished(unsigned int id);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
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

// FUNCTION: USA 0x00094451
// PROTOTYPE: PREVIEW 0x0047F95F identical
SwampScript* VinceArrivalFrontPorchCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("FrontPorch\\FrontPorchCutscenes.cpp", 17) VinceArrivalFrontPorchCutscene(node);
}

// FUNCTION: USA 0x0009457B
void VinceArrivalFrontPorchCutscene::AnimationFinished(unsigned int id)
{
    StateTransition(id, STATE_LAST);
    if (id == ID_VINCE)
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_idle15"), true, false);
}

// FUNCTION: USA 0x00094687
VinceArrivalFrontPorchCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceArrivalFrontPorchCutscene", creationFunc);
}
