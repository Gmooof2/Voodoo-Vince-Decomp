#include "../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string() { _Myres = 15; _Eos(0); }
    basic_string(const E* _Ptr);
    basic_string(const basic_string& _Right);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, npos); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    basic_string& operator+=(const basic_string& _Right) { return append(_Right); }
    basic_string& append(const basic_string& _Right) { return append(_Right, 0, npos); }
    basic_string& append(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    const E* c_str() const { return _Myptr(); }
    unsigned int size() const { return _Mysize; }
    int compare(const E* _Ptr) const;
    static const unsigned int npos = (unsigned int)(-1);
    const E* _Myptr() const { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }
protected:
    void _Eos(unsigned int _Newsize);
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    enum { _BUF_SIZE = 16 / sizeof(E) < 1 ? 1 : 16 / sizeof(E) };
    char _Alval;                       // 0x00
    union {
        E _Buf[_BUF_SIZE];
        E* _Ptr;
    } _Bx;                             // 0x04
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
template <class E, class T, class A>
inline bool operator==(const basic_string<E, T, A>& _Left, const E* _Right)
{
    return _Left.compare(_Right) == 0;
}
template <class E, class T, class A>
inline bool operator!=(const basic_string<E, T, A>& _Left, const E* _Right)
{
    return !(_Left == _Right);
}
template <class T, class A = allocator<T> > class deque { // NAME: proto-pdb:default.pdb
public:
    deque() : _Map(0), _Mapsize(0), _Myoff(0), _Mysize(0) {}
    ~deque() { _Tidy(); }

protected:
    void _Tidy();

private:
    char _Alval;                       // 0x00
    T** _Map;                          // 0x04
    unsigned int _Mapsize;             // 0x08
    unsigned int _Myoff;               // 0x0C
    unsigned int _Mysize;              // 0x10
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

extern "C" int __cdecl sscanf(const char*, const char*, ...); // NAME: proto-pdb:default.pdb

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    const SwampString GetStringRecord(const SwampString& id, const SwampString& def) const;
    int GetIntRecord(const SwampString& id, int def) const;
};
class DumbBase { // NAME: proto-pdb:default.pdb
public:
    unsigned int _RefCount;            // 0x00
};

class BSPQueryResultObject : public DumbBase { // NAME: proto-pdb:default.pdb
public:
    unsigned int HitTag() const { return _tag; }

    unsigned int _tag;                 // 0x04
};

class CollisionResultObject : public BSPQueryResultObject { // NAME: proto-pdb:default.pdb
};

template <class T> class Ptr { // NAME: proto-pdb:default.pdb
public:
    bool IsValid() const { return _Object != 0; }
    const T* operator->() const { return _Object; }

    T* _Object;                        // 0x00
};
struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float _x, float _y, float _z) { x = _x; y = _y; z = _z; }
    void RotateJ(float);

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

class AABox;                          // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        Invalid = 0x1,
        DontDraw = 0x2
    };
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    Vector3 GetFacing() const;
    bool GetRenderingOption(unsigned int option) const { return (_RenderingOptions & option) != 0; }
    bool IsValid() const { return !GetRenderingOption(Invalid); }
    void SetScale(float);

    char field_4[0x88 - 0x4];          // 0x04
    unsigned int _RenderingOptions;    // 0x88
};

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    int GetBoneIndex(const SwampString&, bool) const;
};

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle();
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle&);
    T& operator()() { return *_Resource; }

    T* _Resource;                      // 0x00
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString&);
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

template <class T> class SwampShuffleQueue { // NAME: proto-pdb:default.pdb
public:
    std::deque<T> _queue;              // 0x00
};

class MultiAnimation { // NAME: proto-pdb:default.pdb
public:
    void Load(const SwampString& baseName, const char* formatString, int startindex);
    void Add(ResourceHandle<AnimationResource>);

    SwampShuffleQueue<ResourceHandle<AnimationResource> > _animQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiAnimation, 0x14);

class MultiModel { // NAME: proto-pdb:default.pdb
public:
    void Load(const SwampString& baseName, const char* formatString, int startindex);

    SwampShuffleQueue<ResourceHandle<ModelResource> > _modelQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiModel, 0x14);

// src proto-pdb:default.pdb CollidableCylinder : CollidableNode : SwampSceneNode, at 0x0; CollidableNode not modelled
class CollidableCylinder : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetHeight(float);
    void SetRadius(float);

    char field_8C[0xAC - 0x8C];        // 0x8C
    float _height;                     // 0xAC
    float _radius;                     // 0xB0
};
DECOMP_SIZE_ASSERT(CollidableCylinder, 0xB4);

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    void OverrideTexture(const SwampString& original, const SwampString& replacement);
    void SetShadow(bool, float);
    void SetShadowTexture(const ResourceHandle<TextureResource>&);

    ResourceHandle<ModelResource> _model; // 0xB4
    char field_B8[0xF4 - 0xB8];        // 0xB8
    int _shadowBone;                   // 0xF4
    char field_F8[0x200 - 0xF8];       // 0xF8
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

enum CritterType { // NAME: proto-pdb:default.pdb
    CRITTER_TYPE_NONE = 0x0,
    CRITTER_TYPE_ITEM = 0x1,
    CRITTER_TYPE_ENEMY = 0x2,
    CRITTER_TYPE_STATIC = 0x4,
    CRITTER_TYPE_CARRIEDOBJECT = 0x8,
    CRITTER_TYPE_DUST = 0x10,
    CRITTER_TYPE_FRIEND = 0x20,
    CRITTER_TYPE_HEAVY_OBJECT = 0x40
};

// src proto-pdb:default.pdb Critter : GatorNode : CollidableCylinder : CollidableNode : SwampSceneNode, all at 0x0;
// only CollidableCylinder's _height/_radius, GatorNode's _model/_shadowBone and Critter modelled
class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    float GetHeight() const { return _height; }
    void MakeDead(bool);

    char field_200[0x234 - 0x200];     // 0x200
    Vector3 _homePosition;             // 0x234
    char field_240[0x268 - 0x240];     // 0x240
    CritterType _CritterType;          // 0x268 proto 0x258
    int _health;                       // 0x26C proto 0x25C
    int _maxHealth;                    // 0x270 proto 0x260
    char field_274[0x2C8 - 0x274];     // 0x274
};
DECOMP_SIZE_ASSERT(Critter, 0x2C8);

class Vince : public Critter { // NAME: proto-pdb:default.pdb
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class Locator { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetLocation() const { return _pos; }

    Vector3 _pos;                      // 0x00
    char field_C[0x48 - 0xC];          // 0x0C
};
DECOMP_SIZE_ASSERT(Locator, 0x48);

class LocatorManager { // NAME: proto-pdb:default.pdb
public:
    Locator* Find(const SwampString& s) const;
};
extern LocatorManager* g_locatorManager; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
};

namespace BeepLib { // NAME: proto-pdb:default.pdb
double RandomFloat(float, float);
}

class Globals { // NAME: proto-pdb:default.pdb
public:
    float GetPitFrogPatrolRadius() const { return _pitFrogPatrolRadius; }
    float GetPitFrogLeashRadius() const { return _pitFrogLeashRadius; }
    float GetPitFrogTurnRate() const { return _pitFrogTurnRate; }
    float GetPitFrogSizeVariance() const { return _pitFrogSizeVariance; }
    float GetPitFrogPatrolAfterVinceTime() const { return _pitFrogPatrolAfterVinceTime; }

    char field_0[0x494];               // 0x00
    float _pitFrogPatrolRadius;        // 0x494
    float _pitFrogLeashRadius;         // 0x498
    char field_49C[0x4AC - 0x49C];     // 0x49C
    float _pitFrogTurnRate;            // 0x4AC
    char field_4B0[0x4B8 - 0x4B0];     // 0x4B0
    float _pitFrogSizeVariance;        // 0x4B8
    char field_4BC[0x4C0 - 0x4BC];     // 0x4BC
    float _pitFrogPatrolAfterVinceTime; // 0x4C0
};
extern Globals gSettings; // NAME: proto-pdb:default.pdb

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
    void RegisterFrameTick();
    void UnRegisterFrameTick();
    void RemoveTimerEvents();

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C
    virtual SwampString Save();
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);

    int _state;                        // 0x4C
    Vector3 _wanderPatrolCenter;       // 0x50
    float _wanderPatrolRadius;         // 0x5C
    float _wanderLeashRadius;          // 0x60
    char field_64[0x6C - 0x64];        // 0x64
    Vector3 _wanderDir;                // 0x6C
    char field_78[0xA4 - 0x78];        // 0x78
    float _wanderTurnRate;             // 0xA4
    bool _wanderAvoidLedges;           // 0xA8
    char field_A9[0xBC - 0xA9];        // 0xA9
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line);

class MonsterMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_MONSTER_KILLED = 0x14
    };
    enum AttackDirection { // NAME: proto-pdb:default.pdb
        ATTACKDIR_NONE = 0x0,
        ATTACKDIR_STRAIGHT = 0x1,
        ATTACKDIR_LEFT = 0x2,
        ATTACKDIR_RIGHT = 0x3
    };
    MonsterMain(SwampSceneNode*);
    virtual ~MonsterMain();
    AttackDirection CheckAttackDir();
    virtual void Message(SwampScript*, int, void*);
    virtual void DeathFX();                                        // vtable+0x70
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);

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
    MultiModel _multiModelGiblets;     // 0x1F8
    MultiAnimation _multiAnimCelebrate; // 0x20C
    char field_220[0x240 - 0x220];     // 0x220
};
DECOMP_SIZE_ASSERT(MonsterMain, 0x240);

class PitFrogMain : public MonsterMain { // NAME: proto-pdb:default.pdb
public:
    PitFrogMain(SwampSceneNode* node);
    virtual ~PitFrogMain();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_HIDDEN = 0,
        STATE_HIDDEN_WAIT = 1,
        STATE_HOVERLAND = 2,
        STATE_IDLE = 3,
        STATE_IDLE2 = 4,
        STATE_PATROL = 5,
        STATE_CHASE = 6,
        STATE_WINDUP = 7,
        STATE_ATTACKL = 8,
        STATE_ATTACKR = 9,
        STATE_ATTACKS = 0xa,
        STATE_ATTACKU = 0xb,
        STATE_ATTACK_FINISH = 0xc,
        STATE_WINDUP_ALT = 0xd,
        STATE_ATTACK_ALT = 0xe,
        STATE_DAMAGE = 0xf,
        STATE_DEAD = 0x10,
        STATE_GOHOME = 0x11,
        STATE_CELEBRATE = 0x12
    };
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void TimerEvent(unsigned int timerId);
    virtual void FrameTick();
    virtual void AnimationFinished();
    virtual void DeathFX();
    virtual void CollidedWith(CollisionType type, SwampSceneNode* critterHit, const Ptr<CollisionResultObject>& cr);
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();
    void SetRandomPatrolDir();
    Critter* GetPitFrog() { return (Critter*)_node; }
protected:
    virtual void SetState(int);
public:

    MultiAnimation _multiAnimWindup;   // 0x240
    MultiAnimation _multiAnimAttackLeft; // 0x254
    MultiAnimation _multiAnimAttackRight; // 0x268
    MultiAnimation _multiAnimAttackStraight; // 0x27C
    MultiAnimation _multiAnimAttackUp; // 0x290
    MultiAnimation _multiAnimWindupAlt; // 0x2A4
    MultiAnimation _multiAnimAttackAlt; // 0x2B8
    MultiAnimation _multiAnimIdle;     // 0x2CC
    MultiAnimation _multiAnimIdle2;    // 0x2E0
    MultiAnimation _multiAnimIdleHurt; // 0x2F4
    MultiAnimation _multiAnimRun;      // 0x308
    MultiAnimation _multiAnimWalk;     // 0x31C
    ResourceHandle<AnimationResource> _animHoverLand[3]; // 0x330
    Vector3 _landingFacing;            // 0x33C
    Vector3 _pitPos;                   // 0x348
    bool _haspit;                      // 0x354
    bool _useAltTexture;               // 0x355
    char field_356[0x358 - 0x356];     // 0x356
    SwampString _patrolLoc;            // 0x358
    SwampString _pit;                  // 0x374
    bool _canUseAltAttack;             // 0x390
    int _hoverAnimIndex;               // 0x394
    float _vinceAwayTimer;             // 0x398
};
DECOMP_SIZE_ASSERT(PitFrogMain, 0x39C);

// FUNCTION: USA 0x00115C0C
// PROTOTYPE: PREVIEW 0x0050045A identical
// NAME: proto-pdb:default.pdb
void PitFrogMain::SetRandomPatrolDir()
{
    Vector3 patrol = _node->GetFacing();
    patrol.RotateJ(BeepLib::RandomFloat(-1.5707964f, 1.5707964f));
    _wanderDir = patrol;
}

// FUNCTION: USA 0x00115C5B
// NAME: proto-pdb:default.pdb
void PitFrogMain::AnimationFinished()
{
    switch (_state) {
    case STATE_HOVERLAND:
        SetState(STATE_IDLE);
        _vinceAwayTimer = gSettings.GetPitFrogPatrolAfterVinceTime();
        break;
    case STATE_IDLE2:
        SetState(STATE_IDLE);
        break;
    case STATE_WINDUP:
        switch (CheckAttackDir()) {
        case ATTACKDIR_STRAIGHT: {
            // !FAKE: c2 code; stand-in-local x87; before: one expression hoists the height read before the calls
            // (spill, frame 0x1C), after: the height is read after both GetWorldPosition calls as retail (frame 0x18)
            float v0 = pManager->GetVince()->GetWorldPosition().y - _node->GetWorldPosition().y;
            if (v0 > GetPitFrog()->GetHeight())
                SetState(STATE_ATTACKU);
            else
                SetState(STATE_ATTACKS);
            break;
        }
        case ATTACKDIR_LEFT:
            SetState(STATE_ATTACKL);
            break;
        case ATTACKDIR_RIGHT:
            SetState(STATE_ATTACKR);
            break;
        default:
            SetState(STATE_PATROL);
            break;
        }
        break;
    case STATE_ATTACKL:
    case STATE_ATTACKR:
    case STATE_ATTACKS:
    case STATE_ATTACKU:
        SetState(STATE_IDLE);
        break;
    case STATE_ATTACK_FINISH:
        SetState(STATE_PATROL);
        break;
    case STATE_WINDUP_ALT:
        SetState(STATE_ATTACK_ALT);
        break;
    case STATE_ATTACK_ALT:
        SetState(STATE_PATROL);
        break;
    case STATE_DAMAGE:
        if (GetPitFrog()->_health > GetPitFrog()->_maxHealth / 2)
            SetState(STATE_PATROL);
        else
            SetState(STATE_IDLE);
        break;
    case STATE_DEAD:
        Message(this, MESSAGE_MONSTER_KILLED, 0);
        DeathFX();
        GetPitFrog()->MakeDead(true);
        break;
    }
}

// FUNCTION: USA 0x00115D81
// NAME: proto-pdb:default.pdb
void PitFrogMain::CollidedWith(CollisionType type, SwampSceneNode* critterHit, const Ptr<CollisionResultObject>& cr)
{
    if (cr.IsValid() && _haspit && GetPitFrog()->_health > 0 && (cr->HitTag() & 0x400)) {
        UnRegisterFrameTick();
        RemoveTimerEvents();
        SetState(STATE_HIDDEN_WAIT);
        CritterMain::CollidedWith(type, critterHit, cr);
        return;
    }
    if (type == HorizontalCollision && _state == STATE_GOHOME) {
        SetState(STATE_PATROL);
        _vinceAwayTimer = gSettings.GetPitFrogPatrolAfterVinceTime();
    }
    MonsterMain::CollidedWith(type, critterHit, cr);
}

// FUNCTION: USA 0x00115E06
// PROTOTYPE: PREVIEW 0x00500654 identical
// NAME: proto-pdb:default.pdb
void PitFrogMain::DeathFX()
{
    SoundManager::PlaySound("frogdeath", 0, _node, false, 0.0f, 0.0f);
    MonsterMain::DeathFX();
}

enum {
    MESSAGE_DAMAGE = 0x0,
    MESSAGE_VINCEDIED = 0x2,
    MESSAGE_VINCE_DYING = 0x4,
    MESSAGE_GAMESTART = 0x6,
    MESSAGE_WHAMMY_FINISH = 0xa,
    MESSAGE_CHASE_TARGET_LOST = 0xc,
    MESSAGE_WANDER_END_OF_LEASH = 0xd
};

// FUNCTION: USA 0x00115E52
// NAME: proto-pdb:default.pdb
void PitFrogMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_DAMAGE:
        MonsterMain::Message(source, message, data);
        if (GetPitFrog()->_health <= 0) {
            if (_state != STATE_DEAD)
                SetState(STATE_DEAD);
        } else {
            SetState(STATE_DAMAGE);
        }
        break;
    case MESSAGE_VINCEDIED:
        if (_state == STATE_CELEBRATE) {
            SetState(STATE_IDLE);
            RegisterFrameTick();
        }
        break;
    case MESSAGE_VINCE_DYING:
        switch (_state) {
        case STATE_HIDDEN:
        case STATE_HIDDEN_WAIT:
        case STATE_HOVERLAND:
        case STATE_ATTACKL:
        case STATE_ATTACKR:
        case STATE_ATTACKS:
        case STATE_ATTACKU:
        case STATE_ATTACK_FINISH:
        case STATE_ATTACK_ALT:
        case STATE_DAMAGE:
        case STATE_DEAD:
            break;
        default:
            SetState(STATE_CELEBRATE);
            RemoveTimerEvents();
            UnRegisterFrameTick();
            break;
        }
        break;
    case MESSAGE_GAMESTART:
        if (_useAltTexture)
            GetPitFrog()->OverrideTexture("pitfrog", "pitfrog002");
        break;
    case MESSAGE_WHAMMY_FINISH:
        if (_node->IsValid()) {
            RemoveTimerEvents();
            switch (_state) {
            case STATE_HIDDEN:
            case STATE_HIDDEN_WAIT:
                SetState(STATE_HIDDEN_WAIT);
                break;
            default:
                GetPitFrog()->_CritterType = CRITTER_TYPE_ENEMY;
                SetState(STATE_PATROL);
                break;
            }
            if (_useAltTexture)
                GetPitFrog()->OverrideTexture("pitfrog", "pitfrog002");
        }
        break;
    case MESSAGE_CHASE_TARGET_LOST:
    case MESSAGE_WANDER_END_OF_LEASH:
        if (_state == STATE_CHASE)
            SetState(STATE_PATROL);
        break;
    default:
        MonsterMain::Message(source, message, data);
        break;
    }
}

// FUNCTION: USA 0x00116013
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: not drafted (8.3 T14.c8, 0 att): screened as a wall; retail inlines Vector3::Length as inline-asm sqrt (rsqrtss + fcompi/fcmovbe/ffree, ebp frame, no and esp,-16) at 0x00116227
// need: D116 wall (C0324, C0410): __asm is barred and _mm_rsqrt_ss adds and esp,-16; lift only by a ruling on the asm sqrt; cause: rule wall
void PitFrogMain::TimerEvent(unsigned int timerId)
{
    // not drafted: wall screened before drafting (8.3 T14.c8); body left to the round that lifts the wall
}
#endif

// FUNCTION: USA 0x001162EF
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: not drafted (8.3 T14.c8, 0 att): screened as a wall; retail inlines Vector3::Length as inline-asm sqrt (rsqrtss + fcompi/fcmovbe/ffree, ebp frame, no and esp,-16) at 0x00116446, 0x00116698
// need: D116 wall (C0324, C0410): __asm is barred and _mm_rsqrt_ss adds and esp,-16; lift only by a ruling on the asm sqrt; cause: rule wall
void PitFrogMain::FrameTick()
{
    // not drafted: wall screened before drafting (8.3 T14.c8); body left to the round that lifts the wall
}
#endif

// FUNCTION: USA 0x00116807
// PROTOTYPE: PREVIEW 0x0050104B identical
// NAME: proto-pdb:default.pdb
void PitFrogMain::Load(const BeepTDF& tdf)
{
    _pit = tdf.GetStringRecord("pit", "false");
    if (_pit == "true") {
        SetState(STATE_HIDDEN);
        _haspit = true;
        _wanderAvoidLedges = false;
        _landingFacing = _node->GetFacing();
    } else {
        SetState(STATE_IDLE);
        _haspit = false;
    }
    SwampString landFacing;
    landFacing = tdf.GetStringRecord("landFacing", "");
    if (landFacing.size() != 0) {
        sscanf(landFacing.c_str(), "%f %f %f", &_landingFacing.x, &_landingFacing.y, &_landingFacing.z);
    }
    Vector3 patrolCenter = GetPitFrog()->_homePosition;
    if (_haspit) {
        // !FAKE: inliner; pointer locals and hand form of the inlined Vector3 scale and difference; no PDB free
        // operator, D78); direct member reads score 98.05, the C0191 pointer locals 100.0
        const Vector3* v2 = &_landingFacing;
        Vector3 v0(v2->x * 1.75f, v2->y * 1.75f, v2->z * 1.75f);
        const Vector3* v1 = &GetPitFrog()->_homePosition;
        _pitPos = Vector3(v1->x - v0.x, v1->y - v0.y, v1->z - v0.z);
        _patrolLoc = tdf.GetStringRecord("patrolLoc", "");
        if (_patrolLoc != "") {
            // !FAKE: c2 register allocation; dummy local; the PDB records no local for the Find result
            Locator* p = g_locatorManager->Find(_patrolLoc);
            if (p) {
                patrolCenter = p->GetLocation();
            }
        }
        _hoverAnimIndex = tdf.GetIntRecord("hoverAnim", 0);
    }
    _wanderPatrolCenter = patrolCenter;
}

// FUNCTION: USA 0x00116AA5
// PROTOTYPE: PREVIEW 0x005012E9 identical
// NAME: proto-pdb:default.pdb
SwampString PitFrogMain::Save()
{
    SwampString str = MonsterMain::Save();
    str += format("\t\tpatrolLoc = %s;\n", _patrolLoc.c_str());
    str += format("\t\tpit = %s;\n", _pit.c_str());
    str += format("\t\tlandFacing = %f %f %f;\n", _landingFacing.x, _landingFacing.y, _landingFacing.z);
    return str;
}

// FUNCTION: USA 0x0011740E
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0 + bytes PASS masked 0 (8.4 T8.c1, 2 att); no first diff in the function; precheck relink
// `our ranges overlap at 0x0003DEB9`: the emitted ??_GPitFrogMain lands on the ??_G fold Mainstreet.obj's ??_GGateFrogMain holds
// need: relink accepting two equal-byte ??_G COMDATs at one fold VA (C0297, one ??_G per fold), or GateFrog's ctor guarded instead;
// cause: rule wall
PitFrogMain::PitFrogMain(SwampSceneNode* node)
    : MonsterMain(node), _haspit(false), _canUseAltAttack(true), _hoverAnimIndex(0), _vinceAwayTimer(0.0f)
{
    _multiAnimWindup.Load("pitfrog_preattack", "%s%003i", 1);
    _multiAnimAttackLeft.Load("pitfrog_attackleft", "%s%003i", 1);
    _multiAnimAttackRight.Load("pitfrog_attackright", "%s%003i", 1);
    _multiAnimAttackStraight.Load("pitfrog_attackstraight", "%s%003i", 1);
    _multiAnimAttackUp.Load("pitfrog_attackup", "%s%003i", 1);
    _multiAnimWindupAlt.Load("pitfrog_preattackspin", "%s%003i", 1);
    _multiAnimAttackAlt.Load("pitfrog_attackspin", "%s%003i", 1);
    _animHoverLand[0] = g_swamp->GetAnimationManager().Load("pitfrog_hoverland001");
    _animHoverLand[1] = g_swamp->GetAnimationManager().Load("pitfrog_hoverland002");
    _animHoverLand[2] = g_swamp->GetAnimationManager().Load("pitfrog_hoverland003");
    _multiAnimIdle.Load("pitfrog_idle01", "%s%003i", 1);
    _multiAnimIdle2.Load("pitfrog_ambientCroak", "%s%003i", 1);
    _multiAnimIdle2.Add(g_swamp->GetAnimationManager().Load("pitfrog_idle02"));
    _multiAnimIdleHurt.Load("pitfrog_damagedInjuredIdle", "%s%003i", 1);
    _multiAnimRun.Load("pitfrog_run", "%s%02i", 1);
    _multiAnimWalk.Load("pitfrog_walk", "%s%003i", 1);
    _multiAnimScared.Load("pitfrog_predamage", "%s%003i", 1);
    _multiAnimDamageSpin.Load("pitfrog_damageflipkick", "%s%003i", 1);
    _multiAnimDamagePunch.Load("pitfrog_damageflipkick", "%s%003i", 1);
    _multiAnimDamageHeadSlam.Load("pitfrog_damageheadslam", "%s%003i", 1);
    _multiAnimFlatten.Load("pitfrog_damageflatten", "%s%003i", 1);
    _multiAnimFrozen.Load("pitfrog_damagefrozen", "%s%003i", 1);
    _multiAnimFrozenRecover.Load("pitfrog_damagefrozenrecover", "%s%003i", 1);
    _multiAnimTwister.Load("pitfrog_damagetwister", "%s%003i", 1);
    _multiAnimToxic.Load("pitfrog_damageinjured", "%s%003i", 1);
    _multiAnimPoked.Load("pitfrog_damagepoked", "%s%003i", 1);
    _multiAnimJackhammer.Load("pitfrog_damagejackhammer", "%s%003i", 1);
    _multiAnimDamageDeath.Load("pitfrog_damagedeathpunch", "%s%003i", 1);
    _modelDisintegrate = g_swamp->GetModelManager().Load("pitfrog_disintegrate_base");
    _multiAnimDisintegrate.Load("pitfrog_disintegrate_death", "%s%003i", 1);
    _modelCutHorizontal = g_swamp->GetModelManager().Load("pitfrog_cuthorizontal_base");
    _multiAnimCutHorizontal.Load("pitfrog_cuthorizontal_death", "%s%003i", 1);
    _modelCutVertical = g_swamp->GetModelManager().Load("pitfrog_cutvertical_base");
    _multiAnimCutVertical.Load("pitfrog_cutvertical_death", "%s%003i", 1);
    _multiModelGiblets.Load("pitfrog_giblets", "%s%003i_base", 1);
    _multiAnimCelebrate.Load("pitFrog_AmbientLaugh", "%s%003i", 1);
    _wanderLeashRadius = gSettings.GetPitFrogLeashRadius();
    _wanderPatrolCenter = GetPitFrog()->_homePosition;
    _wanderPatrolRadius = gSettings.GetPitFrogPatrolRadius();
    _wanderTurnRate = gSettings.GetPitFrogTurnRate();
    SetState(STATE_IDLE);
    RegisterFrameTick();
    float scale = BeepLib::RandomFloat(1.0f - gSettings.GetPitFrogSizeVariance(), gSettings.GetPitFrogSizeVariance() + 1.0f);
    GetPitFrog()->SetScale(scale);
    GetPitFrog()->SetRadius(scale * GetPitFrog()->_radius);
    GetPitFrog()->SetHeight(scale * GetPitFrog()->_height);
    GetPitFrog()->SetShadow(true, GetPitFrog()->_radius);
    GetPitFrog()->_shadowBone = GetPitFrog()->_model().GetBoneIndex("move", false);
    GetPitFrog()->SetShadowTexture(g_swamp->GetTextureManager().Load("pitfrogshadow"));
    _useAltTexture = false;
}
#endif

// FUNCTION: USA 0x00117D11
// PROTOTYPE: PREVIEW 0x00502555 identical
// NAME: proto-pdb:default.pdb
SwampScript* PitFrogMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\common\\PitFrog.h", 13) PitFrogMain(node);
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x00117D38
// NAME: proto-pdb:default.pdb
PitFrogMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PitFrogMain", creationFunc);
}
