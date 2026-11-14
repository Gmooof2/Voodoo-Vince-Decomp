// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;

class SwampSceneNode {
public:
    char field_0[0x8];                 // 0x00 (vtable, _Type; not reached)
    SwampString _Name;                 // 0x08
};

// Critter base GatorNode : ... : SwampSceneNode, all at 0x0; not modelled
class Critter : public SwampSceneNode {
};

class Vince : public Critter {
public:
    bool IsOnFire() const;
};

class CritterManager {
public:
    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager;

class AnimCam {
public:
    static void Return(float delay);
};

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
    virtual void AnimationTrigger(const SwampString&, float, float, unsigned int); // vtable+0x28
    virtual bool LosingControl(const SwampString&);                // vtable+0x2C
    virtual void GainingControl(SwampScript*);                     // vtable+0x30
    virtual void Message(SwampScript*, int, void*);                // vtable+0x34
    virtual void EnteringRegion(SwampSceneNode*);                  // vtable+0x38
    virtual void LeavingRegion(SwampSceneNode*);                   // vtable+0x3C
    virtual void SoundFinished(const SwampString&);                // vtable+0x40
    virtual void SoundStreamerFinished(const SwampString&);        // vtable+0x44
    virtual void MovieFinished(const SwampString&);                // vtable+0x48
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual void HitBy(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x50
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58
    virtual void SetNode(SwampSceneNode*);                         // vtable+0x5C
    virtual void InvalidateScript();                               // vtable+0x60

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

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

class CrossBowMain : public CritterMain {
public:
    CrossBowMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

public:
    char field_BC[0xC4 - 0xBC];        // 0xBC (_id, _currentPitch; not reached)
    SwampString _activator;            // 0xC4
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(CrossBowMain, 0xE0);

class CarriedObjectMain : public CritterMain {
public:
    enum States {
        STATE_IDLE = 0
    };

    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class DynamiteMain : public CarriedObjectMain {
public:
    enum States {
        STATE_DROPPING = 3
    };
    virtual void AnimationFinished();
    virtual void HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr);
private:
    void Kerboom();
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    DynamiteMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DynamiteMain, 0xF8);

class VinceFlying : public CritterMain {
public:
    virtual void AnimationFinished();

    char field_BC[0x140 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(VinceFlying, 0x140);

class VinceCrossBow : public VinceFlying {
public:
    enum States {
        STATE_GETTINGON = 4,
        STATE_AIMING = 5
    };
    virtual void AnimationFinished();

    char field_140[0x14C - 0x140];     // 0x140 (_crossbow .. _aimingCam; not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceCrossBow(SwampSceneNode* node);
private:
    // !FAKE: opaque tail; size from the retail creationFunc push (0x150); the PDB says 0x14C, not reached
    char field_14C[0x150 - 0x14C];     // 0x14C (not reached)
};
DECOMP_SIZE_ASSERT(VinceCrossBow, 0x150); // was 0x14C (prototype PDB size)

class Level {
public:
    char field_0[0xC];                 // 0x00
    SwampScript* _script;              // 0x0C
};

class LevelLoader {
public:
    static LevelLoader& Instance();

    char field_0[0x4];                 // 0x00
    Level* _curLevel;                  // 0x04
};

class AreaLoadRegionMain : public SwampScript {
public:
    virtual void LeavingRegion(SwampSceneNode* node);

    char field_4C[0xC0 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(AreaLoadRegionMain, 0xC0);

class AreaLoad_Playroom2TumblerRoomRegionMain : public AreaLoadRegionMain {
public:
    virtual void LeavingRegion(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    AreaLoad_Playroom2TumblerRoomRegionMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(AreaLoad_Playroom2TumblerRoomRegionMain, 0xC0);

class SwitchMain : public CritterMain {

    char field_BC[0x13C - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(SwitchMain, 0x13C);

class BasicWallSwitchMain : public SwitchMain {
};
DECOMP_SIZE_ASSERT(BasicWallSwitchMain, 0x13C);

class LeverTNTMain : public BasicWallSwitchMain {
private:
    LeverTNTMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_13C[0x148 - 0x13C];     // 0x13C (not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(LeverTNTMain, 0x148);

class LevelScript : public SwampScript {

    char field_4C[0x64 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class PlayroomRegionMain : public LevelScript {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    PlayroomRegionMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(PlayroomRegionMain, 0x64);

// FUNCTION: USA 0x0009C42F
SwampScript* AreaLoad_Playroom2TumblerRoomRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("TrophyRoom\\TrophyRoom.cpp", 532) AreaLoad_Playroom2TumblerRoomRegionMain(node);
}

// FUNCTION: USA 0x0009C459
SwampScript* CrossBowMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\trophyroom\\TrophyRoom.h", 14) CrossBowMain(node);
}

// FUNCTION: USA 0x0009C498
// PROTOTYPE: PREVIEW 0x00487525 identical
SwampScript* LeverTNTMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\trophyroom\\TrophyRoom.h", 63) LeverTNTMain(node);
}

// FUNCTION: USA 0x0009C34F
void VinceCrossBow::AnimationFinished()
{
    if (_state == STATE_GETTINGON) {
        AnimCam::Return(0.0f);
        SetState(STATE_AIMING);
    } else {
        VinceFlying::AnimationFinished();
    }
}

// FUNCTION: USA 0x0009C377
void DynamiteMain::AnimationFinished()
{
    if (_state == STATE_DROPPING)
        SetState(STATE_IDLE);
}

// FUNCTION: USA 0x0009C5BB
void CrossBowMain::Message(SwampScript* source, int message, void* data)
{
    if (message == 7)
        _activator = source->_node->_Name;
}

// FUNCTION: USA 0x0009CE79
#ifdef NON_MATCHING
// i10: site-corr pin 0x0009CCAD ??0DynamiteMain@@QAE@PAVSwampSceneNode@@@Z; retag (C0436) needs a pin pass + re-cut
SwampScript* DynamiteMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("TrophyRoom\\TrophyRoom.cpp", 306) DynamiteMain(node);
}
#endif

// FUNCTION: USA 0x0009CF0B
#ifdef NON_MATCHING
// i10: site-corr pin 0x0009CEA3 ??0VinceCrossBow@@QAE@PAVSwampSceneNode@@@Z; retag (C0436) needs a pin pass + re-cut
SwampScript* VinceCrossBow::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\trophyroom\\TrophyRoom.h", 38) VinceCrossBow(node);
}
#endif

// FUNCTION: USA 0x0009D18F
void DynamiteMain::HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr)
{
    if (critterHitBy == pManager->_vinceCache && pManager->_vinceCache->IsOnFire())
        Kerboom();
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x0009D262
SwampScript* PlayroomRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("TrophyRoom\\TrophyRoom.cpp", 483) PlayroomRegionMain(node);
}

// FUNCTION: USA 0x0009D289
CrossBowMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CrossBowMain", creationFunc);
}

// FUNCTION: USA 0x0009D2C5
VinceCrossBow::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceCrossBow", creationFunc);
}

// FUNCTION: USA 0x0009D301
LeverTNTMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("LeverTNTMain", creationFunc);
}

class Dynamite {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

class SwampNodeManager {
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*creationFunc)());
};

// FUNCTION: USA 0x0009D33D
Dynamite::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Dynamite", creationFunc);
}

// FUNCTION: USA 0x0009D379
DynamiteMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DynamiteMain", creationFunc);
}

// FUNCTION: USA 0x0009D3B5
PlayroomRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PlayroomRegionMain", creationFunc);
}

// FUNCTION: USA 0x0009D3F1
AreaLoad_Playroom2TumblerRoomRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("AreaLoad_Playroom2TumblerRoomRegionMain", creationFunc);
}

// FUNCTION: USA 0x0009D42D
void AreaLoad_Playroom2TumblerRoomRegionMain::LeavingRegion(SwampSceneNode* node)
{
    if (node == pManager->_vinceCache)
        LevelLoader::Instance()._curLevel->_script->Message(this, 0x20, 0);
    AreaLoadRegionMain::LeavingRegion(node);
}
