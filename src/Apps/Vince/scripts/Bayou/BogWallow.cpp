#include "../../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const basic_string& _Right); // retail ??0?$basic_string@...@QAE@ABV01@@Z 0x00011753
    basic_string(const E* _Ptr);
    ~basic_string() { _Tidy(true); }
    basic_string& operator+=(const basic_string& _Right) { return (append(_Right)); }
    basic_string& append(const basic_string& _Right) { return (append(_Right, 0, npos)); }
    basic_string& append(const basic_string& _Right, unsigned int _Roff, unsigned int _Count); // retail 0x00017A9A
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, npos); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    int compare(const E* _Ptr) const;
    unsigned int size() const { return _Mysize; }

    static const unsigned int npos;

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char field_0[0x14];                // 0x00
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
template <class E, class T, class A>
inline bool operator==(const basic_string<E, T, A>& _Left, const E* _Right)
{
    return _Left.compare(_Right) == 0;
}
template <class E, class T, class A>
inline basic_string<E, T, A> operator+(const basic_string<E, T, A>& _Left, const basic_string<E, T, A>& _Right)
{
    return (basic_string<E, T, A>(_Left) += _Right);
}
template <class E, class T, class A> const unsigned int basic_string<E, T, A>::npos = (unsigned int)(-1);
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

// FUNCTION: USA 0x0002C2AF
// NAME: proto-pdb:default.pdb
template std::basic_string<char,std::char_traits<char>,std::allocator<char> > std::operator+<char,std::char_traits<char>,std::allocator<char> >(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &,std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &);

class BeepTDF; // NAME: proto-pdb:default.pdb

struct Vector3 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

class DumbBase { // NAME: proto-pdb:default.pdb
public:
    int _RefCount;                     // 0x00
};
DECOMP_SIZE_ASSERT(DumbBase, 0x4);

class BSPQueryResultObject : public DumbBase { // NAME: proto-pdb:default.pdb
public:
    unsigned int HitTag() const { return _tag; }

    unsigned int _tag;                 // 0x04
    char field_8[0x40 - 0x8];          // 0x08
};
DECOMP_SIZE_ASSERT(BSPQueryResultObject, 0x40);

class CollisionResultObject : public BSPQueryResultObject { // NAME: proto-pdb:default.pdb
};
DECOMP_SIZE_ASSERT(CollisionResultObject, 0x40);

template <class T> class Ptr { // NAME: proto-pdb:default.pdb
public:
    const T* operator->() const { return _Object; }

    T* _Object;                        // 0x00
};

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    char field_24[0x2C - 0x24];        // 0x24
    float _length;                     // 0x2C
    char field_30[0x34 - 0x30];        // 0x30
};
DECOMP_SIZE_ASSERT(AnimationResource, 0x34);

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    T& operator()() { return *_Resource; }

    T* _Resource;                      // 0x00
};

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
    void SetAnimationSpeed(float);
    void SetAnimationTime(float time) { _time = time; }
    float GetAnimationLength() const { return _anim._Resource->_length; }

    ResourceHandle<AnimationResource> _anim; // 0x24
    char field_28[0x38 - 0x28];        // 0x28
    float _time;                       // 0x38
    char field_3C[0x68 - 0x3C];        // 0x3C
};
DECOMP_SIZE_ASSERT(AnimationControl, 0x68);

struct Matrix;               // NAME: proto-pdb:default.pdb
struct Quaternion;           // NAME: proto-pdb:default.pdb
struct AABox;                // NAME: proto-pdb:default.pdb
class ModelResource;         // NAME: proto-pdb:default.pdb
class SwampScript;           // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20
    const SwampString& GetName() const { return _Name; }
    Vector3 GetFacing() const;
    void InvalidateChildren();
    SwampScript* GetScript() const;

    char field_4[0x8 - 0x4];           // 0x04
    SwampString _Name;                 // 0x08
    char field_24[0xA4 - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C

    char field_A4[0xAC - 0xA4];        // 0xA4
};
DECOMP_SIZE_ASSERT(CollidableNode, 0xAC);

class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
public:
    char field_AC[0xB4 - 0xAC];        // 0xAC
};
DECOMP_SIZE_ASSERT(CollidableCylinder, 0xB4);

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);

    char field_B4[0x200 - 0xB4];       // 0xB4
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    Critter();
    virtual void Load(const BeepTDF&);                           // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40
    virtual void ReturnToHome();                                   // vtable+0x44
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    bool IsStunned() const;
    int GetHealth() const { return _health; }
    void PlaySound(const SwampString& name, unsigned int flags, bool bAttach, float minDist3D, float maxDist3D);

    float _MaxSpeed;                   // 0x200
    float _CurSpeed;                   // 0x204
    float _stunTimer;                  // 0x208
    char field_20C[0x26C - 0x20C];     // 0x20C
    int _health;                       // 0x26C proto 0x25C
    char field_270[0x288 - 0x270];     // 0x270
    ResourceHandle<AnimationResource> _defaultIdleAnim; // 0x288 proto 0x278
};

// FUNCTION: USA 0x0002BFC9
// PROTOTYPE: PREVIEW 0x0041AA67 identical
// NAME: proto-pdb:default.pdb
// !FAKE: c2 register summary; out-of-class inline drops IsStunned's register summary so Vince::CanBeAttacked
// saves this in esi across the call as retail does (C0222)
inline bool Critter::IsStunned() const
{
    return _stunTimer > 0.0f;
}

class Crawdaddy : public Critter { // NAME: proto-pdb:default.pdb
public:
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode* jorgeNode, const Vector3& delta) const;
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
    // !FAKE: opaque tail; size from the retail push (0x2D8), the PDB says 0x2C8
    char field_28C[0x2D8 - 0x28C];     // 0x28C
};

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
    SwampSceneNode* GetNode() { return _node; }
    void RegisterFrameTick();
    void UnRegisterFrameTick();
    void RegisterTimerEvent(unsigned int timerId, float time, bool repeat);

protected:
    SwampScript(SwampSceneNode* node); // retail ??0SwampScript@@IAE@PAVSwampSceneNode@@@Z

public:
    char field_4[0x20 - 0x4];          // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CrawdaddyHintRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CrawdaddyHintRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode* node);

    bool _trapUpHintDone;              // 0x4C
    bool _trapDownHintDone;            // 0x4D
};
DECOMP_SIZE_ASSERT(CrawdaddyHintRegionMain, 0x50);

// FUNCTION: USA 0x0002BFA9
// NAME: proto-pdb:default.pdb
CrawdaddyHintRegionMain::CrawdaddyHintRegionMain(SwampSceneNode* node) : SwampScript(node), _trapUpHintDone(false), _trapDownHintDone(false)
{
}

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    void SetWanderChaseTarget(const SwampString& targetName);

protected:
    virtual void SetState(int);                                    // vtable+0x6C

public:
    Critter* GetCritter() { return (Critter*)_node; }

    int _state;                      // 0x4C
    Vector3 _wanderPatrolCenter;       // 0x50
    float _wanderPatrolRadius;         // 0x5C
    float _wanderLeashRadius;          // 0x60
    char field_64[0x6C - 0x64];        // 0x64
    Vector3 _wanderDir;                // 0x6C
    char field_78[0x84 - 0x78];        // 0x78
    SwampString _wanderChaseTarget;    // 0x84
    float _wanderSpeed;                // 0xA0
    float _wanderTurnRate;             // 0xA4
    bool _wanderAvoidLedges;           // 0xA8
    char field_A9[0xBC - 0xA9];        // 0xA9
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class BasicDoorMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum State { // NAME: proto-pdb:default.pdb
        STATE_CLOSED = 0,
        STATE_OPEN = 1,
        STATE_OPENING = 2
    };
    virtual ~BasicDoorMain();
    virtual void AnimationFinished();
    virtual void Message(SwampScript*, int, void*);

protected:
    virtual void SetState(int);                                    // vtable+0x6C

public:
    char field_BC[0x110 - 0xBC];       // 0xBC
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

// FUNCTION: USA 0x0002D983
// PROTOTYPE: PREVIEW 0x0041C3CB identical
// NAME: proto-pdb:default.pdb
class CrawdadTrapMain : public BasicDoorMain { // NAME: proto-pdb:default.pdb
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_TRAP_OPENING = 5,
        STATE_TRAP_OPEN = 6,
        STATE_TRAP_CLOSING = 7,
        STATE_TRAP_CLOSED = 8
    };
    enum TimerEvents { // NAME: proto-pdb:default.pdb
        TIMER_CAPTURED = 0
    };
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    virtual void HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr);
    virtual void Message(SwampScript* source, int message, void* data);

private:
    virtual void SetState(int state);

public:
    ResourceHandle<AnimationResource> _animTrap; // 0x110
};
DECOMP_SIZE_ASSERT(CrawdadTrapMain, 0x114);

// FUNCTION: USA 0x0002C0B4
// PROTOTYPE: PREVIEW 0x0041AB61 identical
// NAME: proto-pdb:default.pdb
void CrawdadTrapMain::Message(SwampScript* source, int message, void* data)
{
    BasicDoorMain::Message(source, message, data);
    if (message == 6 && _state != STATE_CLOSED)
        _node->InvalidateChildren();
}

class Vince; // NAME: proto-pdb:default.pdb

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    void ActivateMatching(const SwampString& s, unsigned int zone);
    Critter* Find(const SwampString& name);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
DECOMP_SIZE_ASSERT(CritterManager, 0x2C);

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

// Retail layout (C0147): Vince _vehicleName 0x518 -> 0x548 (as Critter.cpp, Onion.cpp); the span below is opaque.
class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    Critter* GetVehicle() const;
    bool CanBeAttacked() const;
    void PlayHint(const SwampString&, const SwampString&);
    void SetTargetLocation(const SwampString&, bool);

    char field_28C[0x2F5 - 0x28C];     // 0x28C
    bool _inputEnabled;                // 0x2F5 proto 0x2E5
    char field_2F6[0x316 - 0x2F6];     // 0x2F6
    bool _pause;                       // 0x316 proto 0x306
    char field_317[0x34C - 0x317];     // 0x317
    float _monsterIgnoreTimer;         // 0x34C proto 0x338
    char field_350[0x548 - 0x350];     // 0x350
    SwampString _vehicleName;          // 0x548 proto 0x518
};

// FUNCTION: USA 0x0002D1DC
// PROTOTYPE: PREVIEW 0x0041BC05 identical
// NAME: proto-pdb:default.pdb
void CrawdaddyHintRegionMain::EnteringRegion(SwampSceneNode* node)
{
    if (node == pManager->GetVince()->GetVehicle()) {
        if (!_trapUpHintDone) {
            Critter* trap = pManager->Find("crawdadtrap");
            int state;
            trap->GetScript()->Message(this, 0x18, &state);
            if (state == 0) {
                pManager->GetVince()->PlayHint("charmaine_b_bw_04", "");
                _trapUpHintDone = true;
            }
        }
        if (!_trapDownHintDone) {
            Critter* trap = pManager->Find("crawdadtrap");
            int state;
            trap->GetScript()->Message(this, 0x18, &state);
            if (state == 1) {
                pManager->GetVince()->PlayHint("charmaine_b_bw_03", "");
                _trapDownHintDone = true;
            }
        }
    }
}

// FUNCTION: USA 0x0002BFE3
// PROTOTYPE: PREVIEW 0x0041AA81 near-identical
// NAME: proto-pdb:default.pdb
bool Vince::CanBeAttacked() const
{
    return _inputEnabled && GetHealth() > 0 && !IsStunned() && !_pause && _monsterIgnoreTimer == 0.0f;
}

// FUNCTION: USA 0x0002C108
// PROTOTYPE: PREVIEW 0x0041ABB5 near-identical
// NAME: proto-pdb:default.pdb
Critter* Vince::GetVehicle() const
{
    Critter* vehicle = 0;
    if (_vehicleName.size() != 0)
        vehicle = pManager->Find(_vehicleName);
    return vehicle;
}

// FUNCTION: USA 0x0002C173
// PROTOTYPE: PREVIEW 0x0041AC20 identical
// NAME: proto-pdb:default.pdb
bool Crawdaddy::CanJorgeCollideWithMe(const SwampSceneNode* jorgeNode, const Vector3& delta) const
{
    if (jorgeNode->GetName() == "shrimpsub")
        return true;
    return Critter::CanJorgeCollideWithMe(jorgeNode, delta);
}

// FUNCTION: USA 0x0002C1A1
// PROTOTYPE: PREVIEW 0x0041AC4E identical
// NAME: proto-pdb:default.pdb
void CrawdadTrapMain::HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr)
{
    // !FAKE: c1xx front end; cast; retail compares the tag's low byte (cmp byte ptr [eax+4],1), the PDB gives HitTag unsigned int (match_one 99.77 -> 100.0)
    if (critterHitBy && critterHitBy->GetName() == "shrimpsub" && _state == STATE_OPEN && (unsigned char)cr->HitTag() == 1)
        SetState(STATE_TRAP_OPENING);
}

class DockSubMain : public BasicDoorMain { // NAME: proto-pdb:default.pdb
public:
    virtual void HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr);
    virtual void TimerEvent(unsigned int);
    virtual void AnimationFinished();

    static bool _hintDone;

    SwampString _cameraName;           // 0x110
};
DECOMP_SIZE_ASSERT(DockSubMain, 0x12C);

// FUNCTION: USA 0x0002CB72
// NAME: proto-pdb:default.pdb
void DockSubMain::HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr)
{
    // !FAKE: c1xx front end; cast; retail compares the tag's low byte (cmp byte ptr [eax+4],1), the PDB gives HitTag unsigned int (as CrawdadTrapMain::HitBy)
    if (_state == STATE_CLOSED && (unsigned char)cr->HitTag() == 1 && critterHitBy && critterHitBy->GetName() == "shrimpsub") {
        if (!_hintDone) {
            pManager->GetVince()->PlayHint("charmaine_b_bw_02", "");
            _hintDone = true;
        }
        RegisterTimerEvent(0, 1.0f, false);
        Activate();
    }
}

class CrawdaddyMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_IN_TRAP = 0x14
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_PATROL = 0,
        STATE_CHASE = 1,
        STATE_ATTACK = 2,
        STATE_TRAPPED = 3
    };
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone);
    virtual void SetState(int);

    char field_BC[0x10C - 0xBC];       // 0xBC
    float _speed;                      // 0x10C
    bool _trapUpHintDone;              // 0x110
    bool _trapDownHintDone;            // 0x111
};
DECOMP_SIZE_ASSERT(CrawdaddyMain, 0x114);

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach,
                          float minDist3D, float maxDist3D);
};

namespace BeepLib { // NAME: proto-pdb:default.pdb
unsigned int Random();
}

const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0002C1DC
// PROTOTYPE: PREVIEW 0x0041AC89 identical
// NAME: proto-pdb:default.pdb
void CrawdaddyMain::AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone)
{
    // !FAKE: c2 block layout; stand-in locals; node load and format call before the arg pushes, the PDB lists none (match_one 49.84 -> 94.81);
    // v0 points at the format temporary, assigned inside the call's first argument: format runs before the float pushes and
    // its eax is passed (a named string local re-leas its slot, 94.81)
    if (name == "tail") {
        Critter* p = GetCritter();
        const SwampString* v0;
        p->PlaySound(*(v0 = &(const SwampString&)format("crawtail%02d", BeepLib::Random() % 2 + 1)), 0x28, true, 0.0f, 0.0f);
    } else if (name == "pincer") {
        SwampSceneNode* p = GetNode();
        const SwampString* v0;
        SoundManager::PlaySound(*(v0 = &(const SwampString&)format("crawpince%02d", BeepLib::Random() % 3 + 1)), 0x20, p, true, 0.0f, 0.0f);
    } else if (name == "swim") {
        Critter* p = GetCritter();
        const SwampString* v0;
        p->PlaySound(*(v0 = &(const SwampString&)format("crawdist%02d", BeepLib::Random() % 4 + 1)), 0x28, true, 0.0f, 0.0f);
    }
}

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetGameTime() const { return _gameTimePublic; }

    char field_0[0x8];                 // 0x00
    float _gameTimePublic;             // 0x08
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    AnimationManager& GetAnimationManager() const { return *_animationManager; }
    SwampInput& GetInput() const { return *_input; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0x18 - 0x8];          // 0x08
    AnimationManager* _animationManager; // 0x18
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class AnimCam { // NAME: proto-pdb:default.pdb
public:
    static AnimCam* SwitchTo(const SwampString&, float, bool, float);
    static void Return(float);
};

// FUNCTION: USA 0x0002CDEC
// NAME: proto-pdb:default.pdb
void CrawdadTrapMain::SetState(int state)
{
    BasicDoorMain::SetState(state);
    switch (_state) {
    case STATE_CLOSED:
        // !FAKE: inliner; hand form of the inlined Critter::GetDefaultIdleAnim; CrawdadJimmys.cpp defines it out of line (0x19E39), an in-class body collides at relink (precheck LNK2005)
        // Stands in for: GetCritter()->StartAnimation(GetCritter()->GetDefaultIdleAnim(), true, false);
        GetCritter()->StartAnimation(ResourceHandle<AnimationResource>(GetCritter()->_defaultIdleAnim), true, false);
        break;
    case STATE_OPENING:
        _node->InvalidateChildren();
        AnimCam::SwitchTo("camera_crawdadTrap", 0.0f, false, 0.0f);
        break;
    case STATE_TRAP_OPENING:
        GetCritter()->StartAnimation(_animTrap, false, false);
        break;
    case STATE_TRAP_OPEN: {
        ResourceHandle<AnimationControl> ach = GetCritter()->StartAnimation(_animTrap, false, false);
        ach().SetAnimationTime(ach().GetAnimationLength());
        ach().SetAnimationSpeed(0.0f);
        RegisterFrameTick();
        break;
    }
    case STATE_TRAP_CLOSING:
        GetCritter()->StartAnimation(_animTrap, false, true);
        UnRegisterFrameTick();
        AnimCam::SwitchTo("camera_crawdadcaptured", 0.0f, false, 0.0f);
        break;
    case STATE_TRAP_CLOSED: {
        ResourceHandle<AnimationControl> ach = GetCritter()->StartAnimation(_animTrap, false, false);
        ach().SetAnimationTime(0.0f);
        ach().SetAnimationSpeed(0.0f);
        break;
    }
    }
}

// FUNCTION: USA 0x0002CF6E
// PROTOTYPE: PREVIEW 0x0041B997 identical
// NAME: proto-pdb:default.pdb
void CrawdadTrapMain::AnimationFinished()
{
    switch (_state) {
    case STATE_OPENING:
        AnimCam::Return(0.0f);
        break;
    case STATE_TRAP_OPENING:
        SetState(STATE_TRAP_OPEN);
        return;
    case STATE_TRAP_CLOSING:
        SetState(STATE_TRAP_CLOSED);
        GetCritter()->StartAnimation(g_swamp->GetAnimationManager().Load("crawdadTrap_shake"), false, false);
        RegisterTimerEvent(TIMER_CAPTURED, 2.0f, false);
        return;
    }
    BasicDoorMain::AnimationFinished();
}

class LevelScript : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    LevelScript(SwampSceneNode* node, bool isZone);
    virtual void EnteringRegion(SwampSceneNode*);
    virtual bool DoProgressHint(int, const SwampString&); // vtable+0x64

    bool _isZone;                      // 0x4C
    bool _inRegion;                    // 0x4D
    char field_50[0x64 - 0x50];        // 0x50
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class TheBogWallowRegionMain : public LevelScript { // NAME: proto-pdb:default.pdb
public:
    TheBogWallowRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode* node);
    virtual bool DoProgressHint(int level, const SwampString& name);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(TheBogWallowRegionMain, 0x64);

// FUNCTION: USA 0x0002D107
// PROTOTYPE: PREVIEW 0x0041BB30 identical
// NAME: proto-pdb:default.pdb
void TheBogWallowRegionMain::EnteringRegion(SwampSceneNode* node)
{
    if (!_inRegion) {
        LevelScript::EnteringRegion(node);
        pManager->ActivateMatching("mondomole", 0);
    }
}

// FUNCTION: USA 0x0002D149
// NAME: proto-pdb:default.pdb
bool TheBogWallowRegionMain::DoProgressHint(int level, const SwampString& name)
{
    // !FAKE: schedule; stand-in local (no PDB local); retail destroys the name temp before GetScript (edi holds the critter)
    // Stands in for: pManager->Find("shrimpsub")->GetScript()->Message(this, 0x15, &vincehasused);
    Critter* p = pManager->Find("shrimpsub");
    bool vincehasused = false;
    // 0x15: the shrimpsub script's message; its class is not fixed here
    p->GetScript()->Message(this, 0x15, &vincehasused);
    if (vincehasused)
        return true;
    // !FAKE: schedule; stand-in local (no PDB local); retail loads pManager->_vinceCache into esi before the string temp
    // Stands in for: pManager->GetVince()->PlayHint(name, "");
    Vince* v = pManager->GetVince();
    v->PlayHint(name, "");
    if (level == 2)
        return false;
    return true;
}

// FUNCTION: USA 0x0002D331
// PROTOTYPE: PREVIEW 0x0041BD5A identical
// NAME: proto-pdb:default.pdb
void CritterMain::SetWanderChaseTarget(const SwampString& targetName)
{
    _wanderChaseTarget = targetName;
}

class Level { // NAME: proto-pdb:default.pdb
public:
    SwampScript* GetScript() { return _script; }

    char field_0[0xC];                 // 0x00
    SwampScript* _script;              // 0x0C
};

class LevelLoader { // NAME: proto-pdb:default.pdb
public:
    static LevelLoader& Instance();
    Level* GetCurLevel() { return _curLevel; }
    void RequestArea(const SwampString&, const SwampString&, bool, float, bool);

    char field_0[0x4];                 // 0x00
    Level* _curLevel;                  // 0x04
};

class Globals { // NAME: proto-pdb:default.pdb
public:
    float GetCrawdaddyLeashRadius() const { return _crawdaddyLeashRadius; }
    float GetCrawdaddyPatrolRadius() const { return _crawdaddyPatrolRadius; }
    float GetCrawdaddyTurnRate() const { return _crawdaddyTurnRate; }

    char field_0[0x85C];               // 0x00
    float _crawdaddyLeashRadius;       // 0x85C
    float _crawdaddyPatrolRadius;      // 0x860
    float _crawdaddySpeed;             // 0x864
    float _crawdaddyTurnRate;          // 0x868
};

extern Globals gSettings; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0002DD80
// NAME: proto-pdb:default.pdb
void CrawdadTrapMain::TimerEvent(unsigned int timerId)
{
    switch (timerId) {
    case TIMER_CAPTURED:
        // 0x1A: the level script's message; its class is not fixed here
        LevelLoader::Instance().GetCurLevel()->GetScript()->Message(this, 0x1A, 0);
        // !FAKE: provenance; neutral stand-in local; the PDB records no local for the Vince (edi in retail)
        Vince* v0 = pManager->GetVince();
        v0->SetTargetLocation("loadInFrontOfJimmy", false);
        // !FAKE: inliner; hand form of the inlined Vince::SetVehicleName; its in-class body emits a COMDAT that collides with Onion's out-of-line copy (precheck relink LNK2005)
        // Stands in for: v0->SetVehicleName("");
        v0->_vehicleName = "";
        LevelLoader::Instance().RequestArea("d:\\levels\\bayou", "crawdadjimmys", true, g_swamp->GetInput().GetGameTime(), true);
        break;
    }
}

// FUNCTION: USA 0x0002D9BC
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, vptr ??_7TheBogWallowRegionMain 0x001CD510 is site-corr (9.2.2 T7.c3 precheck; C0571)
TheBogWallowRegionMain::TheBogWallowRegionMain(SwampSceneNode* node)
    : LevelScript(node, true)
{
}
#endif

// FUNCTION: USA 0x0002DC91
// PROTOTYPE: PREVIEW 0x0041C6D9 identical
// NAME: proto-pdb:default.pdb
void CrawdaddyMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case 2:
        ((Critter*)_node)->ReturnToHome();
        SetState(STATE_PATROL);
        break;
    case 6: {
        // !FAKE: c2 scheduling; stand-in local; goaway store lands after GetCurLevel, the PDB lists only goaway (match_one 92.86 -> 100.0)
        Level* p = LevelLoader::Instance().GetCurLevel();
        bool goaway = false;
        p->GetScript()->Message(this, 0x1b, &goaway);
        if (goaway) {
            _node->Invalidate();
        } else {
            ((Critter*)_node)->ReturnToHome();
            SetState(STATE_PATROL);
            RegisterFrameTick();
            _wanderLeashRadius = gSettings.GetCrawdaddyLeashRadius();
            _wanderPatrolCenter = _node->GetWorldPosition();
            _wanderPatrolRadius = gSettings.GetCrawdaddyPatrolRadius();
            _wanderSpeed = _speed;
            _wanderAvoidLedges = false;
            _wanderTurnRate = gSettings.GetCrawdaddyTurnRate();
            _wanderDir = _node->GetFacing();
        }
        break;
    }
    case 12:
    case 13:
        SetState(STATE_PATROL);
        break;
    case MESSAGE_IN_TRAP:
        SetState(STATE_TRAPPED);
        break;
    }
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1CrawdadTrapMain@@UAE@XZ because this unit defines
// the ctor (not matched); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_CrawdadTrapMain_dtor(CrawdadTrapMain* p)
{
    p->CrawdadTrapMain::~CrawdadTrapMain();
}

class SwampNodeManager { // NAME: proto-pdb:default.pdb
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*func)());
};

// FUNCTION: USA 0x0002DAB1
// NAME: proto-pdb:default.pdb
Crawdaddy::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Crawdaddy", creationFunc);
}

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

// FUNCTION: USA 0x0002C027
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, inline-ctor vptr ??_7Crawdaddy 0x001CCE78 and ??0Critter 0x000EDA8A are site-corr (9.2.2 T7.c3 precheck; C0571)
SwampSceneNode* Crawdaddy::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("BogWallow\\BogWallow.cpp", 23) Crawdaddy;
}
#endif

class SwitchMain : public CritterMain { // NAME: proto-pdb:default.pdb

    char field_BC[0x13C - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(SwitchMain, 0x13C);

class BasicWallSwitchMain : public SwitchMain { // NAME: proto-pdb:default.pdb
};
DECOMP_SIZE_ASSERT(BasicWallSwitchMain, 0x13C);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class DrawBridgeMain : public BasicDoorMain { // NAME: proto-pdb:default.pdb
public:
    DrawBridgeMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DrawBridgeMain, 0x110);

class GatePipeMain : public BasicDoorMain { // NAME: proto-pdb:default.pdb
public:
    GatePipeMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(GatePipeMain, 0x110);

class Switch_DrawBridgeMain : public BasicWallSwitchMain { // NAME: proto-pdb:default.pdb
public:
    Switch_DrawBridgeMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Switch_DrawBridgeMain, 0x13C);

class Switch_TrapMain : public BasicWallSwitchMain { // NAME: proto-pdb:default.pdb
public:
    Switch_TrapMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Switch_TrapMain, 0x13C);

class Switch_GateMain : public BasicWallSwitchMain { // NAME: proto-pdb:default.pdb
public:
    Switch_GateMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Switch_GateMain, 0x13C);


class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x0002DAED
// NAME: proto-pdb:default.pdb
DrawBridgeMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DrawBridgeMain", creationFunc);
}

// FUNCTION: USA 0x0002DB29
// NAME: proto-pdb:default.pdb
GatePipeMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("GatePipeMain", creationFunc);
}

// FUNCTION: USA 0x0002DB65
// NAME: proto-pdb:default.pdb
Switch_DrawBridgeMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Switch_DrawBridgeMain", creationFunc);
}

// FUNCTION: USA 0x0002DBA1
// NAME: proto-pdb:default.pdb
Switch_TrapMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Switch_TrapMain", creationFunc);
}

// FUNCTION: USA 0x0002DBDD
// NAME: proto-pdb:default.pdb
Switch_GateMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Switch_GateMain", creationFunc);
}

// FUNCTION: USA 0x0002DC19
// NAME: proto-pdb:default.pdb
TheBogWallowRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TheBogWallowRegionMain", creationFunc);
}

// FUNCTION: USA 0x0002D36E
// NAME: proto-pdb:default.pdb
SwampScript* Switch_DrawBridgeMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("BogWallow\\BogWallow.cpp", 708) Switch_DrawBridgeMain(node);
}

// FUNCTION: USA 0x0002D398
// NAME: proto-pdb:default.pdb
SwampScript* Switch_TrapMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("BogWallow\\BogWallow.cpp", 725) Switch_TrapMain(node);
}

// FUNCTION: USA 0x0002D3C2
// NAME: proto-pdb:default.pdb
SwampScript* Switch_GateMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("BogWallow\\BogWallow.cpp", 741) Switch_GateMain(node);
}

// FUNCTION: USA 0x0002D913
// NAME: proto-pdb:default.pdb
SwampScript* DrawBridgeMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("BogWallow\\BogWallow.cpp", 464) DrawBridgeMain(node);
}

// FUNCTION: USA 0x0002D93D
// NAME: proto-pdb:default.pdb
SwampScript* GatePipeMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("BogWallow\\BogWallow.cpp", 498) GatePipeMain(node);
}

// FUNCTION: USA 0x0002D9D6
// NAME: proto-pdb:default.pdb
SwampScript* TheBogWallowRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("BogWallow\\BogWallow.cpp", 760) TheBogWallowRegionMain(node);
}
