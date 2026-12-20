#include "../../../../include/decomp.h"
namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* ptr);
    ~basic_string() { _Tidy(true); }
    int compare(const E* _Ptr) const;

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _pad00[0x1C];
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr { // NAME: proto-pdb:default.pdb
public:
    ~Ptr()
    {
        if (_Object)
            _Object->SubRef();
    }

    T* _Object;                        // 0x00
};
struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float Length() const;
    // !FAKE: TPI ApproxLength, body = hand dot product + retail core-A asm (asm_sqrt.md §c); forced inline; value in st0
    __forceinline float ApproxLength() const
    {
        float f = x * x + y * y + z * z;
        float r;
        __asm {
            rsqrtss xmm0, f
            fld f
            movss r, xmm0
            fld r
            fmul st, st(1)
            fldz
            fxch st(2)
            fcomip st, st(2)
            fcmovbe st, st(1)
            ffree st(1)
        }
    }

    float x; // 0x00
    float y; // 0x04
    float z; // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct AABox;     // NAME: proto-pdb:default.pdb
struct Quaternion { // NAME: proto-pdb:default.pdb
    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
struct Matrix;    // NAME: proto-pdb:default.pdb

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { _RefCount--; }

    char field_0[0x1C];               // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    int GetBoneIndex(const SwampString&, bool) const;
};

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    char field_24[0x10];               // 0x24
};
DECOMP_SIZE_ASSERT(AnimationResource, 0x34);

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();

    char field_24[0x68 - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(AnimationControl, 0x68);

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ResourceHandle& operator=(const ResourceHandle&);
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }
    const T& operator()() const { return *_Resource; }

    T* _Resource;                      // 0x00
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class ModelManager : public ResourceManager<ModelResource> { // NAME: proto-pdb:default.pdb
};

class TextureManager : public ResourceManager<TextureResource> { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    AnimationManager& GetAnimationManager() const { return *_animationManager; }
    ModelManager& GetModelManager() const { return *_modelManager; }
    TextureManager& GetTextureManager() const { return *_textureManager; }

    char field_0[0x18];                // 0x00
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x28 - 0x1C];        // 0x1C
    ModelManager* _modelManager;       // 0x28
    char field_2C[0x38 - 0x2C];        // 0x2C
    TextureManager* _textureManager;   // 0x38
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class MultiAnimation { // NAME: proto-pdb:default.pdb
public:
    void Load(const SwampString& baseName, const char* formatString, int startindex);

    char field_0[0x14];                // 0x00 (_animQueue; not reached)
};
DECOMP_SIZE_ASSERT(MultiAnimation, 0x14);

class DumbBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { --_RefCount; }

    int _RefCount;                     // 0x00
};
DECOMP_SIZE_ASSERT(DumbBase, 0x4);

class BSPQueryResultObject : public DumbBase { // NAME: proto-pdb:default.pdb
public:
    char field_4[0x40 - 0x4];          // 0x04
};
DECOMP_SIZE_ASSERT(BSPQueryResultObject, 0x40);

class CollisionResultObject : public BSPQueryResultObject { // NAME: proto-pdb:default.pdb
};
DECOMP_SIZE_ASSERT(CollisionResultObject, 0x40);

class CritterCollision { // NAME: proto-pdb:default.pdb
public:
    Ptr<CollisionResultObject> _wall;  // 0x00
    Ptr<CollisionResultObject> _floor; // 0x04
};
DECOMP_SIZE_ASSERT(CritterCollision, 0x8);
class SwampScript; // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                         // vtable+0x00
    virtual const AABox& GetBounds() const;            // vtable+0x04
    virtual Vector3 GetWorldPosition() const;          // vtable+0x08
    virtual Quaternion GetWorldRotation() const;       // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);     // vtable+0x10
    virtual void Invalidate();                         // vtable+0x14
    virtual void UpdateAnimation(unsigned int);        // vtable+0x18
    virtual void Update();                             // vtable+0x1C
    virtual void Render(const Matrix&) const;          // vtable+0x20

    SwampScript* GetScript() const;
    Vector3 GetFacing() const;
    const Quaternion& SetFacing(const Vector3& facing);
    void SetScale(float f);

    char field_4[0xA0];                // 0x04
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class SoundNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual void Invalidate();                                     // vtable+0x14
    void Stop();
};

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C

    char field_A4[0x8];                // 0xA4
};
DECOMP_SIZE_ASSERT(CollidableNode, 0xAC);

class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    void SetHeight(float h);
    void SetRadius(float r);
    float GetHeight() const { return _height; }
    float GetRadius() const { return _radius; }

    float _height;                     // 0xAC
    float _radius;                     // 0xB0
};
DECOMP_SIZE_ASSERT(CollidableCylinder, 0xB4);

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Render(const Matrix&) const;                      // vtable+0x20
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    ResourceHandle<AnimationControl> TransitionAnimation(ResourceHandle<AnimationResource>, float, bool, bool);
    void SetAnimSpeed(float speed);
    void SetShadow(bool b, float radius);
    void SetShadowTexture(const ResourceHandle<TextureResource>& tex);
    const ResourceHandle<ModelResource>& GetModel() const { return _model; }
    void SetPosBone(int bone) { _posBone = bone; }

    ResourceHandle<ModelResource> _model; // 0xB4
    char field_B8[0xD4 - 0xB8];        // 0xB8
    int _posBone;                      // 0xD4
    char field_D8[0xF4 - 0xD8];        // 0xD8
    int _shadowBone;                   // 0xF4
    char field_F8[0x200 - 0xF8];       // 0xF8
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    void SetVelocity(const Vector3& v) { _Velocity = v; }
    const Vector3& GetHomePosition() const { return _homePosition; }

    virtual ~Critter();                                            // retail ??1Critter@@UAE@XZ 0x000F0B14
    virtual void Update();                                         // vtable+0x1C
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual void Load(const BeepTDF&);                             // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40
    virtual void ReturnToHome();                                   // vtable+0x44
    void MakeDead(bool);
    void PlaySound(const SwampString&, unsigned int, bool, float, float);
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C

    char field_200[0x20C - 0x200];     // 0x200
    Vector3 _Velocity;                 // 0x20C
    char field_218[0x234 - 0x218];     // 0x218
    Vector3 _homePosition;             // 0x234
    char field_240[0x260 - 0x240];     // 0x240
    bool _OnFloor;                     // 0x260 (proto 0x250)
    char field_261[0x268 - 0x261];     // 0x261
    int _CritterType;                  // 0x268 (proto 0x258)
    int _health;                       // 0x26C (proto 0x25C)
    char field_270[0x2C8 - 0x270];     // 0x270
};
DECOMP_SIZE_ASSERT(Critter, 0x2C8);

enum CritterType { // NAME: proto-pdb:default.pdb
    CRITTER_TYPE_ENEMY = 0x2,
    CRITTER_TYPE_STATIC = 0x4
};

struct DamageSourceInfo { // NAME: proto-pdb:default.pdb
    SwampString sourceType;            // 0x00
    SwampString attackType;            // 0x1C
    float _multiplier;                 // 0x38
    bool _canBlock;                    // 0x3C
};
DECOMP_SIZE_ASSERT(DamageSourceInfo, 0x40);

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_DAMAGE = 0x0,
    MESSAGE_WHAMMY_START = 0x9,
    MESSAGE_WHAMMY_FINISH = 0xA
};

// FUNCTION: USA 0x0007A1C3
// NAME: proto-pdb:default.pdb
class GingerDeadMan : public Critter { // NAME: proto-pdb:default.pdb
public:
    virtual ~GingerDeadMan();
    virtual bool DoesJorgeRepelMe(const SwampSceneNode* jorgeNode, bool bHorizontal) const;
private:
    static int _totalMen;
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    bool CanBeAttacked() const;
};

class Globals { // NAME: proto-pdb:default.pdb
public:
    float GetGingerDMAttackRange() const { return _gingerDMAttackRange; }
    float GetGingerDMWanderRange() const { return _gingerDMWanderRange; }
    float GetGingerDMSizeVariance() const { return _gingerDMSizeVariance; }

    char field_0[0x428];               // 0x00
    float _gingerDMAttackRange;        // 0x428
    float _gingerDMWanderRange;        // 0x42C
    float _gingerDMSizeVariance;       // 0x430
    char field_434[0xA0C - 0x434];     // 0x434
};
DECOMP_SIZE_ASSERT(Globals, 0xA0C);

extern Globals gSettings; // NAME: proto-pdb:default.pdb

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
DECOMP_SIZE_ASSERT(CritterManager, 0x2C);

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
    static SoundNode* CreateSound(const SwampString&, unsigned int, SwampSceneNode*, bool);
};

namespace BeepLib { // NAME: proto-pdb:default.pdb
unsigned int Random();
double RandomFloat(float, float);
}

const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

namespace Particle { // NAME: proto-pdb:default.pdb
void MonsterDeath(const Vector3&); // NAME: proto-pdb:default.pdb
}

class SwampScript { // NAME: proto-pdb:default.pdb
public:
    enum CollisionType { // NAME: proto-pdb:default.pdb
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

    void RegisterTimerEvent(unsigned int, float, bool);
    void UnregisterTimerEvent(unsigned int);
    void RemoveTimerEvents();
    void RegisterFrameTick();
    void SetSleeping(bool sleep) { _sleeping = sleep; }

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x2D - 0x24];        // 0x24 (_parent .. _valid; not reached)
    bool _sleeping;                    // 0x2D
    char field_2E[0x4C - 0x2E];        // 0x2E (_pendingMessages, _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    Critter* GetCritter() { return (Critter*)_node; }
    virtual ~CritterMain();
    virtual void Load(const BeepTDF& tdf);                         // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C
    CritterCollision MoveMe(float);
    void UpdateWander();
    enum WanderModes { // NAME: proto-pdb:default.pdb
        WANDER_NONE = 0x0,
        WANDER_PATROL = 0x1,
        WANDER_CHASE = 0x2,
        WANDER_GOTO = 0x3
    };
    void SetWanderMode(int mode) { _wanderMode = mode; }
    void SetWanderPatrolCenter(const Vector3& center) { _wanderPatrolCenter = center; }
    void SetWanderPatrolRadius(float radius) { _wanderPatrolRadius = radius; }
    void SetWanderSpeed(float speed) { _wanderSpeed = speed; }
    void SetWanderTurnRate(float rate) { _wanderTurnRate = rate; }

    int _state;                        // 0x4C
    Vector3 _wanderPatrolCenter;       // 0x50
    float _wanderPatrolRadius;         // 0x5C
    char field_60[0x68 - 0x60];        // 0x60 (_wanderLeashRadius, _wanderLeashMargin; not reached)
    int _wanderMode;                   // 0x68
    char field_6C[0xA0 - 0x6C];        // 0x6C (_wanderDir .. _wanderChaseTarget; not reached)
    float _wanderSpeed;                // 0xA0
    float _wanderTurnRate;             // 0xA4
    char field_A8[0xBC - 0xA8];        // 0xA8 (_wanderAvoidLedges .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class MonsterMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_MONSTER_KILLED = 0x14
    };
    MonsterMain(SwampSceneNode* node);
    virtual ~MonsterMain();                                        // retail ??1MonsterMain@@UAE@XZ 0x000195A1
    virtual void Message(SwampScript* source, int message, void* data); // vtable+0x34
    virtual void CollidedWith(CollisionType type, SwampSceneNode* critterHit, const Ptr<CollisionResultObject>& cr); // vtable+0x4C
    virtual void HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr); // vtable+0x50
    virtual void InvalidateScript();                               // vtable+0x60
    virtual void DeathFX();                                        // vtable+0x70
    void UpdateKnockBack();

    ResourceHandle<AnimationResource> _animDamage; // 0xBC
    MultiAnimation _multiAnimScared;   // 0xC0
    MultiAnimation _multiAnimDamageSpin; // 0xD4
    MultiAnimation _multiAnimDamagePunch; // 0xE8
    MultiAnimation _multiAnimDamageDeath; // 0xFC
    MultiAnimation _multiAnimDamageHeadSlam; // 0x110
    MultiAnimation _multiAnimFlatten;  // 0x124
    MultiAnimation _multiAnimFrozen;   // 0x138
    MultiAnimation _multiAnimFrozenRecover; // 0x14C
    MultiAnimation _multiAnimTwister;  // 0x160
    MultiAnimation _multiAnimToxic;    // 0x174
    MultiAnimation _multiAnimJackhammer; // 0x188
    MultiAnimation _multiAnimPoked;    // 0x19C
    ResourceHandle<ModelResource> _modelDisintegrate; // 0x1B0
    MultiAnimation _multiAnimDisintegrate; // 0x1B4
    ResourceHandle<ModelResource> _modelCutHorizontal; // 0x1C8
    MultiAnimation _multiAnimCutHorizontal; // 0x1CC
    ResourceHandle<ModelResource> _modelCutVertical; // 0x1E0
    MultiAnimation _multiAnimCutVertical; // 0x1E4
    char field_1F8[0x240 - 0x1F8];     // 0x1F8 (_multiModelGiblets .. _modelRestore; not reached)
};
DECOMP_SIZE_ASSERT(MonsterMain, 0x240);

// only the Messages enum is needed here
class OvenMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_COOKIE_WALKING = 0x15,
        MESSAGE_STOP_BELT = 0x16,
        MESSAGE_START_BELT = 0x17,
        MESSAGE_COOKIE_KILLED = 0x18
    };
};

// FUNCTION: USA 0x0007B033
// NAME: proto-pdb:default.pdb
// ??_GGingerDeadManMain (alias ??_EGingerDeadManMain): emitted with the class vtable by the ctor 0x0007AA42 (T19.c13)
// FUNCTION: USA 0x0007B04F
// PROTOTYPE: PREVIEW 0x00467056 ambiguous
// NAME: proto-pdb:default.pdb
class GingerDeadManMain : public MonsterMain { // NAME: proto-pdb:default.pdb
private:
    GingerDeadManMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void AnimationFinished();
    virtual void TimerEvent(unsigned int timerid);
    virtual void Message(SwampScript* from, int message, void* data);
    void ResetGruntTimer();
    GingerDeadMan* GetGinger() { return (GingerDeadMan*)_node; }
    virtual void DeathFX();
    virtual void SetState(int state);

    enum State { // NAME: proto-pdb:default.pdb
        STATE_WAIT = 0x0,
        STATE_OVEN = 0x1,
        STATE_WALK = 0x2,
        STATE_WALK_REST = 0x3,
        STATE_DAMAGE = 0x4,
        STATE_DEATH_SPIN = 0x5,
        STATE_ATTACK = 0x6
    };
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_FINISHATTACK = 0x0,
        TIMER_REST = 0x1,
        TIMER_GRUNT = 0x2
    };

    ResourceHandle<AnimationResource> _oven;      // 0x240
    ResourceHandle<AnimationResource> _idle;      // 0x244
    ResourceHandle<AnimationResource> _walk;      // 0x248
    ResourceHandle<AnimationResource> _damage;    // 0x24C
    ResourceHandle<AnimationResource> _deathSpin; // 0x250
    ResourceHandle<AnimationResource> _attack;    // 0x254
    SoundNode* _loopSound;                        // 0x258
};
DECOMP_SIZE_ASSERT(GingerDeadManMain, 0x25C);

// FUNCTION: USA 0x0007A139
// PROTOTYPE: PREVIEW 0x00466140 identical
// NAME: proto-pdb:default.pdb
GingerDeadMan::~GingerDeadMan()
{
    --_totalMen;
}

// FUNCTION: USA 0x0007A14A
// PROTOTYPE: PREVIEW 0x00466151 identical
// NAME: proto-pdb:default.pdb
void GingerDeadManMain::ResetGruntTimer()
{
    UnregisterTimerEvent(TIMER_GRUNT);
    RegisterTimerEvent(TIMER_GRUNT, (float)BeepLib::RandomFloat(5.0f, 10.0f), false);
}

// FUNCTION: USA 0x0007A1DF
// PROTOTYPE: PREVIEW 0x004661E6 identical
// NAME: proto-pdb:default.pdb
bool GingerDeadMan::DoesJorgeRepelMe(const SwampSceneNode* jorgeNode, bool bHorizontal) const
{
    if (bHorizontal && jorgeNode == pManager->GetVince()) {
        return true;
    }
    return Critter::DoesJorgeRepelMe(jorgeNode, bHorizontal);
}

// GingerDeadManMain::FrameTick (9.3 T8.c3, D165 helper): 84.36 -> 98.08, frame 0x34 as retail. Residue: the second
// state test is `cmp [esi+0x4c],2` where retail reloads and does `dec eax; dec eax` (1 B longer); the node-position
// and GetFacing temps swap slots (ours -0x10/-0x28, retail -0x28/-0x10); cause: stack layout (not yet levered)
// FUNCTION: USA 0x0007A228
// PROTOTYPE: PREVIEW 0x0046622F identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 98.07971, bytes refused (extent 0x16E vs 0x16F) (9.3 T8.c3)
void GingerDeadManMain::FrameTick()
{
    switch (_state) {
    case STATE_WALK:
    case STATE_WALK_REST:
    case STATE_ATTACK:
        UpdateWander();
        MoveMe(GetCritter()->GetGravity());
        break;
    case STATE_DAMAGE:
        UpdateKnockBack();
        MoveMe(GetCritter()->GetGravity());
        break;
    }
    if (_state == STATE_WALK) {
        // !FAKE: c2 register allocation; neutral stand-in local; retail keeps the Vince pointer in ebx
        Vince* p = pManager->GetVince();
        if (p->CanBeAttacked()) {
            const float attackRange = gSettings.GetGingerDMAttackRange();
            // !FAKE: inliner; neutral stand-in pointer locals; hand form of the inline Vector3 difference (C0191)
            const Vector3* v2 = &_node->GetWorldPosition();
            const Vector3* v3 = &p->GetWorldPosition();
            Vector3 tovince;
            tovince.x = v3->x - v2->x;
            tovince.y = v3->y - v2->y;
            tovince.z = v3->z - v2->z;
            Vector3 facing = _node->GetFacing();
            // !FAKE: c2 block layout; neutral stand-in local; one dot product for both tests
            float v1 = tovince.x * facing.x + tovince.y * facing.y + tovince.z * facing.z;
            if (v1 > 0.0f && v1 < attackRange && tovince.ApproxLength() < attackRange) {
                SetState(STATE_ATTACK);
            }
        }
    }
}
#endif

// FUNCTION: USA 0x0007A397
// PROTOTYPE: PREVIEW 0x0046639E identical
// NAME: proto-pdb:default.pdb
void GingerDeadManMain::TimerEvent(unsigned int timerid)
{
    switch (timerid) {
    case TIMER_GRUNT: {
        // !FAKE: c2 register allocation; neutral stand-in local; retail loads the node before the string (match_one 85.71 -> 100)
        GingerDeadMan* p = GetGinger();
        // !FAKE: c1xx front end; neutral stand-in local, comma expression; retail builds the string before the float arguments (match_one 67.33 -> 100)
        const SwampString* v1;
        p->PlaySound((v1 = &format("gdmgrowl%02d", (BeepLib::Random() & 1) + 1), *v1), 0x28, true, 0.0f, 0.0f);
        ResetGruntTimer();
        break;
    }
    case TIMER_REST:
        SetState(STATE_WALK);
        break;
    case TIMER_FINISHATTACK:
        SetState(STATE_WALK_REST);
        break;
    }
}

// FUNCTION: USA 0x0007A40C
// PROTOTYPE: PREVIEW 0x00466413 identical
// NAME: proto-pdb:default.pdb
void GingerDeadManMain::SetState(int state)
{
    int oldstate = _state;
    _state = state;
    if (_loopSound) {
        _loopSound->Stop();
        _loopSound->Invalidate();
        _loopSound = 0;
    }
    switch (_state) {
    case STATE_OVEN:
        GetGinger()->SetPosBone(GetGinger()->GetModel()().GetBoneIndex("body", false));
        GetCritter()->StartAnimation(_oven, false, false);
        break;
    case STATE_WALK_REST:
        RegisterTimerEvent(TIMER_REST, 0.5f, false);
    case STATE_WALK:
        ResetGruntTimer();
        GetGinger()->SetPosBone(0);
        if (oldstate != STATE_WALK_REST && oldstate != STATE_WALK) {
            GetCritter()->TransitionAnimation(_walk, 0.1f, true, false);
        }
        SetWanderMode(WANDER_PATROL);
        SetWanderTurnRate(4.0f);
        SetWanderSpeed(0.25f);
        SetWanderPatrolCenter(GetCritter()->GetHomePosition());
        SetWanderPatrolRadius(gSettings.GetGingerDMWanderRange());
        break;
    case STATE_DAMAGE:
        UnregisterTimerEvent(TIMER_GRUNT);
        GetCritter()->SetVelocity(Vector3(0.0f, 0.0f, 0.0f));
        GetCritter()->StartAnimation(_damage, false, false);
        SoundManager::PlaySound("gdmdamage", 0x20, _node, true, 0.0f, 0.0f);
        break;
    case STATE_DEATH_SPIN:
        GetCritter()->StartAnimation(_deathSpin, false, false);
        GetCritter()->SetVelocity(Vector3(0.0f, 0.0f, 0.0f));
        break;
    case STATE_ATTACK:
        SetWanderMode(WANDER_CHASE);
        RegisterTimerEvent(TIMER_FINISHATTACK, 0.75f, false);
        GetCritter()->TransitionAnimation(_attack, 0.1f, true, false);
        SetWanderSpeed(0.5f);
        _loopSound = SoundManager::CreateSound("gdmattack", 0xD, GetCritter(), true);
        break;
    }
}

// FUNCTION: USA 0x0007A689
// PROTOTYPE: PREVIEW 0x00466690 identical
// NAME: proto-pdb:default.pdb
void GingerDeadManMain::AnimationFinished()
{
    switch (_state) {
    case STATE_OVEN: {
        SetState(STATE_WALK);
        // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
        Critter* p = pManager->Find("oven");
        p->GetScript()->Message(this, 0x15, 0);
        break;
    }
    case STATE_DAMAGE:
        SetState(STATE_WALK);
        break;
    case STATE_DEATH_SPIN:
        RemoveTimerEvents();
        DeathFX();
        Message(this, 0x14, 0);
        GetCritter()->MakeDead(true);
        break;
    }
}

// FUNCTION: USA 0x0007A71A
// PROTOTYPE: PREVIEW 0x00466721 identical
// NAME: proto-pdb:default.pdb
void GingerDeadManMain::DeathFX()
{
    Particle::MonsterDeath(_node->GetWorldPosition());
    SoundManager::PlaySound("gdmdeath", 0, _node, false, 0.0f, 0.0f);
    SoundManager::PlaySound("monsterpoof", 0, _node, false, 0.0f, 0.0f);
}

// FUNCTION: USA 0x0007A7AA
// NAME: proto-pdb:default.pdb
void GingerDeadManMain::Message(SwampScript* from, int message, void* data)
{
    switch (message) {
    case MESSAGE_MONSTER_KILLED: {
        // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
        Critter* p = pManager->Find("oven");
        p->GetScript()->Message(this, OvenMain::MESSAGE_COOKIE_KILLED, _node);
        if (_state == STATE_OVEN)
            p->GetScript()->Message(this, OvenMain::MESSAGE_COOKIE_WALKING, 0);
        MonsterMain::Message(from, message, data);
        break;
    }
    case MESSAGE_WHAMMY_START:
        switch (_state) {
        case STATE_OVEN: {
            SetSleeping(true);
            GetCritter()->SetAnimSpeed(0.0f);
            // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
            Critter* p = pManager->Find("oven");
            if (_state == STATE_OVEN)
                p->GetScript()->Message(this, OvenMain::MESSAGE_STOP_BELT, 0);
            break;
        }
        default:
            MonsterMain::Message(from, message, data);
            break;
        }
        break;
    case MESSAGE_WHAMMY_FINISH:
        switch (_state) {
        case STATE_OVEN: {
            SetSleeping(false);
            GetCritter()->SetAnimSpeed(1.0f);
            // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
            Critter* p = pManager->Find("oven");
            if (_state == STATE_OVEN)
                p->GetScript()->Message(this, OvenMain::MESSAGE_START_BELT, 0);
            break;
        }
        default:
            MonsterMain::Message(from, message, data);
            SetState(-1);
            SetState(STATE_WALK);
            break;
        }
        break;
    case MESSAGE_DAMAGE: {
        if (_state == STATE_DEATH_SPIN)
            break;
        MonsterMain::Message(from, message, data);
        // !FAKE: c2 register allocation; neutral stand-in local; retail loads the source node into ebx before the compare (no PDB record)
        SwampSceneNode* v0 = from->_node;
        // !FAKE: inliner; hand form of the inline std::operator==(const SwampString&, const char*); a new free operator here has no NAME source (I52)
        // Stands in for: if (((DamageSourceInfo*)data)->attackType == "blender") {
        if (((DamageSourceInfo*)data)->attackType.compare("blender") == 0) {
            SetState(STATE_DEATH_SPIN);
            break;
        }
        // !FAKE: c2 register allocation; neutral stand-in local; retail keeps the critter in edi across the health test (no PDB record)
        Critter* v1 = GetCritter();
        if (v1->_health <= 0) {
            v1->_health = 0;
            RemoveTimerEvents();
            DeathFX();
            GetCritter()->_CritterType = CRITTER_TYPE_STATIC;
            Message(this, MESSAGE_MONSTER_KILLED, 0);
            GetCritter()->MakeDead(true);
            break;
        }
        // !FAKE: inliner; neutral stand-in pointer locals; hand form of the inline Vector3 difference (C0191)
        const Vector3* v2 = &v0->GetWorldPosition();
        const Vector3* v3 = &v1->GetWorldPosition();
        Vector3 dir;
        dir.x = v3->x - v2->x;
        dir.y = v3->y - v2->y;
        dir.z = v3->z - v2->z;
        GetCritter()->SetFacing(Vector3(-dir.x, 0.0f, -dir.z));
        if (_state == STATE_OVEN) {
            // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
            Critter* p = pManager->Find("oven");
            p->GetScript()->Message(this, OvenMain::MESSAGE_COOKIE_WALKING, 0);
        }
        SetState(STATE_DAMAGE);
        break;
    }
    default:
        MonsterMain::Message(from, message, data);
        break;
    }
}

// FUNCTION: USA 0x0007AA42
// NAME: proto-pdb:default.pdb
GingerDeadManMain::GingerDeadManMain(SwampSceneNode* node) : MonsterMain(node), _loopSound(0)
{
    GetCritter()->_CritterType = CRITTER_TYPE_ENEMY;
    _oven = g_swamp->GetAnimationManager().Load("gingerdeadman_oven.anim");
    _idle = g_swamp->GetAnimationManager().Load("gingerdeadman_idle.anim");
    _walk = g_swamp->GetAnimationManager().Load("gingerdeadman_walk.anim");
    _damage = g_swamp->GetAnimationManager().Load("gingerdeadman_damage.anim");
    _deathSpin = g_swamp->GetAnimationManager().Load("gingerdeadman_damageSpinAttack001.anim");
    _attack = g_swamp->GetAnimationManager().Load("gingerdeadman_attack01.anim");
    _multiAnimScared.Load("gingerdeadman_predamage", "%s%003i", 1);
    _multiAnimDamageSpin.Load("gingerdeadman_damageflipkick", "%s%003i", 1);
    _multiAnimDamagePunch.Load("gingerdeadman_damageflipkick", "%s%003i", 1);
    _multiAnimDamageHeadSlam.Load("gingerdeadman_damageflatten", "%s%003i", 1);
    _multiAnimFlatten.Load("gingerdeadman_damageflatten", "%s%003i", 1);
    _multiAnimFrozen.Load("gingerdeadman_damagefrozen", "%s%003i", 1);
    _multiAnimFrozenRecover.Load("gingerdeadman_damagefrozenrecover", "%s%003i", 1);
    _multiAnimTwister.Load("gingerdeadman_damagetwister", "%s%003i", 1);
    _multiAnimToxic.Load("gingerdeadman_damageinjured", "%s%003i", 1);
    _multiAnimPoked.Load("gingerdeadman_damagepoked", "%s%003i", 1);
    _multiAnimJackhammer.Load("gingerdeadman_damagejackhammer", "%s%003i", 1);
    _modelDisintegrate = g_swamp->GetModelManager().Load("gingerdeadman_disintegrate_base");
    _multiAnimDisintegrate.Load("gingerdeadman_disintegrate_death", "%s%003i", 1);
    _modelCutHorizontal = g_swamp->GetModelManager().Load("gingerdeadman_cuthorizontal_base");
    _multiAnimCutHorizontal.Load("gingerdeadman_cuthorizontal_death", "%s%003i", 1);
    _modelCutVertical = g_swamp->GetModelManager().Load("gingerdeadman_cutvertical_base");
    _multiAnimCutVertical.Load("gingerdeadman_cutvertical_death", "%s%003i", 1);
    RegisterFrameTick();
    SetState(STATE_OVEN);
    float scale = (float)BeepLib::RandomFloat(1.0f - gSettings.GetGingerDMSizeVariance(), gSettings.GetGingerDMSizeVariance() + 1.0f);
    _node->SetScale(scale);
    GetCritter()->SetRadius(scale * GetCritter()->GetRadius());
    GetCritter()->SetHeight(scale * GetCritter()->GetHeight());
    GetCritter()->_OnFloor = false;
    GetCritter()->SetShadow(true, GetCritter()->GetRadius());
    GetCritter()->_shadowBone = GetCritter()->GetModel()().GetBoneIndex("body", false);
    GetCritter()->SetShadowTexture(g_swamp->GetTextureManager().Load("gingerdeadmanshadow"));
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1GingerDeadManMain@@UAE@XZ in this unit (its
// user, the ctor, is unmatched); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_GingerDeadManMain_dtor(GingerDeadManMain* p)
{
    p->GingerDeadManMain::~GingerDeadManMain();
}

// FUNCTION: USA 0x0007B0DE
// PROTOTYPE: PREVIEW 0x004670E5 identical
// NAME: proto-pdb:default.pdb
SwampScript* GingerDeadManMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\bakery\\GingerDM.h", 31) GingerDeadManMain(node);
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x0007B105
// NAME: proto-pdb:default.pdb
GingerDeadManMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("GingerDeadManMain", creationFunc);
}
