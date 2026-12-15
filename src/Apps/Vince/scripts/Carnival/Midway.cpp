// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"

namespace std {
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string();
    basic_string(const E* _Ptr);
    ~basic_string() { _Tidy(true); }
    unsigned int size() const { return _Mysize; }

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _pad00[0x14];
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
}

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
class SwampScript;

class SwampSceneNode {
public:
    enum NodeOptions {
        DontDraw = 0x2
    };
    void SetOption(unsigned int option, bool value, bool recursive);
    SwampScript* GetScript() const;
    void SetScript(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& name);
};

class GatorNode : public SwampSceneNode { // (CollidableCylinder .. SwampSceneNode chain; not reached)
public:
    void SetMovingPlatform(bool b) { _movingPlatform = b; }

    char field_0[0xC0];                // 0x00 (not reached)
    bool _movingPlatform;              // 0xC0
};

class Critter : public GatorNode {
public:
    void SetSpecies(std::basic_string<char, std::char_traits<char>, std::allocator<char> > s);
    void SetDeathTemporary(bool b) { _deathTemporary = b; }

    char field_C1[0x260 - 0xC1];       // 0xC1 (not reached)
    bool _deathTemporary;              // 0x260 proto 0x252 (retail layout +0x10, Critter.cpp:963)
};

class RegionTrigger : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void Enable(bool enable) { _enabled = enable; }

    char field_0[0x120];               // 0x00 (not reached)
    bool _enabled;                     // 0x120
};

class RegionManager {
public:
    RegionTrigger* Find(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& name);
};

class Swamp {
public:
    RegionManager& GetRegionManager() const { return *_regionManager; }

    char field_0[0x30];                // 0x00 (not reached)
    RegionManager* _regionManager;     // 0x30
};

extern Swamp* g_swamp;

class Vince : public Critter {
};

class CritterManager {
public:
    Critter* Find(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& s);
    void ActivateMatching(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& s, unsigned int zone);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager;

class AnimCam {
public:
    static AnimCam* SwitchTo(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& name, float hold, bool reverse, float transition);
};

struct Vector3 {
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};

class Locator {
public:
    const Vector3& GetLocation() const { return _pos; }

    Vector3 _pos;                      // 0x00
};

class LocatorManager {
public:
    Locator* Find(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& s) const;
};

extern LocatorManager* g_locatorManager;

class SwampScript {
public:
    enum CollisionType {
        HorizontalCollision = 0,
        VerticalCollision = 1
    };
    virtual ~SwampScript();                                        // vtable+0x00
    virtual bool TestActivate() const;                             // vtable+0x04
    virtual void Activate();                                       // vtable+0x08
    virtual void Deactivate();                                     // vtable+0x0C
    virtual void FrameTick();                                      // vtable+0x10
    virtual void TimerEvent(unsigned int);                         // vtable+0x14
    virtual void AnimationFinished();                              // vtable+0x18
    virtual void SecondaryAnimationFinished();                     // vtable+0x1C
    virtual void AnimationInterrupted();                           // vtable+0x20
    virtual void SecondaryAnimationInterrupted();                  // vtable+0x24
    virtual void AnimationTrigger(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, float, float, unsigned int); // vtable+0x28
    virtual bool LosingControl(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);                // vtable+0x2C
    virtual void GainingControl(SwampScript*);                     // vtable+0x30
    virtual void Message(SwampScript*, int, void*);                // vtable+0x34
    virtual void EnteringRegion(SwampSceneNode*);                  // vtable+0x38
    virtual void LeavingRegion(SwampSceneNode*);                   // vtable+0x3C
    virtual void SoundFinished(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);                // vtable+0x40
    virtual void SoundStreamerFinished(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);        // vtable+0x44
    virtual void MovieFinished(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);                // vtable+0x48
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual void HitBy(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x50
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual std::basic_string<char, std::char_traits<char>, std::allocator<char> > Save();                                    // vtable+0x58
    virtual void SetNode(SwampSceneNode*);                         // vtable+0x5C
    virtual void InvalidateScript();                               // vtable+0x60

protected:
    SwampScript(SwampSceneNode*);
    void RegisterSaveLoadVar(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, bool*, bool);
    void RegisterSaveLoadVar(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, const char*);

public:

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x9];                // 0x24 (_parent .. _valid; not reached)
    bool _sleeping;                    // 0x2D
    char field_2E[0x1E];               // 0x2E (not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    virtual ~CritterMain();
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual std::basic_string<char, std::char_traits<char>, std::allocator<char> > Save(); // vtable+0x58
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:

    int _state;                        // 0x4C
    Vector3 _wanderPatrolCenter;       // 0x50
    char field_5C[0xB8 - 0x5C];        // 0x5C (_wanderPatrolRadius .. _wanderLostTimeStart; not reached)
    float _chaseRangeOverride;         // 0xB8
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class LevelScript : public SwampScript {
public:
    virtual void EnteringRegion(SwampSceneNode* node);

    bool _isZone;                      // 0x4C
    bool _inRegion;                    // 0x4D
    char field_4E[0x64 - 0x4E];        // 0x4E (_progressHintLevel, _progressHints; not reached)
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class BasicDoorMain : public CritterMain {
public:
    enum Message {
        MESSAGE_OPEN = 0x14,
        MESSAGE_CLOSE = 0x15
    };
    virtual void Message(SwampScript* source, int message, void* data);
    GatorNode* GetBasicDoor() { return (GatorNode*)_node; }

    char field_BC[0x110 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

class MonsterMain : public CritterMain {
public:
    enum Messages {
        MESSAGE_MONSTER_KILLED = 0x14
    };
    virtual void InvalidateScript();                               // vtable+0x60
    virtual void HitBy(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x50
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual void DeathFX();                                        // vtable+0x70
    virtual Vector3 GetAttackVectorStraight();                     // vtable+0x74
    virtual Vector3 GetAttackVectorRight();                        // vtable+0x78
    virtual Vector3 GetAttackVectorLeft();                         // vtable+0x7C
    virtual float GetAttackVectorTolerance();                      // vtable+0x80

    char field_BC[0x240 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(MonsterMain, 0x240);

class BubbaGatorMain : public MonsterMain {
public:
    enum States {
        STATE_PATROL = 0x3
    };
    BubbaGatorMain(SwampSceneNode* node);
    virtual ~BubbaGatorMain();
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void TimerEvent(unsigned int);                         // vtable+0x14
    virtual void FrameTick();                                      // vtable+0x10
    virtual void AnimationFinished();                              // vtable+0x18
    virtual void AnimationTrigger(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, float, float, unsigned int); // vtable+0x28
    Critter* GetBubbaGator() { return (Critter*)_node; }
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:

    char field_240[0x388 - 0x240];     // 0x240 (not reached)
};
DECOMP_SIZE_ASSERT(BubbaGatorMain, 0x388);

class TrapBubbaGatorMain : public BubbaGatorMain {
private:
    TrapBubbaGatorMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Activate();

    bool _awake;                       // 0x388
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > _patrolLocator; // 0x38C
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(TrapBubbaGatorMain, 0x3A8);

// FUNCTION: USA 0x0003E0BC
void TrapBubbaGatorMain::Activate()
{
    _awake = true;
    _sleeping = false;
    if (_patrolLocator.size() != 0)
        _wanderPatrolCenter = g_locatorManager->Find(_patrolLocator)->GetLocation();
    SetState(STATE_PATROL);
}

class CutsceneDriver {
public:
    static void SetStream(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& wav, bool looped);
};

class MidwayRegionMain : public LevelScript {
public:
    MidwayRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(MidwayRegionMain, 0x64);

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_VINCEDIED = 0x2,
    MESSAGE_GAMESTART = 0x6
};

class BubbaTrapRegionMain : public SwampScript {
public:
    enum Messages {
        MESSAGE_ONEMOREGATOR = 0x14,
        MESSAGE_ONELESSGATOR = 0x15
    };
    BubbaTrapRegionMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void EnteringRegion(SwampSceneNode* node);
    virtual void LeavingRegion(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    int _gatorCount;                   // 0x4C
    bool _didCamera;                   // 0x50
    bool _active;                      // 0x51
};
DECOMP_SIZE_ASSERT(BubbaTrapRegionMain, 0x54);

class BubbaGatorDoorsMain : public BasicDoorMain {
public:
    BubbaGatorDoorsMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(BubbaGatorDoorsMain, 0x110);

class BreakableWindowMain : public BasicDoorMain {
public:
    BreakableWindowMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(BreakableWindowMain, 0x110);

class FiveLeggedChairMain : public BasicDoorMain {
public:
    FiveLeggedChairMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(FiveLeggedChairMain, 0x110);

class CageBubbaMain : public BubbaGatorMain {
public:
    CageBubbaMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, CreationFunc);
};

// FUNCTION: USA 0x0003E400
void TrapBubbaGatorMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_GAMESTART: {
        _sleeping = !_awake;
        // !FAKE: c1xx front end; neutral stand-in local; before: the chained call destroys the temporary string after Message, after: before GetScript as retail
        RegionTrigger* p = g_swamp->GetRegionManager().Find("bubbatrap");
        p->GetScript()->Message(this, BubbaTrapRegionMain::MESSAGE_ONEMOREGATOR, 0);
        break;
    }
    case MESSAGE_MONSTER_KILLED: {
        // !FAKE: c1xx front end; neutral stand-in local; before: the chained call destroys the temporary string after Message, after: before GetScript as retail
        RegionTrigger* p = g_swamp->GetRegionManager().Find("bubbatrap");
        if (p)
            p->GetScript()->Message(this, BubbaTrapRegionMain::MESSAGE_ONELESSGATOR, 0);
        break;
    }
    }
    BubbaGatorMain::Message(source, message, data);
}

// FUNCTION: USA 0x0003E5EB
void CageBubbaMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_MONSTER_KILLED: {
        // !FAKE: c1xx front end; neutral stand-in local; before: the chained call destroys the temporary string after Message, after: before GetScript as retail
        Critter* p = pManager->Find("FiveLeggedChair");
        p->GetScript()->Message(this, BasicDoorMain::MESSAGE_OPEN, 0);
        BubbaGatorMain::Message(source, message, data);
        break;
    }
    default:
        BubbaGatorMain::Message(source, message, data);
        break;
    }
}

// FUNCTION: USA 0x0003E0FC
void MidwayRegionMain::EnteringRegion(SwampSceneNode* node)
{
    if (!_inRegion) {
        LevelScript::EnteringRegion(node);
        // !FAKE: c1xx front end; neutral stand-in locals; retail destroys each temporary string before the SetOption call
        Critter* v0 = pManager->Find("glassshop");
        Critter* v1 = pManager->Find("glassshopbroken");
        v1->SetOption(SwampSceneNode::DontDraw, v0 != 0, false);
        CutsceneDriver::SetStream("CarnivalEntranceCutscene", false);
    }
}

// FUNCTION: USA 0x0003E1A5
BubbaTrapRegionMain::BubbaTrapRegionMain(SwampSceneNode* node)
    : SwampScript(node), _gatorCount(0), _didCamera(false), _active(false)
{
    RegisterSaveLoadVar("didcamera", &_didCamera, false);
}

// FUNCTION: USA 0x0003E1F9
void BubbaTrapRegionMain::EnteringRegion(SwampSceneNode* node)
{
    if (node == pManager->GetVince()) {
        if (!_active) {
            pManager->ActivateMatching("trapbubbagator", 0);
            // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
            Critter* p = pManager->Find("bubbaGatorDoors");
            p->GetScript()->Message(this, BasicDoorMain::MESSAGE_CLOSE, 0);
            if (!_didCamera) {
                AnimCam::SwitchTo("camera_bubbaTrap", 2.0f, false, 0.0f);
                _didCamera = true;
            }
            _active = true;
        }
    }
}

// FUNCTION: USA 0x0003E2CD
void BubbaTrapRegionMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_VINCEDIED: {
        // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
        Critter* p = pManager->Find("bubbaGatorDoors");
        p->GetScript()->Message(this, BasicDoorMain::MESSAGE_OPEN, 0);
        _active = false;
        break;
    }
    case MESSAGE_ONEMOREGATOR: {
        // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before the test
        Critter* p = pManager->Find("bubbacoin");
        if (p)
            p->SetOption(SwampSceneNode::DontDraw, true, false);
        _gatorCount++;
        break;
    }
    case MESSAGE_ONELESSGATOR:
        if (--_gatorCount == 0) {
            // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
            Critter* p = pManager->Find("bubbaGatorDoors");
            p->GetScript()->Message(this, BasicDoorMain::MESSAGE_OPEN, 0);
            ((RegionTrigger*)_node)->Enable(false);
            // !FAKE: c1xx front end; comma expression; retail calls Find before the SetOption arguments and destroys the
            // temporary string after the call
            // Stands in for: pManager->Find("bubbacoin")->SetOption(SwampSceneNode::DontDraw, false, false);
            p = pManager->Find("bubbacoin"), p->SetOption(SwampSceneNode::DontDraw, false, false);
        }
        break;
    }
}

// FUNCTION: USA 0x0003E543
void FiveLeggedChairMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_OPEN: {
        GetBasicDoor()->SetMovingPlatform(true);
        BasicDoorMain::Message(source, MESSAGE_OPEN, data);
        AnimCam::SwitchTo("camera_chairDrop", 0.0f, false, 0.0f);
        // !FAKE: c2 register allocation; neutral stand-in local; retail holds the vince in esi across the calls
        Vince* v0 = pManager->GetVince();
        v0->SetScript("noscript");
        v0->SetOption(SwampSceneNode::DontDraw, true, false);
        break;
    }
    default:
        BasicDoorMain::Message(source, message, data);
        break;
    }
}

// FUNCTION: USA 0x0003E65D
// PROTOTYPE: PREVIEW 0x0042CB02 identical
SwampScript* BubbaTrapRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\Midway.cpp", 54) BubbaTrapRegionMain(node);
}

// FUNCTION: USA 0x0003E7C1
// PROTOTYPE: PREVIEW 0x0042CC66 identical
SwampScript* BreakableWindowMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\Midway.cpp", 260) BreakableWindowMain(node);
}

// FUNCTION: USA 0x0003E7EB
// PROTOTYPE: PREVIEW 0x0042CC90 identical
SwampScript* FiveLeggedChairMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\Midway.cpp", 283) FiveLeggedChairMain(node);
}

// FUNCTION: USA 0x0003E82F
// PROTOTYPE: PREVIEW 0x0042CCD4 identical
SwampScript* BubbaGatorDoorsMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\Midway.cpp", 213) BubbaGatorDoorsMain(node);
}

// FUNCTION: USA 0x0003E859
SwampScript* MidwayRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\Midway.cpp", 21) MidwayRegionMain(node);
}

// FUNCTION: USA 0x0003E87D
// NAME: proto-pdb:default.pdb
CageBubbaMain::CageBubbaMain(SwampSceneNode* node) : BubbaGatorMain(node)
{
    GetBubbaGator()->SetDeathTemporary(false);
}

// FUNCTION: USA 0x0003E89F
MidwayRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("MidwayRegionMain", creationFunc);
}

// FUNCTION: USA 0x0003E8DB
BubbaTrapRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BubbaTrapRegionMain", creationFunc);
}

// FUNCTION: USA 0x0003E917
// NAME: proto-pdb:default.pdb
TrapBubbaGatorMain::TrapBubbaGatorMain(SwampSceneNode* node) : BubbaGatorMain(node)
{
    RegisterSaveLoadVar("awake", &_awake, false);
    GetBubbaGator()->SetSpecies("bubbagator");
    GetBubbaGator()->SetDeathTemporary(false);
    _chaseRangeOverride = 10.0f;
    RegisterSaveLoadVar("PatrolLoc", &_patrolLocator, "");
}

// FUNCTION: USA 0x0003E9CA
// ??_GTrapBubbaGatorMain: compiler-generated with the vtable TrapBubbaGatorMain's ctor emits (C0024; 7.5 T16.c2)
class TrapBubbaGatorMain;

// FUNCTION: USA 0x0003E9F7
BubbaGatorDoorsMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BubbaGatorDoorsMain", creationFunc);
}

// FUNCTION: USA 0x0003EA33
BreakableWindowMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BreakableWindowMain", creationFunc);
}

// FUNCTION: USA 0x0003EA6F
FiveLeggedChairMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("FiveLeggedChairMain", creationFunc);
}

// FUNCTION: USA 0x0003EAAB
SwampScript* CageBubbaMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\Midway.cpp", 344) CageBubbaMain(node);
}

// FUNCTION: USA 0x0003EAD5
// PROTOTYPE: PREVIEW 0x0042CF7A identical
SwampScript* TrapBubbaGatorMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\Midway.cpp", 141) TrapBubbaGatorMain(node);
}

// FUNCTION: USA 0x0003EAFF
CageBubbaMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CageBubbaMain", creationFunc);
}

// FUNCTION: USA 0x0003EB3B
TrapBubbaGatorMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TrapBubbaGatorMain", creationFunc);
}
