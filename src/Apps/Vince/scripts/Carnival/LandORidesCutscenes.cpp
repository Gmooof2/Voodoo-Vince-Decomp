// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Apps/Vince/core/Vince.h"

class Locator { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetLocation() const { return _pos; }
    const Vector3& GetBasisVector(int i) const { return _basis[i]; }

    Vector3 _pos;                      // 0x00
    Quaternion _rot;                   // 0x0C
    Vector3 _basis[3];                 // 0x1C
    char field_40[0x48 - 0x40];        // 0x40 (_zone, _script; not reached)
};
DECOMP_SIZE_ASSERT(Locator, 0x48);

class LocatorManager { // NAME: proto-pdb:default.pdb
public:
    Locator* Find(const SwampString& s) const;
};
extern LocatorManager* g_locatorManager; // NAME: proto-pdb:default.pdb

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class AnimCam;

class CutsceneDriver : public SwampScript {
protected:
    virtual void AnimationFinished(unsigned int);                  // vtable+0x64
    virtual void AnimationTrigger(unsigned int, const SwampString&, float, float, unsigned int); // vtable+0x68
    virtual void Init();                                           // vtable+0x6C
    virtual void Cleanup();                                        // vtable+0x70
    virtual void SetState(int);                                    // vtable+0x74
    AnimCam* NewCamera(const SwampString&);
    void StateTransition(unsigned int, int);

    char field_4C[0x54 - 0x4C];        // 0x4C (not reached)
    int _state;                        // 0x54
    char field_58[0x78 - 0x58];        // 0x58 (not reached)
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

class VinceRidesChopperCutscene : public CutsceneDriver {
public:
    enum States {
        STATE_V_RIDES1 = 0x0,
        STATE_V_RIDES2 = 0x1,
        STATE_V_RIDES3 = 0x2,
        STATE_LAST = 0x3
    };
    VinceRidesChopperCutscene(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
protected:
    virtual void Cleanup();
private:
    virtual void SetState(int state);

    Vince* _vince;                     // 0x78
    Critter* _chopper;                 // 0x7C
    bool _wasWhammyReady;              // 0x80
};
DECOMP_SIZE_ASSERT(VinceRidesChopperCutscene, 0x84);

class KosmoAppearsLORCutscene : public CutsceneDriver {
public:
    enum Timers {
        TIMER_KOSMOFADE = 0x0
    };
    enum States {
        STATE_V_WALKSIN = 0x0,
        STATE_K_APPEARS = 0x1,
        STATE_K_OTS = 0x2,
        STATE_K_CONTINUES = 0x3,
        STATE_LAST = 0x4
    };
    enum Ids {
        ID_VINCE = 0x1,
        ID_KOSMO = 0x2
    };
    KosmoAppearsLORCutscene(SwampSceneNode* node);
    virtual void AnimationFinished(unsigned int id);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
    virtual void SetState(int state);

    Vince* _vince;                     // 0x78
    GatorNode* _kosmo;                 // 0x7C
    char field_80[0x8C - 0x80];        // 0x80 (not reached)
};
DECOMP_SIZE_ASSERT(KosmoAppearsLORCutscene, 0x8C);

class VinceListeningToKosmoLOR : public SwampScript {
public:
    VinceListeningToKosmoLOR(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
    enum States {
        STATE_IDLE = 0x0,
        STATE_FIDGET = 0x1
    };
    virtual void TimerEvent(unsigned int timerId);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    int _state;                        // 0x4C
    Vince* _vince;                     // 0x50
    int _idle;                         // 0x54
};
DECOMP_SIZE_ASSERT(VinceListeningToKosmoLOR, 0x58);

// FUNCTION: USA 0x0005171A
void VinceListeningToKosmoLOR::TimerEvent(unsigned int timerId)
{
    if (_state == STATE_IDLE) {
        switch (_idle) {
        case 0:
            _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_idle02"), false, false);
            break;
        case 1:
            _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_idle04"), false, false);
            break;
        case 2:
            _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_idle12"), false, false);
            break;
        default:
            _idle = 0;
            return;
        }
        _idle++;
        _state = STATE_FIDGET;
    }
}

// FUNCTION: USA 0x00051934
void VinceRidesChopperCutscene::Cleanup()
{
    CutsceneDriver::Cleanup();
    // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before the _vince calls
    Locator* p = g_locatorManager->Find("locator_vinceend");
    _vince->PopScript();
    _vince->SetOption(SwampSceneNode::DontDraw, true, false);
    _vince->SetWorldPosition(p->GetLocation());
    _vince->SetFacing(p->GetBasisVector(2));
    _vince->SetWhammyReady(_wasWhammyReady);
    _chopper->PopScript();
    _chopper->ReturnToHome();
    _chopper->GetScript()->Message(this, 0x14, 0);
    InvalidateScript();
}

// FUNCTION: USA 0x00051464
void KosmoAppearsLORCutscene::AnimationFinished(unsigned int id)
{
    StateTransition(id, STATE_LAST);
    if (id == ID_VINCE && _state == STATE_V_WALKSIN) {
        _vince->PopScript();
        _vince->SetScript("VinceListeningToKosmoLOR");
    }
}

// FUNCTION: USA 0x000514B5
void KosmoAppearsLORCutscene::SetState(int state)
{
    switch (state) {
    case STATE_V_WALKSIN:
        NewCamera("camera_00");
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_walkstop_short"), false, false);
        break;
    case STATE_K_APPEARS:
        NewCamera("camera_01");
        _kosmo->StartAnimation(g_swamp->GetAnimationManager().Load("kosmoHead_landRides001"), false, false);
        _kosmo->SetOption(SwampSceneNode::DontDraw, false, false);
        break;
    case STATE_K_OTS:
        NewCamera("camera_02");
        break;
    case STATE_K_CONTINUES:
        NewCamera("camera_03");
        RegisterTimerEvent(TIMER_KOSMOFADE, 2.6f, false);
        break;
    }
    _state = state;
}

// FUNCTION: USA 0x000519D8
void VinceRidesChopperCutscene::SetState(int state)
{
    switch (state) {
    case STATE_V_RIDES1:
        NewCamera("camera_LOR_01");
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_LOR_chopperRide"), false, false);
        _chopper->StartAnimation(g_swamp->GetAnimationManager().Load("chopper_LOR_chopperRide"), false, false);
        break;
    case STATE_V_RIDES2:
        NewCamera("camera_LOR_02");
        break;
    case STATE_V_RIDES3:
        NewCamera("camera_LOR_03");
        break;
    }
    _state = state;
}

// FUNCTION: USA 0x00051AF1
// PROTOTYPE: PREVIEW 0x0043E905 identical
SwampScript* VinceListeningToKosmoLOR::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORidesCutscenes.cpp", 221) VinceListeningToKosmoLOR(node);
}

// FUNCTION: USA 0x00051B3F
// PROTOTYPE: PREVIEW 0x0043E953 identical
SwampScript* VinceRidesChopperCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORidesCutscenes.cpp", 292) VinceRidesChopperCutscene(node);
}

// FUNCTION: USA 0x00051EB1
// PROTOTYPE: PREVIEW 0x0043ECA9 identical
SwampScript* KosmoAppearsLORCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORidesCutscenes.cpp", 19) KosmoAppearsLORCutscene(node);
}

// FUNCTION: USA 0x00051ED8
KosmoAppearsLORCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("KosmoAppearsLORCutscene", creationFunc);
}

// FUNCTION: USA 0x00051F14
VinceListeningToKosmoLOR::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceListeningToKosmoLOR", creationFunc);
}

// FUNCTION: USA 0x00051F50
VinceRidesChopperCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceRidesChopperCutscene", creationFunc);
}
