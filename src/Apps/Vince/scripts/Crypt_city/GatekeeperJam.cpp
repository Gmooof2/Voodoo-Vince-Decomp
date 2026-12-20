// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

namespace std {
// VC 7.1 <xutility>/<xmemory>/<memory>/<vector> bodies for the vector<unsigned char> rows (C0132); retail calls
// _Copy_backward_opt, _Uninit_copy and vector::_Insert_n out of line (0x00060677, 0x000606AD, 0x00061E4E): declared only
struct _Scalar_ptr_iterator_tag {};
template <class _BidIt1, class _BidIt2> _BidIt2 _Copy_backward_opt(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest, _Scalar_ptr_iterator_tag);
template <class _BidIt1, class _BidIt2> inline _BidIt2 copy_backward(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest)
{
    // !FAKE: c1xx front end; hand-inline; VC 7.1's _Ptr_cat(unsigned char*, unsigned char*) has no PDB or symbols name
    // (provenance untagged); its body inline here gives the same uninitialized tag slot (match_one 100.0 both ways)
    // Stands in for: return (_Copy_backward_opt(_First, _Last, _Dest, _Ptr_cat(_First, _Dest)));
    _Scalar_ptr_iterator_tag tmp;
    return (_Copy_backward_opt(_First, _Last, _Dest, tmp));
}
template <class _OutIt, class _Diff, class _Ty> inline void fill_n(_OutIt _First, _Diff _Count, const _Ty& _Val)
{
    for (; 0 < _Count; --_Count, ++_First)
        *_First = _Val;
}
template <class _Ty> class allocator {
};
template <class _Ty1, class _Ty2> _Ty2* _Uninit_copy(_Ty1* _First, _Ty1* _Last, _Ty2* _Dest, allocator<_Ty2>&, _Scalar_ptr_iterator_tag);
template <class _InIt, class _FwdIt, class _Alloc> inline _FwdIt _Uninitialized_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc& _Al)
{
    // !FAKE: c1xx front end; hand-inline; VC 7.1's _Ptr_cat(unsigned char*, unsigned char*) has no PDB or symbols name
    // (provenance untagged); its body inline here gives the same uninitialized tag slot (match_one 100.0 both ways)
    // Stands in for: return (_Uninit_copy(_First, _Last, _Dest, _Al, _Ptr_cat(_First, _Dest)));
    _Scalar_ptr_iterator_tag tmp;
    return (_Uninit_copy(_First, _Last, _Dest, _Al, tmp));
}
template <class _Ty, class _Diff, class _Tval> inline void _Uninit_fill_n(_Ty* _First, _Diff _Count, const _Tval& _Val, allocator<_Ty>&, _Scalar_ptr_iterator_tag)
{
    fill_n(_First, _Count, _Val);
}
template <class _FwdIt, class _Diff, class _Tval, class _Alloc> inline void _Uninitialized_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al)
{
    // !FAKE: c1xx front end; hand-inline; VC 7.1's _Ptr_cat(unsigned char*, unsigned char*) has no PDB or symbols name
    // (provenance untagged); its body inline here gives the same code (match_one 100.0 both ways)
    // Stands in for: _Uninit_fill_n(_First, _Count, _Val, _Al, _Ptr_cat(_First, _First));
    _Scalar_ptr_iterator_tag tmp;
    _Uninit_fill_n(_First, _Count, _Val, _Al, tmp);
}
template <class _Ty, class _Ax = allocator<_Ty> > class vector {
public:
    typedef _Ty* pointer;
    typedef unsigned int size_type;
    class const_iterator {
    public:
        const_iterator(pointer _Ptr) { _Myptr = _Ptr; }
        int operator-(const const_iterator& _Right) const { return (_Myptr - _Right._Myptr); }
        pointer _Myptr;
    };
    class iterator : public const_iterator {
    public:
        iterator(pointer _Ptr) : const_iterator(_Ptr) {}
        iterator& operator+=(int _Off)
        {
            this->_Myptr += _Off;
            return (*this);
        }
        iterator operator+(int _Off) const
        {
            iterator _Tmp = *this;
            return (_Tmp += _Off);
        }
        int operator-(const const_iterator& _Right) const { return ((const_iterator) * this - _Right); }
    };
    size_type capacity() const { return (_Myfirst == 0 ? 0 : _Myend - _Myfirst); }
    iterator begin() { return (iterator(_Myfirst)); }
    iterator end() { return (iterator(_Mylast)); }
    size_type size() const { return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst); }
    void push_back(const _Ty& _Val)
    {
        if (size() < capacity())
            _Mylast = _Ufill(_Mylast, 1, _Val);
        else
            insert(end(), _Val);
    }
    iterator insert(iterator _Where, const _Ty& _Val)
    {
        size_type _Off = size() == 0 ? 0 : _Where - begin();
        _Insert_n(_Where, (size_type)1, _Val);
        return (begin() + _Off);
    }

protected:
    template <class _Iter> pointer _Ucopy(_Iter _First, _Iter _Last, pointer _Ptr)
    {
        return (_Uninitialized_copy(_First, _Last, _Ptr, this->_Alval));
    }
    void _Insert_n(iterator _Where, size_type _Count, const _Ty& _Val);
    pointer _Ufill(pointer _Ptr, size_type _Count, const _Ty& _Val)
    {
        _Uninitialized_fill_n(_Ptr, _Count, _Val, this->_Alval);
        return (_Ptr + _Count);
    }

    _Ax _Alval;                        // 0x00
    pointer _Myfirst;                  // 0x04
    pointer _Mylast;                   // 0x08
    pointer _Myend;                    // 0x0C
};
}

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    int GetIntRecord(const SwampString& id, int def) const;
};
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
class SwampScript;

struct AABox;                // NAME: proto-pdb:default.pdb
struct Matrix;
struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion() {}
    Quaternion(float x, float y, float z) { Set(x, y, z); }
    void Set(float, float, float);

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        DontDraw = 0x2
    };
    SwampSceneNode(int);
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
protected:
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18 (protected: pin ?UpdateAnimation@SwampSceneNode@@MAEXI@Z)
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20
public:
    SwampScript* GetScript() const;
    const Quaternion& SetFacing(const Vector3& facing);
    void SetOption(unsigned int option, bool value, bool recursive);
    unsigned int GetZone() const;
    void RemoveNodeFromScene();
    void AddChild(SwampSceneNode*);
};

class AnimationResource;
class ModelResource;
template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }
    T& operator()() { return *_Resource; }

    T* _Resource;                      // 0x00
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

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
    void SetAnimationTime(float time) { _time = time; }

    ResourceHandle<AnimationResource> _anim; // 0x24
    char field_28[0x38 - 0x28];        // 0x28 (_owner .. _lightEnabled; not reached)
    float _time;                       // 0x38
};

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    char field_24[0x10];               // 0x24
};
DECOMP_SIZE_ASSERT(AnimationResource, 0x34);

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C
};

class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
};

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    void SetAnimSpeed(float);
    ResourceHandle<AnimationControl> GetCurrentAnimation() const { return _currentAnim; }
    const AnimationResource* GetCurAnimPtr() const { return _currentAnim._Resource ? _currentAnim._Resource->_anim._Resource : 0; }

    char field_4[0x140 - 0x4];         // 0x04 (not reached)
    ResourceHandle<AnimationControl> _currentAnim; // 0x140
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_144[0x2FB - 0x144];     // 0x144 (not reached)
    bool _readyToUseObject;            // 0x2FB (proto 0x2EB)
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }
    Critter* Find(const SwampString&);
    Critter* Create(const SwampString& name, const SwampString& scriptname, const char* species, ResourceHandle<ModelResource> mh, const Vector3& loc, const Quaternion& orient, unsigned int zone);

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb
extern "C" int __cdecl sprintf(char*, const char*, ...); // NAME: proto-pdb:default.pdb
extern "C" int __cdecl _strnicmp(const char*, const char*, unsigned int); // NAME: proto-pdb:default.pdb

class SwampGamePad { // NAME: proto-pdb:default.pdb
public:
    bool WasButtonPressed(int) const;
};

enum { // NAME: proto-pdb:default.pdb
    BUTTON_A = 8,
    BUTTON_B = 9
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    bool IsGamePaused() const { return _pauseGame; }
    const SwampGamePad* GetPad(int) const;

    char field_0[0x34];                // 0x00 (not reached)
    bool _pauseGame;                   // 0x34
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class ModelManager : public ResourceManager<ModelResource> { // NAME: proto-pdb:default.pdb
};

class SwampRenderer { // NAME: proto-pdb:default.pdb
public:
    int GetScreenWidth() const { return _screenWidth; }
    int GetScreenHeight() const { return _screenHeight; }

    char field_0[0x2C];                // 0x00
    int _screenWidth;                  // 0x2C
    int _screenHeight;                 // 0x30
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }
    ModelManager& GetModelManager() const { return *_modelManager; }
    SwampRenderer& GetRenderer() const { return *_renderer; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    SwampRenderer* _renderer;          // 0x08
    char field_C[0x28 - 0xC];          // 0x0C (not reached)
    ModelManager* _modelManager;       // 0x28
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class Locator { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetLocation() const { return _pos; }
    const Vector3& GetBasisVector(int i) const { return _basis[i]; }

    Vector3 _pos;                      // 0x00
    char field_C[0x1C - 0xC];          // 0x0C (_rot; not reached)
    Vector3 _basis[3];                 // 0x1C
    char field_40[0x48 - 0x40];        // 0x40 (_zone, _script; not reached)
};
DECOMP_SIZE_ASSERT(Locator, 0x48);

class LocatorManager { // NAME: proto-pdb:default.pdb
public:
    Locator* Find(const SwampString& s) const;
};
extern LocatorManager* g_locatorManager; // NAME: proto-pdb:default.pdb

class HUDUI { // NAME: proto-pdb:default.pdb
public:
    static HUDUI& Instance() { return *_self; }

    char field_0[0xE4];                // 0x00 (not reached)
    bool _letterboxEnabled;            // 0xE4

private:
    static HUDUI* _self;
};

class AnimCam { // NAME: proto-pdb:default.pdb
public:
    static AnimCam* SwitchTo(const SwampString&, float, bool, float);
    static void Return(float);
};

class GameCam; // NAME: proto-pdb:default.pdb
class VinceCam { // NAME: proto-pdb:default.pdb
public:
    void CopyCamera(GameCam* pcam);
};

class CameraManager { // NAME: proto-pdb:default.pdb
public:
    GameCam* Find(const SwampString&) const;
    const SwampString& GetCurCamName() const { return _curCamName; }

    char field_0[0xC];                 // 0x00
    SwampString _curCamName;           // 0x0C
};
extern CameraManager* g_CameraManager; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
};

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
    void RegisterFrameTick();

    SwampString _name;                 // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    virtual ~CritterMain();
    virtual void Message(SwampScript*, int, void*);
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class LevelScript : public SwampScript {

    char field_4C[0x64 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class SkeletonJazzGuyCCMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    SkeletonJazzGuyCCMain(SwampSceneNode* node);
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_TRIGGERSTART = 0x15,
        MESSAGE_SETSTAGECOUNTER = 0x16,
        MESSAGE_ANNOUNCESTAGE = 0x17,
        MESSAGE_BADNOTE = 0x18,
        MESSAGE_PUZZLESOLVED = 0x19,
        MESSAGE_PUZZLESOLVED_FINISHED = 0x1A,
        MESSAGE_MENU_TRYAGAIN = 0x1B,
        MESSAGE_MENU_EXIT = 0x1C
    };
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_PLAY_STAGE_SAMPLE = 0x0,
        TIMER_PUZZLESOLVED = 0x1,
        TIMER_BADNOTE = 0x2,
        TIMER_ANNOUNCESTAGE = 0x3
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0x0,
        STATE_COLLAPSED = 0x1,
        STATE_COMEONBACK = 0x2,
        STATE_TRYAGAIN = 0x3
    };
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    virtual void Activate();
    virtual void SoundFinished(const SwampString& name);
    virtual void SetState(int state);

    char field_BC[0xCC - 0xBC];        // 0xBC (_noteTimings; not reached)
    int _noteIndex;                    // 0xCC
    int _stageIndex;                   // 0xD0
    float _noteTimer;                  // 0xD4
    bool _solved;                      // 0xD8
    Critter* _collapsedGuy;            // 0xDC
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(SkeletonJazzGuyCCMain, 0xE0);

// FUNCTION: USA 0x000617CD
// NAME: proto-pdb:default.pdb
class BarMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    BarMain(SwampSceneNode* node);
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_PLUCK = 0x14,
        MESSAGE_SILENT_PLUCK = 0x15,
        MESSAGE_OPEN = 0x16,
        MESSAGE_OPEN_INSTANT = 0x17,
        MESSAGE_HIGHLIGHT = 0x18
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0x0,
        STATE_RINGING = 0x1,
        STATE_OPENING = 0x2,
        STATE_OPEN = 0x3
    };
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void SetState(int state);
    virtual void AnimationFinished();
    virtual void Load(const BeepTDF& tdf);
    Critter* GetBar() { return (Critter*)_node; }

    ResourceHandle<AnimationResource> _animIdle; // 0xBC
    ResourceHandle<AnimationResource> _animRing; // 0xC0
    ResourceHandle<AnimationResource> _animOpen; // 0xC4
    ResourceHandle<ModelResource> _originalModel; // 0xC8
    ResourceHandle<ModelResource> _highlightedModel; // 0xCC
    bool _highlighted;                 // 0xD0
    char _soundName[32];               // 0xD1
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(BarMain, 0xF4);

class VincePinHitMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    VincePinHitMain(SwampSceneNode* node);
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_PLAY = 0x14
    };
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_STRIKEBAR = 0x0
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0x0,
        STATE_PLAY = 0x1
    };
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void TimerEvent(unsigned int timerId);
    Critter* GetVincePinHit() { return (Critter*)_node; }
private:
    virtual void SetState(int state);

public:
    ResourceHandle<AnimationResource> _animIdle; // 0xBC
    ResourceHandle<AnimationResource> _animHit; // 0xC0
    Critter* _barHit;                  // 0xC4
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VincePinHitMain, 0xC8);

class SkeletonJazzGuyCCCollapseMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    SkeletonJazzGuyCCCollapseMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void SoundFinished(const SwampString& name);

    SwampScript* _parent;              // 0x4C
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(SkeletonJazzGuyCCCollapseMain, 0x50);

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_WHOSYOURDADDY = 0x7
};

class GateHarpMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    GateHarpMain(SwampSceneNode* node);
    enum States { // NAME: proto-pdb:default.pdb
        STATE_CLOSED = 0x0,
        STATE_OPENING = 0x1,
        STATE_OPEN = 0x2
    };
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_OPEN = 0x14,
        MESSAGE_OPEN_INSTANT = 0x15
    };
    Critter* GetGateHarp() { return (Critter*)_node; }
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void AnimationFinished();
private:
    virtual void SetState(int state);

    ResourceHandle<AnimationResource> _animOpenGate; // 0xBC
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(GateHarpMain, 0xC0);

class VinceGatekeeperJam : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    VinceGatekeeperJam(SwampSceneNode* node);
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_BEGINPUZZLE = 0x14,
        MESSAGE_CONTINUE = 0x15,
        MESSAGE_NOTEHIT = 0x16
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0x0,
        STATE_READY = 0x1,
        STATE_PLAYNOTE = 0x2,
        STATE_MOVELEFT = 0x3,
        STATE_MOVERIGHT = 0x4,
        STATE_LISTENING = 0x5,
        STATE_WAITNOTEHIT = 0x6
    };
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void InvalidateScript();
    Vince* GetVince() const { return (Vince*)_node; }
private:
    Critter* GetCurrentBar() const;
    void Setup();
    void SetNoteIndex(int ni);
    virtual void SetState(int state);

    ResourceHandle<AnimationResource> _animIdle; // 0xBC
    ResourceHandle<AnimationResource> _animPlayNote; // 0xC0
    Vector3 _notePositions[6];         // 0xC4
    int _noteIndex;                    // 0x10C
    int _noteIndexLast;                // 0x110
    float _sideInterp;                 // 0x114
    char field_118[0x120 - 0x118];     // 0x118 (_sequenceCounter, _stageCounter; not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceGatekeeperJam, 0x120);

// FUNCTION: USA 0x00060601
// PROTOTYPE: PREVIEW 0x0044CBE9 identical
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyCCMain::Activate()
{
    if (!_solved)
        Message(this, MESSAGE_TRIGGERSTART, 0);
}

// FUNCTION: USA 0x00060631
// PROTOTYPE: PREVIEW 0x0044CC19 identical
// NAME: proto-pdb:default.pdb
void BarMain::AnimationFinished()
{
    switch (_state) {
    case STATE_RINGING:
        SetState(STATE_IDLE);
        break;
    case STATE_OPENING:
        SetState(STATE_OPEN);
        break;
    }
}

// FUNCTION: USA 0x00060646
void GateHarpMain::AnimationFinished()
{
    if (_state == STATE_OPENING)
        SetState(STATE_OPEN);
}

// FUNCTION: USA 0x00060654
// PROTOTYPE: PREVIEW 0x0044CC3C identical
// NAME: proto-pdb:default.pdb
void VincePinHitMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_PLAY:
        _barHit = (Critter*)data;
        SetState(STATE_PLAY);
        break;
    default:
        CritterMain::Message(source, message, data);
    }
}

// FUNCTION: USA 0x000606CB
// PROTOTYPE: PREVIEW 0x0044CCB3 identical
SwampScript* SkeletonJazzGuyCCCollapseMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("GatekeeperJam\\GatekeeperJam.cpp", 515) SkeletonJazzGuyCCCollapseMain(node);
}

// FUNCTION: USA 0x00060703
// PROTOTYPE: PREVIEW 0x0044CCFA identical
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyCCCollapseMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_WHOSYOURDADDY:
        _parent = source;
        break;
    case SkeletonJazzGuyCCMain::MESSAGE_PUZZLESOLVED_FINISHED:
        _parent->Message(source, message, data);
        break;
    }
}

// FUNCTION: USA 0x000607E3
// PROTOTYPE: PREVIEW 0x0044CDDA identical
// NAME: proto-pdb:default.pdb
void GateHarpMain::SetState(int state)
{
    _state = state;
    switch (state) {
    case STATE_OPENING:
        GetGateHarp()->StartAnimation(_animOpenGate, false, false);
        break;
    case STATE_OPEN:
        GetGateHarp()->StartAnimation(_animOpenGate, false, true);
        GetGateHarp()->SetAnimSpeed(0.0f);
        break;
    }
}

// FUNCTION: USA 0x0006088A
// NAME: proto-pdb:default.pdb
void VincePinHitMain::SetState(int state)
{
    _state = state;
    switch (state) {
    case STATE_IDLE:
        GetVincePinHit()->StartAnimation(_animIdle, false, false);
        break;
    case STATE_PLAY: {
        GetVincePinHit()->StartAnimation(_animHit, false, false);
        ResourceHandle<AnimationControl> tmp = GetVincePinHit()->GetCurrentAnimation();
        tmp().SetAnimationTime(0.0f);
        RegisterTimerEvent(TIMER_STRIKEBAR, 0.132f, false);
        break;
    }
    }
}

// FUNCTION: USA 0x00060918
// NAME: proto-pdb:default.pdb
Critter* VinceGatekeeperJam::GetCurrentBar() const
{
    // !FAKE: c2 register allocation; dummy local; pManager loaded into esi before the format call only with it (probe va_dis obj: +0xD differs without, no difference with)
    CritterManager* tmp = pManager;
    return tmp->Find(format("bar%i", _noteIndex));
}

// FUNCTION: USA 0x0006099D
// PROTOTYPE: PREVIEW 0x0044CF86 near-identical
// NAME: proto-pdb:default.pdb
void VinceGatekeeperJam::InvalidateScript()
{
    // !FAKE: c1xx front end; dummy local; the PDB records no local, without it GetCurrentBar is called twice (match_one 85.28 -> 100)
    Critter* p = GetCurrentBar();
    if (p)
        p->GetScript()->Message(this, BarMain::MESSAGE_HIGHLIGHT, (void*)0);
    GetVince()->_readyToUseObject = true;
    SwampScript::InvalidateScript();
}

// FUNCTION: USA 0x000609CE
// PROTOTYPE: PREVIEW 0x0044CFB7 identical
// NAME: proto-pdb:default.pdb
void VinceGatekeeperJam::SetNoteIndex(int ni)
{
    GetCurrentBar()->GetScript()->Message(this, BarMain::MESSAGE_HIGHLIGHT, (void*)0);
    _noteIndex = ni;
    GetCurrentBar()->GetScript()->Message(this, BarMain::MESSAGE_HIGHLIGHT, (void*)1);
}

// FUNCTION: USA 0x00060A11
// PROTOTYPE: PREVIEW 0x0044CFFA identical
// NAME: proto-pdb:default.pdb
void VincePinHitMain::TimerEvent(unsigned int timerId)
{
    if (timerId == TIMER_STRIKEBAR) {
        _barHit->GetScript()->Message(this, BarMain::MESSAGE_PLUCK, 0);
        _barHit = 0;
        pManager->GetVince()->GetScript()->Message(this, VinceGatekeeperJam::MESSAGE_NOTEHIT, 0);
    }
}

// FUNCTION: USA 0x00061E04
// PROTOTYPE: PREVIEW 0x0044E3ED identical
// NAME: proto-pdb:default.pdb
void VinceGatekeeperJam::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_BEGINPUZZLE:
        SetState(STATE_IDLE);
        Setup();
        break;
    case MESSAGE_NOTEHIT:
        if (_state == STATE_WAITNOTEHIT)
            SetState(STATE_READY);
        break;
    case MESSAGE_CONTINUE:
        SetState(STATE_READY);
        break;
    default:
        CritterMain::Message(source, message, data);
    }
}

// FUNCTION: USA 0x0006072E
// NAME: proto-pdb:default.pdb
void BarMain::SetState(int state)
{
    _state = state;
    switch (state) {
    case STATE_IDLE:
        GetBar()->SetModel(_highlighted ? _highlightedModel : _originalModel);
        GetBar()->StartAnimation(_animIdle, true, false);
        GetBar()->SetAnimSpeed(4.0f);
        break;
    case STATE_RINGING:
        GetBar()->SetModel(_highlightedModel);
        GetBar()->StartAnimation(_animRing, false, false);
        GetBar()->SetAnimSpeed(4.0f);
        break;
    case STATE_OPENING:
        GetBar()->SetModel(_originalModel);
        GetBar()->StartAnimation(_animOpen, false, false);
        break;
    case STATE_OPEN:
        GetBar()->StartAnimation(_animOpen, false, true);
        GetBar()->SetAnimSpeed(0.0f);
        break;
    }
}

class CXBFont { // NAME: proto-pdb:default.pdb
public:
    long DrawText(float, float, unsigned long, const unsigned short*, unsigned long, float);
};

class LocalizedStrings { // NAME: proto-pdb:default.pdb
public:
    static LocalizedStrings& Instance();
    const unsigned short* GetGameString(const SwampString& str);
};

class FontManager { // NAME: proto-pdb:default.pdb
public:
    CXBFont* Load(const char*);
};

FontManager& GetFontManager(); // NAME: proto-pdb:default.pdb

class GatekeeperTryAgainMenu : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    GatekeeperTryAgainMenu(SwampScript* script);
    virtual void Update();
    virtual void Render(const Matrix&) const;

    char field_4[0xA4 - 0x4];          // 0x04 (not reached)
    CXBFont* _font;                    // 0xA4
    SwampScript* _returnScript;        // 0xA8
};
DECOMP_SIZE_ASSERT(GatekeeperTryAgainMenu, 0xAC);

// FUNCTION: USA 0x00060A56
// PROTOTYPE: PREVIEW 0x0044D03F ambiguous
// NAME: proto-pdb:default.pdb
GatekeeperTryAgainMenu::GatekeeperTryAgainMenu(SwampScript* script)
    : SwampSceneNode(9), _returnScript(script)
{
    _font = GetFontManager().Load("pauseCounters");
    SoundManager::PlaySound("frontdialog", 0, 0, false, 0.0f, 0.0f);
}

// FUNCTION: USA 0x00060ACB
// NAME: proto-pdb:default.pdb
void GatekeeperTryAgainMenu::Update()
{
    if (g_swamp->GetInput().IsGamePaused())
        return;
    const SwampGamePad* pad = g_swamp->GetInput().GetPad(0);
    if (pad->WasButtonPressed(BUTTON_A)) {
        SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
        _returnScript->Message(0, SkeletonJazzGuyCCMain::MESSAGE_MENU_TRYAGAIN, 0);
        Invalidate();
    } else if (pad->WasButtonPressed(BUTTON_B)) {
        SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
        _returnScript->Message(0, SkeletonJazzGuyCCMain::MESSAGE_MENU_EXIT, 0);
        Invalidate();
    }
}

// FUNCTION: USA 0x00060B93
// NAME: proto-pdb:default.pdb
// same code as RatRaceTryAgainMenu::Render (0x00064484)
void GatekeeperTryAgainMenu::Render(const Matrix& m) const
{
    std::basic_string<unsigned short, std::char_traits<unsigned short>, std::allocator<unsigned short> > str = LocalizedStrings::Instance().GetGameString("gktryagain");
    _font->DrawText(g_swamp->GetRenderer().GetScreenWidth() * 0.5f, g_swamp->GetRenderer().GetScreenHeight() * 0.5f, 0xFFFFFFFF, str.c_str(), 2, 0.0f);
}

// FUNCTION: USA 0x00060C24
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyCCMain::TimerEvent(unsigned int timerId)
{
    switch (timerId) {
    case TIMER_PLAY_STAGE_SAMPLE:
        if (_noteTimer == 0.0f) {
            char buffer[32];
            sprintf(buffer, "ccgj_horn0%i", _stageIndex + 1);
            SoundManager::PlaySound(buffer, 0x20, _collapsedGuy, true, 0.0f, 0.0f);
            _noteIndex = 0;
            RegisterFrameTick();
        }
        break;
    case TIMER_PUZZLESOLVED:
        Message(this, MESSAGE_PUZZLESOLVED, 0);
        break;
    case TIMER_BADNOTE:
        Message(this, MESSAGE_BADNOTE, 0);
        break;
    case TIMER_ANNOUNCESTAGE:
        Message(this, MESSAGE_ANNOUNCESTAGE, 0);
        break;
    }
}

// FUNCTION: USA 0x00060CD6
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyCCMain::AnimationFinished()
{
    switch (_state) {
    case STATE_COMEONBACK: {
        SetState(STATE_COLLAPSED);
        Vince* vince = pManager->GetVince();
        vince->GetScript()->InvalidateScript();
        vince->SetOption(2, false, false);
        AnimCam::Return(0.0f);
        AnimCam::SwitchTo("camera_harpPuzzleEnd", 0.0f, false, 0.0f);
        VinceCam* cam = (VinceCam*)g_CameraManager->Find("vincecam");
        cam->CopyCamera(g_CameraManager->Find(g_CameraManager->GetCurCamName()));
        AnimCam::Return(1.0f);
        break;
    }
    case STATE_TRYAGAIN:
        SetState(STATE_COLLAPSED);
        AnimCam::SwitchTo("camera_harpPuzzle", 0.0f, false, 0.0f);
        HUDUI::Instance()._letterboxEnabled = false;
        _stageIndex = 0;
        Message(this, MESSAGE_ANNOUNCESTAGE, 0);
        break;
    }
}

// 7.1 T10.c2: re-test unchanged (81.45); --control "/O1 /Oy /Ob1" unchanged; Quaternion(float, float, float) wall per C0041
// FUNCTION: USA 0x00061379
#ifdef NON_MATCHING
// best: match_one objdiff 81.45, bytes mismatch at +0x5 (frame 0x84 vs retail 0x88; 7.1 T10.c2 re-test same): inlining decision, our /O1 build
// keeps Quaternion(float, float, float) out of line (retail and proto inline it to a Set call; no out-of-line copy in
// retail); retail also spills pManager to a slot before GetZone. Hand forms (named v0 + Set, comma Set) move Set before
// the string temps (T11.c6 log)
void VinceGatekeeperJam::Setup()
{
    SetNoteIndex(3);
    _node->SetWorldPosition(_notePositions[_noteIndex]);
    Critter* gatekeeper = pManager->Find("SkeletonJazzGuyCC");
    gatekeeper->GetScript()->Message(this, SkeletonJazzGuyCCMain::MESSAGE_SETSTAGECOUNTER, 0);
    gatekeeper->GetScript()->RegisterTimerEvent(SkeletonJazzGuyCCMain::TIMER_ANNOUNCESTAGE, 1.0f, false);
    SetState(STATE_LISTENING);
    Critter* armpin = pManager->Create("vincepinhit", "vincepinhit", "vincepinhit", g_swamp->GetModelManager().Load("vincepinhit_base"), Vector3(0.04f, 0.21f, -0.04f), Quaternion(0.0f, 3.1415927f, 0.0f), gatekeeper->GetZone());
    armpin->RemoveNodeFromScene();
    _node->AddChild(armpin);
    _node->SetOption(SwampSceneNode::DontDraw, true, false);
}
#endif

// 7.1 T10.c2: re-test unchanged (81.78, first diff +0x9 push ebx vs retail push esi); switch (_state), --control
// "/O2 /Oy-" (jump table), "/O1 /Oy /Ob2" and "/O1 /Oy /Ob1" unchanged: retail saves ebx inside case STATE_IDLE only
// FUNCTION: USA 0x000614F6
#ifdef NON_MATCHING
// best: match_one objdiff 81.78, bytes mismatch (6.5 T11.c5; 7.1 T10.c2 re-test same); wall: codegen class, ours keeps the constant 1 in ebx for the whole function (prologue push ebx, cmp-tree switch), retail saves ebx only inside case STATE_IDLE and dispatches with a dec chain; 4 probe forms (empty WAITNOTEHIT/PLAYNOTE cases, (void*)true, return in IDLE) unchanged
// NAME: proto-pdb:default.pdb
void VinceGatekeeperJam::SetState(int state)
{
    _state = state;
    switch (state) {
    case STATE_IDLE: {
        Vince* vince = GetVince();
        Locator* loc = g_locatorManager->Find("locator_approachGate");
        vince->SetWorldPosition(loc->GetLocation());
        vince->SetFacing(loc->GetBasisVector(2));
        vince->StartAnimation(_animIdle, true, false);
        break;
    }
    case STATE_READY:
        GetCurrentBar()->GetScript()->Message(this, BarMain::MESSAGE_HIGHLIGHT, (void*)1);
        if (GetVince()->GetCurAnimPtr() != _animIdle._Resource)
            GetVince()->StartAnimation(_animIdle, true, false);
        break;
    case STATE_MOVELEFT:
    case STATE_MOVERIGHT:
        _sideInterp = 0.0f;
        break;
    case STATE_LISTENING:
        GetCurrentBar()->GetScript()->Message(this, BarMain::MESSAGE_HIGHLIGHT, (void*)0);
        if (GetVince()->GetCurAnimPtr() != _animIdle._Resource)
            GetVince()->StartAnimation(_animIdle, true, false);
        break;
    }
}
#endif

// FUNCTION: USA 0x000619C5
// NAME: proto-pdb:default.pdb
void GateHarpMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_OPEN:
        if (_state == STATE_CLOSED) {
            SetState(STATE_OPENING);
            for (int i = 0; i < 6; i++) {
                SwampString name = format("bar%i", i);
                pManager->Find(name)->GetScript()->Message(this, BarMain::MESSAGE_OPEN, 0);
            }
            SoundManager::PlaySound("ccgj_gateop", 0, _node, true, 0.0f, 0.0f);
        }
        break;
    case MESSAGE_OPEN_INSTANT:
        if (_state != STATE_OPEN) {
            SetState(STATE_OPEN);
            for (int i = 0; i < 6; i++) {
                SwampString name = format("bar%i", i);
                pManager->Find(name)->GetScript()->Message(this, BarMain::MESSAGE_OPEN_INSTANT, 0);
            }
        }
        break;
    default:
        CritterMain::Message(source, message, data);
    }
}

// FUNCTION: USA 0x00061813
// NAME: proto-pdb:default.pdb
void BarMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_PLUCK:
        SetState(STATE_RINGING);
        SoundManager::PlaySound(_soundName, 0, _node, true, 0.0f, 0.0f);
        break;
    case MESSAGE_SILENT_PLUCK:
        SetState(STATE_RINGING);
        break;
    case MESSAGE_OPEN:
        SetState(STATE_OPENING);
        break;
    case MESSAGE_OPEN_INSTANT:
        SetState(STATE_OPEN);
        break;
    case MESSAGE_HIGHLIGHT:
        // !FAKE: c2 code; byte read of data; retail reads the low byte of data, no compare (a (bool) conversion emits cmp/setne)
        // Stands in for: _highlighted = (bool)data;
        _highlighted = *(bool*)&data;
        GetBar()->SetModel(_highlighted ? _highlightedModel : _originalModel);
        break;
    }
}

// FUNCTION: USA 0x00061B65
// PROTOTYPE: PREVIEW 0x0044E14E identical
SwampScript* BarMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\crypt_city\\gatekeeperjam\\GatekeeperJam.h", 145) BarMain(node);
}

// FUNCTION: USA 0x00061B8F
// PROTOTYPE: PREVIEW 0x0044E178 identical
SwampScript* GateHarpMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\crypt_city\\gatekeeperjam\\GatekeeperJam.h", 197) GateHarpMain(node);
}

// FUNCTION: USA 0x00061BB9
// PROTOTYPE: PREVIEW 0x0044E1A2 identical
SwampScript* VincePinHitMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\crypt_city\\gatekeeperjam\\GatekeeperJam.h", 231) VincePinHitMain(node);
}

class GatekeeperJamRegionMain : public LevelScript {
public:
    GatekeeperJamRegionMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(GatekeeperJamRegionMain, 0x64);

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x0006203D
// PROTOTYPE: PREVIEW 0x0044E626 identical
SwampScript* VinceGatekeeperJam::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\crypt_city\\gatekeeperjam\\GatekeeperJam.h", 90) VinceGatekeeperJam(node);
}

// FUNCTION: USA 0x0006256F
// PROTOTYPE: PREVIEW 0x0044EB58 identical
SwampScript* SkeletonJazzGuyCCMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\crypt_city\\gatekeeperjam\\GatekeeperJam.h", 34) SkeletonJazzGuyCCMain(node);
}

// FUNCTION: USA 0x000625B0
SwampScript* GatekeeperJamRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\crypt_city\\gatekeeperjam\\GatekeeperJam.h", 16) GatekeeperJamRegionMain(node);
}

// FUNCTION: USA 0x000625D4
GatekeeperJamRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("GatekeeperJamRegionMain", creationFunc);
}

// FUNCTION: USA 0x00062610
SkeletonJazzGuyCCMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SkeletonJazzGuyCCMain", creationFunc);
}

// FUNCTION: USA 0x0006264C
VinceGatekeeperJam::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceGatekeeperJam", creationFunc);
}

// FUNCTION: USA 0x00062688
BarMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BarMain", creationFunc);
}

// FUNCTION: USA 0x000626C4
GateHarpMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("GateHarpMain", creationFunc);
}

// FUNCTION: USA 0x00062700
VincePinHitMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VincePinHitMain", creationFunc);
}

// FUNCTION: USA 0x00062BBF
SkeletonJazzGuyCCCollapseMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SkeletonJazzGuyCCCollapseMain", creationFunc);
}

// FUNCTION: USA 0x000606F2
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyCCCollapseMain::SoundFinished(const SwampString& name)
{
    if (_parent)
        _parent->SoundFinished(name);
}

// FUNCTION: USA 0x00060957
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyCCMain::SoundFinished(const SwampString& name)
{
    if (!_strnicmp(name.c_str(), "ccgj_horn", 9))
        pManager->GetVince()->GetScript()->Message(this, VinceGatekeeperJam::MESSAGE_CONTINUE, 0);
}

// FUNCTION: USA 0x000618B0
// NAME: proto-pdb:default.pdb
void BarMain::Load(const BeepTDF& tdf)
{
    // !FAKE: c1xx front end; stand-in local; the PDB records no local, retail ends the string temporary before SetState
    // (probe va_dis obj: before +0x1A differs, after no difference)
    // Stands in for: SetState(tdf.GetIntRecord("state", 0));
    int state = tdf.GetIntRecord("state", 0);
    SetState(state);
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1BarMain@@UAE@XZ (no vptr store, so no declared
// dtor) in this unit and no matched function odr-uses it; this qualified call odr-uses it (matched_set [[emitter]] row)
void pin_emit_BarMain_dtor(BarMain* p)
{
    p->BarMain::~BarMain();
}

// FUNCTION: USA 0x00060872
// NAME: proto-pdb:default.pdb
template unsigned char * std::vector<unsigned char,std::allocator<unsigned char> >::_Ucopy<unsigned char *>(unsigned char *,unsigned char *,unsigned char *);

// FUNCTION: USA 0x00060694
// PROTOTYPE: PREVIEW 0x0044CC7C identical
// NAME: proto-pdb:default.pdb
template void std::fill_n<unsigned char *,unsigned int,unsigned char>(unsigned char *,unsigned int,unsigned char const &);

// !FAKE: c1xx front end; hand-inline; copy_backward's body above holds the neutral local `tmp` standing in for VC 7.1's _Ptr_cat (no PDB or symbols name)
// FUNCTION: USA 0x0006083B
// NAME: proto-pdb:default.pdb
template unsigned char * std::copy_backward<unsigned char *,unsigned char *>(unsigned char *,unsigned char *,unsigned char *);

// !FAKE: c1xx front end; hand-inline; _Uninitialized_copy's body above holds the neutral local `tmp` standing in for VC 7.1's _Ptr_cat (no PDB or symbols name)
// FUNCTION: USA 0x00060855
// NAME: proto-pdb:default.pdb
template unsigned char * std::_Uninitialized_copy<unsigned char *,unsigned char *,std::allocator<unsigned char> >(unsigned char *,unsigned char *,unsigned char *,std::allocator<unsigned char> &);

// FUNCTION: USA 0x000608F8
// PROTOTYPE: PREVIEW 0x0044CEE1 identical
// NAME: proto-pdb:default.pdb
template unsigned char * std::vector<unsigned char,std::allocator<unsigned char> >::_Ufill(unsigned char *,unsigned int,unsigned char const &);

// FUNCTION: USA 0x000620A1
// PROTOTYPE: PREVIEW 0x0044E68A identical
// NAME: proto-pdb:default.pdb
template std::vector<unsigned char,std::allocator<unsigned char> >::iterator std::vector<unsigned char,std::allocator<unsigned char> >::insert(std::vector<unsigned char,std::allocator<unsigned char> >::iterator,unsigned char const &);

// FUNCTION: USA 0x00062122
// NAME: proto-pdb:default.pdb
template void std::vector<unsigned char,std::allocator<unsigned char> >::push_back(unsigned char const &);
