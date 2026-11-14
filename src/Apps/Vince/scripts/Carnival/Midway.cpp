// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"

namespace std {
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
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
class SwampSceneNode;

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

    char field_4[0x29];                // 0x04 (_name .. _valid; not reached)
    bool _sleeping;                    // 0x2D
    char field_2E[0x1E];               // 0x2E (not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    Vector3 _wanderPatrolCenter;       // 0x50
    char field_5C[0x60];               // 0x5C (_wanderPatrolRadius .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class MonsterMain : public CritterMain {

    char field_BC[0x240 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(MonsterMain, 0x240);

class BubbaGatorMain : public MonsterMain {
public:
    enum States {
        STATE_PATROL = 0x3
    };

    char field_240[0x388 - 0x240];     // 0x240 (not reached)
};
DECOMP_SIZE_ASSERT(BubbaGatorMain, 0x388);

class TrapBubbaGatorMain : public BubbaGatorMain {
private:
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

class MidwayRegionMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class BubbaTrapRegionMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class BubbaGatorDoorsMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class BreakableWindowMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class FiveLeggedChairMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class CageBubbaMain {
public:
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
