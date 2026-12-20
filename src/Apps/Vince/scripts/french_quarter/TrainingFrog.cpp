// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;
class SwampSceneNode;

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

class BasicDoorMain : public CritterMain {
public:
    virtual void AnimationFinished();

    char field_BC[0x110 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

class DoorsCourtyardMain : public BasicDoorMain {
public:
    DoorsCourtyardMain(SwampSceneNode* node);
    virtual void AnimationFinished();
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(DoorsCourtyardMain, 0x110);

class DoorsHallwayMain : public BasicDoorMain {
public:
    DoorsHallwayMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(DoorsHallwayMain, 0x110);

class MonsterMain : public CritterMain {

    char field_BC[0x240 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(MonsterMain, 0x240);

class PitFrogMain : public MonsterMain {
public:
    virtual void Message(SwampScript* source, int message, void* data);
    virtual SwampString Save();

    char field_240[0x39C - 0x240];     // 0x240 (not reached)
};
DECOMP_SIZE_ASSERT(PitFrogMain, 0x39C);

class TrainingFrogMain : public PitFrogMain {
public:
    virtual void Message(SwampScript* source, int message, void* data);
    virtual SwampString Save();
};
DECOMP_SIZE_ASSERT(TrainingFrogMain, 0x39C);

// FUNCTION: USA 0x00075945
#ifdef NON_MATCHING
// best: match_one objdiff 25.0, bytes match (masked 0) (9.3 T8.c3, 1 att); va_dis obj: no difference
// need: a re-cut with a boundary at 0x0007594A: the cut symbol runs 0x14 B over four jmp stubs to FUN_00075959
// (0x0007594A, 0x0007594F, 0x00075954 unnamed); cause: cut extent
void TrainingFrogMain::Message(SwampScript* source, int message, void* data)
{
    PitFrogMain::Message(source, message, data);
}
#endif

class TrainingFrogBMain : public TrainingFrogMain {
public:
    TrainingFrogBMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(TrainingFrogBMain, 0x39C);

class TrainingFrogBAltMain : public TrainingFrogBMain {
public:
    TrainingFrogBAltMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(TrainingFrogBAltMain, 0x39C);

// FUNCTION: USA 0x0007598B
SwampString TrainingFrogMain::Save()
{
    SwampString str("");
    return str + PitFrogMain::Save();
}

class Vince {
public:
    void PlayHint(const SwampString&, const SwampString&);
};

class CritterManager {
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
DECOMP_SIZE_ASSERT(CritterManager, 0x2C);

extern CritterManager* pManager;

// FUNCTION: USA 0x00075C79
// PROTOTYPE: PREVIEW 0x00461B02 identical
void DoorsCourtyardMain::AnimationFinished()
{
    BasicDoorMain::AnimationFinished();
    pManager->GetVince()->PlayHint("vquip_mdeath_07", "");
}

// FUNCTION: USA 0x00075D2F
SwampScript* DoorsCourtyardMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\courtyard\\TrainingFrog.h", 94) DoorsCourtyardMain(node);
}

// FUNCTION: USA 0x00075DB8
SwampScript* DoorsHallwayMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\courtyard\\TrainingFrog.h", 80) DoorsHallwayMain(node);
}

class TrainingFrogAMain : public TrainingFrogMain {
public:
    TrainingFrogAMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(TrainingFrogAMain, 0x39C);

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x00075EBC
DoorsHallwayMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DoorsHallwayMain", creationFunc);
}

// FUNCTION: USA 0x00075EF8
DoorsCourtyardMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DoorsCourtyardMain", creationFunc);
}

// FUNCTION: USA 0x00075F79
// PROTOTYPE: PREVIEW 0x00461F56 identical
SwampScript* TrainingFrogAMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\courtyard\\TrainingFrog.h", 39) TrainingFrogAMain(node);
}

// FUNCTION: USA 0x00075FA0
SwampScript* TrainingFrogBMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\courtyard\\TrainingFrog.h", 53) TrainingFrogBMain(node);
}

// FUNCTION: USA 0x00075FC7
TrainingFrogAMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TrainingFrogAMain", creationFunc);
}

// FUNCTION: USA 0x00076003
TrainingFrogBMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TrainingFrogBMain", creationFunc);
}

// FUNCTION: USA 0x00076057
SwampScript* TrainingFrogBAltMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\courtyard\\TrainingFrog.h", 66) TrainingFrogBAltMain(node);
}

// FUNCTION: USA 0x0007607E
TrainingFrogBAltMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TrainingFrogBAltMain", creationFunc);
}
