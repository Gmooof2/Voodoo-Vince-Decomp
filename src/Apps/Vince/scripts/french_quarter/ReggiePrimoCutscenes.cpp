// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include "Libs/Swamp/include/SwampScriptManager.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Libs/Swamp/include/SwampGatorNode.h"

struct Vector3;

class CritterMain : public SwampScript {
public:
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class Critter : public GatorNode { // (GatorNode .. SwampSceneNode chain; not reached)
public:
    void SetLoadedNames(const SwampString& base, const SwampString& instance);

    char field_200[0x28C - 0x200];     // 0x200 (not reached)
    SwampString _baseName;             // 0x28C proto 0x27C
    SwampString _instanceName;         // 0x2A8 proto 0x298
    bool _shouldBeSaved;               // 0x2C4 proto 0x2B4
};

class Vince : public Critter {
};

class Locator { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetLocation() const { return _pos; }
    const Vector3& GetBasisVector(int i) const { return _basis[i]; }

    Vector3 _pos;                      // 0x00
    Quaternion _rot;                   // 0x0C
    Vector3 _basis[3];                 // 0x1C
};

class LocatorManager { // NAME: proto-pdb:default.pdb
public:
    Locator* Find(const SwampString& s) const;
};
extern LocatorManager* g_locatorManager; // NAME: proto-pdb:default.pdb

class FireFlyNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    char field_A4[0xCE - 0xA4];        // 0xA4 (not reached)
    bool _deleteWhenDone;              // 0xCE
};

class SwampParticleManager { // NAME: proto-pdb:default.pdb
public:
    FireFlyNode* Add(const SwampString&, const SwampString&, unsigned int, bool);
};
extern SwampParticleManager* g_particleManager; // NAME: proto-pdb:default.pdb

class GameCam { // NAME: proto-pdb:default.pdb
public:
    void SetShakeFactor(float shake, float duration);
};

class CameraManager { // NAME: proto-pdb:default.pdb
public:
    GameCam* Find(const SwampString&) const;
    const SwampString& GetCurCamName() const { return _curCamName; }

    char field_0[0xC];                 // 0x00
    SwampString _curCamName;           // 0x0C
};
extern CameraManager* g_CameraManager; // NAME: proto-pdb:default.pdb

class CritterManager {
public:
    Critter* Find(const SwampString&);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager;

class SteamRollerMain : public CritterMain {
public:
    SteamRollerMain(SwampSceneNode* node);
    virtual void Activate();
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(SteamRollerMain, 0xBC);

class PowerIconMain : public CritterMain {

    char field_BC[0xD8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(PowerIconMain, 0xD8);

class RewardPowerIconMain : public PowerIconMain {
};
DECOMP_SIZE_ASSERT(RewardPowerIconMain, 0xD8);

class RewardReggiePrimoMain : public RewardPowerIconMain {
public:
    RewardReggiePrimoMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(RewardReggiePrimoMain, 0xD8);

class AnimCam; // NAME: proto-pdb:default.pdb

class CutsceneDriver : public SwampScript {
public:
    virtual void AnimationFinished(unsigned int id);               // vtable+0x64
    virtual void AnimationTrigger(unsigned int id, const SwampString& name, float value, float prev, unsigned int bone); // vtable+0x68

protected:
    virtual void Init();                                           // vtable+0x6C
    virtual void Cleanup();                                        // vtable+0x70
public:
    virtual void SetState(int);                                    // vtable+0x74

protected:
    void StateTransition(unsigned int id, int lastState);
    AnimCam* NewCamera(const SwampString&);

public:
    char field_4C[0x54 - 0x4C];        // 0x4C (not reached)
    int _state;                        // 0x54
    char field_58[0x78 - 0x58];        // 0x58 (not reached)
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

class ReggiePrimoDieCutscene : public CutsceneDriver {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
    ReggiePrimoDieCutscene(SwampSceneNode* node);
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_DOEXPLOSION = 0x0
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_RPEXPLODE = 0x0,
        STATE_CANGASAPPEAR = 0x1,
        STATE_REGGIEYAPPING = 0x2,
        STATE_VINCEANNOYED = 0x3,
        STATE_LAST = 0x4
    };
    virtual void TimerEvent(unsigned int id);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
    virtual void SetState(int state);

    Vince* _vince;                     // 0x78
    Critter* _reggie;                  // 0x7C
    Critter* _primo;                   // 0x80
    Critter* _canGas;                  // 0x84
    Critter* _reggieWreckage;          // 0x88
    Critter* _reggieRemains;           // 0x8C
    Critter* _primoRemains;            // 0x90
    FireFlyNode* _rpBuildUp;           // 0x94
    bool _wasWhammyReady;              // 0x98
};
DECOMP_SIZE_ASSERT(ReggiePrimoDieCutscene, 0x9C);

class VinceSteamrollerCutscene : public CutsceneDriver {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
    enum States {
        STATE_POURGAS = 0x0,
        // 0x1..0xA: not used in this unit's bodies
        STATE_LAST = 0xB
    };
    virtual void AnimationFinished(unsigned int id);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_78[0x94 - 0x78];        // 0x78 (_vince .. _wasWhammyReady; not reached)
public:
    VinceSteamrollerCutscene(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceSteamrollerCutscene, 0x94);

// FUNCTION: USA 0x00082419
// NAME: proto-pdb:default.pdb
void ReggiePrimoDieCutscene::TimerEvent(unsigned int id)
{
    switch (id) {
    case TIMER_DOEXPLOSION: {
        _reggie->Invalidate();
        _reggie = 0;
        _reggieRemains->SetOption(2, false, false);
        _primo->Invalidate();
        _primo = 0;
        _primoRemains->SetOption(2, false, false);
        Locator* l = g_locatorManager->Find("locator_particleRPExplosion");
        // !FAKE: c2 code order; stand-in local; no PDB local for the new particle node (no before/after recorded)
        FireFlyNode* v0 = g_particleManager->Add("rpexplosion", "rpexplosion", 0, true);
        v0->_deleteWhenDone = true;
        v0->SetWorldPosition(l->GetLocation());
        _rpBuildUp->SetOption(2, true, false);
        g_CameraManager->Find(g_CameraManager->GetCurCamName())->SetShakeFactor(-0.8f, -1.0f);
        break;
    }
    }
}

// FUNCTION: USA 0x0008200E
// PROTOTYPE: PREVIEW 0x0046DF13 identical
// NAME: proto-pdb:default.pdb
void ReggiePrimoDieCutscene::SetState(int state)
{
    switch (state) {
    case STATE_RPEXPLODE: {
        NewCamera("camera_01");
        _reggie->StartAnimation(g_swamp->GetAnimationManager().Load("reggie_anticFlame"), false, false);
        _primo->StartAnimation(g_swamp->GetAnimationManager().Load("primo_anticFlame"), false, false);
        Locator* l = g_locatorManager->Find("locator_particleRPExplosion");
        _rpBuildUp = g_particleManager->Add("rpbuildup", "rpbuildup", 0, true);
        _rpBuildUp->SetWorldPosition(l->GetLocation());
        _rpBuildUp->SetFacing(l->GetBasisVector(2));
        RegisterTimerEvent(TIMER_DOEXPLOSION, 4.0f, false);
        break;
    }
    case STATE_CANGASAPPEAR: {
        NewCamera("camera_02");
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_steamroller01"), false, false);
        _canGas->StartAnimation(g_swamp->GetAnimationManager().Load("canGas_fall"), false, false);
        _canGas->SetOption(SwampSceneNode::DontDraw, false, false);
        _reggieWreckage->SetOption(SwampSceneNode::DontDraw, false, false);
        _reggieWreckage->StartAnimation(g_swamp->GetAnimationManager().Load("reggieWreckage_chunksFlying"), false, false);
        Critter* reward = pManager->Find("RewardReggiePrimo");
        reward->GetScript()->Message(this, 0x17, 0);
        break;
    }
    case STATE_REGGIEYAPPING:
        NewCamera("camera_03");
        _vince->SetOption(SwampSceneNode::DontDraw, true, false);
        _reggieWreckage->StartAnimation(g_swamp->GetAnimationManager().Load("reggieWreckage_stillTalking01"), false, false);
        break;
    case STATE_VINCEANNOYED:
        NewCamera("camera_04");
        _vince->SetOption(SwampSceneNode::DontDraw, false, false);
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_steamroller01b"), false, false);
        break;
    }
    _state = state;
}

// FUNCTION: USA 0x00081F59
// PROTOTYPE: PREVIEW 0x0046DE18 identical
void VinceSteamrollerCutscene::AnimationFinished(unsigned int id)
{
    StateTransition(id, STATE_LAST);
}

// FUNCTION: USA 0x00081FA8
// PROTOTYPE: PREVIEW 0x0046DEAD identical
SwampScript* SteamRollerMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("mainstreet\\ReggiePrimoCutscenes.cpp", 18) SteamRollerMain(node);
}

// FUNCTION: USA 0x00081FE7
// PROTOTYPE: PREVIEW 0x0046DEEC identical
SwampScript* RewardReggiePrimoMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("mainstreet\\ReggiePrimoCutscenes.cpp", 75) RewardReggiePrimoMain(node);
}

// FUNCTION: USA 0x00082F83
// NAME: proto-pdb:default.pdb
void Critter::SetLoadedNames(const SwampString& base, const SwampString& instance)
{
    _shouldBeSaved = true;
    _baseName = base;
    _instanceName = instance;
}

// FUNCTION: USA 0x00083CA9
// PROTOTYPE: PREVIEW 0x0046FB4F identical
SwampScript* ReggiePrimoDieCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("mainstreet\\ReggiePrimoCutscenes.cpp", 87) ReggiePrimoDieCutscene(node);
}

class WallBlockingSquareMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

// FUNCTION: USA 0x00083CD0
SwampScript* VinceSteamrollerCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("mainstreet\\ReggiePrimoCutscenes.cpp", 359) VinceSteamrollerCutscene(node);
}

// FUNCTION: USA 0x00083D83
SteamRollerMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SteamRollerMain", creationFunc);
}

// FUNCTION: USA 0x00083DBF
void SteamRollerMain::Activate()
{
    // !FAKE: c2 register allocation; neutral stand-in local; retail holds the vince in esi across the calls
    Vince* v0 = pManager->GetVince();
    v0->GetScript()->Message(this, 0x17, (void*)1); // VinceMain::MESSAGE_DROPOBJECT
    v0->PopScript();
    pManager->Find("activator_steamRoller")->Invalidate();
    SwampScriptManager::Instance().Create("VinceSteamrollerCutscene", 0);
}

// FUNCTION: USA 0x00083E48
WallBlockingSquareMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WallBlockingSquareMain", creationFunc);
}

// FUNCTION: USA 0x00083E84
RewardReggiePrimoMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("RewardReggiePrimoMain", creationFunc);
}

// FUNCTION: USA 0x00083EC0
ReggiePrimoDieCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ReggiePrimoDieCutscene", creationFunc);
}

// FUNCTION: USA 0x00083EFC
VinceSteamrollerCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceSteamrollerCutscene", creationFunc);
}
