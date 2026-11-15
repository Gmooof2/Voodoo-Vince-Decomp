// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class SwampSceneNode {
public:
    enum NodeOptions {
        Unlit = 0x200
    };
    void SetOption(unsigned int option, bool value, bool recursive);
};

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;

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
    char field_24[0x4C - 0x24];        // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0xBC - 0x50];        // 0x50 (not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class CarriedObjectMain : public CritterMain {
public:
    enum Messages {
        MESSAGE_PICKUP = 0x14,
        MESSAGE_DROP = 0x15
    };
    virtual void Message(SwampScript* source, int message, void* data);

    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class AppleMain : public CarriedObjectMain {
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
    AppleMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(AppleMain, 0xF8);

// FUNCTION: USA 0x00085F8A
void AppleMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_PICKUP:
        _node->SetOption(SwampSceneNode::Unlit, false, true);
        break;
    case MESSAGE_DROP:
        _node->SetOption(SwampSceneNode::Unlit, true, true);
        break;
    }
    CarriedObjectMain::Message(source, message, data);
}

class VinceCutScene : public CritterMain {
};
DECOMP_SIZE_ASSERT(VinceCutScene, 0xBC);

class VinceThrowApple : public VinceCutScene {
public:
    VinceThrowApple(SwampSceneNode* node);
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
    void Add(const SwampString&, CreationFunc);
};

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class Critter : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};
class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
};

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_GAMESTART = 0x6
};

class VinceKickedByHorse : public SwampScript {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceKickedByHorse(SwampSceneNode* node);
private:
    char field_4C[0x5C - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(VinceKickedByHorse, 0x5C);

class StatueHorseMain : public CritterMain {
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0x0,
        STATE_EATINGAPPLE = 0x1,
        STATE_AWAKE = 0x2,
        STATE_KICK = 0x3
    };
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_KICKVINCE = 0x14
    };
    virtual void Message(SwampScript* source, int message, void* data);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    StatueHorseMain(SwampSceneNode* node);
private:
    char field_BC[0xC8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(StatueHorseMain, 0xC8);

// FUNCTION: USA 0x00085FC7
// PROTOTYPE: PREVIEW 0x00471E26 identical
SwampScript* AppleMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\HorseStatue.h", 58) AppleMain(node);
}

// FUNCTION: USA 0x0008639E
// NAME: proto-pdb:default.pdb
void StatueHorseMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_GAMESTART:
        if (pManager->Find("activator_horseFeed")) {
            // !FAKE: c2 code order; stand-in local; the name temporary dies before SetOption only with it (probe: +0xD differs without)
            Critter* v0 = pManager->Find("activator_horseKick");
            v0->SetOption(2, true, true);
        }
        break;
    case MESSAGE_KICKVINCE:
        if (_state == STATE_AWAKE) {
            SetState(STATE_KICK);
            SoundManager::PlaySound("qsq_horsekicks", 0x20, _node, true, 0.0f, 0.0f);
        }
        break;
    }
}

// FUNCTION: USA 0x00086821
// PROTOTYPE: PREVIEW 0x004725BA identical
SwampScript* VinceKickedByHorse::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\HorseStatue.h", 72) VinceKickedByHorse(node);
}

// FUNCTION: USA 0x00086845
SwampScript* VinceThrowApple::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("theSquare\\HorseStatue.cpp", 26) VinceThrowApple(node);
}

// FUNCTION: USA 0x00086961
// PROTOTYPE: PREVIEW 0x004726FA identical
SwampScript* StatueHorseMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\HorseStatue.h", 15) StatueHorseMain(node);
}

// FUNCTION: USA 0x000869B8
StatueHorseMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("StatueHorseMain", creationFunc);
}

class Apple {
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

// FUNCTION: USA 0x000869F4
Apple::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Apple", creationFunc);
}

// FUNCTION: USA 0x00086A30
AppleMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("AppleMain", creationFunc);
}

// FUNCTION: USA 0x00086A6C
VinceKickedByHorse::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceKickedByHorse", creationFunc);
}

// FUNCTION: USA 0x00086AA8
VinceThrowApple::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceThrowApple", creationFunc);
}
