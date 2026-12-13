#include "../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* _Ptr);
    ~basic_string() { _Tidy(true); }
    int compare(const E* _Ptr) const;

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    unsigned int _pad00[0x1C / 4];
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

namespace BeepLib { // NAME: proto-pdb:default.pdb
SwampString AddExtension(const SwampString& s, const SwampString& ext); // NAME: proto-pdb:default.pdb
}

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle&);

    T* _Resource;                      // 0x00
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString&);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetElapsedTime() const { return _elapsed; }

    float _elapsed;                    // 0x00
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x4];                         // 0x00
    SwampInput* _input;                        // 0x04
    char field_8[0x18 - 0x8];                  // 0x08
    AnimationManager* _animationManager;       // 0x18
    char field_1C[0x68 - 0x1C];                // 0x1C
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampScript();                                        // vtable+0x00
    virtual bool TestActivate() const;                             // vtable+0x04
    virtual void Activate();                                       // vtable+0x08
};

struct Vector3;    // NAME: proto-pdb:default.pdb
struct Quaternion; // NAME: proto-pdb:default.pdb
struct AABox;      // NAME: proto-pdb:default.pdb
struct Matrix;     // NAME: proto-pdb:default.pdb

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

    int _Type;                         // 0x04
    SwampString _Name;                 // 0x08
    char field_24[0xA4 - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class SwampCamera : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampCamera();
    virtual Vector3 GetViewPosition() const;                       // vtable+0x24
    virtual Matrix GetViewMatrix() const;                          // vtable+0x28
    virtual const Matrix& GetProjectionMatrix() const;             // vtable+0x2C
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    ResourceHandle<AnimationControl> StartPlayback(const ResourceHandle<AnimationResource>&, bool, bool);

    char field_A4[0xC4 - 0xA4];        // 0xA4
    float _speed;                      // 0xC4
    char field_C8[0x10C - 0xC8];       // 0xC8
};
DECOMP_SIZE_ASSERT(SwampCamera, 0x10C);

class GameCam : public SwampCamera { // NAME: proto-pdb:default.pdb
public:
    GameCam();
    virtual ~GameCam() {}
    virtual void Activate();                                       // vtable+0x30
    virtual void LosingControl();                                  // vtable+0x34
    virtual Vector3 GetViewPosition() const;                       // vtable+0x24

    float _shakeFactor;                // 0x10C
    float _shakeDuration;              // 0x110
    float _shakeTimer;                 // 0x114
    bool _isCurrentCamera;             // 0x118
    bool _isAnimated;                  // 0x119

protected:
    virtual void Update();                                         // vtable+0x1C
};
DECOMP_SIZE_ASSERT(GameCam, 0x11C);

// FUNCTION: USA 0x000FDAE9
// NAME: proto-pdb:default.pdb
// ??_GAnimCam (alias ??_EAnimCam): compiler-generated with the vtable AnimCam's ctor emits
class AnimCam : public GameCam { // NAME: proto-pdb:default.pdb
public:
    AnimCam();
    virtual ~AnimCam();
    virtual void Activate();
    static void Return(float delay);
private:
    virtual void Update();
public:

    float _holdTime;                               // 0x11C
    float _delay;                                  // 0x120
    ResourceHandle<AnimationControl> _camPath;     // 0x124
private:
    static SwampString s_returnCamera;
};
DECOMP_SIZE_ASSERT(AnimCam, 0x128);

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetAnimSpeed(float);
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_A4[0x316 - 0xA4];       // 0xA4
    bool _pause;                       // 0x316 proto 0x306
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
DECOMP_SIZE_ASSERT(CritterManager, 0x2C);

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x000FDA9A
// NAME: proto-pdb:default.pdb
AnimCam::AnimCam()
    : _holdTime(0.0f), _delay(0.0f)
{
}

// FUNCTION: USA 0x000FDAC3
// NAME: proto-pdb:default.pdb
AnimCam::~AnimCam()
{
}

// FUNCTION: USA 0x000FDB05
// PROTOTYPE: PREVIEW 0x004E8961 identical
// NAME: proto-pdb:default.pdb
void AnimCam::Activate()
{
    _delay = _holdTime;
    if (_isAnimated)
    {
        SwampString name = BeepLib::AddExtension(_Name, ".campath");
        ResourceHandle<AnimationResource> path = g_swamp->_animationManager->Load(name);
        _camPath = StartPlayback(path, false, _speed < 0.0f);
    }
    if (GetScript())
        GetScript()->Activate();
}

// FUNCTION: USA 0x000FDD0F
// PROTOTYPE: PREVIEW 0x004E8B6B near-identical
// NAME: proto-pdb:default.pdb
void AnimCam::Update()
{
    GameCam::Update();
    if (_isCurrentCamera && _holdTime != 0.0f) {
        if (_delay > 0.0f) {
            _delay -= g_swamp->_input->GetElapsedTime();
            if (_delay <= 0.0f)
                _delay = 0.0f;
        }
        if (_delay <= 0.0f) {
            if (s_returnCamera.compare("vincecam") == 0) {
                // !FAKE: c2 register allocation; neutral stand-in local (no PDB local); pManager reloaded without it (match_one 94.33 -> 100.0)
                Vince* p = pManager->_vinceCache;
                p->_pause = false;
                p->SetAnimSpeed(1.0f);
            }
            if (_isAnimated)
                _camPath = StartPlayback(ResourceHandle<AnimationResource>(), false, false);
            Return(0.0f);
        }
    }
}
