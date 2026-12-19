#include "../../../../include/decomp.h"
#include <string.h>
#pragma intrinsic(memcpy) // src proto-pdb:default.pdb memcpy
#pragma intrinsic(memcmp) // !FAKE: preprocessor; #pragma intrinsic(memcmp) compiler directive; retail basic_string::rfind inlines char_traits<char>::compare as repe cmpsb (match_one 57.93 -> 100.0)
#pragma intrinsic(strlen) // !FAKE: preprocessor; #pragma intrinsic(strlen) compiler directive; retail basic_string::append(const char*) inlines char_traits<char>::length as the strlen loop, without it a call to strlen (probe rc 1 -> 0)
#include <math.h>
#include <xmmintrin.h>
// !FAKE: preprocessor; #pragma intrinsic(fmod) compiler directive; retail calls __CIfmod (WindyBits::Render)
#pragma intrinsic(fmod)

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <> struct char_traits<char> { // NAME: proto-pdb:default.pdb
    static bool eq(const char& _Left, const char& _Right) { return _Left == _Right; }
    static int compare(const char* _First1, const char* _First2, unsigned int _Count)
    {
        return ::memcmp(_First1, _First2, _Count);
    }
    static unsigned int length(const char* _First) { return ::strlen(_First); }
    static char* copy(char* _First1, const char* _First2, unsigned int _Count);
};
template <class T> class allocator;
class _String_base { // NAME: proto-pdb:default.pdb
public:
    void _Xlen() const;
};
template <class E, class T, class A> class basic_string : public _String_base {
public:
    basic_string(const E* ptr);
    basic_string(const basic_string& _Right);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return assign(_Right); }
    basic_string& assign(const basic_string& _Right) { return assign(_Right, 0, (unsigned int)(-1)); } // npos
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    basic_string& append(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    basic_string& append(const E* _Ptr, unsigned int _Count);
    basic_string& append(const E* _Ptr) { return append(_Ptr, T::length(_Ptr)); }
    basic_string& operator+=(const E* _Ptr) { return append(_Ptr); }
    unsigned int rfind(const E* _Ptr, unsigned int _Off, unsigned int _Count) const;
    int compare(const E* _Ptr) const;
    const E* c_str() const { return _Myptr(); }
    E* _Myptr() { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }
    const E* _Myptr() const { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }

protected:
    void _Eos(unsigned int _Newsize);
    bool _Grow(unsigned int _Newsize, bool _Trim = false);
    bool _Inside(const E* _Ptr);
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
basic_string<E, T, A>& basic_string<E, T, A>::append(const E* _Ptr, unsigned int _Count)
{
    if (_Inside(_Ptr))
        return append(*this, _Ptr - _Myptr(), _Count);
    if ((unsigned int)(-1) - _Mysize <= _Count) // npos; static left undeclared (C0215)
        _String_base::_Xlen();

    unsigned int _Num;
    if (0 < _Count && _Grow(_Num = _Mysize + _Count)) {
        T::copy(_Myptr() + _Mysize, _Ptr, _Count);
        _Eos(_Num);
    }
    return *this;
}
template <class E, class T, class A>
unsigned int basic_string<E, T, A>::rfind(const E* _Ptr, unsigned int _Off, unsigned int _Count) const
{
    if (_Count == 0)
        return _Off < _Mysize ? _Off : _Mysize;
    if (_Count <= _Mysize) {
        const E* _Uptr = _Myptr() + (_Off < _Mysize - _Count ? _Off : _Mysize - _Count);
        for (;; --_Uptr)
            if (T::eq(*_Uptr, *_Ptr) && T::compare(_Uptr, _Ptr, _Count) == 0)
                return _Uptr - _Myptr();
            else if (_Uptr == _Myptr())
                break;
    }

    return (unsigned int)(-1); // npos
}
template <class E, class T, class A>
basic_string<E, T, A> operator+(const basic_string<E, T, A>& _Left, const E* _Right)
{
    return (basic_string<E, T, A>(_Left) += _Right);
}
template <class T, class A = allocator<T> > class deque { // src proto-pdb:default.pdb deque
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

// FUNCTION: USA 0x000292B0
// PROTOTYPE: PREVIEW 0x00488991 identical
// NAME: proto-pdb:default.pdb
template unsigned int std::basic_string<char,std::char_traits<char>,std::allocator<char> >::rfind(char const *,unsigned int,unsigned int)const;

// FUNCTION: USA 0x000294FC
// PROTOTYPE: PREVIEW 0x004182B9 identical
// NAME: proto-pdb:default.pdb
template std::basic_string<char,std::char_traits<char>,std::allocator<char> > & std::basic_string<char,std::char_traits<char>,std::allocator<char> >::append(char const *,unsigned int);

// FUNCTION: USA 0x0002958C
// NAME: proto-pdb:default.pdb
template std::basic_string<char,std::char_traits<char>,std::allocator<char> > & std::basic_string<char,std::char_traits<char>,std::allocator<char> >::append(char const *);

// FUNCTION: USA 0x00029ABD
// NAME: proto-pdb:default.pdb
template std::basic_string<char,std::char_traits<char>,std::allocator<char> > std::operator+<char,std::char_traits<char>,std::allocator<char> >(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &,char const *);

class SwampSceneNode;        // NAME: proto-pdb:default.pdb
class SwampScript;           // NAME: proto-pdb:default.pdb

void* operator new(unsigned int size, const char* file, int line);

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
class ModelResource;         // NAME: proto-pdb:default.pdb
class AnimationResource;     // NAME: proto-pdb:default.pdb
class AnimationControl;      // NAME: proto-pdb:default.pdb
struct AABox;                // NAME: proto-pdb:default.pdb
struct Matrix;               // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle& operator=(const ResourceHandle& other);
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource)
    {
        if (_Resource)
            _Resource->AddRef();
    }
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }

    T* _Resource;                      // 0x00
};

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float _x, float _y, float _z) { x = _x; y = _y; z = _z; }
    Vector3& operator+=(const Vector3& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    Vector3& operator-=(const Vector3& v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    Vector3& operator*=(float f)
    {
        x *= f;
        y *= f;
        z *= f;
        return *this;
    }

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion() {}
    Quaternion(const Vector3& v) { Set(v); }
    Quaternion(const Vector3& axis, float angle) { Set(axis, angle); }
    void Set(const Vector3&);
    void Set(const Vector3&, float);
    void Apply(const Vector3&, Vector3&) const;

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

float FastReciprocalSquareRoot(float); // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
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
    unsigned int GetZone() const;
    enum NodeRenderingSettings { // NAME: proto-pdb:default.pdb
        Alpha = 0x0
    };
    Vector3 GetFacing() const;
    const Quaternion& SetFacing(const Vector3&);
    void SetOption(unsigned int, bool, bool);
    void SetRenderingSetting(unsigned int, unsigned int, bool);
    unsigned int GetRenderingSetting(unsigned int setting) const { return _RenderingSetting[setting]; }
    bool PopScript();
    void SetScript(const SwampString&);
    const Vector3& SetLocation(const Vector3&);
    const Vector3& GetLocation() const { return _Location; }

    char field_4[0x34 - 0x4];          // 0x04
    Vector3 _Location;                 // 0x34
    char field_40[0x8C - 0x40];        // 0x40
    unsigned int _RenderingSetting[1]; // 0x8C
    char field_90[0xA4 - 0x90];        // 0x90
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
    void GetBoneOrientation(const SwampString&, Quaternion&, Vector3&) const;
    ResourceHandle<AnimationControl> TransitionAnimation(ResourceHandle<AnimationResource>, float, bool, bool);
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);

    char field_B4[0x140 - 0xB4];       // 0xB4
    ResourceHandle<AnimationControl> _currentAnim; // 0x140
    char field_144[0x200 - 0x144];     // 0x144
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    virtual void Load(const BeepTDF&);                             // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40
    virtual void ReturnToHome();                                   // vtable+0x44

    bool IsOnFloor() const { return _OnFloor; }
    const Vector3& GetVelocity() const { return _Velocity; }
    void SetVelocity(const Vector3& v) { _Velocity = v; }
    void SetSpecies(SwampString);
    Vector3 GetVelocityToTarget(const Vector3&, const Vector3&, float, float);

    char field_200[0x20C - 0x200];     // 0x200
    Vector3 _Velocity;                 // 0x20C
    SwampString _species;              // 0x218
    char field_234[0x250 - 0x234];     // 0x234
    bool _OnFloor;                     // 0x250
    char field_251[0x2C8 - 0x251];     // 0x251
};
DECOMP_SIZE_ASSERT(Critter, 0x2C8);

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_2C8[0x2F5 - 0x2C8];     // 0x2C8
    bool _inputEnabled;                // 0x2F5 proto 0x2E5
    char field_2F6[0x564 - 0x2F6];     // 0x2F6
    Vector3 _pushVel;                 // 0x564 (proto 0x534)
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Create(const SwampString&, const SwampString&, const char*, ResourceHandle<ModelResource>, const Vector3&,
                    const Quaternion&, unsigned int);
    Critter* Find(const SwampString&);
    void NotifyMatchingCritters(const char*, SwampScript*, unsigned int, void*);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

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
    void RegisterTimerEvent(unsigned int id, float deltaTime, bool looped);
    void UnregisterTimerEvent(unsigned int id);
    void RemoveTimerEvents();
    SwampSceneNode* GetNode() { return _node; }
    const SwampString& GetName() { return _name; }

    SwampString _name;                 // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24

protected:
    SwampScript(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class HannahStartBattleRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    HannahStartBattleRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode* node);
    virtual void LeavingRegion(SwampSceneNode* node);
    virtual void FrameTick();
};
DECOMP_SIZE_ASSERT(HannahStartBattleRegionMain, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual void Message(SwampScript*, int, void*);
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual void Load(const BeepTDF&);
    virtual SwampString Save();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:
    Critter* GetCritter() { return (Critter*)_node; }

    int _state;                        // 0x4C
    char field_50[0xBC - 0x50];        // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class SwampCamera : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    char field_A4[0x10C - 0xA4];       // 0xA4
};
DECOMP_SIZE_ASSERT(SwampCamera, 0x10C);

class GameCam : public SwampCamera { // NAME: proto-pdb:default.pdb
public:
    char field_10C[0x11C - 0x10C];     // 0x10C
};
DECOMP_SIZE_ASSERT(GameCam, 0x11C);

class VinceBlowBack : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    VinceBlowBack(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void InvalidateScript();

    Vector3 _controlPoint[4];          // 0xBC
    float _time;                       // 0xEC
    float _totalTime;                  // 0xF0
    GameCam* _vincecam;                // 0xF4
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceBlowBack, 0xF8);

class QuickRand { // NAME: proto-pdb:default.pdb
public:
    QuickRand(unsigned __int64 seed);
    unsigned int GetRandom()
    {
        unsigned __int64 tmp = (unsigned __int64)_Mul * 0x7F13AC69 + _Carry;
        _Mul = (unsigned int)tmp;
        _Carry = (unsigned int)(tmp >> 32);
        return _Mul;
    }
    float GetRandomFloat();

    unsigned int _Mul;                 // 0x00
    unsigned int _Carry;               // 0x04
};
DECOMP_SIZE_ASSERT(QuickRand, 0x8);

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class VertexShaderResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    char field_24[0x30 - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(VertexShaderResource, 0x30);

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    char field_24[0x30 - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(TextureResource, 0x30);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    char field_24[0x2C - 0x24];        // 0x24
    float _length;                     // 0x2C
};

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
    float GetAnimationLength() const { return _anim._Resource->_length; }

    ResourceHandle<AnimationResource> _anim; // 0x24
    char field_28[0x38 - 0x28];        // 0x28
    float _time;                       // 0x38
    char field_3C[0x68 - 0x3C];        // 0x3C
};
DECOMP_SIZE_ASSERT(AnimationControl, 0x68);

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString&);
};

class ModelManager : public ResourceManager<ModelResource> { // NAME: proto-pdb:default.pdb
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetElapsedTime() const { return _elapsed; }
    double GetGameTimeAccurate() const { return _gameTimeInternal; }

    float _elapsed;                    // 0x00
    char field_4[0x10 - 0x4];          // 0x04
    double _gameTimeInternal;          // 0x10
};

class RegionManager { // NAME: proto-pdb:default.pdb
public:
    void CheckForRegionCrossings(SwampSceneNode* node, const Vector3& start, const Vector3& end, bool testEndOnly) const;
};

class SwampRenderer;  // NAME: proto-pdb:default.pdb
class TextureManager; // NAME: proto-pdb:default.pdb

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampCamera* GetCamera() const { return _currentCamera; }
    SwampInput& GetInput() const { return *_input; }
    SwampRenderer& GetRenderer() const { return *_renderer; }
    AnimationManager& GetAnimationManager() const { return *_animationManager; }
    ModelManager& GetModelManager() const { return *_modelManager; }
    RegionManager& GetRegionManager() const { return *_regionManager; }
    TextureManager& GetTextureManager() const { return *_textureManager; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    SwampRenderer* _renderer;          // 0x08
    char field_C[0x18 - 0xC];          // 0x0C
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x28 - 0x1C];        // 0x1C
    ModelManager* _modelManager;       // 0x28
    char field_2C[0x30 - 0x2C];        // 0x2C
    RegionManager* _regionManager;     // 0x30
    char field_34[0x38 - 0x34];        // 0x34
    TextureManager* _textureManager;   // 0x38
    char field_3C[0x40 - 0x3C];        // 0x3C
    SwampCamera* _currentCamera;       // 0x40
};
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class SoundNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetVolume(float);
};

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static SoundNode* CreateSound(const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach);
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
};

template <class T> class SwampShuffleQueue { // NAME: proto-pdb:default.pdb
public:
    T Fetch();

    std::deque<T> _queue;              // 0x00
};

class MultiAnimation { // NAME: proto-pdb:default.pdb
public:
    void Load(const SwampString& baseName, const char* formatString, int startindex);
    ResourceHandle<AnimationResource> FetchAnim() { return _animQueue.Fetch(); }
    operator ResourceHandle<AnimationResource>() { return FetchAnim(); }
    SwampShuffleQueue<ResourceHandle<AnimationResource> > _animQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiAnimation, 0x14);

// Retail layout = the PDB HannahMain record of size 0x138 (ti 0x142b3)
class Settings { // NAME: proto-pdb:default.pdb
public:
    float GetParamFloat(const SwampString&, float) const;

    char field_0[0x34];                // 0x00
};
DECOMP_SIZE_ASSERT(Settings, 0x34);

class Globals : public Settings { // NAME: proto-pdb:default.pdb
public:
    float GetHannahDebrisLobFactor() const { return _hannahDebrisLobbiness; }

    char field_34[0x790 - 0x34];       // 0x34
    float _hannahDebrisLobbiness;      // 0x790
    char field_794[0x7D0 - 0x794];     // 0x794
    float _hannahWindmillTimer[3];     // 0x7D0
    char field_7DC[0xA0C - 0x7DC];     // 0x7DC
};
DECOMP_SIZE_ASSERT(Globals, 0xA0C);
extern Globals gSettings; // NAME: proto-pdb:default.pdb

const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

class AnimCam { // NAME: proto-pdb:default.pdb
public:
    static AnimCam* SwitchTo(const SwampString&, float, bool, float);
    static void Return(float);
};

namespace BeepLib { // NAME: proto-pdb:default.pdb
double RandomFloat(float, float);
unsigned int Random();
}

class WindyBits; // NAME: proto-pdb:default.pdb
class FireFlyNode; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0002A085
// NAME: proto-pdb:default.pdb
// ??_GHannahMain: compiler-generated with the vtable HannahMain's ctor emits (C0193)
class HannahMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_LAUNCHCRAP = 0x0,
        TIMER_TICKSOUND = 0x1,
        TIMER_TIMESUP = 0x2,
        TIMER_IDLEUPDATE = 0x3
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0x0,
        STATE_TAUNT = 0x1,
        STATE_TIMER = 0x2,
        STATE_DAMAGE = 0x3,
        STATE_BLOW = 0x4,
        STATE_DEATH = 0x5
    };
    HannahMain(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void TimerEvent(unsigned int id);
    virtual void AnimationFinished();
    virtual void AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void SetState(int state);
    void SetAttackLevel(int level);
private:
    void TossCrap();
    void SetCrapTimer();
public:

    MultiAnimation _multiAnimIdle;     // 0xBC
    MultiAnimation _multiAnimBlowBack; // 0xD0
    ResourceHandle<AnimationResource> _animTaunt;      // 0xE4
    ResourceHandle<AnimationResource> _animDamage;     // 0xE8
    ResourceHandle<AnimationResource> _animAttack[4];  // 0xEC
    int _attackLevel;                  // 0xFC
    int _fanCount;                     // 0x100
    FireFlyNode* _effect;              // 0x104
    SwampShuffleQueue<SwampString> _debrisNames; // 0x108
    SoundNode* _loopSound;             // 0x11C
    bool _battleOn;                    // 0x120
    float _minCrapTime;                // 0x124
    float _maxCrapTime;                // 0x128
    WindyBits* _gary;                  // 0x12C
    float _distToScoot;                // 0x130
    SoundNode* _tickSound;             // 0x134
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(HannahMain, 0x138);

// FUNCTION: USA 0x00028C89
// PROTOTYPE: PREVIEW 0x00417ABC identical
// NAME: proto-pdb:default.pdb
float QuickRand::GetRandomFloat()
{
    unsigned int bits = (GetRandom() >> 9) | 0x3F800000;
    return *(float*)&bits - 1.0f;
}

// FUNCTION: USA 0x00029E9F
// NAME: proto-pdb:default.pdb
HannahMain::HannahMain(SwampSceneNode* node)
    : CritterMain(node), _fanCount(0), _effect(0), _battleOn(false), _gary(0), _tickSound(0)
{
    _animTaunt = g_swamp->GetAnimationManager().Load("hannah_ambienttaunt");
    _animDamage = g_swamp->GetAnimationManager().Load("hannah_reaction001");
    _multiAnimBlowBack.Load("hannah_ambientexpression", "%s%003i", 1);
    for (int i = 0; i < 4; i++)
        _animAttack[i] = g_swamp->GetAnimationManager().Load(format("hannah_attack%02d", i + 1));
    _loopSound = SoundManager::CreateSound("hurrbigroar", 5, GetNode(), true);
    SetAttackLevel(1);
}

// FUNCTION: USA 0x00028CBE
// PROTOTYPE: PREVIEW 0x00417AF6 identical
// NAME: proto-pdb:default.pdb
void HannahMain::SetAttackLevel(int level)
{
    _attackLevel = level;
}

// FUNCTION: USA 0x00028CCB
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, vptr ??_7HannahStartBattleRegionMain 0x001CC718 is site-corr (9.2.2 T7.c3 precheck; C0571)
HannahStartBattleRegionMain::HannahStartBattleRegionMain(SwampSceneNode* node)
    : SwampScript(node)
{
}
#endif

// FUNCTION: USA 0x00028D58
// PROTOTYPE: PREVIEW 0x00417B90 identical
// NAME: proto-pdb:default.pdb
template ResourceHandle<TextureResource>::ResourceHandle(const ResourceHandle<TextureResource>& h);

// FUNCTION: USA 0x00028D6C
// PROTOTYPE: PREVIEW 0x00417BA4 identical
// NAME: proto-pdb:default.pdb
QuickRand::QuickRand(unsigned __int64 seed)
{
    _Mul = (unsigned int)seed * 2 + 1;
    _Carry = (unsigned int)(seed >> 32) >> 2;
    GetRandom();
}

struct D3DResource; // NAME: proto-pdb:default.pdb
extern "C" unsigned long __stdcall D3DResource_Release(D3DResource* pThis); // src proto-pdb:default.pdb D3DResource_Release

struct D3DResource { // NAME: proto-pdb:default.pdb
    unsigned long __stdcall Release() { return D3DResource_Release(this); }

    unsigned long Common;              // 0x00
    unsigned long Data;                // 0x04
    unsigned long Lock;                // 0x08
};
DECOMP_SIZE_ASSERT(D3DResource, 0xC);

struct D3DVertexBuffer : public D3DResource { // NAME: proto-pdb:default.pdb
};
DECOMP_SIZE_ASSERT(D3DVertexBuffer, 0xC);

template <class T> void RELEASE(T*& obj); // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x00028D42
// NAME: proto-pdb:default.pdb
template <class T>
void RELEASE(T*& obj)
{
    if (obj) {
        obj->Release();
        obj = 0;
    }
}
extern "C" void __stdcall D3DDevice_SetStreamSource(unsigned int, D3DVertexBuffer*, unsigned int); // src proto-pdb:default.pdb D3DDevice_SetStreamSource
extern "C" void __fastcall D3DDevice_SetVertexShaderConstant1(int, const void*); // src proto-pdb:default.pdb D3DDevice_SetVertexShaderConstant1
extern "C" void __fastcall D3DDevice_SetVertexShaderConstant4(int, const void*); // src proto-pdb:default.pdb D3DDevice_SetVertexShaderConstant4
extern "C" void __fastcall D3DDevice_SetVertexShaderConstantNotInline(int, const void*, unsigned int); // src proto-pdb:default.pdb D3DDevice_SetVertexShaderConstantNotInline

struct Vector4 { // NAME: proto-pdb:default.pdb
    void Set(float x_, float y_, float z_, float w_) { x = x_; y = y_; z = z_; w = w_; }
    operator Vector3() const { return *(const Vector3*)this; }

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Vector4, 0x10);

struct Matrix { // NAME: proto-pdb:default.pdb
    void Translation(const Vector3&);
    void Multiply(const Matrix& m, Matrix& result) const;

    Vector4 row[4];                    // 0x00
};
DECOMP_SIZE_ASSERT(Matrix, 0x40);

enum _D3DPRIMITIVETYPE { // NAME: proto-pdb:default.pdb
    D3DPT_POINTLIST = 1
};

enum _D3DTRANSFORMSTATETYPE { // NAME: proto-pdb:default.pdb
    D3DTS_VIEW = 0
};

struct _D3DMATRIX; // NAME: proto-pdb:default.pdb

extern "C" long __stdcall D3DDevice_GetTransform(_D3DTRANSFORMSTATETYPE, _D3DMATRIX*); // src proto-pdb:default.pdb D3DDevice_GetTransform
extern "C" void __stdcall D3DDevice_DrawVertices(_D3DPRIMITIVETYPE, unsigned int, unsigned int); // src proto-pdb:default.pdb D3DDevice_DrawVertices

enum _D3DRENDERSTATETYPE { // NAME: proto-pdb:default.pdb
    D3DRS_SIMPLE_MAX = 0x5C,
    D3DRS_DEFERRED_MAX = 0x88,
    D3DRS_PSTEXTUREMODES = 0x88,
    D3DRS_VERTEXBLEND = 0x89,
    D3DRS_FOGCOLOR = 0x8A,
    D3DRS_FILLMODE = 0x8B,
    D3DRS_BACKFILLMODE = 0x8C,
    D3DRS_TWOSIDEDLIGHTING = 0x8D,
    D3DRS_NORMALIZENORMALS = 0x8E,
    D3DRS_ZENABLE = 0x8F,
    D3DRS_STENCILENABLE = 0x90,
    D3DRS_STENCILFAIL = 0x91,
    D3DRS_FRONTFACE = 0x92,
    D3DRS_CULLMODE = 0x93,
    D3DRS_TEXTUREFACTOR = 0x94,
    D3DRS_ZBIAS = 0x95,
    D3DRS_LOGICOP = 0x96,
    D3DRS_EDGEANTIALIAS = 0x97,
    D3DRS_MULTISAMPLEANTIALIAS = 0x98,
    D3DRS_MULTISAMPLEMASK = 0x99,
    D3DRS_MULTISAMPLEMODE = 0x9A,
    D3DRS_MULTISAMPLERENDERTARGETMODE = 0x9B,
    D3DRS_SHADOWFUNC = 0x9C,
    D3DRS_LINEWIDTH = 0x9D,
    D3DRS_SAMPLEALPHA = 0x9E,
    D3DRS_DXT1NOISEENABLE = 0x9F,
    D3DRS_YUVENABLE = 0xA0,
    D3DRS_OCCLUSIONCULLENABLE = 0xA1,
    D3DRS_STENCILCULLENABLE = 0xA2,
    D3DRS_ROPZCMPALWAYSREAD = 0xA3,
    D3DRS_ROPZREAD = 0xA4,
    D3DRS_DONOTCULLUNCOMPRESSED = 0xA5,
    D3DRS_MAX = 0xA6,
    D3DRS_FORCE_DWORD = 0x7FFFFFFF
};
extern "C" unsigned long D3DSIMPLERENDERSTATEENCODE[]; // src proto-pdb:default.pdb D3DSIMPLERENDERSTATEENCODE
extern "C" unsigned long D3DDIRTYFROMRENDERSTATE[]; // src proto-pdb:default.pdb D3DDIRTYFROMRENDERSTATE
extern "C" unsigned long D3D__DirtyFlags; // src proto-pdb:default.pdb D3D__DirtyFlags
extern "C" unsigned long D3D__RenderState[]; // src proto-pdb:default.pdb D3D__RenderState
extern "C" void __fastcall D3DDevice_SetRenderState_Simple(unsigned long, unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_Simple
extern "C" void __stdcall D3DDevice_SetRenderState_PSTextureModes(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_PSTextureModes
extern "C" void __stdcall D3DDevice_SetRenderState_VertexBlend(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_VertexBlend
extern "C" void __stdcall D3DDevice_SetRenderState_FogColor(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_FogColor
extern "C" void __stdcall D3DDevice_SetRenderState_FillMode(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_FillMode
extern "C" void __stdcall D3DDevice_SetRenderState_BackFillMode(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_BackFillMode
extern "C" void __stdcall D3DDevice_SetRenderState_TwoSidedLighting(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_TwoSidedLighting
extern "C" void __stdcall D3DDevice_SetRenderState_NormalizeNormals(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_NormalizeNormals
extern "C" void __stdcall D3DDevice_SetRenderState_ZEnable(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_ZEnable
extern "C" void __stdcall D3DDevice_SetRenderState_StencilEnable(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_StencilEnable
extern "C" void __stdcall D3DDevice_SetRenderState_StencilFail(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_StencilFail
extern "C" void __stdcall D3DDevice_SetRenderState_FrontFace(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_FrontFace
extern "C" void __stdcall D3DDevice_SetRenderState_CullMode(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_CullMode
extern "C" void __stdcall D3DDevice_SetRenderState_TextureFactor(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_TextureFactor
extern "C" void __stdcall D3DDevice_SetRenderState_ZBias(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_ZBias
extern "C" void __stdcall D3DDevice_SetRenderState_LogicOp(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_LogicOp
extern "C" void __stdcall D3DDevice_SetRenderState_EdgeAntiAlias(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_EdgeAntiAlias
extern "C" void __stdcall D3DDevice_SetRenderState_MultiSampleAntiAlias(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_MultiSampleAntiAlias
extern "C" void __stdcall D3DDevice_SetRenderState_MultiSampleMask(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_MultiSampleMask
extern "C" void __stdcall D3DDevice_SetRenderState_MultiSampleMode(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_MultiSampleMode
extern "C" void __stdcall D3DDevice_SetRenderState_MultiSampleRenderTargetMode(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_MultiSampleRenderTargetMode
extern "C" void __stdcall D3DDevice_SetRenderState_ShadowFunc(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_ShadowFunc
extern "C" void __stdcall D3DDevice_SetRenderState_LineWidth(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_LineWidth
extern "C" void __stdcall D3DDevice_SetRenderState_SampleAlpha(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_SampleAlpha
extern "C" void __stdcall D3DDevice_SetRenderState_Dxt1NoiseEnable(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_Dxt1NoiseEnable
extern "C" void __stdcall D3DDevice_SetRenderState_YuvEnable(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_YuvEnable
extern "C" void __stdcall D3DDevice_SetRenderState_OcclusionCullEnable(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_OcclusionCullEnable
extern "C" void __stdcall D3DDevice_SetRenderState_StencilCullEnable(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_StencilCullEnable
extern "C" void __stdcall D3DDevice_SetRenderState_RopZCmpAlwaysRead(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_RopZCmpAlwaysRead
extern "C" void __stdcall D3DDevice_SetRenderState_RopZRead(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_RopZRead
extern "C" void __stdcall D3DDevice_SetRenderState_DoNotCullUncompressed(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_DoNotCullUncompressed

extern "C" D3DVertexBuffer* __stdcall D3DDevice_CreateVertexBuffer2(unsigned int length); // src proto-pdb:default.pdb D3DDevice_CreateVertexBuffer2
extern "C" unsigned char* __stdcall D3DVertexBuffer_Lock2(D3DVertexBuffer* vb, unsigned long flags); // src proto-pdb:default.pdb D3DVertexBuffer_Lock2
extern "C" long __stdcall D3DXGetErrorStringA(long hr, char* buffer, unsigned int size); // src proto-pdb:default.pdb D3DXGetErrorStringA

// FUNCTION: USA 0x0002942C
// NAME: proto-pdb:default.pdb
class WindyBits : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    struct Floater { // NAME: proto-pdb:default.pdb
        char pos[0xC];                 // 0x00
        unsigned int color;            // 0x0C
    };
    WindyBits(unsigned int numBits);
    virtual ~WindyBits();
protected:
    virtual void Render(const Matrix& m) const;
    static void InitShaders();
public:

    unsigned int _numBits;             // 0xA4
    D3DVertexBuffer* _vertexBuffer;    // 0xA8
};
DECOMP_SIZE_ASSERT(WindyBits, 0xAC);

class SwampRenderer { // NAME: proto-pdb:default.pdb
public:
    template <class T> D3DVertexBuffer* CreateVertexBuffer(const T* verts, unsigned int num) const;
    long SetStreamSource(D3DVertexBuffer* vb, unsigned int stride);
    void SetVertexShaderConstant(int regnum, const Vector4* data, int count) const;
    void SetRenderState(_D3DRENDERSTATETYPE state, unsigned long value);
    void SetTexture(unsigned long, const ResourceHandle<TextureResource>&);
    void SetEmptyTexture(unsigned long);
    void GetProjectionTransform(Matrix&) const;
    float GetProjectionScaleFactor() const { return _projectionScaleFactor; }

    char field_0[0x44];                // 0x00
    D3DVertexBuffer* _CurrentVB;       // 0x44
    char field_48[0x74 - 0x48];        // 0x48
    float _projectionScaleFactor;      // 0x74
    char field_78[0x38C - 0x78];       // 0x78
};
DECOMP_SIZE_ASSERT(SwampRenderer, 0x38C);

class TextureManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<TextureResource> GetCircleTexture() const { return _circleTexture; }

    char field_0[0x5C];                // 0x00
    ResourceHandle<TextureResource> _circleTexture; // 0x5C
    char field_60[0x84 - 0x60];        // 0x60
};
DECOMP_SIZE_ASSERT(TextureManager, 0x84);

// FUNCTION: USA 0x00028D96
// NAME: proto-pdb:default.pdb
void SwampRenderer::SetRenderState(_D3DRENDERSTATETYPE state, unsigned long value)
{
    // !FAKE: inliner; hand form of the XDK inline D3DDevice_SetRenderState body; retail expands it here
    if (state < D3DRS_SIMPLE_MAX)
        D3DDevice_SetRenderState_Simple(D3DSIMPLERENDERSTATEENCODE[state], value);
    else if (state < D3DRS_DEFERRED_MAX) {
        D3D__DirtyFlags |= D3DDIRTYFROMRENDERSTATE[state - D3DRS_SIMPLE_MAX];
        D3D__RenderState[state] = value;
    }
    else if (state == D3DRS_PSTEXTUREMODES)
        D3DDevice_SetRenderState_PSTextureModes(value);
    else if (state == D3DRS_VERTEXBLEND)
        D3DDevice_SetRenderState_VertexBlend(value);
    else if (state == D3DRS_FOGCOLOR)
        D3DDevice_SetRenderState_FogColor(value);
    else if (state == D3DRS_FILLMODE)
        D3DDevice_SetRenderState_FillMode(value);
    else if (state == D3DRS_BACKFILLMODE)
        D3DDevice_SetRenderState_BackFillMode(value);
    else if (state == D3DRS_TWOSIDEDLIGHTING)
        D3DDevice_SetRenderState_TwoSidedLighting(value);
    else if (state == D3DRS_NORMALIZENORMALS)
        D3DDevice_SetRenderState_NormalizeNormals(value);
    else if (state == D3DRS_ZENABLE)
        D3DDevice_SetRenderState_ZEnable(value);
    else if (state == D3DRS_STENCILENABLE)
        D3DDevice_SetRenderState_StencilEnable(value);
    else if (state == D3DRS_STENCILFAIL)
        D3DDevice_SetRenderState_StencilFail(value);
    else if (state == D3DRS_CULLMODE)
        D3DDevice_SetRenderState_CullMode(value);
    else if (state == D3DRS_FRONTFACE)
        D3DDevice_SetRenderState_FrontFace(value);
    else if (state == D3DRS_TEXTUREFACTOR)
        D3DDevice_SetRenderState_TextureFactor(value);
    else if (state == D3DRS_ZBIAS)
        D3DDevice_SetRenderState_ZBias(value);
    else if (state == D3DRS_LOGICOP)
        D3DDevice_SetRenderState_LogicOp(value);
    else if (state == D3DRS_EDGEANTIALIAS)
        D3DDevice_SetRenderState_EdgeAntiAlias(value);
    else if (state == D3DRS_MULTISAMPLEANTIALIAS)
        D3DDevice_SetRenderState_MultiSampleAntiAlias(value);
    else if (state == D3DRS_MULTISAMPLEMASK)
        D3DDevice_SetRenderState_MultiSampleMask(value);
    else if (state == D3DRS_MULTISAMPLEMODE)
        D3DDevice_SetRenderState_MultiSampleMode(value);
    else if (state == D3DRS_MULTISAMPLERENDERTARGETMODE)
        D3DDevice_SetRenderState_MultiSampleRenderTargetMode(value);
    else if (state == D3DRS_SHADOWFUNC)
        D3DDevice_SetRenderState_ShadowFunc(value);
    else if (state == D3DRS_LINEWIDTH)
        D3DDevice_SetRenderState_LineWidth(value);
    else if (state == D3DRS_SAMPLEALPHA)
        D3DDevice_SetRenderState_SampleAlpha(value);
    else if (state == D3DRS_DXT1NOISEENABLE)
        D3DDevice_SetRenderState_Dxt1NoiseEnable(value);
    else if (state == D3DRS_YUVENABLE)
        D3DDevice_SetRenderState_YuvEnable(value);
    else if (state == D3DRS_OCCLUSIONCULLENABLE)
        D3DDevice_SetRenderState_OcclusionCullEnable(value);
    else if (state == D3DRS_STENCILCULLENABLE)
        D3DDevice_SetRenderState_StencilCullEnable(value);
    else if (state == D3DRS_ROPZCMPALWAYSREAD)
        D3DDevice_SetRenderState_RopZCmpAlwaysRead(value);
    else if (state == D3DRS_ROPZREAD)
        D3DDevice_SetRenderState_RopZRead(value);
    else if (state == D3DRS_DONOTCULLUNCOMPRESSED)
        D3DDevice_SetRenderState_DoNotCullUncompressed(value);
}

// FUNCTION: USA 0x00029017
// NAME: proto-pdb:default.pdb
void SwampRenderer::SetVertexShaderConstant(int regnum, const Vector4* data, int count) const
{
    if (count == 1)
        D3DDevice_SetVertexShaderConstant1(regnum + 96, data);
    else if (count == 4)
        D3DDevice_SetVertexShaderConstant4(regnum + 96, data);
    else
        D3DDevice_SetVertexShaderConstantNotInline(regnum + 96, data, count * 4);
}

// FUNCTION: USA 0x0002904B
// PROTOTYPE: PREVIEW 0x00417E83 identical
// NAME: proto-pdb:default.pdb
long SwampRenderer::SetStreamSource(D3DVertexBuffer* vb, unsigned int stride)
{
    if (vb != _CurrentVB) {
        _CurrentVB = vb;
        D3DDevice_SetStreamSource(0, vb, stride);
    }
    return 0;
}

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

class CameraManager { // NAME: proto-pdb:default.pdb
public:
    GameCam* Find(const SwampString&) const;
};
extern CameraManager* g_CameraManager; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x000295AF
// NAME: proto-pdb:default.pdb
VinceBlowBack::VinceBlowBack(SwampSceneNode* node) : CritterMain(node)
{
    GetCritter()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_flip"), true, true);
    Critter* hannah = pManager->Find("hannah");
    ResourceHandle<AnimationControl> ach = hannah->_currentAnim;
    _time = 0.0f;
    _totalTime = (ach._Resource->GetAnimationLength() - ach._Resource->_time) * 0.8f;
    RegisterFrameTick();
    _controlPoint[0] = _node->GetWorldPosition();
    // !FAKE: stand-in-local; p holds the Find result (no PDB local); trial 6.5 T18.c7: one expression copies endPos before the string dtor (probe rc 1)
    // Stands in for: Vector3 endPos = g_locatorManager->Find("locator_blowback")->GetLocation();
    Locator* p = g_locatorManager->Find("locator_blowback");
    Vector3 endPos = p->GetLocation();
    Vector3 hannaPos = hannah->GetWorldPosition();
    {
        // !FAKE: inliner; v0, v1 (neutral names) are hand forms of the inlined Vector3 free operators (no PDB record, D78); ref-bound temporaries as FrameTick, no before/after recorded
        const Vector3& cp0 = _controlPoint[0];
        const Vector3& v1 = Vector3(cp0.x - endPos.x, cp0.y - endPos.y, cp0.z - endPos.z);
        const Vector3& v0 = Vector3(hannaPos.x - endPos.x, hannaPos.y - endPos.y, hannaPos.z - endPos.z);
        // !FAKE: ordering; else-side first; trial 6.5 T18.c7: `> 0.0f` with the arms swapped selects endPos first (probe rc 1)
        if (v0.x * v1.x + v0.y * v1.y + v0.z * v1.z <= 0.0f)
            _controlPoint[3] = cp0;
        else
            _controlPoint[3] = endPos;
    }
    {
        // !FAKE: inliner; v2, v3 (neutral names) are hand forms of the inlined Vector3 free operators (no PDB record, D78); no before/after recorded
        const Vector3& cp0 = _controlPoint[0];
        const Vector3& cp3 = _controlPoint[3];
        Vector3 diff(cp3.x - cp0.x, cp3.y - cp0.y, cp3.z - cp0.z);
        const Vector3& v2 = Vector3(diff.x * 0.33f, diff.y * 0.33f, diff.z * 0.33f);
        _controlPoint[1] = Vector3(v2.x + cp0.x, v2.y + cp0.y, v2.z + cp0.z);
        const Vector3& v3 = Vector3(diff.x * 0.67f, diff.y * 0.67f, diff.z * 0.67f);
        _controlPoint[2] = Vector3(v3.x + cp0.x, v3.y + cp0.y, v3.z + cp0.z);
    }
    _controlPoint[1].y = _controlPoint[2].y = _controlPoint[3].y + 2.0f;
    _vincecam = g_CameraManager->Find("vincecam");
}

// FUNCTION: USA 0x00029068
// NAME: proto-pdb:default.pdb
void VinceBlowBack::FrameTick()
{
    _time += g_swamp->_input->GetElapsedTime();
    if (_time > _totalTime) {
        _time = _totalTime;
        InvalidateScript();
    }
    // !FAKE: c2 register allocation; register local v0; v0 is the x87-held u (no PDB record: register locals on the FP stack are not emitted)
    float v0 = _time / _totalTime;
    float u2 = v0 * v0;
    float u3 = u2 * v0;
    float iu = 1.0f - v0;
    float v9 = iu * iu; // !FAKE: c2 register allocation; x87-held register local (no PDB record)
    float iu3 = iu * v9;
    // !FAKE: inliner; v1..v8 (neutral names) are hand forms of the inlined Vector3 free operators; no PDB record (D78), no before/after recorded
    const Vector3& p3 = _controlPoint[3];
    Vector3 v1;
    v1.x = u3 * p3.x;
    v1.y = u3 * p3.y;
    v1.z = u3 * p3.z;
    Vector3 v2;
    {
        const Vector3& p2 = _controlPoint[2];
        const Vector3& t2a = Vector3(p2.x * 3.0f, p2.y * 3.0f, p2.z * 3.0f); // !FAKE: inliner; ref-bound temporary
        const Vector3& t2b = Vector3(t2a.x * u2, t2a.y * u2, t2a.z * u2);     // !FAKE: inliner; ref-bound temporary
        v2.x = t2b.x * iu;
        v2.y = t2b.y * iu;
        v2.z = t2b.z * iu;
    }
    Vector3 v3;
    {
        const Vector3& p1 = _controlPoint[1];
        const Vector3& t1a = Vector3(p1.x * 3.0f, p1.y * 3.0f, p1.z * 3.0f); // !FAKE: inliner; ref-bound temporary
        const Vector3& t1b = Vector3(t1a.x * v0, t1a.y * v0, t1a.z * v0);     // !FAKE: inliner; ref-bound temporary
        v3.x = t1b.x * v9;
        v3.y = t1b.y * v9;
        v3.z = t1b.z * v9;
    }
    const Vector3& p0 = _controlPoint[0];
    Vector3 v4;
    v4.x = iu3 * p0.x;
    v4.y = iu3 * p0.y;
    v4.z = iu3 * p0.z;
    Vector3 v5;
    v5.x = v4.x + v3.x;
    v5.y = v4.y + v3.y;
    v5.z = v4.z + v3.z;
    Vector3 v6;
    v6.x = v5.x + v2.x;
    v6.y = v5.y + v2.y;
    v6.z = v5.z + v2.z;
    Vector3 newloc;
    newloc.x = v6.x + v1.x;
    newloc.y = v6.y + v1.y;
    newloc.z = v6.z + v1.z;
    Vector3 oldloc = _node->GetLocation();
    _node->SetLocation(newloc);
    g_swamp->GetRegionManager().CheckForRegionCrossings(_node, oldloc, newloc, false);
    {
        Vector3 v7;
        v7.x = newloc.x - oldloc.x;
        v7.y = newloc.y - oldloc.y;
        v7.z = newloc.z - oldloc.z;
        Vector3 v8;
        v8.x = v7.x + _vincecam->GetLocation().x;
        v8.y = v7.y + _vincecam->GetLocation().y;
        v8.z = v7.z + _vincecam->GetLocation().z;
        _vincecam->SetLocation(v8);
    }
}

// FUNCTION: USA 0x00028CE3
// NAME: proto-pdb:default.pdb
template <class T> D3DVertexBuffer* SwampRenderer::CreateVertexBuffer(const T* verts, unsigned int num) const
{
    unsigned int size = num * sizeof(T);
    D3DVertexBuffer* vb = D3DDevice_CreateVertexBuffer2(size);
    long hr = vb ? 0 : 0x8007000E;
    if (hr < 0) {
        char buff[0x80];
        D3DXGetErrorStringA(hr, buff, sizeof(buff));
    }
    unsigned char* p = D3DVertexBuffer_Lock2(vb, 0x30);
    memcpy(p, verts, size);
    return vb;
}
template D3DVertexBuffer* SwampRenderer::CreateVertexBuffer<WindyBits::Floater>(const WindyBits::Floater*,
    unsigned int) const;

// FUNCTION: USA 0x00029271
// NAME: proto-pdb:default.pdb
void HannahStartBattleRegionMain::EnteringRegion(SwampSceneNode* node)
{
    if (node == pManager->GetVince())
        RegisterFrameTick();
}

// FUNCTION: USA 0x00029288
// NAME: proto-pdb:default.pdb
WindyBits::~WindyBits()
{
    RELEASE(_vertexBuffer);
}

// FUNCTION: USA 0x00029B3D
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 99.14, +0x1B: stack layout only; crapola/view slots swapped, temp pool order permuted; cause: stack layout
// 8.4 T7.c1+c7 (0 att, ~37 probes, normdiff 14+): decl placement (i/j/k, all PDB-order at top) gives identical code
void WindyBits::Render(const Matrix& m) const
{
    if (GetRenderingSetting(Alpha)) {
        Vector3 camPos = g_swamp->GetCamera()->GetWorldPosition();
        SwampRenderer& renderer = g_swamp->GetRenderer();
        InitShaders();
        renderer.SetStreamSource(_vertexBuffer, sizeof(Floater));
        Matrix crapola;
        Matrix view;
        D3DDevice_GetTransform(D3DTS_VIEW, (_D3DMATRIX*)&view);
        Matrix proj;
        renderer.GetProjectionTransform(proj);
        Vector4 offset;
        // !FAKE: inliner; hand form of the inline Vector4(float, float, float) ctor; Matrix keeps no ctor (an empty Vector4() un-inlines it)
        // Stands in for: Vector4 offset(0.0f, 0.0f, fmod(g_swamp->GetInput().GetGameTimeAccurate() * 1.5, 1.0));
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = fmod(g_swamp->GetInput().GetGameTimeAccurate() * 1.5, 1.0);
        crapola.Translation(offset);
        // retail: register 0 biased by 96 (the XDK inline SetVertexShaderConstant form)
        D3DDevice_SetVertexShaderConstant4(0 + 96, &crapola);
        // !FAKE: inliner; hand form of the retail-inlined Matrix product by value: stand-in v0 for its result; the PDB records only viewproj
        Matrix v0;
        view.Multiply(proj, v0);
        Matrix viewproj = v0;
        D3DDevice_SetVertexShaderConstant4(4 + 96, &viewproj);
        // !FAKE: c2 x87 scheduling; stand-in local for the reciprocal scale; no PDB local
        float v1 = 1.0f / renderer.GetProjectionScaleFactor();
        Vector4 params;
        params.Set(-0.4f * v1, 1.0f, v1 * -3.2f, 8.0f);
        D3DDevice_SetVertexShaderConstant1(9 + 96, &params);
        // !FAKE: inliner; hand form of the XDK inline D3DDevice_SetRenderState bodies; retail encodings, constant-folded
        D3D__DirtyFlags |= 0x900;
        D3D__RenderState[0x76] = 1;
        D3DDevice_SetRenderState_Simple(0x4035C, 0);
        renderer.SetTexture(3, g_swamp->GetTextureManager().GetCircleTexture());
        D3DDevice_SetRenderState_Simple(0x40304, 1);
        D3DDevice_SetRenderState_Simple(0x40344, 0x302);
        D3DDevice_SetRenderState_Simple(0x40348, 0x303);
        camPos *= 0.4f;
        camPos += Vector3(100.0f, 100.0f, 100.0f);
        // !FAKE: c2 float conversion; stand-in locals for the cvttss2si operands; no PDB local
        float v4 = camPos.z, v3 = camPos.y, v2 = camPos.x;
        Vector3 camPosUnit((float)_mm_cvtt_ss2si(_mm_load_ss(&v2)), (float)_mm_cvtt_ss2si(_mm_load_ss(&v3)),
                           (float)_mm_cvtt_ss2si(_mm_load_ss(&v4)));
        camPosUnit -= Vector3(100.0f, 100.0f, 100.0f);
        camPosUnit *= 2.5f;
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                for (int k = -1; k <= 1; k++) {
                    offset.Set(i * 2.5f + camPosUnit.x, j * 2.5f + camPosUnit.y, k * 2.5f + camPosUnit.z, 2.5f);
                    D3DDevice_SetVertexShaderConstant1(8 + 96, &offset);
                    D3DDevice_DrawVertices(D3DPT_POINTLIST, 0, _numBits);
                }
            }
        }
        renderer.SetEmptyTexture(3);
        D3DDevice_SetRenderState_Simple(0x40304, 0);
        D3DDevice_SetRenderState_Simple(0x4035C, 1);
        D3D__DirtyFlags |= 0x900;
        D3D__RenderState[0x76] = 0;
        renderer.SetStreamSource(0, 0);
    }
}
#endif

// FUNCTION: USA 0x000292A6
// NAME: proto-pdb:default.pdb
template ResourceHandle<VertexShaderResource>::~ResourceHandle();

// FUNCTION: USA 0x00029448
// PROTOTYPE: PREVIEW 0x00418205 identical
// NAME: proto-pdb:default.pdb
void HannahMain::SetCrapTimer()
{
    _minCrapTime = gSettings.GetParamFloat(format("HANNAH_DEBRIS_FREQUENCY_%d_MIN", _attackLevel), 0.0f);
    _maxCrapTime = gSettings.GetParamFloat(format("HANNAH_DEBRIS_FREQUENCY_%d_MAX", _attackLevel), 2.0f);
    RegisterTimerEvent(TIMER_LAUNCHCRAP, BeepLib::RandomFloat(_minCrapTime, _maxCrapTime), false);
}

// FUNCTION: USA 0x00029821
// PROTOTYPE: PREVIEW 0x004185DE identical
// NAME: proto-pdb:default.pdb
void HannahMain::AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone)
{
    if (_state == 4 && value > 0.0f) {
        {
            // !FAKE: inliner; stand-in locals, hand form of the inlined SwampSceneNode::SetVisible(false, false); COMDAT clash:
            // its in-class body emits a COMDAT named like CrawdadJimmys' matched row 0x00019DA1
            SwampString v0("lighthouse");
            Critter* p = pManager->Find(v0);
            p->SetOption(2, true, false); // proto-pdb:default.pdb SwampSceneNode::DontDraw
        }
        GetCritter()->ReturnToHome();
        AnimCam::SwitchTo("camera_vinceBlowback", 0.0f, false, 0.0f);
        pManager->GetVince()->PopScript();
        pManager->GetVince()->SetScript("vinceblowback");
    }
}

// FUNCTION: USA 0x000298F3
// PROTOTYPE: PREVIEW 0x004186B0 identical
// NAME: proto-pdb:default.pdb
void HannahStartBattleRegionMain::FrameTick()
{
    // !FAKE: c1xx front end; stand-in local; ends the string temporary before the test (not a PDB local)
    Critter* tmp = pManager->Find("hannah");
    if (tmp) {
        if (pManager->GetVince()->IsOnFloor()) {
            tmp->GetScript()->Message(this, 0x17, 0); // proto-pdb:default.pdb HannahMain::MESSAGE_BATTLEON
            UnRegisterFrameTick();
        }
    } else {
        UnRegisterFrameTick();
    }
}

// FUNCTION: USA 0x0002995A
// PROTOTYPE: PREVIEW 0x00418717 identical
// NAME: proto-pdb:default.pdb
void HannahStartBattleRegionMain::LeavingRegion(SwampSceneNode* node)
{
    if (node == pManager->GetVince()) {
        // !FAKE: c1xx front end; stand-in local; ends the string temporary before the test (not a PDB local)
        Critter* tmp = pManager->Find("hannah");
        if (tmp)
            tmp->GetScript()->Message(this, 0x18, 0); // proto-pdb:default.pdb HannahMain::MESSAGE_BATTLEOFF
        UnRegisterFrameTick();
    }
}

// FUNCTION: USA 0x00029AF2
// PROTOTYPE: PREVIEW 0x004188AF identical
// NAME: proto-pdb:default.pdb
void Critter::SetSpecies(SwampString s)
{
    _species = s;
}

// FUNCTION: USA 0x00029B16
// PROTOTYPE: PREVIEW 0x004188D3 identical
// NAME: proto-pdb:default.pdb
SwampScript* VinceBlowBack::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("HurricaneHanna\\Hannah.cpp", 31) VinceBlowBack(node);
}

// FUNCTION: USA 0x0002A0A1
// NAME: proto-pdb:default.pdb
// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1HannahMain@@UAE@XZ because this unit defines
// the ctor (not matched); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_HannahMain_dtor(HannahMain* p)
{
    p->HannahMain::~HannahMain();
}

// ?EnteringRegion@FireRegionMain 0x00029271 unmatched, no draft; fold-name wall: FireRegionMain is FireRegion.obj's;
// this unit's copy is HannahStartBattleRegionMain::EnteringRegion (not pinned); match_one `not defined in Hannah.obj`.
// Lift: pin/rename the row to ?EnteringRegion@HannahStartBattleRegionMain@@UAEXPAVSwampSceneNode@@@Z.
// 7.1 T9.c1: still `not defined in Hannah.obj` (pin 0x17 fold-alias, sole name FireRegionMain); va_dis vt 0x001CC718
// slot +0x38 = 0x00029271; PDB proc HannahStartBattleRegionMain::EnteringRegion exists (stream 232). Need: that name
// pinned last at 0x00029271 (C0199) + re-cut.
// 7.2 T7.c4: pin sized 0x17 landed; HannahStartBattleRegionMain::EnteringRegion drafted at 0x00029271 above.

// FUNCTION: USA 0x0002A0FC
// PROTOTYPE: PREVIEW 0x00418EB9 identical
// NAME: proto-pdb:default.pdb
SwampScript* HannahMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\bayou\\hurricanehanna\\Hannah.h", 48) HannahMain(node);
}

// FUNCTION: USA 0x0002A123
// PROTOTYPE: PREVIEW 0x00418EE0 identical
// NAME: proto-pdb:default.pdb
void HannahMain::TossCrap()
{
    if (!_battleOn)
        return;
    Vince* vince = pManager->GetVince();
    Vector3 startloc;
    Quaternion rot;
    GetCritter()->GetBoneOrientation("mouth", rot, startloc);
    startloc += GetCritter()->GetWorldPosition();
    Vector3 vinceloc = vince->GetWorldPosition();
    SwampString name = _debrisNames.Fetch();
    // !FAKE: c2 register allocation; stand-in locals assigned in the call args (C0245); retail loads the model manager
    // and GetZone's this before the c_str spill, then pManager into esi (match_one 99.25 -> 100.0)
    CritterManager* v7;
    const char* v4;
    ModelManager* v5;
    SwampSceneNode* v6;
    Critter* crap = (v7 = pManager)->Create("", "HannahDebris", (v4 = name.c_str()), (v5 = &g_swamp->GetModelManager())->Load(name + "_base"),
                                     startloc, GetCritter()->GetFacing(), (v6 = GetNode())->GetZone());
    crap->SetSpecies(name);
    Vector3 vel = crap->GetVelocityToTarget(startloc, vinceloc, crap->GetGravity(), gSettings.GetHannahDebrisLobFactor());
    // !FAKE: inliner; ref-bound temporary; the inlined x-z length's operand
    Vector3& d = Vector3();
    d.x = vinceloc.x - startloc.x;
    d.z = vinceloc.z - startloc.z;
    // !FAKE: inliner; stand-in local; hand form of the inlined x-z length
    float v0 = d.z * d.z + d.x * d.x;
    float dist = FastReciprocalSquareRoot(v0) * v0;
    d = vel;
    v0 = d.z * d.z + d.x * d.x;
    float crapspeed = FastReciprocalSquareRoot(v0) * v0;
    float v1 = dist / crapspeed; // !FAKE: inliner; stand-in local; hand form of the inlined Vector3 * float
    Vector3 vincevel = vince->GetVelocity();
    vincevel.y = 0.0f;
    vinceloc += Vector3(vincevel.x * v1, vincevel.y * v1, vincevel.z * v1);
    Vector3 destloc;
    {
        // !FAKE: inliner; ref-bound temporaries; hand form of the inlined (vinceloc - startloc) * 0.5f + startloc
        const Vector3& d = Vector3(vinceloc.x - startloc.x, vinceloc.y - startloc.y, vinceloc.z - startloc.z);
        const Vector3& v2 = Vector3(d.x * 0.5f, d.y * 0.5f, d.z * 0.5f);
        destloc = Vector3(v2.x + startloc.x, v2.y + startloc.y, v2.z + startloc.z);
    }
    vel = crap->GetVelocityToTarget(startloc, destloc, crap->GetGravity(), gSettings.GetHannahDebrisLobFactor());
    float v3 = (_attackLevel - 1) * 0.062831856f; // !FAKE: c2 register allocation; stand-in local; one angle value
    {
        Vector3 diff;
        Quaternion(Vector3(0.0f, 1.0f, 0.0f), BeepLib::RandomFloat(-v3, v3)).Apply(vel, diff);
        vel = diff;
    }
    crapspeed = gSettings.GetParamFloat(format("HANNAH_DEBRIS_SPEED_%d", _attackLevel), 1.0f);
    crap->SetVelocity(Vector3(vel.x * crapspeed, vel.y * crapspeed, vel.z * crapspeed));
    SoundManager::PlaySound("hurrspit", 0x20, GetNode(), true, 0.0f, 0.0f);
}

// pinned _IDLE_MIN_TIME 0x001CC70C, _IDLE_MAX_TIME 0x001CC710 (D162, 8.3 T10)
static const float IDLE_MIN_TIME = 4.0f; // proto-pdb:default.pdb S_LDATA32 IDLE_MIN_TIME
static const float IDLE_MAX_TIME = 10.0f; // proto-pdb:default.pdb S_LDATA32 IDLE_MAX_TIME

// FUNCTION: USA 0x0002A4ED
// NAME: proto-pdb:default.pdb
void HannahMain::SetState(int state)
{
    if (_tickSound) {
        _tickSound->Invalidate();
        _tickSound = 0;
    }
    switch (state) {
    case STATE_IDLE:
        UnregisterTimerEvent(TIMER_LAUNCHCRAP);
        RegisterTimerEvent(TIMER_LAUNCHCRAP, 2.0f, false);
        GetCritter()->TransitionAnimation(_multiAnimIdle, 0.2f, false, false);
        RegisterTimerEvent(TIMER_IDLEUPDATE, BeepLib::RandomFloat(IDLE_MIN_TIME, IDLE_MAX_TIME), false);
        RegisterFrameTick();
        break;
    case STATE_TAUNT:
        GetCritter()->StartAnimation(_animTaunt, false, false);
        break;
    case STATE_TIMER:
        UnregisterTimerEvent(TIMER_LAUNCHCRAP);
        AnimCam::SwitchTo("camera_vinceFry", 0.0f, false, 0.0f);
        GetCritter()->StartAnimation(_multiAnimBlowBack, false, false);
        RegisterTimerEvent(TIMER_TICKSOUND, gSettings._hannahWindmillTimer[_attackLevel - 1] - 5.0f, false);
        RegisterTimerEvent(TIMER_TIMESUP, gSettings._hannahWindmillTimer[_attackLevel - 1], false);
        pManager->GetVince()->PopScript();
        pManager->GetVince()->SetScript("");
        _distToScoot = 3.0f;
        {
            // !FAKE: inliner; stand-in locals; hand form of the inlined SwampSceneNode::SetVisible(true, false) (as AnimationTrigger)
            SwampString v1("lighthouse");
            Critter* v2 = pManager->Find(v1);
            v2->SetOption(2, false, false); // proto-pdb:default.pdb SwampSceneNode::DontDraw
        }
        RegisterFrameTick();
        break;
    case STATE_DAMAGE:
    case STATE_DEATH:
        RemoveTimerEvents();
        pManager->GetVince()->_inputEnabled = false;
        GetCritter()->StartAnimation(_animDamage, false, false);
        break;
    case STATE_BLOW: {
        pManager->GetVince()->SetScript("");
        pManager->NotifyMatchingCritters("fan", this, 0x14, 0);
        _fanCount = 0;
        _loopSound->SetVolume(1.0f);
        GetCritter()->StartAnimation(_animAttack[_attackLevel], false, false);
        // !FAKE: c2 scheduling; stand-in local p and pointer to the format result; retail reads _node before Random (C0538)
        // Stands in for: SoundManager::PlaySound(format("hurrwind%02d", BeepLib::Random() % 4 + 1), 0x20, GetNode(), true, 0.0f, 0.0f);
        SwampSceneNode* p = GetNode();
        const SwampString* v0;
        SoundManager::PlaySound(*(v0 = &(const SwampString&)format("hurrwind%02d", BeepLib::Random() % 4 + 1)), 0x20, p, true, 0.0f, 0.0f);
        RegisterFrameTick();
        break;
    }
    }
    _state = state;
}

// FUNCTION: USA 0x0002A7C6
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 88.58, bytes mismatch +0x14 (7.4 T20.c3): this in esi as retail, but a zero register ebx (retail none)
// was 72.14 (7.4 T19.c4, 10 att): stack 0x68 and TIMER/BLOW blocks as retail; this in ebx; with a zero register edi (retail esi, no zero register); STATE_IDLE operator- stays out of line (retail inlines both uses)
// need: a form that inlines the IDLE vince-minus-node subtraction (z-first into diff) and frees edi; stop pack: docs/evidence/gen7/stop_packs_7.4/packs.py 0002A7C6 (C0053)
// 7.4 T20 M17 opus: IDLE pointer locals + diff = Vector3(..): probe first diff +0x12 -> +0x3 (frame 0x5C), 0 runs, best 72.14; 7.4 T20 M17 opus: same + TIMER/BLOW const Vector3* p (TIMER p->x * elapsed): probe first diff +0x12 -> +0x3 (frame 0x74), 0 runs, best 72.14; 7.4 T20 M17 fable: IDLE pointer locals + diff.Set(..): probe first diff +0x12 -> +0x3 (frame 0x5C), 0 runs, best 72.14; 7.4 T20 M17 fable: same + TIMER critter local v3/pointer p, BLOW pointer p: probe first diff +0x12 -> +0x14, 1 runs, best 88.58 (kept; D157 operator- still used by TIMER); 7.4 T20 M17 both: fable IDLE + opus TIMER/BLOW: probe first diff +0x12 -> +0x14, 1 runs, best 86.43
// !FAKE: inliner; unit-local free inline Vector3 operator (D157); ?FrameTick@HannahMain 0x0002A7C6 guarded, no row at 100
inline Vector3 operator-(const Vector3& a, const Vector3& b)
{
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

void HannahMain::FrameTick()
{
    float elapsed = g_swamp->GetInput().GetElapsedTime();
    unsigned int alpha;
    if (_fanCount == 3) {
        int a = (int)((int)_gary->GetRenderingSetting(SwampSceneNode::Alpha) - elapsed * 255.0f);
        alpha = a < 0 ? 0 : a;
    } else {
        alpha = (unsigned int)(_gary->GetRenderingSetting(SwampSceneNode::Alpha) + elapsed * 255.0f);
        if (alpha > 255)
            alpha = 255;
    }
    _gary->SetRenderingSetting(SwampSceneNode::Alpha, alpha, true);

    Vector3 diff;
    switch (_state) {
    case STATE_IDLE: {
        // !FAKE: inliner; neutral stand-in and pointer locals, hand form of retail's inlined Vector3 difference; match_one 72.14 -> 88.58 (with the TIMER/BLOW pointer forms)
        // Stands in for: diff = pManager->GetVince()->GetWorldPosition() - GetCritter()->GetWorldPosition();
        Vince* v0 = pManager->GetVince();
        const Vector3* v1 = &GetCritter()->GetWorldPosition();
        const Vector3* v2 = &v0->GetWorldPosition();
        diff.Set(v2->x - v1->x, v2->y - v1->y, v2->z - v1->z);
        diff.y = GetCritter()->GetFacing().y;
        GetCritter()->SetFacing(diff);
        break;
    }
    case STATE_TIMER:
        if (_distToScoot > 0.0f) {
            _distToScoot -= elapsed;
            if (_distToScoot <= 0.0f) {
                _distToScoot = 0.0f;
                AnimCam::Return(0.0f);
                pManager->GetVince()->PopScript();
                GetCritter()->TransitionAnimation(_multiAnimIdle._animQueue.Fetch(), 0.2f, true, false);
            } else {
                // !FAKE: inliner; hand form of the Vector3 scaling (neutral critter local, pointer to the GetFacing result); match_one 66.81 -> 72.14 (ref form), 72.14 -> 88.58 (this form)
                // Stands in for: diff = GetCritter()->GetFacing() * elapsed; (no operator* in the PDB)
                Critter* v3 = GetCritter();
                const Vector3* p = &v3->GetFacing();
                diff.x = elapsed * p->x;
                diff.y = elapsed * p->y;
                diff.z = elapsed * p->z;
                v3->SetWorldPosition(v3->GetWorldPosition() - diff);
            }
        }
        break;
    case STATE_BLOW:
    {
        // !FAKE: inliner; hand form of the Vector3 scaling (pointer to the GetFacing result); match_one 66.81 -> 72.14 (ref form), 72.14 -> 88.58 (this form)
        // Stands in for: diff = GetCritter()->GetFacing() * 3.0f; (no operator* in the PDB)
        const Vector3* p = &GetCritter()->GetFacing();
        diff.x = p->x * 3.0f;
        diff.y = p->y * 3.0f;
        diff.z = p->z * 3.0f;
    }
        pManager->GetVince()->_pushVel = diff;
        break;
    default:
        UnRegisterFrameTick();
        break;
    }
}
#endif

// FUNCTION: USA 0x0002A9F6
// NAME: proto-pdb:default.pdb
void HannahMain::TimerEvent(unsigned int id)
{
    switch (id) {
    case TIMER_LAUNCHCRAP:
        TossCrap();
        SetCrapTimer();
        break;
    case TIMER_TICKSOUND:
        _tickSound = SoundManager::CreateSound("timertik", 5, GetNode(), true);
        break;
    case TIMER_TIMESUP: {
        SwampScript* script = pManager->GetVince()->GetScript();
        if (script) {
            if (script->GetName().compare("vinceswing") == 0) {
                pManager->GetVince()->PopScript();
                script = pManager->GetVince()->GetScript();
            }
        } else {
            // !FAKE: c2 block layout; duplicated statement; 97.48 -> 100
            RegisterTimerEvent(TIMER_TIMESUP, 1.0f, false);
            break;
        }
        if (script && script->GetName().compare("vincemain") == 0)
            SetState(STATE_BLOW);
        else
            RegisterTimerEvent(TIMER_TIMESUP, 1.0f, false);
        break;
    }
    case TIMER_IDLEUPDATE:
        if (_state == STATE_IDLE) {
            GetCritter()->TransitionAnimation(_multiAnimIdle, 0.1f, false, false);
            RegisterTimerEvent(TIMER_IDLEUPDATE, BeepLib::RandomFloat(IDLE_MIN_TIME, IDLE_MAX_TIME), false);
        }
        break;
    }
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x0002B25A
// NAME: proto-pdb:default.pdb
HannahMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("HannahMain", creationFunc);
}

// FUNCTION: USA 0x0002B296
// NAME: proto-pdb:default.pdb
VinceBlowBack::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceBlowBack", creationFunc);
}
