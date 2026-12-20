// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3 {
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    void RotateJ(float);

    float x; // 0x00
    float y; // 0x04
    float z; // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Vector4 {
    // !FAKE: inliner; hand form of the PDB inline conversion operator (as FanCeiling.cpp); no before/after recorded
    operator Vector3() const { return *(const Vector3*)this; }

    float x; // 0x00
    float y; // 0x04
    float z; // 0x08
    float w; // 0x0C
};
DECOMP_SIZE_ASSERT(Vector4, 0x10);

struct Matrix {
    const Vector4& operator[](int i) const { return row[i]; }

    Vector4 row[4]; // 0x00
};
DECOMP_SIZE_ASSERT(Matrix, 0x40);

struct AABox;
struct Quaternion {
    void Apply(const Vector3&, Vector3&) const;

    Vector3 v; // 0x00
    float w;   // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

class SwampSceneNode {
public:
    enum NodeOptions {
        Invalid = 0x1,
        DontDraw = 0x2
    };
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    unsigned int GetZone() const;
    void SetOption(unsigned int, bool, bool);
    const Quaternion& GetRotation() const { return _Rotation; }
    bool GetOption(unsigned int option) const { return (_RenderingOptions & option) != 0; }
    bool IsValid() const { return !GetOption(Invalid); }

    char field_4[0x40 - 0x4];          // 0x04 (not reached)
    Quaternion _Rotation;              // 0x40
    char field_50[0x88 - 0x50];        // 0x50 (not reached)
    unsigned int _RenderingOptions;    // 0x88
    char field_8C[0xA4 - 0x8C];        // 0x8C (not reached)
};

class AnimationControl;
class AnimationResource;
template <class T> class ResourceHandle {
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }
    ResourceHandle& operator=(const ResourceHandle& h);

    T& operator()() { return *_Resource; }
    bool IsValid() const { return _Resource != 0; }

    T* _Resource;                      // 0x00
};
struct Matrix;
class ModelResource;

class GatorNode : public SwampSceneNode { // (.. SwampSceneNode chain; not reached)
public:
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    ResourceHandle<AnimationControl>& StartSecondaryAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    Matrix GetBoneOrientation(const SwampString&) const;
    void SetPosBone(int b) { _posBone = b; }
    ResourceHandle<AnimationControl> GetCurrentAnimation() const { return _currentAnim; }
    int GetBoneIndex(const SwampString& name, bool b) const;

    char field_A4[0xB4 - 0xA4];        // 0xA4 (not reached)
    ResourceHandle<ModelResource> _model; // 0xB4
    char field_B8[0xD4 - 0xB8];        // 0xB8 (not reached)
    int _posBone;                      // 0xD4
    char field_D8[0x140 - 0xD8];       // 0xD8 (not reached)
    ResourceHandle<AnimationControl> _currentAnim; // 0x140
    char field_144[0x200 - 0x144];     // 0x144 (not reached)
};

class Critter : public GatorNode {
public:
    virtual void Load(const BeepTDF&);                             // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40
    virtual void ReturnToHome();                                   // vtable+0x44
    void MakeDead(bool);
    void PlaySound(const SwampString&, unsigned int, bool, float, float);
    void SetVelocity(const Vector3& v) { _Velocity = v; }

    char field_200[0x20C - 0x200];     // 0x200 (not reached)
    Vector3 _Velocity;                 // 0x20C
    char field_218[0x26C - 0x218];     // 0x218 (not reached)
    int _health;                       // 0x26C (proto 0x25C)
};

class Vince : public SwampSceneNode { // (Critter .. SwampSceneNode chain; not reached)
public:
    bool CanBeAttacked() const;
};

class CritterManager {
public:
    Critter* Create(const SwampString& name, const SwampString& scriptname, const char* species,
                    ResourceHandle<ModelResource> mh, const Vector3& loc, const Quaternion& orient, unsigned int zone);

    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager;

class Globals {
public:
    float GetRoachPatrolBoredTimeMin() const { return _roachPatrolBoredTimeMin; }
    float GetRoachPatrolBoredTimeMax() const { return _roachPatrolBoredTimeMax; }
    float GetRoachAlertRange() const { return _roachAlertRange; }
    float GetRoachAlertCylBottom() const { return _roachAlertCylBottom; }
    float GetRoachAlertCylTop() const { return _roachAlertCylTop; }
    float GetRoachBombCountdown() const { return _roachBombCountdown; }

    char field_0[0x434];               // 0x00 (not reached)
    float _roachPatrolBoredTimeMin;    // 0x434
    float _roachPatrolBoredTimeMax;    // 0x438
    char field_43C[0x448 - 0x43C];     // 0x43C (not reached)
    float _roachAlertRange;            // 0x448
    char field_44C[0x470 - 0x44C];     // 0x44C (not reached)
    float _roachBombCountdown;         // 0x470
    char field_474[0x47C - 0x474];     // 0x474 (not reached)
    float _roachAlertCylBottom;        // 0x47C
    float _roachAlertCylTop;           // 0x480
};
extern Globals gSettings;

template <class T> class ResourceManager {
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> {
};

class ModelManager : public ResourceManager<ModelResource> {
};

class Swamp {
public:
    AnimationManager& GetAnimationManager() const { return *_animationManager; }
    ModelManager& GetModelManager() const { return *_modelManager; }

    char field_0[0x18];                // 0x00 (not reached)
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x28 - 0x1C];        // 0x1C (not reached)
    ModelManager* _modelManager;       // 0x28
};
extern Swamp* g_swamp;

class BeepTDF {
public:
    const SwampString GetStringRecord(const SwampString& id, const SwampString& def) const;
};

class SoundNode : public SwampSceneNode {
public:
    void Stop();
};

class ModelResource;

class SoundManager {
public:
    static SoundNode* CreateSound(const SwampString&, unsigned int, SwampSceneNode*, bool);
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
};

namespace BeepLib {
double RandomFloat(float, float);
unsigned int Random();
}

const SwampString format(const char*, ...);

namespace Particle {
void MonsterDeath(const Vector3&);
}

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
    void RegisterTimerEvent(unsigned int, float, bool);
    void RemoveTimerEvents();
    void RegisterFrameTick();
    void UnRegisterFrameTick();

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    Critter* GetCritter() { return (Critter*)_node; }
    virtual ~CritterMain();
    virtual SwampString Save();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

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
    void AddRef() { ++_RefCount; }
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationResource : public ResourceBase {
};

class ModelResource : public ResourceBase {
public:
    int GetBoneIndex(const SwampString&, bool) const;
};

inline int GatorNode::GetBoneIndex(const SwampString& name, bool b) const { return _model._Resource->GetBoneIndex(name, b); }

class AnimationControl : public ResourceBase {
public:
    void SubRef();
    void SetAnimationTime(float time) { _time = time; }
    float GetAnimationTime() const { return _time; }
    void SetAnimationSpeed(float);

    char field_24[0x38 - 0x24];        // 0x24 (not reached)
    float _time;                       // 0x38
};

template <class T> class SwampShuffleQueue {
public:
    T Fetch();

    std::deque<T> _queue;              // 0x00
};

class MultiAnimation {
public:
    ResourceHandle<AnimationResource> FetchAnim() { return _animQueue.Fetch(); }

    SwampShuffleQueue<ResourceHandle<AnimationResource> > _animQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiAnimation, 0x14);

class MonsterMain : public CritterMain {
public:
    enum Messages {
        MESSAGE_MONSTER_KILLED = 0x14
    };
    virtual ~MonsterMain();
    virtual void Message(SwampScript*, int, void*);
    virtual void DeathFX();                                        // vtable+0x70

protected:
    void StartCelebration();

public:
    ResourceHandle<AnimationResource> _animDamage; // 0xBC
    char field_C0[0x240 - 0xC0];       // 0xC0 (not reached)
};
DECOMP_SIZE_ASSERT(MonsterMain, 0x240);

class SoundNode;

class FireFlyNode : public SwampSceneNode {
public:
    void Play();

    char field_A4[0xCE - 0xA4];        // 0xA4 (not reached)
    bool _deleteWhenDone;              // 0xCE
    char field_CF[0xE8 - 0xCF];        // 0xCF (not reached)
};
DECOMP_SIZE_ASSERT(FireFlyNode, 0xE8);

class SwampParticleManager {
public:
    FireFlyNode* Add(const SwampString&, const SwampString&, unsigned int, bool);
};
extern SwampParticleManager* g_particleManager;

class RoachMain : public MonsterMain {
public:
    enum Timers {
        TIMER_READY = 0,
        TIMER_HOVER_SOUND = 1
    };
    enum States {
        STATE_PATROL = 0,
        STATE_PATROL_REST = 1,
        STATE_ATTACK = 2,
        STATE_CELEBRATE = 3,
        STATE_DEATH = 4
    };
    RoachMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void FrameTick();
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    virtual void SecondaryAnimationFinished();
    virtual void AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone);
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();
private:
    virtual void SetState(int state);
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
    enum States {
        STATE_FALL = 0,
        STATE_ARMED = 1,
        STATE_ARMED_PAUSED = 2,
        STATE_BOOM = 3,
        STATE_BOOM_FINISH = 4
    };
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void SetState(int state);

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
    SoundNode* _loopSound;             // 0xCC
    bool _falling;                     // 0xD0
};
DECOMP_SIZE_ASSERT(RoachBombMain, 0xD4); // was 0xCC

// RoachMain::FrameTick: frame 0x24 vs retail 0x30; the GetWorldPosition temps sit at
// -0x18/-0x24 (ours share tovince's slot) vs retail -0x24/-0x30; body otherwise equal. Retail inlines a Vector3
// difference the PDB records no operator for (D78/D117); 9 hand forms tried (T11.c4 log)
// 7.4 T20 M17 fable: tovince declared first, componentwise fill: probe first diff +0x3 -> +0x3 (frame still 0x24), 0 runs, best 81.57
// 9.3 T8.c3: re-measure of this body 99.95775 (81.57 was the older scorer); `const Vector3&` bound call results: 89.69,
// extent 0xAF (worse); 20 att, stop; cause: stack layout
// FUNCTION: USA 0x00132414
#ifdef NON_MATCHING
// best: match_one objdiff 99.95775, bytes mismatch +0x5 (9.3 T8.c3); frame 0x24 vs retail 0x30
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

// FUNCTION: USA 0x001324C5
void RoachMain::TimerEvent(unsigned int timerId)
{
    if (timerId == TIMER_READY && _state == STATE_PATROL_REST)
        SetState(STATE_PATROL);
}

// FUNCTION: USA 0x001324DC
void RoachMain::SecondaryAnimationFinished()
{
    switch (_state) {
    case STATE_ATTACK:
        SetState(STATE_PATROL_REST);
        break;
    }
}

enum {
    MESSAGE_DAMAGE = 0x0,
    MESSAGE_VINCEDIED = 0x2,
    MESSAGE_VINCE_DYING = 0x4,
    MESSAGE_GAMESTART = 0x6,
    MESSAGE_WHAMMY_START = 0x9,
    MESSAGE_WHAMMY_FINISH = 0xa
};

// FUNCTION: USA 0x00132522
void RoachMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_MONSTER_KILLED:
        if (_hoverSound) {
            _hoverSound->Stop();
            _hoverSound->Invalidate();
            _hoverSound = 0;
        }
        MonsterMain::Message(source, message, data);
        break;
    case MESSAGE_WHAMMY_START:
        if (GetCritter()->_health > 0) {
            // !FAKE: provenance; neutral stand-in local; the PDB proc records only pos, retail keeps the handle in edi to the case end (no before/after recorded)
            ResourceHandle<AnimationControl> v0 = GetCritter()->GetCurrentAnimation();
            _animTimeRestore = v0().GetAnimationTime();
            Vector3 pos = _node->GetWorldPosition();
            GetCritter()->SetPosBone(0);
            _node->SetWorldPosition(pos);
            MonsterMain::Message(source, message, data);
        }
        break;
    case MESSAGE_WHAMMY_FINISH:
        if (_node->IsValid()) {
            GetCritter()->ReturnToHome();
            GetCritter()->SetPosBone(GetCritter()->GetBoneIndex("move", false));
            SetState(STATE_PATROL_REST);
            // !FAKE: provenance; neutral stand-in local; the PDB proc records only pos, retail keeps the handle in edi to the case end (no before/after recorded)
            ResourceHandle<AnimationControl> v0 = GetCritter()->GetCurrentAnimation();
            v0().SetAnimationTime(_animTimeRestore);
            MonsterMain::Message(source, message, data);
        }
        break;
    case MESSAGE_GAMESTART:
        SetState(STATE_PATROL_REST);
        MonsterMain::Message(source, message, data);
        break;
    case MESSAGE_VINCE_DYING:
        if (_state != STATE_DEATH) {
            // !FAKE: provenance; neutral stand-in local; the PDB proc records only pos, retail keeps the handle in edi to the case end (no before/after recorded)
            ResourceHandle<AnimationControl> v0 = GetCritter()->GetCurrentAnimation();
            _animTimeRestore = v0().GetAnimationTime();
            Vector3 pos = _node->GetWorldPosition();
            GetCritter()->SetPosBone(0);
            _node->SetWorldPosition(pos);
            SetState(STATE_CELEBRATE);
            RemoveTimerEvents();
            UnRegisterFrameTick();
        }
        break;
    case MESSAGE_VINCEDIED:
        if (_state == STATE_CELEBRATE) {
            GetCritter()->ReturnToHome();
            GetCritter()->SetPosBone(GetCritter()->GetBoneIndex("move", false));
            // !FAKE: provenance; neutral stand-in local; the PDB proc records only pos, retail keeps the handle in edi to the case end (no before/after recorded)
            ResourceHandle<AnimationControl> v0 = GetCritter()->GetCurrentAnimation();
            v0().SetAnimationTime(_animTimeRestore);
            RegisterFrameTick();
            SetState(STATE_PATROL_REST);
        }
        break;
    case MESSAGE_DAMAGE:
        if (_state != STATE_DEATH && GetCritter()->_health > 0) {
            Vector3 pos = _node->GetWorldPosition();
            GetCritter()->SetPosBone(0);
            _node->SetWorldPosition(pos);
            MonsterMain::Message(source, message, data);
            SetState(STATE_DEATH);
        }
        break;
    default:
        MonsterMain::Message(source, message, data);
        break;
    }
}

// FUNCTION: USA 0x00132797
void RoachMain::AnimationFinished()
{
    if (_state == STATE_DEATH) {
        Message(this, MESSAGE_MONSTER_KILLED, 0);
        Particle::MonsterDeath(_node->GetWorldPosition());
        SoundManager::PlaySound("beetdeath", 0, _node, false, 0.0f, 0.0f);
        DeathFX();
        GetCritter()->MakeDead(true);
    }
}

// FUNCTION: USA 0x00132811
void RoachMain::Load(const BeepTDF& tdf)
{
    _pathAnimName = tdf.GetStringRecord("PathAnim", "");
    if (_pathAnimName.empty())
        _pathAnimName = "roach_flypath001";
    _animPath = g_swamp->GetAnimationManager().Load(_pathAnimName);
}

// FUNCTION: USA 0x001328C1
void RoachMain::AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone)
{
    switch (_state) {
    case STATE_ATTACK:
        if (value > prev) {
            Matrix bonemat = GetCritter()->GetBoneOrientation("locator_attack");
            // !FAKE: inliner; neutral stand-in locals; hand form of the by-value Quaternion::Apply and the inline free
            // Vector3 operator+ (no PDB record, D78; as FanCeiling.cpp), probe normdiff 141 -> 74; retail calls both node
            // getters directly
            // Stands in for: Vector3 pos = _node->GetWorldRotation().Apply(bonemat[3]) + _node->GetWorldPosition();
            Vector3 v2 = bonemat[3];
            const Quaternion* q = &_node->SwampSceneNode::GetWorldRotation();
            Vector3 v1; // !FAKE: inliner; neutral stand-in local; the hand-inlined Apply's out parameter (block above)
            q->Apply(v2, v1);
            Vector3 v0(v1); // !FAKE: inliner; neutral stand-in local; the hand-inlined Apply's return copy (block above)
            const Vector3* p = &_node->SwampSceneNode::GetWorldPosition();
            Vector3 pos(v0.x + p->x, v0.y + p->y, v0.z + p->z);
            // !FAKE: c2 register allocation; stand-in locals assigned in the call args (C0245, as Hannah.cpp); retail spills
            // pManager, holds the model manager in edi and the node in ebx past GetZone (probe normdiff 74 -> 0)
            CritterManager* v3;
            ModelManager* v4;
            SwampSceneNode* v5;
            Critter* bomb = (v3 = pManager)->Create("roachbomb", "roachbomb", "roachbomb",
                                                    (v4 = &g_swamp->GetModelManager())->Load("roachbomb_base"),
                                                    pos, v5->GetRotation(), (v5 = _node)->GetZone());
            Vector3 dir(0.0f, 0.0f, 1.0f);
            dir.RotateJ(BeepLib::RandomFloat(0.0f, 6.2831855f));
            Vector3 vel(dir.x, dir.y + 1.0f, dir.z);
            bomb->SetVelocity(vel);
        }
        break;
    }
}

// FUNCTION: USA 0x00132C94
SwampString RoachMain::Save()
{
    return MonsterMain::Save() + format("\t\tPathAnim = %s;\n", _pathAnimName.c_str());
}

// FUNCTION: USA 0x001331EC
// PROTOTYPE: PREVIEW 0x0051BBAA identical
void RoachMain::SetState(int state)
{
    float restTimeMin = gSettings.GetRoachPatrolBoredTimeMin();
    float restTimeMax = gSettings.GetRoachPatrolBoredTimeMax();
    switch (_state) {
    case STATE_ATTACK:
        GetCritter()->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
        break;
    }
    _state = state;
    switch (state) {
    case STATE_PATROL:
        GetCritter()->ReturnToHome();
        GetCritter()->StartAnimation(_animPath, true, false);
        GetCritter()->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
        break;
    case STATE_PATROL_REST:
        GetCritter()->ReturnToHome();
        GetCritter()->StartAnimation(_animPath, true, false);
        GetCritter()->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
        RegisterTimerEvent(0, BeepLib::RandomFloat(restTimeMin, restTimeMax), false);
        break;
    case STATE_ATTACK:
        GetCritter()->StartSecondaryAnimation(_multiAnimAttack.FetchAnim(), false, false);
        break;
    case STATE_CELEBRATE:
        StartCelebration();
        break;
    case STATE_DEATH:
        GetCritter()->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
        if (_animDamage.IsValid())
            GetCritter()->StartAnimation(_animDamage, false, false);
        else
            AnimationFinished();
        break;
    }
    SwampString name = format("beetpat%02d", BeepLib::Random() % 3 + 1);
    if (_hoverSound) {
        _hoverSound->Stop();
        _hoverSound->Invalidate();
    }
    _hoverSound = SoundManager::CreateSound(name, 0xD, GetCritter(), true);
}

// FUNCTION: USA 0x00132A5D
void RoachBombMain::SetState(int state)
{
    _state = state;
    switch (state) {
    case STATE_FALL:
        _falling = true;
        break;
    case STATE_ARMED: {
        ResourceHandle<AnimationControl> ach = GetCritter()->StartAnimation(g_swamp->GetAnimationManager().Load("roachbomb_idle"), false, false);
        ach().SetAnimationSpeed(_age / gSettings.GetRoachBombCountdown() * 2.0f + 1.0f);
        break;
    }
    case STATE_ARMED_PAUSED: {
        ResourceHandle<AnimationControl> ach = GetCritter()->StartAnimation(g_swamp->GetAnimationManager().Load("roachbomb_idle"), false, false);
        ach().SetAnimationSpeed(0.0f);
        break;
    }
    }
}

// FUNCTION: USA 0x00132B6F
void RoachBombMain::DoExplosion()
{
    if (_state == STATE_BOOM || _state == STATE_BOOM_FINISH)
        return;
    SetState(STATE_BOOM);
    _node->SetOption(SwampSceneNode::DontDraw, true, false);
    GetCritter()->StartAnimation(ResourceHandle<AnimationResource>(), false, false);
    _effect = g_particleManager->Add("", "areaeffect_roachBomb", 0, false);
    _effect->SetWorldPosition(_node->GetWorldPosition());
    _effect->_deleteWhenDone = false;
    _effect->Play();
    _killRadius = 0.0f;
    if (_loopSound) {
        _loopSound->Invalidate();
        _loopSound = 0;
    }
    GetCritter()->PlaySound("beetbombexp", 0x28, false, 0.0f, 0.0f);
}

// FUNCTION: USA 0x00132E05
void RoachBombMain::Message(SwampScript* source, int message, void* data)
{
    if (message == 9)
        DoExplosion();
}

// FUNCTION: USA 0x001331C5
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x00132CFB ??0RoachBombMain is site-corr (9.2.2 T7.c3 precheck; C0571)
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
