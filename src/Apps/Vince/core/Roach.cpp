// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3 {
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float x; // 0x00
    float y; // 0x04
    float z; // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct AABox;
struct Quaternion;

class SwampSceneNode {
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
};

class Vince : public SwampSceneNode { // (Critter .. SwampSceneNode chain; not reached)
public:
    bool CanBeAttacked() const;
};

class CritterManager {
public:
    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager;

class Globals {
public:
    float GetRoachAlertRange() const { return _roachAlertRange; }
    float GetRoachAlertCylBottom() const { return _roachAlertCylBottom; }
    float GetRoachAlertCylTop() const { return _roachAlertCylTop; }

    char field_0[0x448];               // 0x00 (not reached)
    float _roachAlertRange;            // 0x448
    char field_44C[0x47C - 0x44C];     // 0x44C (not reached)
    float _roachAlertCylBottom;        // 0x47C
    float _roachAlertCylTop;           // 0x480
};
extern Globals gSettings;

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

class MonsterMain : public CritterMain {
public:
    virtual ~MonsterMain();

    char field_BC[0x240 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(MonsterMain, 0x240);

namespace std {
template <class T, class A = allocator<T> > class deque {
public:
    ~deque() { _Tidy(); }

protected:
    void _Tidy();

private:
    char _pad00[0x14];
};
}

class ResourceBase {
public:
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationResource : public ResourceBase {
};

template <class T> class ResourceHandle {
public:
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }

    T* _Resource;                      // 0x00
};

template <class T> class SwampShuffleQueue {
public:
    std::deque<T> _queue;              // 0x00
};

class MultiAnimation {
public:
    SwampShuffleQueue<ResourceHandle<AnimationResource> > _animQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiAnimation, 0x14);

class SoundNode;
class FireFlyNode;

class RoachMain : public MonsterMain {
public:
    enum States {
        STATE_PATROL = 0,
        STATE_PATROL_REST = 1,
        STATE_ATTACK = 2,
        STATE_CELEBRATE = 3,
        STATE_DEATH = 4
    };
    RoachMain(SwampSceneNode* node);
    virtual void FrameTick();
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animPath; // 0x240
    MultiAnimation _multiAnimAttack;   // 0x244
    SwampString _pathAnimName;         // 0x258
    float _animTimeRestore;            // 0x274
    SoundNode* _hoverSound;            // 0x278
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(RoachMain, 0x27C);

class RoachBombMain : public CritterMain {
public:
    virtual void Message(SwampScript* source, int message, void* data);

private:
    void DoExplosion();

    FireFlyNode* _effect;              // 0xBC
    float _killRadius;                 // 0xC0
    float _age;                        // 0xC4
    float _initAnimSpeed;              // 0xC8
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    RoachBombMain(SwampSceneNode* node);
private:
    char field_CC[0xD4 - 0xCC];        // 0xCC (not reached)
};
DECOMP_SIZE_ASSERT(RoachBombMain, 0xD4); // was 0xCC

// FUNCTION: USA 0x00132414
#ifdef NON_MATCHING
// best: match_one objdiff 81.57, bytes mismatch at +0x5: frame 0x24 vs retail 0x30; the GetWorldPosition temps sit at
// -0x18/-0x24 (ours share tovince's slot) vs retail -0x24/-0x30; body otherwise equal. Retail inlines a Vector3
// difference the PDB records no operator for (D78/D117); 9 hand forms tried (T11.c4 log)
void RoachMain::FrameTick()
{
    float alertRange = gSettings.GetRoachAlertRange();
    float alertCylTop = gSettings.GetRoachAlertCylTop();
    float alertCylBottom = gSettings.GetRoachAlertCylBottom();
    if (_state == STATE_PATROL) {
        // !FAKE: c2 register allocation; neutral stand-in local; retail holds pManager->_vinceCache in edi across the calls
        Vince* v0 = pManager->_vinceCache;
        if (v0->CanBeAttacked()) {
            // !FAKE: inliner; neutral stand-in local; hand form of an inlined Vector3 difference (the PDB has no free operator)
            const Vector3* p = &_node->GetWorldPosition();
            // !FAKE: inliner; neutral stand-in local; hand form of an inlined Vector3 difference (the PDB has no free operator)
            const Vector3* v1 = &v0->GetWorldPosition();
            Vector3 tovince(v1->x - p->x, v1->y - p->y, v1->z - p->z);
            if (tovince.y > alertCylBottom && tovince.y < alertCylTop
                && tovince.z * tovince.z + tovince.x * tovince.x < alertRange * alertRange)
                SetState(STATE_ATTACK);
        }
    }
}
#endif

// FUNCTION: USA 0x00132E05
void RoachBombMain::Message(SwampScript* source, int message, void* data)
{
    if (message == 9)
        DoExplosion();
}

// FUNCTION: USA 0x001331C5
#ifdef NON_MATCHING
// i10: site-corr pin 0x00132CFB ??0RoachBombMain@@QAE@PAVSwampSceneNode@@@Z; retag (C0436) needs a pin pass + re-cut
SwampScript* RoachBombMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\common\\Roach.h", 66) RoachBombMain(node);
}
#endif

// FUNCTION: USA 0x00133813
// PROTOTYPE: PREVIEW 0x0051C1D1 identical
// ??1RoachMain: compiler-generated (implicit, no vptr store; a user-declared dtor stores ??_7RoachMain, 93.33);
// emitted by pin_emit_RoachMain_dtor
class RoachMain;

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1RoachMain@@UAE@XZ in this unit (no vptr store, so
// no declared dtor; its ctor 0x001333B2 is unmatched); this qualified call odr-uses it instead (matched_set [[emitter]]
// row)
void pin_emit_RoachMain_dtor(RoachMain* p)
{
    p->RoachMain::~RoachMain();
}

// FUNCTION: USA 0x00133845
// PROTOTYPE: PREVIEW 0x0051C203 identical
SwampScript* RoachMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\common\\Roach.h", 16) RoachMain(node);
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x0013386C
RoachBombMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("RoachBombMain", creationFunc);
}

// FUNCTION: USA 0x001338A8
RoachMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("RoachMain", creationFunc);
}
