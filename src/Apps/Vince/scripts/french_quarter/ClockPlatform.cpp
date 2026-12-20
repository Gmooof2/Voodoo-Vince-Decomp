// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    double GetFloatRecord(const SwampString& id, double def) const;
};
struct Vector4 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};

// BSPQueryResultObject base (DumbBase) folded into an opaque span
class CollisionResultObject { // NAME: proto-pdb:default.pdb
public:
    const Vector4& ImpactPlane() const { return _plane; }

    char field_0[0x10];                // 0x00
    Vector4 _plane;                    // 0x10
};

template <class T> class Ptr { // NAME: proto-pdb:default.pdb
public:
    T* operator->() const { return _Object; }

    T* _Object;                        // 0x00
};
class SwampSceneNode;
struct Matrix;
class ModelResource;
template <class T> class ResourceHandle;

struct Vector3 { // NAME: proto-pdb:default.pdb
    void Normalize();

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion { // NAME: proto-pdb:default.pdb
    void Set(float, float, float);
    void Apply(const Vector3&, Vector3&) const;

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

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
    void UnregisterTimerEvent(unsigned int);
    void RegisterFrameTick();
protected:
    void RegisterSaveLoadVar(const SwampString& name, int* addr, int defaultval);
public:
    void UnRegisterFrameTick();

protected:
    SwampScript(SwampSceneNode*);

public:
    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:
    // !FAKE: c1xx front end; friend declaration (access); ClockPlatformMain::UpdateStoreDoor calls SetState through a CritterMain* (retail slot name is protected MAEXH)
    friend class ClockPlatformMain;

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

namespace std {
template <class T> class allocator {
};
template <class _Ty, class _Ax = allocator<_Ty> > class vector {
public:
    class const_iterator {
    public:
        const_iterator(_Ty* _Ptr) { _Myptr = _Ptr; }
        const _Ty& operator*() const { return (*_Myptr); }
        const_iterator& operator+=(int _Off) { _Myptr += _Off; return (*this); }
        const_iterator& operator-=(int _Off) { return (*this += -_Off); }

        _Ty* _Myptr;                   // 0x00
    };
    class iterator : public const_iterator {
    public:
        iterator(_Ty* _Ptr) : const_iterator(_Ptr) {}
        _Ty& operator*() const { return ((_Ty&)**(const_iterator*)this); }
        iterator& operator-=(int _Off) { (*(const_iterator*)this) -= _Off; return (*this); }
        iterator operator-(int _Off) const { iterator _Tmp = *this; return (_Tmp -= _Off); }
    };
    unsigned int size() const;
    iterator end() { return (iterator(_Mylast)); }
    _Ty& back() { return (*(end() - 1)); }
private:
    _Ax _Alval;                        // 0x00
    _Ty* _Myfirst;                     // 0x04
    _Ty* _Mylast;                      // 0x08
    _Ty* _Myend;                       // 0x0C
};
template <class _Ty, class _Container = vector<_Ty> > class stack {
public:
    unsigned int size() const { return (c.size()); }
    _Ty& top() { return (c.back()); }
protected:
    _Container c;                      // 0x00
};
}

struct SwampSceneNodeStack {
    void ReturnToPool() { _inUse = false; }

    std::stack<SwampSceneNode*, std::vector<SwampSceneNode*, std::allocator<SwampSceneNode*> > > _stack; // 0x00
    bool _inUse;                       // 0x10
};
DECOMP_SIZE_ASSERT(SwampSceneNodeStack, 0x14);

class RootNode; // NAME: proto-pdb:default.pdb
class SwampScene {
public:
    SwampSceneNodeStack* GetNodeStack() const;
    RootNode* GetRootNode() const { return _root; }
    void AddNode(SwampSceneNode* node, unsigned int zone);

    RootNode* _root;                   // 0x00
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetElapsedTime() const { return _elapsed; }

    float _elapsed;                    // 0x00
};

class Swamp {
public:
    SwampInput& GetInput() const { return *_input; }

    char field_0[0x4];                 // 0x00 (_animationManager; not reached)
    SwampInput* _input;                // 0x04
    char field_8[0x4];                 // 0x08 (_renderer; not reached)
    SwampScene* _scene;                // 0x0C
};
extern Swamp* g_swamp;

class SwampSceneNode {
public:
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        Invalid = 0x1,
        DontDraw = 0x2
    };
    enum SwampSceneNodeTypes { // NAME: proto-pdb:default.pdb
        UI = 0x9,
        Sky = 0xA
    };
    class iterator {
    public:
        iterator();
        iterator(SwampSceneNode* p, int type);
        ~iterator() { _nodeStack->ReturnToPool(); }
        int operator!=(const iterator& r);
        SwampSceneNode*& operator*() { return _nodeStack->_stack.top(); }
        iterator& operator++();

        int _type;                     // 0x00
        SwampSceneNodeStack* _nodeStack; // 0x04
    };
    SwampSceneNode(int type);
    virtual ~SwampSceneNode();         // vtable+0x00
    virtual const struct AABox& GetBounds() const;                 // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
protected:
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20
public:
    SwampScript* GetScript() const;
    void SetOption(unsigned int option, bool value, bool recursive);
    const Vector3& SetLocation(const Vector3&);
    const Vector3& GetLocation() const { return _Location; }
    const Quaternion& SetFacing(const Vector3&);
    bool GetRenderingOption(unsigned int option) const { return (_RenderingOptions & option) != 0; }
    bool IsValid() const { return !GetRenderingOption(Invalid); }
    iterator begin(int type) const { return iterator((SwampSceneNode*)this, type); }
    iterator end() const { return iterator(); }

    int _Type;                       // 0x04
    char field_8[0x34 - 0x8];          // 0x08 (not reached)
    Vector3 _Location;                 // 0x34
    char field_40[0x88 - 0x40];        // 0x40 (not reached)
    unsigned int _RenderingOptions;    // 0x88
    char field_8C[0xA4 - 0x8C];        // 0x8C (not reached)
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);
DECOMP_SIZE_ASSERT(SwampSceneNode::iterator, 0x8);

class RootNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class SwampSky : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    char field_A4[0xB0 - 0xA4];        // 0xA4 (not reached)
    bool _nightAndDay;                 // 0xB0
    float _nightDayScroll;             // 0xB4
};

class CXBFont;

// FUNCTION: USA 0x000841A6
// NAME: proto-pdb:default.pdb
// ??_GDigitalClockHud: compiler-generated with the vtable DigitalClockHud's ctor emits
class DigitalClockHud : public SwampSceneNode {
public:
    DigitalClockHud();
    virtual ~DigitalClockHud();
    void FadeIn();
    void FadeOut();
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20

    CXBFont* _font;                    // 0xA4
    bool _on;                          // 0xA8
    float _fade;                       // 0xAC
};
DECOMP_SIZE_ASSERT(DigitalClockHud, 0xB0);

class ResourceBase {
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};

class AnimationResource : public ResourceBase {
};

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
    void SetAnimationSpeed(float);
};

template <class T> class ResourceHandle {
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle& h);
    T& operator()() { return *_Resource; }

    T* _Resource;                      // 0x00
};

// visible body: cl 13.10 /O1 elides a null temporary's dtor after operator= only with it (C0136; as LevelLoader.cpp)
// NAME: proto-pdb:default.pdb
template <class T> ResourceHandle<T>& ResourceHandle<T>::operator=(const ResourceHandle& h)
{
    if (_Resource)
        _Resource->SubRef();
    _Resource = h._Resource;
    if (_Resource)
        _Resource->AddRef();
    return *this;
}

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C

    char field_A4[0xAC - 0xA4];        // 0xA4 (not reached)
};

class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
public:
    float GetHeight() const { return _height; }
    float GetRadius() const { return _radius; }

    float _height;                     // 0xAC
    float _radius;                     // 0xB0
};

class GatorNode : public CollidableCylinder {
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    ResourceHandle<AnimationControl> GetCurrentAnimation() const { return _currentAnim; }
    void SetAnimSpeed(float);
    virtual void SetModel(const ResourceHandle<ModelResource>&);  // vtable+0x30
    void SetShadow(bool b, float radius);

    char field_B4[0x140 - 0xB4];       // 0xB4 (not reached)
    ResourceHandle<AnimationControl> _currentAnim; // 0x140
    char field_144[0x200 - 0x144];     // 0x144 (not reached)
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetVelocity() const { return _Velocity; }
    void SetVelocity(const Vector3& v) { _Velocity = v; }
    virtual void Load(const BeepTDF&);                             // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40
    virtual void ReturnToHome();                                   // vtable+0x44

    char field_200[0x20C - 0x200];     // 0x200 (not reached)
    Vector3 _Velocity;                 // 0x20C
    char field_218[0x26C - 0x218];     // 0x218 (not reached)
    int _health;                       // 0x26C proto 0x25C
    char field_270[0x2C8 - 0x270];     // 0x270 (not reached)

    int GetHealth() const { return _health; }
};
DECOMP_SIZE_ASSERT(Critter, 0x2C8);

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_2C8[0x2F5 - 0x2C8];     // 0x2C8
    bool _inputEnabled;                // 0x2F5 proto 0x2E5
    char field_2F6[0x320 - 0x2F6];     // 0x2F6
    float field_320;                   // 0x320
};

class ClockFigure : public Critter { // NAME: proto-pdb:default.pdb
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class DamageSourceInfo { // NAME: proto-pdb:default.pdb
public:
    DamageSourceInfo();
    ~DamageSourceInfo();

    SwampString sourceType;            // 0x00
    SwampString attackType;            // 0x1C
    float _multiplier;                 // 0x38
    bool _canBlock;                    // 0x3C
};
DECOMP_SIZE_ASSERT(DamageSourceInfo, 0x40);

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_DAMAGE = 0x0,
    MESSAGE_GAMESTART = 0x6
};

class SoundNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
    static SoundNode* CreateSound(const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach);
};

class Globals { // NAME: proto-pdb:default.pdb
public:
    int GetVinceAmbientIdleMin() const { return _vinceAmbientIdleMin; }
    int GetVinceAmbientIdleMax() const { return _vinceAmbientIdleMax; }
    float GetTheSquareClockFigureSpeed() const { return _theSquareClockFigureSpeed; }
    float GetTheSquareClockFigureHammerTime() const { return _theSquareClockFigureHammerTime; }
    float GetTheSquareTimeOfDayStart() const { return _theSquareTimeOfDayStart; }

    float GetTheSquareClockspeed() const { return _theSquareClockspeed; }
    float GetTheSquareClockPlatformDeceleration() const { return _theSquareClockPlatformDeceleration; }
    float GetTheSquareMovieTheaterOpenTime() const { return _theSquareMovieTheaterOpenTime; }
    float GetTheSquareMovieTheaterCloseTime() const { return _theSquareMovieTheaterCloseTime; }
    float GetTheSquarePawnShopOpenTime() const { return _theSquarePawnShopOpenTime; }
    float GetTheSquarePawnShopCloseTime() const { return _theSquarePawnShopCloseTime; }
    float GetTheSquareJazzClubOpenTime() const { return _theSquareJazzClubOpenTime; }
    float GetTheSquareJazzClubCloseTime() const { return _theSquareJazzClubCloseTime; }
    float GetTheSquareBurlesqueOpenTime() const { return _theSquareBurlesqueOpenTime; }
    float GetTheSquareBurlesqueCloseTime() const { return _theSquareBurlesqueCloseTime; }
    float GetTheSquareCostumeBallOpenTime() const { return _theSquareCostumeBallOpenTime; }
    float GetTheSquareCostumeBallCloseTime() const { return _theSquareCostumeBallCloseTime; }

    char field_0[0x154];               // 0x00
    int _vinceAmbientIdleMin;          // 0x154
    int _vinceAmbientIdleMax;          // 0x158
    char field_15C[0x27C - 0x15C];     // 0x15C
    float _theSquareClockspeed;        // 0x27C
    float _theSquareMovieTheaterOpenTime; // 0x280
    float _theSquareMovieTheaterCloseTime; // 0x284
    float _theSquarePawnShopOpenTime;  // 0x288
    float _theSquarePawnShopCloseTime; // 0x28C
    float _theSquareJazzClubOpenTime;  // 0x290
    float _theSquareJazzClubCloseTime; // 0x294
    float _theSquareBurlesqueOpenTime; // 0x298
    float _theSquareBurlesqueCloseTime; // 0x29C
    float _theSquareCostumeBallOpenTime; // 0x2A0
    float _theSquareCostumeBallCloseTime; // 0x2A4
    float _theSquareClockPlatformDeceleration; // 0x2A8
    float _theSquareClockFigureSpeed;  // 0x2AC
    float _theSquareClockFigureHammerTime; // 0x2B0
    char field_2B4[0x2B8 - 0x2B4];     // 0x2B4 (_theSquareClockFigureDamage; not reached)
    float _theSquareTimeOfDayStart;    // 0x2B8
};
extern Globals gSettings; // NAME: proto-pdb:default.pdb

namespace BeepLib { // NAME: proto-pdb:default.pdb
unsigned int Random();
double RandomFloat(float, float);
}
const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

class HUDUI { // NAME: proto-pdb:default.pdb
public:
    static HUDUI& Instance() { return *_self; }

    char field_0[0xE4];                // 0x00
    bool _letterboxEnabled;            // 0xE4

private:
    static HUDUI* _self;
};

class GameCam;

class VinceCam {
public:
    void CopyCamera(GameCam*);
};

class AnimCam {
public:
    static void Return(float);
};

class CameraManager {
public:
    GameCam* Find(const SwampString&) const;

    char field_0[0xC];                 // 0x00 (_cameras; not reached)
    SwampString _curCamName;           // 0x0C
};
extern CameraManager* g_CameraManager;

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class ClockHandLittleMain : public SwampScript {
public:
    ClockHandLittleMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockHandLittleMain, 0x4C);

class VinceShared : public CritterMain {

    char field_BC[0xE4 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(VinceShared, 0xE4);

class VinceMain : public VinceShared {
public:
    VinceMain(SwampSceneNode* node, int dummy);
    virtual void SetState(int);
    void ResetIdleCount();
protected:
    void CacheAnims();
public:

    int _idleCount;                    // 0xE4
    char field_E8[0x18C - 0xE8];       // 0xE8 (not reached)
};
DECOMP_SIZE_ASSERT(VinceMain, 0x18C);

class VinceClockPlatform : public VinceMain {
public:
    VinceClockPlatform(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(VinceClockPlatform, 0x18C);

class ClockPlatformMain : public CritterMain {
public:
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_RANDOMBELL = 0x0,
        TIMER_HIDETIME = 0x1
    };
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_SHOWTIME = 0x14,
        MESSAGE_HIDETIME = 0x15,
        MESSAGE_QUERY_TOUCHED_ONCE = 0x16
    };
    ClockPlatformMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void HitBy(CollisionType type, SwampSceneNode* hitBy, const Ptr<CollisionResultObject>& cr);
    void SetActive(bool);
    void KnockVinceOff();
    void RestoreVinceCamera();
    void OpenClockDoors();
    void CloseClockDoors();
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();
    virtual void FrameTick();
    virtual void TimerEvent(unsigned int timerId);
    void UpdatePlatform();
    void UpdateStores();
    void UpdateStoreDoor(float opentime, float closetime, const SwampString& doorname);
    void SetTimeOfDay(float);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    bool _active;                      // 0xBC
    float _angle;                      // 0xC0
    float _turnRate;                   // 0xC4
    float _timeOfDay;                  // 0xC8
    bool _firstSet;                    // 0xCC
    SwampSky* _sky;                    // 0xD0
    DigitalClockHud* _hud;             // 0xD4
    int _touchedOnce;                  // 0xD8
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockPlatformMain, 0xDC);

// ??_GClockFigureMain 0x000857EE unmatched, no draft (9.2.2 T5.c1): bytes match, objdiff None: the cut names the VA
// ??_GClockFigureNightMain (ClockFigureDay/NightMain share the body; their ctors are not matched), so our emitted
// ??_GClockFigureMain has no partner (cut-name wall). Lift: re-cut with the VA named ??_GClockFigureMain (recut.py).
// 9.3 T7.c1: unchanged after the t93p re-cut (delink obj still names the VA ??_GClockFigureNightMain); match_one
// best: bytes match, objdiff None.
class ClockFigureMain : public SwampScript {
public:
    enum States {
        STATE_IDLE = 0,
        STATE_MOVING = 1
    };
    enum Messages {
        MESSAGE_MOVE = 0x14
    };
    enum Timers {
        TIMER_HAMMER = 0x0,
        TIMER_FINISHMOVE = 0x1,
        TIMER_PLAYBELL = 0x2
    };
    ClockFigureMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    void SetState(int);
    virtual void FrameTick();
    void HitVince();
    ClockFigure* GetClockFigure() { return (ClockFigure*)_node; }

    int _state;                                    // 0x4C
    ResourceHandle<AnimationResource> _animIdle;   // 0x50
    ResourceHandle<AnimationResource> _animHammer; // 0x54
    Vector3 _orbitVector;                          // 0x58
    Vector3 _orbitPoint;                           // 0x64
    float _angle;                                  // 0x70
    bool _canHitVince;                             // 0x74
    SoundNode* _sound;                             // 0x78
};
DECOMP_SIZE_ASSERT(ClockFigureMain, 0x7C);

class ClockFigureDayMain : public ClockFigureMain {
public:
    ClockFigureDayMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockFigureDayMain, 0x7C);

class ClockFigureNightMain : public ClockFigureMain {
public:
    ClockFigureNightMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockFigureNightMain, 0x7C);

class BasicDoorMain : public CritterMain {
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_OPENING = 2,
        STATE_CLOSING = 3
    };
    enum Message { // NAME: proto-pdb:default.pdb
        MESSAGE_OPEN = 0x14,
        MESSAGE_CLOSE = 0x15
    };
    Critter* GetBasicDoor() { return (Critter*)_node; }
protected:
    virtual void SetState(int state);

    char field_BC[0x110 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

class ClockDoorMain : public BasicDoorMain {
public:
    ClockDoorMain(SwampSceneNode* node);
    virtual void SetState(int state);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockDoorMain, 0x110);

class FontManager { // NAME: proto-pdb:default.pdb
public:
    CXBFont* Load(const char* name);
};
FontManager& GetFontManager(); // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x00083F7A
DigitalClockHud::DigitalClockHud() : SwampSceneNode(UI)
{
    _fade = 0.0f;
    _on = false;
    _font = GetFontManager().Load("menus");
}

// FUNCTION: USA 0x00083FB4
// NAME: proto-pdb:default.pdb
DigitalClockHud::~DigitalClockHud()
{
}

// FUNCTION: USA 0x00083FBF
void DigitalClockHud::FadeIn()
{
    _on = true;
}

// FUNCTION: USA 0x00083FC7
void DigitalClockHud::FadeOut()
{
    _on = false;
}

// FUNCTION: USA 0x00083FCF
SwampSceneNode::iterator::iterator()
{
    _nodeStack = g_swamp->_scene->GetNodeStack();
}

class ClockPlatform : public Critter {
public:
    ClockPlatform();
private:
    static SwampSceneNode* creationFunc();

    // !FAKE: opaque tail; size from the retail creationFunc push (0x2D8); the PDB says 0x2C8, not reached
    char field_2C8[0x2D8 - 0x2C8];     // 0x2C8 (not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockPlatform, 0x2D8); // was 0x2C8 (prototype PDB size)

class ClockHandBigMain : public SwampScript {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    ClockHandBigMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(ClockHandBigMain, 0x4C);

// FUNCTION: USA 0x00084013
SwampSceneNode* ClockPlatform::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 41) ClockPlatform;
}

// FUNCTION: USA 0x00084068
SwampScript* ClockHandLittleMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 137) ClockHandLittleMain(node);
}

// FUNCTION: USA 0x0008408F
// PROTOTYPE: PREVIEW 0x00522B60 identical
SwampScript* ClockHandBigMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 150) ClockHandBigMain(node);
}

// FUNCTION: USA 0x0008417C
// PROTOTYPE: PREVIEW 0x0047000B identical
// ??1ClockFigureMain: compiler-generated (implicit, no vptr store); emitted by pin_emit_ClockFigureMain_dtor
class ClockFigureMain;

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1ClockFigureMain@@UAE@XZ in this unit (no vptr
// store, so no declared dtor; no matched function odr-uses it); this qualified call odr-uses it instead (matched_set
// [[emitter]] row)
void pin_emit_ClockFigureMain_dtor(ClockFigureMain* p)
{
    p->ClockFigureMain::~ClockFigureMain();
}

// FUNCTION: USA 0x00084195
void ClockFigureMain::AnimationFinished()
{
    ((GatorNode*)_node)->StartAnimation(_animIdle, false, false);
}

// FUNCTION: USA 0x000841C2
// PROTOTYPE: PREVIEW 0x00470051 near-identical
void DigitalClockHud::Update()
{
    float elapsed = g_swamp->GetInput().GetElapsedTime();
    if (!pManager->GetVince()->_inputEnabled || HUDUI::Instance()._letterboxEnabled) {
        _fade = 0.0f;
    } else if (_on) {
        if (_fade < 1.0f) {
            _fade += elapsed;
            if (_fade > 1.0f)
                _fade = 1.0f;
        }
    } else {
        if (_fade > 0.0f) {
            _fade -= elapsed;
            if (_fade <= 0.0f)
                _fade = 0.0f;
        }
    }
}

// FUNCTION: USA 0x00084291
int SwampSceneNode::iterator::operator!=(const iterator& r)
{
    // !FAKE: c1xx front end; neutral stand-in local; retail calls r's size() before it loads this->_nodeStack
    // Stands in for: return _nodeStack->_stack.size() != r._nodeStack->_stack.size();
    unsigned int tmp = r._nodeStack->_stack.size();
    return _nodeStack->_stack.size() != tmp;
}

// 7.1 T10.c2: PDB begin(int)/end()/IsValid() and the VC 7.1 vector iterator back() fixed the loop; the one wall left is
// the unit opt: --control "/O1 /Oy /Ob1" passes (100, bytes match) and keeps the unit's 45 other rows byte-equal (va_dis);
// 7.1 T8 set the unit opt to /O1 /Oy /Ob1
// FUNCTION: USA 0x000843F2
// NAME: proto-pdb:default.pdb
void ClockPlatformMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_GAMESTART: {
        // !FAKE: c2 code order; stand-in local; no PDB local for the found sky (no before/after recorded)
        SwampSky* v0 = 0;
        for (SwampSceneNode::iterator nit = g_swamp->_scene->GetRootNode()->begin(-1); nit != g_swamp->_scene->GetRootNode()->end(); ++nit) {
            SwampSceneNode* v1 = *nit;
            if (v1->IsValid() && v1->_Type == SwampSceneNode::Sky) {
                v0 = (SwampSky*)v1;
                v0->_nightDayScroll = _timeOfDay * (1.0f / 24.0f);
                break;
            }
        }
        if (v0 && v0->_nightAndDay)
            _sky = v0;
        break;
    }
    case MESSAGE_SHOWTIME:
        _hud->FadeIn();
        if (data) {
            float timeout = *(float*)data;
            UnregisterTimerEvent(TIMER_HIDETIME);
            RegisterTimerEvent(TIMER_HIDETIME, timeout, false);
        }
        break;
    case MESSAGE_HIDETIME:
        _hud->FadeOut();
        break;
    case MESSAGE_QUERY_TOUCHED_ONCE:
        *(int*)data = _touchedOnce;
        break;
    }
}

// FUNCTION: USA 0x0008431F
void ClockDoorMain::SetState(int state)
{
    BasicDoorMain::SetState(state);
    switch (state) {
    case STATE_OPENING:
        GetBasicDoor()->GetCurrentAnimation()().SetAnimationSpeed(0.1f);
        break;
    case STATE_CLOSING:
        GetBasicDoor()->GetCurrentAnimation()().SetAnimationSpeed(-0.1f);
        break;
    }
}

// FUNCTION: USA 0x0008459D
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (T20.c6); relink: .text vsize 0x145014 != 0x14515C (??_G at VinceMain fold 0x000F89C0, no class-own pin)
// need (7.4 T19.c5 screen, ??_G pin landed): names for slots +0x10 0x000855B2 (FrameTick) and +0x60 0x000840B6 (InvalidateScript)
VinceClockPlatform::VinceClockPlatform(SwampSceneNode* node) : VinceMain(node, 0)
{
    RegisterFrameTick();
    ResetIdleCount();
    SetState(0x17);
    ((Vince*)_node)->field_320 = ((Vince*)_node)->_radius * 0.2f;
    ((GatorNode*)_node)->SetShadow(true, 0.0f);
    CacheAnims();
}
#endif

// FUNCTION: USA 0x000845FA
// PROTOTYPE: PREVIEW 0x00470473 identical
SwampScript* VinceClockPlatform::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 168) VinceClockPlatform(node);
}

// FUNCTION: USA 0x00084624
ClockPlatformMain::ClockPlatformMain(SwampSceneNode* node) : CritterMain(node)
{
    _angle = 0.0f;
    _turnRate = 0.0f;
    _active = false;
    _firstSet = true;
    _timeOfDay = 0.0f;
    _sky = 0;
    _hud = 0;
    RegisterFrameTick();
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    _hud = new("theSquare\\ClockPlatform.cpp", 65) DigitalClockHud;
    g_swamp->_scene->AddNode(_hud, 0);
    RegisterSaveLoadVar("touchedonce", &_touchedOnce, 0);
}

// FUNCTION: USA 0x000846E1
void ClockPlatformMain::OpenClockDoors()
{
    // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
    // Stands in for: pManager->Find("ClockDoorLeft")->GetScript()->Message(this, BasicDoorMain::MESSAGE_OPEN, 0);
    Critter* p = pManager->Find("ClockDoorLeft");
    p->GetScript()->Message(this, BasicDoorMain::MESSAGE_OPEN, 0);
    // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
    // Stands in for: pManager->Find("ClockDoorRight")->GetScript()->Message(this, BasicDoorMain::MESSAGE_OPEN, 0);
    p = pManager->Find("ClockDoorRight");
    p->GetScript()->Message(this, BasicDoorMain::MESSAGE_OPEN, 0);
}

// FUNCTION: USA 0x00084769
void ClockPlatformMain::CloseClockDoors()
{
    // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
    // Stands in for: pManager->Find("ClockDoorLeft")->GetScript()->Message(this, BasicDoorMain::MESSAGE_CLOSE, 0);
    Critter* p = pManager->Find("ClockDoorLeft");
    p->GetScript()->Message(this, BasicDoorMain::MESSAGE_CLOSE, 0);
    // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
    // Stands in for: pManager->Find("ClockDoorRight")->GetScript()->Message(this, BasicDoorMain::MESSAGE_CLOSE, 0);
    p = pManager->Find("ClockDoorRight");
    p->GetScript()->Message(this, BasicDoorMain::MESSAGE_CLOSE, 0);
}

// FUNCTION: USA 0x000844FF
// NAME: proto-pdb:default.pdb
void ClockPlatformMain::UpdateStoreDoor(float opentime, float closetime, const SwampString& doorname)
{
    // !FAKE: c1xx front end; stand-in locals (the PDB lists none); retail calls GetScript before the null test of the
    // critter (probe: GetScript inside the test differs at +0x4, as here no difference)
    Critter* v0 = pManager->Find(doorname);
    CritterMain* v1 = (CritterMain*)v0->GetScript();
    if (v0) {
        if (opentime < closetime) {
            if (_timeOfDay >= opentime && _timeOfDay < closetime)
                v1->SetState(1);
            else
                v1->SetState(0);
        } else {
            if ((_timeOfDay < 24.0f && _timeOfDay > opentime) || (_timeOfDay >= 0.0f && _timeOfDay < closetime))
                v1->SetState(1);
            else
                v1->SetState(0);
        }
    }
}

// FUNCTION: USA 0x0008494B
// NAME: proto-pdb:default.pdb
void ClockPlatformMain::UpdatePlatform()
{
    Quaternion q;
    q.Set(0.0f, _angle, 0.0f);
    {
        // !FAKE: inliner; hand-inline; the Vector3(1, 0, 0) temporary of the by-value Quaternion::Apply (no Vector3 ctor in this file)
        // Stands in for: _node->SetFacing(q.Apply(Vector3(1.0f, 0.0f, 0.0f)));
        Vector3 v0;
        v0.x = 1.0f;
        v0.y = 0.0f;
        v0.z = 0.0f;
        // !FAKE: inliner; hand-inline; out-parameter of the by-value Quaternion::Apply retail inlines (as FrameTick's v1)
        Vector3 v1;
        q.Apply(v0, v1);
        // !FAKE: inliner; hand-inline; the by-value return copy retail moves to [ebp-0x24] before SetFacing (movsd x3)
        Vector3 v2 = v1;
        _node->SetFacing(v2);
    }
    // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before the null test
    // Stands in for: pManager->Find("ClockHandBig") tested, then ->GetScript()->Message(...)
    Critter* p = pManager->Find("ClockHandBig");
    if (p)
        p->GetScript()->Message(this, 0x14, &_timeOfDay); // proto-pdb:default.pdb ClockHandBigMain::MESSAGE_ADJUSTTIME
    p = pManager->Find("ClockHandLittle");
    if (p)
        p->GetScript()->Message(this, 0x14, &_timeOfDay); // proto-pdb:default.pdb ClockHandLittleMain::MESSAGE_ADJUSTTIME
}

// FUNCTION: USA 0x000847F1
void ClockPlatformMain::UpdateStores()
{
    float opentime;
    float closetime;
    opentime = gSettings.GetTheSquareMovieTheaterOpenTime();
    closetime = gSettings.GetTheSquareMovieTheaterCloseTime();
    UpdateStoreDoor(opentime, closetime, "DoorMovieTheater");
    opentime = gSettings.GetTheSquareBurlesqueOpenTime();
    closetime = gSettings.GetTheSquareBurlesqueCloseTime();
    UpdateStoreDoor(opentime, closetime, "DoorBurlesqueClub");
    opentime = gSettings.GetTheSquareCostumeBallOpenTime();
    closetime = gSettings.GetTheSquareCostumeBallCloseTime();
    UpdateStoreDoor(opentime, closetime, "DoorCostumeBall");
    opentime = gSettings.GetTheSquareJazzClubOpenTime();
    closetime = gSettings.GetTheSquareJazzClubCloseTime();
    UpdateStoreDoor(opentime, closetime, "DoorJazzClub");
    opentime = gSettings.GetTheSquarePawnShopOpenTime();
    closetime = gSettings.GetTheSquarePawnShopCloseTime();
    UpdateStoreDoor(opentime, closetime, "DoorPawnShop");
}

// FUNCTION: USA 0x00084A3B
void ClockPlatformMain::RestoreVinceCamera()
{
    VinceCam* cam = (VinceCam*)g_CameraManager->Find("vincecam");
    cam->CopyCamera(g_CameraManager->Find(g_CameraManager->_curCamName));
    AnimCam::Return(1.0f);
}

// FUNCTION: USA 0x00084A92
// NAME: proto-pdb:default.pdb
void ClockPlatformMain::TimerEvent(unsigned int timerId)
{
    switch (timerId) {
    case TIMER_RANDOMBELL:
        if (!_active)
            SoundManager::PlaySound("BellChime", 0x20, _node, true, 0.0f, 0.0f);
        RegisterTimerEvent(TIMER_RANDOMBELL, BeepLib::RandomFloat(5.0f, 15.0f), false);
        break;
    case TIMER_HIDETIME:
        _hud->FadeOut();
        break;
    }
}

// FUNCTION: USA 0x00084B28
void ClockPlatformMain::Load(const BeepTDF& tdf)
{
    _timeOfDay = tdf.GetFloatRecord("timeofday", gSettings.GetTheSquareTimeOfDayStart());
}

// FUNCTION: USA 0x00084388
SwampString ClockPlatformMain::Save()
{
    return format("timeofday = %f;\n", _timeOfDay);
}

// FUNCTION: USA 0x00084BD6
void ClockFigureMain::SetState(int state)
{
    if (state == _state)
        return;
    switch (state) {
    case STATE_IDLE:
        GetClockFigure()->ReturnToHome();
        _node->SetOption(SwampSceneNode::DontDraw, true, false);
        UnRegisterFrameTick();
        break;
    case STATE_MOVING: {
        _node->SetOption(SwampSceneNode::DontDraw, false, false);
        // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetLocation
        // Stands in for: _orbitPoint = pManager->Find("ClockPlatform")->GetLocation();
        Critter* p = pManager->Find("ClockPlatform");
        _orbitPoint = p->GetLocation();
        _orbitPoint.y = _node->GetLocation().y;
        // !FAKE: inliner; hand form of the inlined Vector3 difference (the PDB records no free operator); stand-ins v0, v1, v2
        // Stands in for: _orbitVector = _node->GetLocation() - _orbitPoint;
        const Vector3& v0 = _node->GetLocation();
        const Vector3& v2 = _orbitPoint;
        // !FAKE: inliner; neutral stand-in local v1; the result temporary of the inlined Vector3 difference above
        Vector3 v1;
        v1.x = v0.x - v2.x;
        v1.y = v0.y - v2.y;
        v1.z = v0.z - v2.z;
        _orbitVector = v1;
        _angle = 0.0f;
        RegisterFrameTick();
        RegisterTimerEvent(TIMER_HAMMER, gSettings.GetTheSquareClockFigureHammerTime(), false);
        RegisterTimerEvent(TIMER_FINISHMOVE, 4.712389f / gSettings.GetTheSquareClockFigureSpeed(), false);
        _canHitVince = true;
        _sound = SoundManager::CreateSound("qsq_clkfig", 5, GetClockFigure(), true);
        break;
    }
    }
    _state = state;
}

// FUNCTION: USA 0x00084D05
void ClockFigureMain::TimerEvent(unsigned int timerId)
{
    switch (timerId) {
    case TIMER_HAMMER:
        GetClockFigure()->StartAnimation(_animHammer, false, false);
        GetClockFigure()->SetAnimSpeed(0.5f);
        RegisterTimerEvent(TIMER_PLAYBELL, 0.15f, false);
        break;
    case TIMER_FINISHMOVE: {
        SetState(STATE_IDLE);
        // !FAKE: c1xx front end; neutral stand-in local; retail destroys the temporary string before GetScript
        // Stands in for: ((ClockPlatformMain*)pManager->Find("ClockPlatform")->GetScript())->CloseClockDoors();
        Critter* p = pManager->Find("ClockPlatform");
        ((ClockPlatformMain*)p->GetScript())->CloseClockDoors();
        if (_sound) {
            _sound->Invalidate();
            _sound = 0;
        }
        break;
    }
    case TIMER_PLAYBELL:
        if (_canHitVince)
            SoundManager::PlaySound("qsq_figbell", 0x20, _node, true, 0.0f, 0.0f);
        break;
    }
}

// FUNCTION: USA 0x000851BD
// PROTOTYPE: PREVIEW 0x00471036 identical
SwampScript* ClockPlatformMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 54) ClockPlatformMain(node);
}

// FUNCTION: USA 0x000854AB
// PROTOTYPE: PREVIEW 0x0047130F near-identical
void ClockPlatformMain::HitBy(CollisionType type, SwampSceneNode* hitBy, const Ptr<CollisionResultObject>& cr)
{
    // !FAKE: c2 register allocation; neutral stand-in local (no PDB local); retail loads the Vince cache before the _active test (match_one 90.17 -> 100.0)
    Vince* p = pManager->GetVince();
    if (!_active && p == hitBy && p->GetHealth() > 0 && type == VerticalCollision && cr->ImpactPlane().y > 0.0f) {
        _touchedOnce = 1;
        SetActive(true);
    }
}

// FUNCTION: USA 0x000854F9
void ClockPlatformMain::KnockVinceOff()
{
    // !FAKE: c2 register allocation; neutral stand-in locals; retail loads the vince and the node before the calls
    Vince* v0 = pManager->GetVince();
    SwampSceneNode* v1 = _node;
    RestoreVinceCamera();
    SetActive(false);
    DamageSourceInfo dsi;
    dsi.sourceType = "clockfigure";
    dsi.attackType = "bump";
    v0->GetScript()->Message(this, MESSAGE_DAMAGE, &dsi);
    // !FAKE: inliner; pointer locals; hand form of retail's inlined Vector3 difference, no before/after recorded (C0191)
    const Vector3* p0 = &v1->GetWorldPosition();
    const Vector3* p1 = &v0->GetWorldPosition();
    Vector3 push;
    push.x = p1->x - p0->x;
    push.y = p1->y - p0->y;
    push.z = p1->z - p0->z;
    push.x *= 1.2f;
    push.z *= 1.2f;
    push.y = v0->GetVelocity().y;
    v0->SetVelocity(push);
}

// FUNCTION: USA 0x000857AD
ClockFigureMain::ClockFigureMain(SwampSceneNode* node)
    : SwampScript(node), _canHitVince(false)
{
    _animIdle = ResourceHandle<AnimationResource>();
    SetState(STATE_IDLE);
    _sound = 0;
}

// FUNCTION: USA 0x000858C8
void ClockFigureMain::Message(SwampScript* source, int message, void* data)
{
    if (message == MESSAGE_MOVE && _state == STATE_IDLE)
        SetState(STATE_MOVING);
}

// FUNCTION: USA 0x000858DF
void ClockFigureMain::HitVince()
{
    ClockPlatform* platform = (ClockPlatform*)pManager->Find("ClockPlatform");
    if (_canHitVince) {
        // !FAKE: c2 register allocation; neutral stand-in local; retail loads the vince before GetScript
        Vince* v0 = pManager->GetVince();
        ((ClockPlatformMain*)platform->GetScript())->KnockVinceOff();
        SoundManager::PlaySound("qsq_figvince", 0x20, v0, true, 0.0f, 0.0f);
        _canHitVince = false;
    }
}

// FUNCTION: USA 0x00085970
// PROTOTYPE: PREVIEW 0x004717D4 identical
SwampScript* ClockFigureDayMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 247) ClockFigureDayMain(node);
}

// FUNCTION: USA 0x00085997
// PROTOTYPE: PREVIEW 0x004717FB identical
SwampScript* ClockFigureNightMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 262) ClockFigureNightMain(node);
}

// FUNCTION: USA 0x000859BE
void ClockPlatformMain::FrameTick()
{
    float dtime = g_swamp->GetInput().GetElapsedTime();
    if (_turnRate != 0.0f) {
        float delta = dtime * _turnRate;
        float decel = gSettings.GetTheSquareClockPlatformDeceleration() * dtime;
        if (1.0f < decel)
            decel = 1.0f;
        _turnRate -= decel * _turnRate;
        _angle += delta;
        if (_angle > 6.283185307179586)
            _angle -= 6.2831855f;
        else if (_angle < 0.0f)
            _angle += 6.2831855f;
        float tod = gSettings.GetTheSquareClockspeed() * delta + _timeOfDay;
        if (tod > 24.0f)
            tod -= 24.0f;
        else if (tod < 0.0f)
            tod += 24.0f;
        SetTimeOfDay(tod);
        UpdatePlatform();
    }
}

// FUNCTION: USA 0x00085AAF
// NAME: proto-pdb:default.pdb
void ClockFigureMain::FrameTick()
{
    ClockFigure* clockFigure = GetClockFigure();
    _angle += gSettings.GetTheSquareClockFigureSpeed() * g_swamp->GetInput().GetElapsedTime();
    Quaternion q;
    q.Set(0.0f, _angle, 0.0f);
    Vector3 v;
    {
        // !FAKE: inliner; dummy local; hand form of the by-value Quaternion::Apply, block-scoped so its slot is shared (no before/after recorded)
        // Stands in for: Vector3 v = q.Apply(_orbitVector);
        Vector3 v1;
        q.Apply(_orbitVector, v1);
        v = v1;
    }
    {
        // !FAKE: inliner; dummy local; no PDB-recorded Vector3 operator+, member stores keep retail's x-first sum (no before/after recorded)
        // Stands in for: clockFigure->SetLocation(v + _orbitPoint);
        Vector3 v2;
        v2.x = v.x + _orbitPoint.x;
        v2.y = v.y + _orbitPoint.y;
        v2.z = v.z + _orbitPoint.z;
        clockFigure->SetLocation(v2);
    }
    Vector3 facing;
    facing.x = -v.x;
    facing.y = -v.y;
    facing.z = -v.z;
    facing.Normalize();
    clockFigure->SetFacing(facing);
    // !FAKE: c2 register allocation; pointer local; retail reads Vince's location through ecx, not an eax copy (98.87 -> 100.0)
    Vince* p = pManager->GetVince();
    if (p) {
        Vector3 tovince;
        tovince.x = p->GetLocation().x - clockFigure->GetLocation().x;
        tovince.y = p->GetLocation().y - clockFigure->GetLocation().y;
        tovince.z = p->GetLocation().z - clockFigure->GetLocation().z;
        if (tovince.y < clockFigure->GetHeight()) {
            // !FAKE: c2 x87 order; dummy local; retail sums the radii before the squares (no before/after recorded)
            float v3 = p->GetRadius() + clockFigure->GetRadius();
            if (tovince.z * tovince.z + tovince.x * tovince.x < v3 * v3)
                HitVince();
        }
    }
}

// FUNCTION: USA 0x00085C26
// PROTOTYPE: PREVIEW 0x00471A8A identical
SwampScript* ClockDoorMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 181) ClockDoorMain(node);
}

class Sky_TheSquare_DayNightSkyMain : public CritterMain {
public:
    Sky_TheSquare_DayNightSkyMain(SwampSceneNode* node);
    virtual void Load(const BeepTDF& tdf);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Sky_TheSquare_DayNightSkyMain, 0xBC);

// FUNCTION: USA 0x000843C3
void Sky_TheSquare_DayNightSkyMain::Load(const BeepTDF& tdf)
{
    InvalidateScript();
}

// FUNCTION: USA 0x000843CB
SwampScript* Sky_TheSquare_DayNightSkyMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("theSquare\\ClockPlatform.cpp", 26) Sky_TheSquare_DayNightSkyMain(node);
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

class SwampNodeManager {
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*creationFunc)());
};

// FUNCTION: USA 0x00085C50
ClockPlatform::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("ClockPlatform", creationFunc);
}

// FUNCTION: USA 0x00085C8C
ClockPlatformMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockPlatformMain", creationFunc);
}

class ClockHandLittle {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

// FUNCTION: USA 0x00085CC8
ClockHandLittle::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("ClockHandLittle", creationFunc);
}

class ClockHandBig {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

// FUNCTION: USA 0x00085D04
ClockHandBig::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("ClockHandBig", creationFunc);
}

// FUNCTION: USA 0x00085D40
ClockHandLittleMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockHandLittleMain", creationFunc);
}

// FUNCTION: USA 0x00085D7C
ClockHandBigMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockHandBigMain", creationFunc);
}

// FUNCTION: USA 0x00085DB8
VinceClockPlatform::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceClockPlatform", creationFunc);
}

// FUNCTION: USA 0x00085DF4
ClockDoorMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockDoorMain", creationFunc);
}

class ClockFigureDay {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

// FUNCTION: USA 0x00085E30
ClockFigureDay::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("ClockFigureDay", creationFunc);
}

// FUNCTION: USA 0x00085E6C
ClockFigureDayMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockFigureDayMain", creationFunc);
}

class ClockFigureNight {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

// FUNCTION: USA 0x00085EA8
ClockFigureNight::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("ClockFigureNight", creationFunc);
}

// FUNCTION: USA 0x00085EE4
ClockFigureNightMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockFigureNightMain", creationFunc);
}

// FUNCTION: USA 0x00085F20
Sky_TheSquare_DayNightSkyMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Sky_TheSquare_DayNightSkyMain", creationFunc);
}

// FUNCTION: USA 0x00083FE6
void VinceMain::ResetIdleCount()
{
    _idleCount = gSettings.GetVinceAmbientIdleMin() + BeepLib::Random() % (gSettings.GetVinceAmbientIdleMax() - gSettings.GetVinceAmbientIdleMin());
}

struct FigureTimeInfo { // NAME: proto-pdb:default.pdb
    ~FigureTimeInfo();

    SwampString _name;                 // 0x00
    float _time;                       // 0x1C
};
DECOMP_SIZE_ASSERT(FigureTimeInfo, 0x20);

// FUNCTION: USA 0x0008437E
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (6.5 T12.c20, cut alias of ??1basic_string); relink: our ranges overlap at 0x0008437E (C0039)
FigureTimeInfo::~FigureTimeInfo()
{
}
#endif

class VinceWalkOut : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_SETWALKOUTANIM = 0x0
    };
    VinceWalkOut(SwampSceneNode* node);
    virtual void FrameTick();
    virtual bool LosingControl(const SwampString&);
    virtual void Message(SwampScript*, int, void*);
    Vince* GetVince() { return (Vince*)_node; }
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:

    int _oldBone;                      // 0x4C
    SwampString _animName;             // 0x50
    bool _onFloor;                     // 0x6C
};
DECOMP_SIZE_ASSERT(VinceWalkOut, 0x70);

// FUNCTION: USA 0x00085F5C
// NAME: proto-pdb:default.pdb
bool VinceWalkOut::LosingControl(const SwampString& newname)
{
    return false;
}
