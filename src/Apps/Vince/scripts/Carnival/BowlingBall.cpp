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

class CarriedObjectMain : public CritterMain {

    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class HeavyObjectMain : public CarriedObjectMain {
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
