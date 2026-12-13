#include "../../../../include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

struct AABox;      // NAME: proto-pdb:default.pdb

float FastReciprocalSquareRoot(float); // NAME: proto-pdb:default.pdb

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Vector4 { // NAME: proto-pdb:default.pdb
    // !FAKE: c1xx front end; ctors dropped; an inline Vector4() keeps Matrix() out of line (vector ctor iterator)

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Vector4, 0x10);

struct Matrix { // NAME: proto-pdb:default.pdb
    Matrix() {}
    Vector4& operator[](int i) { return row[i]; }

    Vector4 row[4];                    // 0x00
};
DECOMP_SIZE_ASSERT(Matrix, 0x40);

struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion() {}
    Quaternion(float x, float y, float z, float w_)
    {
        v.x = x;
        v.y = y;
        v.z = z;
        w = w_;
    }
    void Apply(const Vector3&, Vector3&) const;
    void Matrix(::Matrix&) const;

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

extern "C" void __stdcall D3DDevice_SetVertexShader(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetVertexShader

class AnimationControl { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
};

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { _RefCount--; }
    void AddRef() { _RefCount++; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};
class VertexShaderResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle& h);
    T* Ptr() { return _Resource; }

    T* _Resource;                      // 0x00
};

struct Vector2 { // NAME: proto-pdb:default.pdb
    float u;                           // 0x00
    float v;                           // 0x04
};

class Sprite { // NAME: proto-pdb:default.pdb
public:
    Sprite();
    void SetTexture(const SwampString& filename);
    void SetLocation(float x, float y) { _loc.u = x; _loc.v = y; }
    void SetScale(float s) { _scale.u = _scale.v = s; }

    Vector2 _loc;                      // 0x00
    int _w;                            // 0x08
    int _h;                            // 0x0C
    Vector2 _scale;                    // 0x10
    ResourceHandle<TextureResource> _texture; // 0x18
    char field_1C[0x4C - 0x1C];        // 0x1C
};
DECOMP_SIZE_ASSERT(Sprite, 0x4C);

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};
class TextureManager : public ResourceManager<TextureResource> { // NAME: proto-pdb:default.pdb
};

class SwampRenderer { // NAME: proto-pdb:default.pdb
public:
    long SetVertexShader(unsigned long handle);

    char field_0[0x2C];                // 0x00
    int _screenWidth;                  // 0x2C
    int _screenHeight;                 // 0x30
    char field_34[0x4C - 0x34];        // 0x34
    ResourceHandle<VertexShaderResource> _CurrentVertexShader; // 0x4C
    const void* _CurrentVertexDeclaration; // 0x50
    char field_54[0x38C - 0x54];       // 0x54
};
DECOMP_SIZE_ASSERT(SwampRenderer, 0x38C);

class Swamp { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x8];                 // 0x00
    TextureManager& GetTextureManager() const { return *_textureManager; }

    SwampRenderer* _renderer;          // 0x08
    char field_C[0x38 - 0xC];          // 0x0C
    TextureManager* _textureManager;   // 0x38
    char field_3C[0x68 - 0x3C];        // 0x3C
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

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

    char field_4[0xA0];                // 0x04
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

// FUNCTION: USA 0x000576B9
// PROTOTYPE: PREVIEW 0x00443F34 identical
// NAME: proto-pdb:default.pdb
class SwampCamera : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual void UpdateAnimation(unsigned int);
    char field_A4[0xC0 - 0xA4];        // 0xA4
    ResourceHandle<AnimationControl> _currentPath; // 0xC0
    char field_C4[0x10C - 0xC4];       // 0xC4
};
DECOMP_SIZE_ASSERT(SwampCamera, 0x10C);

class GameCam : public SwampCamera { // NAME: proto-pdb:default.pdb
public:
    GameCam();

    char field_10C[0x11C - 0x10C];     // 0x10C
};
DECOMP_SIZE_ASSERT(GameCam, 0x11C);

class AirplaneCam : public GameCam { // NAME: proto-pdb:default.pdb
public:
    virtual ::Matrix GetViewMatrix() const;

    char field_11C[0x138 - 0x11C];     // 0x11C
};
DECOMP_SIZE_ASSERT(AirplaneCam, 0x138);

class UINode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    UINode();
    void SetOffscreenLoc(const Vector3& loc);
    virtual void Update();                                         // vtable+0x1C (retail UAEXXZ)

    char field_A4[0xD4 - 0xA4];        // 0xA4
};
DECOMP_SIZE_ASSERT(UINode, 0xD4);

// FUNCTION: USA 0x000578F3
// NAME: proto-pdb:default.pdb
// ??_GOverheatUI: compiler-generated with the vtable OverheatUI's ctor emits (C0024; 7.4 T19.c2)
// FUNCTION: USA 0x0005790F
// PROTOTYPE: PREVIEW 0x00444195 identical
// NAME: proto-pdb:default.pdb
class OverheatUI : public UINode { // NAME: proto-pdb:default.pdb
public:
    OverheatUI();
    virtual void Render(const Matrix&) const;                      // vtable+0x20 (retail UBEXABUMatrix)
    void SetOverheatIndicator(bool o) { _overheat = o; }
    void SetHeatIndicator(float hl) { _heatLevel = hl; }

    bool _overheat;                    // 0xD4
    float _heatLevel;                  // 0xD8
    Sprite _iconMask;                  // 0xDC
    Sprite _icon;                      // 0x128
};
DECOMP_SIZE_ASSERT(OverheatUI, 0x174);

// FUNCTION: USA 0x00057807
// NAME: proto-pdb:default.pdb
class ShootingUI : public UINode { // NAME: proto-pdb:default.pdb
public:
    ShootingUI();
    void SetAimPosition(float x, float y) { _x = x; _y = y; }

    float _x;                          // 0xD4
    float _y;                          // 0xD8
    ResourceHandle<TextureResource> _tex; // 0xDC
};
DECOMP_SIZE_ASSERT(ShootingUI, 0xE0);

class ShootingCam : public GameCam { // NAME: proto-pdb:default.pdb
public:
    ShootingCam();
    virtual ~ShootingCam();
    virtual void Invalidate();
    virtual void Update();
    void AimCenter();
    void SetOverheatIndicator(bool o);
    void SetHeatIndicator(float hl);

    float _x;                          // 0x11C
    float _y;                          // 0x120
    float _vx;                         // 0x124
    float _vy;                         // 0x128
    float _moveMultiplier;             // 0x12C
    float _maxVelocity;                // 0x130
    Vector3 _aimVect;                  // 0x134
    ShootingUI* _ui;                   // 0x140
    OverheatUI* _heatUI;               // 0x144
};
DECOMP_SIZE_ASSERT(ShootingCam, 0x148);

// FUNCTION: USA 0x00056FA0
// PROTOTYPE: PREVIEW 0x00443915 identical
// NAME: proto-pdb:default.pdb
void ShootingCam::Invalidate()
{
    if (_ui) {
        _ui->Invalidate();
        _ui = 0;
    }
    if (_heatUI) {
        _heatUI->Invalidate();
        _heatUI = 0;
    }
    GameCam::Invalidate();
}

// FUNCTION: USA 0x00056FD5
// PROTOTYPE: PREVIEW 0x0044394A identical
// NAME: proto-pdb:default.pdb
void ShootingCam::SetOverheatIndicator(bool o)
{
    if (_heatUI)
        _heatUI->SetOverheatIndicator(o);
}

// FUNCTION: USA 0x00056FEC
// PROTOTYPE: PREVIEW 0x00443961 identical
// NAME: proto-pdb:default.pdb
void ShootingCam::SetHeatIndicator(float hl)
{
    if (_heatUI)
        _heatUI->SetHeatIndicator(hl);
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1SwampCamera@@UAE@XZ in this unit (no matched
// function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_SwampCamera_dtor(SwampCamera* p)
{
    p->SwampCamera::~SwampCamera();
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1OverheatUI@@UAE@XZ in this unit (no matched
// function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_OverheatUI_dtor(OverheatUI* p)
{
    p->OverheatUI::~OverheatUI();
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1ShootingUI@@UAE@XZ in this unit (no matched
// function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_ShootingUI_dtor(ShootingUI* p)
{
    p->ShootingUI::~ShootingUI();
}

// FUNCTION: USA 0x00057200
// PROTOTYPE: PREVIEW 0x00443B47 identical
// NAME: proto-pdb:default.pdb
void ShootingCam::AimCenter()
{
    SwampRenderer* renderer = g_swamp->_renderer;
    _x = renderer->_screenWidth * 0.5f;
    _y = renderer->_screenHeight * 0.5f;
    if (_ui)
        _ui->SetAimPosition(_x, _y);
}

template <class T> ResourceHandle<T>& ResourceHandle<T>::operator=(const ResourceHandle& h)
{
    if (_Resource)
        _Resource->SubRef();
    _Resource = h._Resource;
    if (_Resource)
        _Resource->AddRef();
    return *this;
}

// FUNCTION: USA 0x00057242
// PROTOTYPE: PREVIEW 0x00443B89 identical
// NAME: proto-pdb:default.pdb
long SwampRenderer::SetVertexShader(unsigned long handle)
{
    _CurrentVertexShader = ResourceHandle<VertexShaderResource>();
    _CurrentVertexDeclaration = 0;
    D3DDevice_SetVertexShader(handle);
    return 0;
}

// FUNCTION: USA 0x000573CD
// PROTOTYPE: PREVIEW 0x00505256 identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 97.73, bytes mismatch (return copy: lea esi before mov eax,[ebp+8]; 14 drafts)
Matrix AirplaneCam::GetViewMatrix() const
{
    Matrix matView;
    Quaternion q = GetWorldRotation();
    Vector3 row3;
    // !FAKE: inliner; hand form of the by-value Quaternion::Inverse and Norm; /O1 keeps them out of line (C0125)
    float tmp = FastReciprocalSquareRoot(q.v.x * q.v.x + q.w * q.w + q.v.y * q.v.y + q.v.z * q.v.z);
    Quaternion qinv(-(q.v.x * tmp), -(q.v.y * tmp), -(q.v.z * tmp), q.w * tmp);
    qinv.Matrix(matView);
    // !FAKE: inliner; hand form of the by-value Quaternion::Apply; /O1 keeps it out of line (C0191)
    {
        const Vector3* p = &GetWorldPosition();
        Vector3 v0;
        qinv.Apply(*p, v0);
        row3 = v0;
    }
    {
        // !FAKE: inliner; hand form of the Vector4 ctor (dropped above); no before/after recorded
        Vector4 v1;
        v1.x = -row3.x;
        v1.y = -row3.y;
        v1.z = -row3.z;
        v1.w = 1.0f;
        matView[3] = v1;
    }
    return matView;
}
#endif

// FUNCTION: USA 0x000576F5
// PROTOTYPE: PREVIEW 0x00443F70 identical
// NAME: proto-pdb:default.pdb
ShootingCam::ShootingCam()
    : _x(0.0f), _y(0.0f), _vx(0.0f), _vy(0.0f), _moveMultiplier(100.0f), _maxVelocity(800.0f),
      _aimVect(0.0f, 0.0f, 1.0f), _ui(0), _heatUI(0)
{
}

// FUNCTION: USA 0x0005775D
// PROTOTYPE: PREVIEW 0x00443FE3 identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match; its ??_GShootingUI 54.55 (ours inlines the implicit ~ShootingUI, retail calls ??1ShootingUI 0x00057807); a user-declared dtor makes ??_G match but adds a vptr store to ??1 (75.8)
// need: ??_GShootingUI calling the implicit ??1ShootingUI out of line (relink overlap at 0x00057807); Render 0x0005726C is named now (T19.c2 screen)
ShootingUI::ShootingUI() : _x(0.0f), _y(0.0f)
{
    SetOffscreenLoc(Vector3(0.0f, 0.0f, 0.0f));
    _tex = g_swamp->GetTextureManager().Load("TargetingCrosshairs");
}
#endif

// FUNCTION: USA 0x00057819
// PROTOTYPE: PREVIEW 0x0044409F identical
// NAME: proto-pdb:default.pdb
OverheatUI::OverheatUI() : _overheat(false), _heatLevel(0.0f)
{
    SetOffscreenLoc(Vector3(0.0f, 0.0f, 0.0f));
    _icon.SetTexture("needlehat_iconmeter");
    _icon.SetLocation(500.0f, 320.0f);
    _icon.SetScale(1.75f);
    _iconMask.SetTexture("needlehat_icon");
    _iconMask.SetLocation(500.0f, 320.0f);
    _iconMask.SetScale(1.75f);
}
