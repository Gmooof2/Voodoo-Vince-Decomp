// !FAKE: c2 intrinsics; file-scope pragma; retail inlines fsqrt in VinceSpring::CalcSpeeds under /O1 /Oy (C0213);
// the CRT sqrt declared first so the pragma precedes <math.h> (its sqrt(float) inline then gets fsqrt)
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
#include <math.h>
#include "../../../../include/decomp.h"
namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string();
    basic_string(const E* ptr);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, npos); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    int compare(const E* _Ptr) const;
    static const unsigned int npos;

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char field_0[0x14];                // 0x00
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
template <class E, class T, class A> const unsigned int basic_string<E, T, A>::npos = (unsigned int)(-1);
template <class E, class T, class A>
inline bool operator==(const basic_string<E, T, A>& _Left, const E* _Right)
{
    return _Left.compare(_Right) == 0;
}
// VC 7.1 <xutility>/<xmemory>/<memory>/<deque> bodies for the deque rows (C0132); retail calls
// _Uninitialized_copy, _Construct and deque::_Xlen out of line at named fold VAs (0x0007F3FD, 0x000AE5C1,
// 0x0001D5C2): declared only; fill_n (0x00033F35) keeps its inline body, retail calls it out of line anyway
struct _Scalar_ptr_iterator_tag {};
template <class _Ty> inline _Scalar_ptr_iterator_tag _Ptr_cat(_Ty**, _Ty**)
{
    _Scalar_ptr_iterator_tag _Cat;
    return (_Cat);
}
template <class _Ty> inline _Ty* _Allocate(unsigned int _Count, _Ty*)
{
    return ((_Ty*)operator new(_Count * sizeof(_Ty)));
}
template <class _T1, class _T2> void _Construct(_T1* _Ptr, const _T2& _Val);
template <class _Ty> inline void _Destroy(_Ty* _Ptr)
{
    (_Ptr)->~_Ty();
}
template <class _Ty> class allocator {
public:
    typedef _Ty* pointer;
    typedef unsigned int size_type;
    template <class _Other> struct rebind {
        typedef allocator<_Other> other;
    };
    void deallocate(pointer _Ptr, size_type) { operator delete(_Ptr); }
    pointer allocate(size_type _Count) { return (_Allocate(_Count, (pointer)0)); }
    void construct(pointer _Ptr, const _Ty& _Val) { _Construct(_Ptr, _Val); }
    void destroy(pointer _Ptr) { _Destroy(_Ptr); }
    unsigned int max_size() const
    {
        unsigned int _Count = (unsigned int)(-1) / sizeof(_Ty);
        return (0 < _Count ? _Count : 1);
    }
};
template <class _OutIt, class _Diff, class _Ty> inline void fill_n(_OutIt _First, _Diff _Count, const _Ty& _Val)
{
    for (; 0 < _Count; --_Count, ++_First)
        *_First = _Val;
}
template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninitialized_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc& _Al);
template <class _Ty, class _Diff, class _Tval>
inline void _Uninit_fill_n(_Ty* _First, _Diff _Count, const _Tval& _Val, allocator<_Ty>&, _Scalar_ptr_iterator_tag)
{
    fill_n(_First, _Count, _Val);
}
template <class _FwdIt, class _Diff, class _Tval, class _Alloc>
inline void _Uninitialized_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al)
{
    _Uninit_fill_n(_First, _Count, _Val, _Al, _Ptr_cat(_First, _First));
}
template <class _Ty, class _Alloc>
inline void _Destroy_range(_Ty* _First, _Ty* _Last, _Alloc& _Al, _Scalar_ptr_iterator_tag)
{
}
template <class _Ty, class _Alloc> inline void _Destroy_range(_Ty* _First, _Ty* _Last, _Alloc& _Al)
{
    _Destroy_range(_First, _Last, _Al, _Ptr_cat(_First, _Last));
}
template <class _Ty, class _Alloc> class _Deque_map {
protected:
    typedef typename _Alloc::template rebind<_Ty>::other::pointer _Tptr;
    typename _Alloc::template rebind<_Tptr>::other _Almap; // 0x00
};
template <class _Ty, class _Alloc> class _Deque_val : public _Deque_map<_Ty, _Alloc> {
protected:
    typedef typename _Alloc::template rebind<_Ty>::other _Alty;
    _Alty _Alval;                      // 0x01
};
template <class _Ty, class _Ax = allocator<_Ty> > class deque : public _Deque_val<_Ty, _Ax> {
public:
    enum {
        _DEQUEMAPSIZ = 8,
        _DEQUESIZ = sizeof(_Ty) <= 1 ? 16 : sizeof(_Ty) <= 2 ? 8 : sizeof(_Ty) <= 4 ? 4 : sizeof(_Ty) <= 8 ? 2 : 1
    };
    typedef unsigned int size_type;
    typedef _Ty* _Tptr;
    typedef _Tptr* _Mapptr;
    typedef deque<_Ty, _Ax> _Myt;
    class const_iterator {
    public:
        const_iterator(size_type _Off, const _Myt* _Pdeque)
        {
            _Mycont = _Pdeque;
            _Myoff = _Off;
        }
        // !FAKE: c1xx front end; declared only; retail calls the named fold VA 0x0005C44F out of line
        const _Ty& operator*() const;

    protected:
        const _Myt* _Mycont;
        size_type _Myoff;
    };
    class iterator : public const_iterator {
    public:
        iterator(size_type _Off, const _Myt* _Pdeque) : const_iterator(_Off, _Pdeque) {}
        _Ty& operator*() const { return ((_Ty&)**(const_iterator*)this); }
    };
    deque()
    {
        _Map = 0;
        _Mapsize = 0;
        _Myoff = 0;
        _Mysize = 0;
    }
    ~deque() { _Tidy(); }
    iterator begin() { return (iterator(_Myoff, this)); }
    _Ty& front() { return (*begin()); }
    size_type max_size() const { return (this->_Alval.max_size()); }
    bool empty() const { return (_Mysize == 0); }
    void pop_front()
    {
        if (!empty()) {
            size_type _Block = _Myoff / _DEQUESIZ;
            this->_Alval.destroy(_Map[_Block] + _Myoff % _DEQUESIZ);
            if (_Mapsize * _DEQUESIZ <= ++_Myoff)
                _Myoff = 0;
            if (--_Mysize == 0)
                _Myoff = 0;
        }
    }
    void push_back(const _Ty& _Val)
    {
        if ((_Myoff + _Mysize) % _DEQUESIZ == 0 && _Mapsize <= (_Mysize + _DEQUESIZ) / _DEQUESIZ)
            _Growmap(1);
        size_type _Newoff = _Myoff + _Mysize;
        size_type _Block = _Newoff / _DEQUESIZ;
        if (_Mapsize <= _Block)
            _Block -= _Mapsize;
        if (_Map[_Block] == 0)
            _Map[_Block] = this->_Alval.allocate(_DEQUESIZ);
        this->_Alval.construct(_Map[_Block] + _Newoff % _DEQUESIZ, _Val);
        ++_Mysize;
    }

protected:
    // !FAKE: c2 noreturn; declaration-only __declspec(noreturn) _Xlen; without: _Growmap differs (1 of 39 functions) -> with: all matched (V6.3-N2)
    // retail 0x0001D5C2 (named fold alias) is called out of line and _Growmap does not reload eax after it; the VC 7.1
    // body (throw length_error) gives that but emits unnamed throw-info data (C0236)
    __declspec(noreturn) void _Xlen() const;
    // declared only; retail ~VinceSpring calls the named fold VA 0x0002E6E8 out of line
    void _Tidy();
    void _Growmap(size_type _Count)
    {
        if (max_size() / _DEQUESIZ - _Mapsize < _Count)
            _Xlen();

        size_type _Inc = _Mapsize / 2;
        if (_Inc < _DEQUEMAPSIZ)
            _Inc = _DEQUEMAPSIZ;
        if (_Count < _Inc && _Mapsize <= max_size() / _DEQUESIZ - _Inc)
            _Count = _Inc;
        size_type _Myboff = _Myoff / _DEQUESIZ;
        _Mapptr _Newmap = this->_Almap.allocate(_Mapsize + _Count);
        _Mapptr _Myptr = _Newmap + _Myboff;

        _Myptr = _Uninitialized_copy(_Map + _Myboff, _Map + _Mapsize, _Myptr, this->_Almap);
        if (_Myboff <= _Count) {
            _Myptr = _Uninitialized_copy(_Map, _Map + _Myboff, _Myptr, this->_Almap);
            _Uninitialized_fill_n(_Myptr, _Count - _Myboff, (_Tptr)0, this->_Almap);
            _Uninitialized_fill_n(_Newmap, _Myboff, (_Tptr)0, this->_Almap);
        } else {
            _Uninitialized_copy(_Map, _Map + _Count, _Myptr, this->_Almap);
            _Myptr = _Uninitialized_copy(_Map + _Count, _Map + _Myboff, _Newmap, this->_Almap);
            _Uninitialized_fill_n(_Myptr, _Count, (_Tptr)0, this->_Almap);
        }

        _Destroy_range(_Map + _Myboff, _Map + _Mapsize, this->_Almap);
        if (_Map)
            this->_Almap.deallocate(_Map, _Mapsize);

        _Map = _Newmap;
        _Mapsize += _Count;
    }

    _Mapptr _Map;                      // 0x04
    size_type _Mapsize;                // 0x08
    size_type _Myoff;                  // 0x0C
    size_type _Mysize;                 // 0x10
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
class AABox;                 // NAME: proto-pdb:default.pdb
class Matrix;                // NAME: proto-pdb:default.pdb
class Quaternion;            // NAME: proto-pdb:default.pdb
class AnimationControl;      // NAME: proto-pdb:default.pdb
class SwampScript;           // NAME: proto-pdb:default.pdb

namespace BeepLib { // NAME: proto-pdb:default.pdb
unsigned int Random();
}
const SwampString format(const char* fmt, ...); // NAME: proto-pdb:default.pdb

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
    ResourceHandle() : _Resource(0) {}
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }
    ResourceHandle& operator=(const ResourceHandle&);
    T& operator()() { return *_Resource; }

    T* _Resource;                      // 0x00
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class ModelResource;  // NAME: proto-pdb:default.pdb

class ModelManager : public ResourceManager<ModelResource> { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x18];                // 0x00
    AnimationManager* GetAnimationManager() { return _animationManager; }
    ModelManager& GetModelManager() const { return *_modelManager; }
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x28 - 0x1C];        // 0x1C
    ModelManager* _modelManager;       // 0x28
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};

struct AACylinder { // NAME: proto-pdb:default.pdb
    Vector3 center;                    // 0x00
    float radius;                      // 0x0C
    float half_height;                 // 0x10
};

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    const AACylinder& GetCylinder() const;
};

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        DontDraw = 0x2
    };
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20
    Vector3 GetFacing() const;
    SwampScript* GetScript() const;
    void SetOption(unsigned int option, bool value, bool recursive);

    char field_4[0xA4 - 0x4];          // 0x04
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
    void SetHeight(float h);
    float GetHeight() const { return _height; }

    float _height;                     // 0xAC
    float _radius;                     // 0xB0
};
DECOMP_SIZE_ASSERT(CollidableCylinder, 0xB4);

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>& anim, bool, bool);
    ResourceHandle<AnimationControl>& StartSecondaryAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    void SetProjectedShadow(const ResourceHandle<ModelResource>& mh);
    const ResourceHandle<ModelResource>& GetModel() const { return _model; }

    ResourceHandle<ModelResource> _model; // 0xB4
    char field_B8[0x200 - 0xB8];       // 0xB8 (not reached)
};

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString& name, unsigned int, SwampSceneNode*, bool, float, float);
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    virtual void Load(const BeepTDF&);                             // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40
    void SetMaxSpeed(float v) { _MaxSpeed = v; }
    void SetVelocity(const Vector3& v) { _Velocity = v; }
    void PlaySound(const SwampString& name, unsigned int flags, bool bAttach, float minDist3D, float maxDist3D);

    float _MaxSpeed;                   // 0x200
    char field_204[0x20C - 0x204];     // 0x204
    Vector3 _Velocity;                 // 0x20C
    char field_218[0x26C - 0x218];     // 0x218 (not reached)
    int _health;                       // 0x26C (proto 0x25C)
    char field_270[0x2C8 - 0x270];     // 0x270 (not reached)
};
DECOMP_SIZE_ASSERT(Critter, 0x2C8);

class CarriedObject : public Critter { // NAME: proto-pdb:default.pdb
};

// Retail layout: _carriedObject proto 0x2F0 + 0x10; _fadeInAnim proto 0x374 + 0x14 (Onion.cpp: _targetLocation 0x3A4)
class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    CarriedObject* GetCarriedObject() const { return _carriedObject; }
    const SwampString& GetFadeInAnim() const { return _fadeInAnim; }
    void DropObjectNow(bool respawn);
    void SetFadeInAnim(const SwampString& s) { _fadeInAnim = s; }

    char field_2C8[0x300 - 0x2C8];     // 0x2C8 (not reached)
    CarriedObject* _carriedObject;     // 0x300 (proto 0x2F0)
    char field_304[0x388 - 0x304];     // 0x304 (not reached)
    SwampString _fadeInAnim;           // 0x388 (proto 0x374)
};

class Globals { // NAME: proto-pdb:default.pdb
public:
    float GetVinceSpringJumpDist() const { return _vinceSpringJumpDist; }
    float GetVinceSpringJumpHeight() const { return _vinceSpringJumpHeight; }
    float GetVinceSpringSampleDuration() const { return _vinceSpringSampleDuration; }
    float GetVinceSpringCameraOrbitRadius() const { return _vinceSpringCameraOrbitRadius; }
    float GetVinceSpringCameraElevation() const { return _vinceSpringCameraElevation; }
    float GetVinceSpringCameraLookAhead() const { return _vinceSpringCameraLookAhead; }

    char field_0[0xB4];                // 0x00
    float _vinceSpringJumpDist;        // 0xB4
    float _vinceSpringJumpHeight;      // 0xB8
    float _vinceSpringSampleDuration;  // 0xBC
    float _vinceSpringCameraOrbitRadius; // 0xC0
    float _vinceSpringCameraElevation; // 0xC4
    float _vinceSpringCameraLookAhead; // 0xC8
};

extern Globals gSettings; // NAME: proto-pdb:default.pdb

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString& name);
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class GameCam { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x11C];               // 0x00
};
DECOMP_SIZE_ASSERT(GameCam, 0x11C);

class VinceCam : public GameCam { // NAME: proto-pdb:default.pdb
public:
    void TransitionTo(float radius, float elevation, float lookAhead, float delay);
    void SetVSpeedFactor(float f) { _vspeedFactor = f; }
    void SetTurnSpeedFactor(float f) { _turnspeedFactor = f; }

    char field_11C[0x1A4 - 0x11C];     // 0x11C (not reached)
    float _vspeedFactor;               // 0x1A4
    float _turnspeedFactor;            // 0x1A8
    char field_1AC[0x238 - 0x1AC];     // 0x1AC (not reached)
};
DECOMP_SIZE_ASSERT(VinceCam, 0x238);

class CameraManager { // NAME: proto-pdb:default.pdb
public:
    GameCam* Find(const SwampString& s) const;
};

extern CameraManager* g_CameraManager; // NAME: proto-pdb:default.pdb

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

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    SwampScript* _parent;              // 0x24
    char field_28[0x24];               // 0x28 (_frameTicks .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual void CollidedWith(CollisionType type, SwampSceneNode* critterHit, const Ptr<CollisionResultObject>& cr); // vtable+0x4C
    virtual void Load(const BeepTDF& tdf);                         // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68

protected:
    virtual void SetState(int);                                    // vtable+0x6C

public:

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class SoundResource; // NAME: proto-pdb:default.pdb

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_DAMAGE = 0x0
};

// only the Message enum is needed here
class SpringMain { // NAME: proto-pdb:default.pdb
public:
    enum Message { // NAME: proto-pdb:default.pdb
        MESSAGE_INCREMENTBOUNCECOUNT = 0x19 // retail value (VinceSpring::SetState 0x0005C823); proto-pdb 0x18
    };
};

// fold-alias owner of deque::_Growmap 0x0005CF1A (C0234); only ReggieTaunt is needed
class ReggieWreckageMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    struct ReggieTaunt { // NAME: proto-pdb:default.pdb
        ResourceHandle<AnimationResource> _anim; // 0x00
        ResourceHandle<SoundResource> _sound;    // 0x04
    };
};

// FUNCTION: USA 0x0005C6DD
// NAME: proto-pdb:default.pdb
// ??_GVinceSpring (alias ??_EVinceSpring): compiler-generated with the vtable VinceSpring's ctor emits
class VinceSpring : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    struct HeightSample { // NAME: proto-pdb:default.pdb
        float height;                  // 0x00
        float time;                    // 0x04
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0,
        STATE_GRAB = 1,
        STATE_JUMP = 2,
        STATE_FALL = 3,
        STATE_LANDSTART = 4,
        STATE_LANDEND = 5,
        STATE_FALLOFDOOM = 6,
        STATE_NONE = 7
    };
    VinceSpring(SwampSceneNode* node);
    virtual ~VinceSpring();
    virtual void InvalidateScript();
    virtual void FrameTick();
    virtual void AnimationFinished();
    virtual bool LosingControl(const SwampString& newname);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void SoundFinished(const SwampString& name);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
    void CalcSpeeds(float jumpheight);
    void IncreaseJumpHeight();
    void CacheAnims();
    void SetState(int state, bool force);
    Vince* GetVince() { return (Vince*)_node; }

    ResourceHandle<AnimationResource> _idle;       // 0xBC
    ResourceHandle<AnimationResource> _prejump;    // 0xC0
    ResourceHandle<AnimationResource> _jumpstart;  // 0xC4
    ResourceHandle<AnimationResource> _fall;       // 0xC8
    ResourceHandle<AnimationResource> _land;       // 0xCC
    ResourceHandle<AnimationResource> _grab;       // 0xD0
    ResourceHandle<AnimationResource> _damage;     // 0xD4
    ResourceHandle<AnimationResource> _death;      // 0xD8
    ResourceHandle<AnimationResource> _landstart;  // 0xDC
    ResourceHandle<AnimationResource> _landend;    // 0xE0
    ResourceHandle<AnimationResource> _tumble;     // 0xE4
    ResourceHandle<ModelResource> _oldModel;       // 0xE8
    float _oldHeight;                  // 0xEC
    int _state;                        // 0xF0
    float _jumpHeight;                 // 0xF4
    bool _rejump;                      // 0xF8
    float _jumpDiff;                   // 0xFC
    Vector3 _jumpFacing;               // 0x100
    float _doomTimer;                  // 0x10C
    float _sampleDuration;             // 0x110
    std::deque<HeightSample> _ySamples; // 0x114
    bool _playingRaspberry;            // 0x128
    SwampString _restoreFadeInAnim;    // 0x12C
};
DECOMP_SIZE_ASSERT(VinceSpring, 0x148);

// FUNCTION: USA 0x0005C472
// PROTOTYPE: PREVIEW 0x00448990 identical
// NAME: proto-pdb:default.pdb
void VinceSpring::CalcSpeeds(float jumpheight)
{
    // !FAKE: c2 x87 register allocation; neutral stand-in local; the gravity value is held on the x87 stack (no PDB record)
    float tmp = GetVince()->GetGravity();
    GetVince()->SetMaxSpeed(gSettings.GetVinceSpringJumpDist() / (2.0f * sqrtf(jumpheight / tmp)));
    GetVince()->SetVelocity(Vector3(0.0f, sqrtf(2.0f * (tmp * jumpheight)), 0.0f));
}

// FUNCTION: USA 0x0005C4C5
// PROTOTYPE: PREVIEW 0x004489E3 identical
// NAME: proto-pdb:default.pdb
void VinceSpring::IncreaseJumpHeight()
{
    _jumpHeight = (gSettings.GetVinceSpringJumpHeight() < _jumpHeight + _jumpDiff) ? gSettings.GetVinceSpringJumpHeight() : _jumpHeight + _jumpDiff;
}

// FUNCTION: USA 0x0005C4EF
// PROTOTYPE: PREVIEW 0x00448A0D near-identical
// NAME: proto-pdb:default.pdb
void VinceSpring::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_DAMAGE:
        _parent->Message(source, message, data);
        if (GetVince()->_health > 0) {
            GetVince()->StartAnimation(_damage, false, false);
        } else {
            GetVince()->SetModel(_oldModel);
            GetVince()->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
        }
        break;
    default:
        _parent->Message(source, message, data);
        break;
    }
}

// FUNCTION: USA 0x0005C616
// NAME: proto-pdb:default.pdb
VinceSpring::~VinceSpring()
{
}

// FUNCTION: USA 0x0005CB52
// NAME: proto-pdb:default.pdb
VinceSpring::VinceSpring(SwampSceneNode* node) : CritterMain(node), _state(STATE_NONE), _playingRaspberry(false)
{
    _jumpFacing = GetVince()->GetFacing();
    CacheAnims();
    RegisterFrameTick();
    GetVince()->SetMaxSpeed(0.0f);
    _oldModel = GetVince()->GetModel();
    _oldHeight = GetVince()->GetHeight();
    ResourceHandle<ModelResource> mh = g_swamp->GetModelManager().Load("vince_spring_base.gator");
    GetVince()->SetModel(mh);
    GetVince()->SetProjectedShadow(ResourceHandle<ModelResource>());
    GetVince()->StartAnimation(ResourceHandle<AnimationResource>(), false, false);
    GetVince()->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
    GetVince()->SetHeight(mh().GetCylinder().half_height * 2.0f);
    _restoreFadeInAnim = GetVince()->GetFadeInAnim();
    GetVince()->SetFadeInAnim("vince_spring_idle01");
    if (GetVince()->GetCarriedObject())
        GetVince()->GetCarriedObject()->SetOption(SwampSceneNode::DontDraw, true, false);
    _rejump = false;
    _jumpHeight = 0.0f;
    _jumpDiff = gSettings.GetVinceSpringJumpHeight() * 0.2f;
    SetState(STATE_GRAB, false);
    _doomTimer = 0.0f;
    _sampleDuration = gSettings.GetVinceSpringSampleDuration();
    float orbitRadius = gSettings.GetVinceSpringCameraOrbitRadius();
    float elevation = gSettings.GetVinceSpringCameraElevation();
    float lookAhead = gSettings.GetVinceSpringCameraLookAhead();
    // !FAKE: c1xx front end; neutral stand-in local v0; retail holds the Find result in edi across three uses (no PDB record)
    // Stands in for: ((VinceCam*)g_CameraManager->Find("vincecam"))->TransitionTo(orbitRadius, elevation, lookAhead, 0.5f); (and the two setters on the same Find result)
    VinceCam* v0 = (VinceCam*)g_CameraManager->Find("vincecam");
    v0->TransitionTo(orbitRadius, elevation, lookAhead, 0.5f);
    v0->SetVSpeedFactor(2.0f);
    v0->SetTurnSpeedFactor(8.0f);
}

// FUNCTION: USA 0x0005C6F9
// PROTOTYPE: PREVIEW 0x00448C66 near-identical
// NAME: proto-pdb:default.pdb
void VinceSpring::SetState(int state, bool force)
{
    if (state == _state && !force)
        return;
    switch (state) {
    case STATE_IDLE:
        GetVince()->StartAnimation(_idle, true, false);
        break;
    case STATE_GRAB:
        GetVince()->StartAnimation(_grab, false, false);
        break;
    case STATE_JUMP: {
        _jumpFacing = GetVince()->GetFacing();
        GetVince()->StartAnimation(_jumpstart, false, false);
        CalcSpeeds(_jumpHeight);
        // !FAKE: inliner; hand form of the inline Critter::PlaySound body (stand-in local v0); Onion.cpp defines it out of
        // line (0x000180E8), so an in-class body here emits a colliding COMDAT (LNK2005 at relink, C0282)
        Vince* v0 = GetVince();
        // !FAKE: c1xx front end; neutral stand-in local v1, comma expression; retail builds the string before the other arguments
        const SwampString* v1;
        SoundManager::PlaySound((v1 = &format("ccsh_sprg%02d", (BeepLib::Random() & 3) + 1), *v1), 0x20, v0, true, 0.0f, 0.0f);
        _rejump = false;
        // !FAKE: c1xx temporary lifetime; neutral stand-in local; retail destroys the "spring" string temp before GetScript (no PDB record)
        Critter* p = pManager->Find("spring");
        p->GetScript()->Message(this, SpringMain::MESSAGE_INCREMENTBOUNCECOUNT, 0);
        break;
    }
    case STATE_FALL:
        GetVince()->StartAnimation(_fall, true, false);
        break;
    case STATE_LANDSTART:
        GetVince()->SetMaxSpeed(0.0f);
        GetVince()->StartAnimation(_landstart, false, false);
        break;
    case STATE_LANDEND:
        GetVince()->StartAnimation(_landend, false, false);
        break;
    }
    _state = state;
}

// FUNCTION: USA 0x0005C8D5
// PROTOTYPE: PREVIEW 0x00448E42 identical
// NAME: proto-pdb:default.pdb
void VinceSpring::CacheAnims()
{
    _grab = g_swamp->GetAnimationManager()->Load("vince_spring_get");
    _damage = g_swamp->GetAnimationManager()->Load("vince_spring_damage01");
    _death = g_swamp->GetAnimationManager()->Load("vince_spring_death");
    _idle = g_swamp->GetAnimationManager()->Load("vince_spring_idle01");
    _jumpstart = g_swamp->GetAnimationManager()->Load("vince_spring_jumpstart");
    _fall = g_swamp->GetAnimationManager()->Load("vince_spring_jumpfloat");
    _landstart = g_swamp->GetAnimationManager()->Load("vince_spring_jumpland_1");
    _landend = g_swamp->GetAnimationManager()->Load("vince_spring_jumpland_2");
    _tumble = g_swamp->GetAnimationManager()->Load("vince_spring_tumblefall");
}

// FUNCTION: USA 0x0005D02F
// PROTOTYPE: PREVIEW 0x00449487 identical
// NAME: proto-pdb:default.pdb
SwampScript* VinceSpring::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\crypt_city\\sarcophagushustle\\VinceSpring.h", 11) VinceSpring(node);
}

#ifndef NON_MATCHING
// !FAKE: c1xx front end; declaration-only explicit specialization (C0132, C0154); push_back calls the named fold VA 0x0005CF1A
// out of line; the body would emit a second copy of the ReggieTaunt-named row here (fill_n stays visible:
// declared only, _Growmap's register allocation changes, 67.6)
namespace std {
template <> void deque<VinceSpring::HeightSample,std::allocator<VinceSpring::HeightSample> >::_Growmap(unsigned int);
}
#endif

// FUNCTION: USA 0x0005C577
// PROTOTYPE: PREVIEW 0x00448A94 identical
// NAME: proto-pdb:default.pdb
template void std::deque<VinceSpring::HeightSample,std::allocator<VinceSpring::HeightSample> >::pop_front();

// FUNCTION: USA 0x0005C59E
// PROTOTYPE: PREVIEW 0x00448B0B identical
// NAME: proto-pdb:default.pdb
void VinceSpring::SoundFinished(const SwampString& name)
{
    if (_playingRaspberry && name == "intnowhammy")
        _playingRaspberry = false;
}

// FUNCTION: USA 0x0005C5C2
// NAME: proto-pdb:default.pdb
bool VinceSpring::LosingControl(const SwampString& newname)
{
    if (newname == "vincedeath") {
        GetVince()->DropObjectNow(true);
        InvalidateScript();
        return true;
    }
    if (newname == "vincefallofdoom")
        return true;
    if (newname == "vincefadein")
        return true;
    return false;
}

// FUNCTION: USA 0x0005CF1A
// PROTOTYPE: PREVIEW 0x0046C4CB identical
// NAME: proto-pdb:default.pdb
template void std::deque<ReggieWreckageMain::ReggieTaunt,std::allocator<ReggieWreckageMain::ReggieTaunt> >::_Growmap(unsigned int);

// FUNCTION: USA 0x0005C55F
// NAME: proto-pdb:default.pdb
// fold-alias: the cut names this VA front<ReggieTaunt>; the row's own name is front<HeightSample> (C0043)
template ReggieWreckageMain::ReggieTaunt& std::deque<ReggieWreckageMain::ReggieTaunt,std::allocator<ReggieWreckageMain::ReggieTaunt> >::front();

// FUNCTION: USA 0x0005D056
// PROTOTYPE: PREVIEW 0x004494AE identical
// NAME: proto-pdb:default.pdb
template void std::deque<VinceSpring::HeightSample,std::allocator<VinceSpring::HeightSample> >::push_back(VinceSpring::HeightSample const &);

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x0005D4CF
// NAME: proto-pdb:default.pdb
VinceSpring::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceSpring", creationFunc);
}
