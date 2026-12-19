// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include "Libs/SwampShared/SwampResource.h"
#include "Libs/Swamp/include/SwampGatorNode.h"
#include "Libs/Swamp/include/SwampScript.h"
#include "Apps/Vince/core/Critter.h"
#include "Apps/Vince/core/CritterMain.h"
#include "Apps/Vince/core/CritterManager.h"
#include "Apps/Vince/core/CameraManager.h"

class AnimCam : public GameCam { // NAME: proto-pdb:default.pdb
public:
    static AnimCam* SwitchTo(const SwampString& name, float hold, bool reverse, float transition);
    ResourceHandle<AnimationControl> GetAnimHandle() { return _camPath; }

    char field_A4[0x124 - 0xA4];       // 0xA4 (not reached)
    ResourceHandle<AnimationControl> _camPath; // 0x124
};

class VinceCam : public GameCam { // NAME: proto-pdb:default.pdb
public:
    void ResetLocation(bool);
};

enum {
    MESSAGE_VINCEDIED = 0x2,
    MESSAGE_GAMESTART = 0x6,
    MESSAGE_READY = 0x8
};

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class LevelScript : public SwampScript {

    char field_4C[0x64 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class BoltroidBattleRegionMain : public LevelScript {
public:
    BoltroidBattleRegionMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_64[0x68 - 0x64];        // 0x64 (not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(BoltroidBattleRegionMain, 0x68);

class TrainCollideRegionMain : public SwampScript {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    TrainCollideRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode* node);
    virtual void LeavingRegion(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(TrainCollideRegionMain, 0x4C);

class TrainMain : public CritterMain {
public:
    enum Messages {
        MESSAGE_START_PATH1 = 0x14,
        MESSAGE_START_PATH2 = 0x15,
        MESSAGE_START_PATH3 = 0x16,
        MESSAGE_VINCEINSWEETSPOT = 0x17,
        MESSAGE_SETCOLLIDABLE = 0x18
    };
    enum States {
        STATE_HIDDEN = 0,
        STATE_PATH1 = 1,
        STATE_PATH2 = 2,
        STATE_PATH3 = 3
    };
    TrainMain(SwampSceneNode* node);
    virtual void AnimationFinished();
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);
    Critter* GetTrain() { return (Critter*)_node; }
protected:
    virtual void SetState(int state);

    static int _hiddenTrainCount;
public:

    ResourceHandle<AnimationResource> _animPath1; // 0xBC
    ResourceHandle<AnimationResource> _animPath2; // 0xC0
    ResourceHandle<AnimationResource> _animPath3; // 0xC4
    bool _vinceInSweetSpot;            // 0xC8
};
DECOMP_SIZE_ASSERT(TrainMain, 0xCC);

class Train_AaMain : public TrainMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Train_AaMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Train_AaMain, 0xCC);

class Train_AbMain : public TrainMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Train_AbMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Train_AbMain, 0xCC);

class TrainSwitchMain : public CritterMain {
public:
    enum Messages {
        MESSAGE_DISABLE = 0x14,
        MESSAGE_ENABLE = 0x15
    };
    enum Timers {
        TIMER_CAMERA_0 = 0,
        TIMER_CAMERA_1 = 1,
        TIMER_CAMERA_2 = 2
    };
    enum States {
        STATE_OFF = 0,
        STATE_ON = 1
    };
    virtual bool TestActivate() const;
    virtual void AnimationFinished();
    virtual int GetTrainMessage() = 0;                             // vtable+0x70
protected:
    virtual void SetState(int state);
public:

    ResourceHandle<AnimationResource> _animThrowSwitch; // 0xBC
    SwampString _cameraSequence[3];    // 0xC0
    bool _enabled;                     // 0x114
};
DECOMP_SIZE_ASSERT(TrainSwitchMain, 0x118);

class TrainSwitchAMain : public TrainSwitchMain {
public:
    virtual int GetTrainMessage();
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    TrainSwitchAMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(TrainSwitchAMain, 0x118);

class TrainSwitchBMain : public TrainSwitchMain {
public:
    virtual int GetTrainMessage();
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    TrainSwitchBMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(TrainSwitchBMain, 0x118);

class TrainSwitchCMain : public TrainSwitchMain {
public:
    virtual int GetTrainMessage();
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    TrainSwitchCMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(TrainSwitchCMain, 0x118);

class BasicDoorMain : public CritterMain {
public:
    enum State {
        STATE_CLOSED = 0,
        STATE_OPEN = 1
    };
    virtual void Message(SwampScript* source, int message, void* data);

    char field_BC[0x110 - 0xBC];       // 0xBC
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

class EntryHatchMain : public BasicDoorMain {
public:
    virtual void Message(SwampScript* source, int message, void* data);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    EntryHatchMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(EntryHatchMain, 0x110);

// FUNCTION: USA 0x000946F7
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (7.4 T19.c11)
// need: fold 0x000946F7 is already emitted by matched fflycontroller.obj (?Set@FFlyControllerV3 slot); precheck relink `our ranges overlap at 0x000946F7` (C0390 caveat)
void TrainMain::Load(const BeepTDF& tdf)
{
}
#endif

// FUNCTION: USA 0x000946FA
SwampScript* TrainCollideRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\boltroidbattle\\BoltroidBattle.h", 188) TrainCollideRegionMain(node);
}

// FUNCTION: USA 0x00095801
void TrainCollideRegionMain::EnteringRegion(SwampSceneNode* node)
{
    // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before the GetScript calls
    Critter* p = pManager->Find("train_aa");
    p->GetScript()->Message(this, TrainMain::MESSAGE_VINCEINSWEETSPOT, (void*)1);
    p->GetScript()->Message(this, TrainMain::MESSAGE_SETCOLLIDABLE, (void*)0);
    p = pManager->Find("train_ab");
    p->GetScript()->Message(this, TrainMain::MESSAGE_SETCOLLIDABLE, (void*)0);
}

// FUNCTION: USA 0x0009589E
void TrainCollideRegionMain::LeavingRegion(SwampSceneNode* node)
{
    // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before the GetScript calls
    Critter* p = pManager->Find("train_aa");
    p->GetScript()->Message(this, TrainMain::MESSAGE_VINCEINSWEETSPOT, (void*)0);
    p->GetScript()->Message(this, TrainMain::MESSAGE_SETCOLLIDABLE, (void*)1);
    p = pManager->Find("train_ab");
    p->GetScript()->Message(this, TrainMain::MESSAGE_SETCOLLIDABLE, (void*)1);
}

// FUNCTION: USA 0x0009593B
SwampScript* Train_AaMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\boltroidbattle\\BoltroidBattle.h", 85) Train_AaMain(node);
}

// FUNCTION: USA 0x00095962
SwampScript* Train_AbMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\boltroidbattle\\BoltroidBattle.h", 93) Train_AbMain(node);
}

// FUNCTION: USA 0x00095A7F
SwampScript* TrainSwitchAMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\boltroidbattle\\BoltroidBattle.h", 142) TrainSwitchAMain(node);
}

// FUNCTION: USA 0x00095AA9
SwampScript* TrainSwitchBMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\boltroidbattle\\BoltroidBattle.h", 156) TrainSwitchBMain(node);
}

// FUNCTION: USA 0x00095AD3
SwampScript* TrainSwitchCMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\boltroidbattle\\BoltroidBattle.h", 170) TrainSwitchCMain(node);
}

// FUNCTION: USA 0x00095BBD
SwampScript* EntryHatchMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\boltroidbattle\\BoltroidBattle.h", 38) EntryHatchMain(node);
}

// FUNCTION: USA 0x00095BE4
// PROTOTYPE: PREVIEW 0x00480F55 identical
SwampScript* BoltroidBattleRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\boltroidbattle\\BoltroidBattle.h", 18) BoltroidBattleRegionMain(node);
}

// FUNCTION: USA 0x00094721
void TrainMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_VINCEDIED:
    case MESSAGE_GAMESTART:
        SetState(STATE_HIDDEN);
        break;
    case MESSAGE_START_PATH1:
        SetState(STATE_PATH1);
        break;
    case MESSAGE_START_PATH2:
        SetState(STATE_PATH2);
        break;
    case MESSAGE_START_PATH3:
        SetState(STATE_PATH3);
        break;
    case MESSAGE_VINCEINSWEETSPOT:
        _vinceInSweetSpot = data != 0;
        break;
    case MESSAGE_SETCOLLIDABLE:
        // !FAKE: inliner; hand form of CollidableNode::SetCollidable; _collidable (0xA8) sits in SwampGatorNode.h's opaque field_A4 span
        // Stands in for: GetTrain()->SetCollidable(data != 0);
        GetTrain()->field_A4[4] = data != 0;
        break;
    default:
        CritterMain::Message(source, message, data);
        break;
    }
}

class Globals { // NAME: proto-pdb:default.pdb
public:
    float GetBoltroidTrainPath1Speed() const { return _boltroidTrainPath1Speed; }
    float GetBoltroidTrainPath2Speed() const { return _boltroidTrainPath2Speed; }
    float GetBoltroidTrainPath3Speed() const { return _boltroidTrainPath3Speed; }

    char field_0[0x5C8];               // 0x00
    float _boltroidTrainPath1Speed;    // 0x5C8
    float _boltroidTrainPath2Speed;    // 0x5CC
    float _boltroidTrainPath3Speed;    // 0x5D0
};

extern Globals gSettings; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x000948A6
// PROTOTYPE: PREVIEW 0x0047FD56 identical
#ifdef NON_MATCHING
// best: match_one objdiff 100.0 + bytes match (7.3 T20.c2)
// need: pin ?AnimationFinished@TrainMain at unnamed slot +18 0x00094DD2 (??_7 0x001E4F98); fold-alias pin ??_GTrainMain at slot-0 fold 0x00090CA4; _hiddenTrainCount site-corr (I10) (7.4 T19.c4 screen; +28/+54/+58 named now)
TrainMain::TrainMain(SwampSceneNode* node) : CritterMain(node)
{
    _vinceInSweetSpot = false;
    // !FAKE: inliner; hand form of GatorNode::SetMovingPlatform; _movingPlatform (0xC0) sits in SwampGatorNode.h's opaque field_B4 span; no before/after recorded
    // Stands in for: GetTrain()->SetMovingPlatform(true);
    GetTrain()->field_B4[0xC] = true;
    _state = -1;
    _hiddenTrainCount = 0;
}
#endif

// FUNCTION: USA 0x00094DD2
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 88.06, extent 0xA6 != 0xA7 (T7.c1, 4 att): register choice only; retail holds the three 0 args
// (_Tidy, Message data, SetState) in edi (xor edi,edi; push ebx) and p in ebx, ours pushes 0 thrice and keeps p in edi
// (C0545 web weight); tried: p = 0 init, a shared int zero, default first (unchanged)
void TrainMain::AnimationFinished()
{
    Critter* p;
    switch (_state) {
    case STATE_PATH1:
        p = pManager->Find("trainSwitchA");
        break;
    case STATE_PATH2:
        p = pManager->Find("trainSwitchB");
        break;
    case STATE_PATH3:
        p = pManager->Find("trainSwitchC");
        break;
    default:
        return;
    }
    p->GetScript()->Message(this, MESSAGE_READY, 0);
    SetState(STATE_HIDDEN);
}
#endif

// FUNCTION: USA 0x00094E79
void TrainMain::SetState(int state)
{
    if (_state == STATE_HIDDEN)
        _hiddenTrainCount--;
    _state = state;
    switch (state) {
    case STATE_HIDDEN:
        GetTrain()->StartAnimation(ResourceHandle<AnimationResource>(), false, false);
        GetTrain()->SetOption(SwampSceneNode::DontDraw, true, false);
        _hiddenTrainCount++;
        if (_hiddenTrainCount == 2) {
            Critter* trainSwitch = pManager->Find("trainSwitchA");
            trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_ENABLE, 0);
            trainSwitch = pManager->Find("trainSwitchB");
            trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_ENABLE, 0);
            trainSwitch = pManager->Find("trainSwitchC");
            trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_ENABLE, 0);
        }
        break;
    case STATE_PATH1: {
        GetTrain()->SetOption(SwampSceneNode::DontDraw, false, false);
        GetTrain()->StartAnimation(_animPath1, false, false);
        GetTrain()->SetWorldPosition(Vector3(0.0f, 0.0f, 0.0f));
        // !FAKE: c2 stack packing; component temporary; the unnamed temporary takes its own slot per case, retail's one shared slot (frame 0x1a8 -> 0x188, probe qnamed)
        // Stands in for: GetTrain()->SetRotation(Quaternion(0.0f, 0.0f, 0.0f, 1.0f));
        Quaternion tmp(0.0f, 0.0f, 0.0f, 1.0f);
        GetTrain()->SetRotation(tmp);
        GetTrain()->SetAnimSpeed(gSettings.GetBoltroidTrainPath1Speed());
        Critter* trainSwitch = pManager->Find("trainSwitchA");
        trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_DISABLE, 0);
        trainSwitch = pManager->Find("trainSwitchB");
        trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_DISABLE, 0);
        trainSwitch = pManager->Find("trainSwitchC");
        trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_DISABLE, 0);
        break;
    }
    case STATE_PATH2: {
        GetTrain()->SetOption(SwampSceneNode::DontDraw, false, false);
        GetTrain()->StartAnimation(_animPath2, false, false);
        GetTrain()->SetWorldPosition(Vector3(0.0f, 0.0f, 0.0f));
        // !FAKE: c2 stack packing; component temporary; the unnamed temporary takes its own slot per case, retail's one shared slot (frame 0x1a8 -> 0x188, probe qnamed)
        // Stands in for: GetTrain()->SetRotation(Quaternion(0.0f, 0.0f, 0.0f, 1.0f));
        Quaternion tmp(0.0f, 0.0f, 0.0f, 1.0f);
        GetTrain()->SetRotation(tmp);
        GetTrain()->SetAnimSpeed(gSettings.GetBoltroidTrainPath2Speed());
        Critter* trainSwitch = pManager->Find("trainSwitchA");
        trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_DISABLE, 0);
        trainSwitch = pManager->Find("trainSwitchB");
        trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_DISABLE, 0);
        trainSwitch = pManager->Find("trainSwitchC");
        trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_DISABLE, 0);
        break;
    }
    case STATE_PATH3: {
        GetTrain()->SetOption(SwampSceneNode::DontDraw, false, false);
        GetTrain()->StartAnimation(_animPath3, false, false);
        GetTrain()->SetWorldPosition(Vector3(0.0f, 0.0f, 0.0f));
        // !FAKE: c2 stack packing; component temporary; the unnamed temporary takes its own slot per case, retail's one shared slot (frame 0x1a8 -> 0x188, probe qnamed)
        // Stands in for: GetTrain()->SetRotation(Quaternion(0.0f, 0.0f, 0.0f, 1.0f));
        Quaternion tmp(0.0f, 0.0f, 0.0f, 1.0f);
        GetTrain()->SetRotation(tmp);
        GetTrain()->SetAnimSpeed(gSettings.GetBoltroidTrainPath3Speed());
        Critter* trainSwitch = pManager->Find("trainSwitchA");
        trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_DISABLE, 0);
        trainSwitch = pManager->Find("trainSwitchB");
        trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_DISABLE, 0);
        trainSwitch = pManager->Find("trainSwitchC");
        trainSwitch->GetScript()->Message(this, TrainSwitchMain::MESSAGE_DISABLE, 0);
        break;
    }
    }
}

// FUNCTION: USA 0x0009481F
bool TrainSwitchMain::TestActivate() const
{
    if (_enabled && _state != STATE_ON)
        return true;
    return false;
}

// FUNCTION: USA 0x00094833
void TrainSwitchMain::SetState(int state)
{
    _state = state;
    switch (state) {
    case STATE_OFF:
        GetCritter()->StartAnimation(ResourceHandle<AnimationResource>(), false, false);
        break;
    case STATE_ON:
        GetCritter()->StartAnimation(_animThrowSwitch, false, false);
        break;
    }
}

// FUNCTION: USA 0x000955CC
void TrainSwitchMain::AnimationFinished()
{
    switch (_state) {
    case STATE_ON: {
        // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before the GetScript calls
        Critter* p = pManager->Find("train_aa");
        p->GetScript()->Message(this, GetTrainMessage(), 0);
        p = pManager->Find("train_ab");
        p->GetScript()->Message(this, GetTrainMessage(), 0);
        ResourceHandle<AnimationControl> ach = AnimCam::SwitchTo(_cameraSequence[0], 0.0f, false, 0.0f)->GetAnimHandle();
        RegisterTimerEvent(TIMER_CAMERA_0, ach().GetAnimationLength(), false);
        // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before the ResetLocation call
        GameCam* v0 = g_CameraManager->Find("vincecam");
        ((VinceCam*)v0)->ResetLocation(true);
        pManager->InvalidateMatching("poodlegrenade", 0);
        break;
    }
    }
}

// FUNCTION: USA 0x00094879
// PROTOTYPE: PREVIEW 0x0047FD29 identical
// ??1TrainSwitchMain: compiler-generated (implicit, no vptr store; declared dtor 80.0); emitted by pin_emit_TrainSwitchMain_dtor
class TrainSwitchMain;

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1TrainSwitchMain@@UAE@XZ in this unit (no vptr
// store, so no declared dtor; no matched function odr-uses it); this qualified call odr-uses it instead (matched_set
// [[emitter]] row)
void pin_emit_TrainSwitchMain_dtor(TrainSwitchMain* p)
{
    p->TrainSwitchMain::~TrainSwitchMain();
}

// FUNCTION: USA 0x000959D1
int TrainSwitchAMain::GetTrainMessage()
{
    return TrainMain::MESSAGE_START_PATH1;
}

// FUNCTION: USA 0x00095A23
int TrainSwitchBMain::GetTrainMessage()
{
    return TrainMain::MESSAGE_START_PATH2;
}

// FUNCTION: USA 0x00095A75
int TrainSwitchCMain::GetTrainMessage()
{
    return TrainMain::MESSAGE_START_PATH3;
}

// FUNCTION: USA 0x000946DB
void EntryHatchMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_VINCEDIED:
    case MESSAGE_GAMESTART:
        SetState(STATE_OPEN);
        break;
    default:
        BasicDoorMain::Message(source, message, data);
        break;
    }
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x00095C08
BoltroidBattleRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BoltroidBattleRegionMain", creationFunc);
}

// FUNCTION: USA 0x00095C44
EntryHatchMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("EntryHatchMain", creationFunc);
}

// FUNCTION: USA 0x00095C80
Train_AaMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Train_AaMain", creationFunc);
}

// FUNCTION: USA 0x00095CBC
Train_AbMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Train_AbMain", creationFunc);
}

// FUNCTION: USA 0x00095CF8
TrainSwitchAMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TrainSwitchAMain", creationFunc);
}

// FUNCTION: USA 0x00095D34
TrainSwitchBMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TrainSwitchBMain", creationFunc);
}

// FUNCTION: USA 0x00095D70
TrainSwitchCMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TrainSwitchCMain", creationFunc);
}

// FUNCTION: USA 0x00095DAC
TrainCollideRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TrainCollideRegionMain", creationFunc);
}
