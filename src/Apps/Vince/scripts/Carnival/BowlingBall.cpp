// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include "Libs/Swamp/include/SwampScriptManager.h"

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;
class SwampSceneNode;

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }
    ResourceHandle& operator=(const ResourceHandle& other);

    T* _Resource;                      // 0x00
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x18];                // 0x00
    AnimationManager* GetAnimationManager() { return _animationManager; }
    AnimationManager* _animationManager; // 0x18
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class Critter : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    char field_A4[0x264 - 0xA4];       // 0xA4
    float _wallThreshold;              // 0x264 (proto 0x254)
    char field_268[0x2D8 - 0x268];     // 0x268
};

class CarriedObject : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_2D8[0x2F0 - 0x2D8];     // 0x2D8
    bool _twoHandedCarry;              // 0x2F0 (proto 0x2E0)
};

class CritterMain : public SwampScript {
public:
    virtual ~CritterMain();
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:
    Critter* GetCritter() { return (Critter*)GetNode(); }

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class CarriedObjectMain : public CritterMain {
public:
    virtual ~CarriedObjectMain();
    virtual void FrameTick();
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void AnimationFinished();
    CarriedObject* GetCarriedObject() { return (CarriedObject*)GetNode(); }

    ResourceHandle<AnimationResource> _animCarry; // 0xBC
    char field_C0[0xF8 - 0xC0];        // 0xC0 (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class HeavyObjectMain : public CarriedObjectMain {
public:
    HeavyObjectMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void FrameTick();
};
DECOMP_SIZE_ASSERT(HeavyObjectMain, 0xF8);

class BowlingBallMain : public HeavyObjectMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    BowlingBallMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(BowlingBallMain, 0xF8);

// FUNCTION: USA 0x0003DF74
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0 + bytes PASS (7.4 T19.c12)
// need: precheck relink `our ranges overlap at 0x0003C6C8`: slot-0 fold held by matched ??_GGasCanisterMain (RocketLab.obj) despite the ??_GBowlingBallMain pin (C0390 caveat)
BowlingBallMain::BowlingBallMain(SwampSceneNode* node) : HeavyObjectMain(node)
{
    _animCarry = g_swamp->GetAnimationManager()->Load("bowlingball_walk");
    GetCritter()->_wallThreshold = 0.174532935f;
    GetCarriedObject()->_twoHandedCarry = true;
}
#endif

// FUNCTION: USA 0x0003DFED
// PROTOTYPE: PREVIEW 0x0042C498 identical
SwampScript* BowlingBallMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\BowlingBall.cpp", 18) BowlingBallMain(node);
}

class BowlingBall {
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

// FUNCTION: USA 0x0003E044
BowlingBall::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("BowlingBall", creationFunc);
}

// FUNCTION: USA 0x0003E080
BowlingBallMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BowlingBallMain", creationFunc);
}
