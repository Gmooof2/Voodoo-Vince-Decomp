// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

struct Vector3 {
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion {
    Quaternion(const Vector3& v) { Set(v); }
    void Set(const Vector3& facing);

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

class SwampSceneNode {
public:
    const Quaternion& SetRotation(const Quaternion& q);
    const Quaternion& SetFacing(const Vector3& facing);
};

// FUNCTION: USA 0x0001B133
const Quaternion& SwampSceneNode::SetFacing(const Vector3& facing)
{
    return SetRotation(Quaternion(facing));
}

class SwampScript {
public:
    virtual ~SwampScript();

    char field_4[0x4C - 0x4];          // 0x04 (not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CutsceneDriver : public SwampScript {
public:
    char field_4C[0x5C - 0x4C];        // 0x4C (_cam .. _cameraShake; not reached)
    SwampString _cameraName;           // 0x5C
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

// FUNCTION: USA 0x0001B157
// PROTOTYPE: PREVIEW 0x0040A3D8 identical
// ??1CutsceneDriver: compiler-generated (implicit, no vptr store); emitted by pin_emit_CutsceneDriver_dtor
class CutsceneDriver;

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1CutsceneDriver@@UAE@XZ in this unit (no vptr
// store, so no declared dtor; no matched function odr-uses it); this qualified call odr-uses it instead (matched_set
// [[emitter]] row)
void pin_emit_CutsceneDriver_dtor(CutsceneDriver* p)
{
    p->CutsceneDriver::~CutsceneDriver();
}

class JimmyChallengeCutscene {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class JimmyEvilPlanCutscene {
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
    void Add(const SwampString&, CreationFunc);
};

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;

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

class VinceMeetsJimmyCutscene : public CutsceneDriver {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceMeetsJimmyCutscene(SwampSceneNode* node);
private:
    char field_78[0x84 - 0x78];        // 0x78 (not reached)
};
DECOMP_SIZE_ASSERT(VinceMeetsJimmyCutscene, 0x84);

// FUNCTION: USA 0x0001C6F6
SwampScript* VinceMeetsJimmyCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("CrawdadJimmys\\JimmyCutscenes.cpp", 19) VinceMeetsJimmyCutscene(node);
}

// FUNCTION: USA 0x0001C771
VinceMeetsJimmyCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceMeetsJimmyCutscene", creationFunc);
}

// FUNCTION: USA 0x0001C7AD
JimmyChallengeCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("JimmyChallengeCutscene", creationFunc);
}

// FUNCTION: USA 0x0001C7E9
JimmyEvilPlanCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("JimmyEvilPlanCutscene", creationFunc);
}
