#include "../../../../include/decomp.h"
#ifdef NON_MATCHING // FogZone::Render draft
// !FAKE: c2 intrinsics; file-scope pragma; the unit has no /Oi, retail inlines fsin/fcos in FogZone::Render
extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sin, cos, fabs)
#endif

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const char* s);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& r) { return assign(r, 0, (unsigned int)-1); }
    basic_string& assign(const basic_string& r, unsigned int pos, unsigned int n);
    const E* c_str() const { return _Myptr(); }
    const E* _Myptr() const { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }

protected:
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
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

struct _D3DVERTEXSHADERINPUT { // NAME: proto-pdb:default.pdb
    unsigned long StreamIndex;         // 0x00
    unsigned long Offset;              // 0x04
    unsigned long Format;              // 0x08
    unsigned char TessType;            // 0x0C
    unsigned char TessSource;          // 0x0D
};
DECOMP_SIZE_ASSERT(_D3DVERTEXSHADERINPUT, 0x10);

struct _D3DVERTEXATTRIBUTEFORMAT { // NAME: proto-pdb:default.pdb
    _D3DVERTEXSHADERINPUT Input[16];   // 0x00
};
DECOMP_SIZE_ASSERT(_D3DVERTEXATTRIBUTEFORMAT, 0x100);

void InitVAF(_D3DVERTEXATTRIBUTEFORMAT& vaf); // NAME: proto-pdb:default.pdb

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float _x, float _y, float _z) { x = _x; y = _y; z = _z; }
    void Set(float _x, float _y, float _z) { x = _x; y = _y; z = _z; }
    void Normalize();

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Vector4 { // NAME: proto-pdb:default.pdb
    Vector4() {}
    Vector4(float _x, float _y, float _z, float _w) { x = _x; y = _y; z = _z; w = _w; }
    Vector4(const Vector3& v) { x = v.x; y = v.y; z = v.z; w = 1.0f; }

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Vector4, 0x10);

struct AABox { // NAME: proto-pdb:default.pdb
    void AddPoint(const Vector3&);
    bool Empty() const;

    Vector3 low;                       // 0x00
    Vector3 high;                      // 0x0C
};
DECOMP_SIZE_ASSERT(AABox, 0x18);

struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion() {}

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);
struct Matrix { // NAME: proto-pdb:default.pdb
    Matrix() {}
    void FullInvert();
    void Apply(const Vector3& vec, Vector3& result) const;
    void Multiply(const Matrix& m, Matrix& result) const;

    Vector4 row[4];                    // 0x00
};
DECOMP_SIZE_ASSERT(Matrix, 0x40);

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { --_RefCount; }

    SwampString _Name;                 // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    const AABox& GetBounds() const;
    void LowLevelRender(bool) const;
    bool IsPointInsideBaseModel(const Vector3& p) const;
};

class PixelShaderResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class VertexShaderResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    char field_24[0x30 - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(VertexShaderResource, 0x30);

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle& h);

    T* _Resource;                      // 0x00
};
DECOMP_SIZE_ASSERT(ResourceHandle<PixelShaderResource>, 0x4);

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);

    char field_0[0x58];                // 0x00
};
DECOMP_SIZE_ASSERT(ResourceManager<PixelShaderResource>, 0x58);

class PixelShaderManager : public ResourceManager<PixelShaderResource> { // NAME: proto-pdb:default.pdb
};
DECOMP_SIZE_ASSERT(PixelShaderManager, 0x58);

class ModelManager : public ResourceManager<ModelResource> { // NAME: proto-pdb:default.pdb
};

class VertexShaderManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<VertexShaderResource> CreateShader(const SwampString& name, const _D3DVERTEXATTRIBUTEFORMAT* vaf);

    char field_0[0x58];                // 0x00
};
DECOMP_SIZE_ASSERT(VertexShaderManager, 0x58);

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    double GetSessionTimeAccurate() const { return _gameTimeInternal; }

    char field_0[0x10];                // 0x00
    double _gameTimeInternal;          // 0x10
};

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class TextureManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<TextureResource> GetGradientTexture() const { return _gradientTexture; }
    ResourceHandle<TextureResource> GetVolumeNoise() const { return _volumeNoise; }

    char field_0[0x60];                // 0x00
    ResourceHandle<TextureResource> _gradientTexture; // 0x60
    char field_64[0x68 - 0x64];        // 0x64
    ResourceHandle<TextureResource> _volumeNoise;     // 0x68
};

class SwampRenderer; // NAME: proto-pdb:default.pdb
class SwampScene;    // NAME: proto-pdb:default.pdb
class SwampCamera;   // NAME: proto-pdb:default.pdb

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }
    SwampRenderer& GetRenderer() const { return *_renderer; }
    SwampScene& GetScene() const { return *_scene; }
    ModelManager& GetModelManager() const { return *_modelManager; }
    PixelShaderManager& GetPixelShaderManager() const { return *_pixelShaderManager; }
    TextureManager& GetTextureManager() const { return *_textureManager; }
    VertexShaderManager& GetVertexShaderManager() const { return *_vertexShaderManager; }
    SwampCamera* GetCamera() const { return _currentCamera; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    SwampRenderer* _renderer;          // 0x08
    SwampScene* _scene;                // 0x0C
    char field_10[0x28 - 0x10];        // 0x10
    ModelManager* _modelManager;       // 0x28
    PixelShaderManager* _pixelShaderManager;   // 0x2C
    char field_30[0x38 - 0x30];        // 0x30
    TextureManager* _textureManager;   // 0x38
    VertexShaderManager* _vertexShaderManager; // 0x3C
    SwampCamera* _currentCamera;       // 0x40
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    const SwampString GetStringRecord(const SwampString& id, const SwampString& def) const;
    int GetIntRecord(const SwampString& id, int def) const;
    double GetFloatRecord(const SwampString& id, double def) const;

    SwampString _blockname;            // 0x00
    char field_1C[0x58 - 0x1C];        // 0x1C
};
DECOMP_SIZE_ASSERT(BeepTDF, 0x58);

extern "C" int __cdecl sscanf(const char*, const char*, ...); // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum SwampSceneNodeTypes { Effect = 0xD };
    enum NodeOptions { DontDraw = 0x2, SortedRender = 0x10 };

    SwampSceneNode(int type);
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3& pos);             // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
protected:
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C
public:
    virtual void Render(const Matrix&) const;                      // vtable+0x20
    void SetOption(unsigned int option, bool value, bool recursive);
    const Vector3& SetLocation(const Vector3&);
    const Quaternion& SetRotation(const Quaternion&);

    int _Type;                         // 0x04
    SwampString _Name;                 // 0x08
    char field_24[0x6C - 0x24];        // 0x24
    AABox _BoundingBox;                // 0x6C
    char field_84[0xA4 - 0x84];        // 0x84
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class FogZone : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    FogZone(const BeepTDF* def);
    FogZone(const ResourceHandle<ModelResource>& volume, const Vector3& color, float visibilityDistance);
    virtual ~FogZone();                                            // vtable+0x00
    virtual void Render(const Matrix&) const;                      // vtable+0x20

protected:
    void InitShaders();
    static bool IsPointInside(const Vector3& loc, const Vector3* verts, unsigned int numIndices,
                              const unsigned short* indices);

    ResourceHandle<ModelResource> _model;          // 0xA4
    Vector3 _points[8];                // 0xA8
    Vector4 _color;                    // 0x108
    unsigned long _destAlphaBlend;     // 0x118
    float _visibilityDistance;         // 0x11C
    float _noiseSpeed;                 // 0x120
    float _noiseScale;                 // 0x124
    ResourceHandle<PixelShaderResource> _pshader;  // 0x128
    ResourceHandle<VertexShaderResource> _vshader; // 0x12C
    static _D3DVERTEXATTRIBUTEFORMAT _vaf;
};
DECOMP_SIZE_ASSERT(FogZone, 0x130);

class SwampCamera : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    float GetNearPlane() const { return _nearPlane; }
    float GetFarPlane() const { return _farPlane; }

    char field_A4[0xAC - 0xA4];        // 0xA4
    float _nearPlane;                  // 0xAC
    float _farPlane;                   // 0xB0
    char field_B4[0x10C - 0xB4];       // 0xB4
};
DECOMP_SIZE_ASSERT(SwampCamera, 0x10C);

class RootNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    unsigned long GetFogColor() const { return _fogColor; }
    void GetFogShaderParameters(float* densityMultiplier, float* distanceAdjustment) const;

    unsigned long _fogColor;           // 0xA4
    float _fogDistance;                // 0xA8
    float _fogDensity;                 // 0xAC
};
DECOMP_SIZE_ASSERT(RootNode, 0xB0);

class SwampScene { // NAME: proto-pdb:default.pdb
public:
    RootNode* GetRootNode() const { return _root; }

    RootNode* _root;                   // 0x00
    char field_4[0x14 - 0x4];          // 0x04
};
DECOMP_SIZE_ASSERT(SwampScene, 0x14);

class DrawLevel { // NAME: proto-pdb:default.pdb
public:
    static bool AreWeMirroring() { return _mirroringHappening; }

protected:
    static bool _mirroringHappening;
};

enum _D3DRENDERSTATETYPE { // NAME: proto-pdb:default.pdb
    D3DRS_ALPHABLENDENABLE = 0x3B,
    D3DRS_ZWRITEENABLE = 0x40,
    D3DRS_STENCILZFAIL = 0x44,
    D3DRS_STENCILPASS = 0x45,
    D3DRS_STENCILFUNC = 0x46,
    D3DRS_STENCILREF = 0x47,
    D3DRS_FOGENABLE = 0x5C,
    D3DRS_STENCILENABLE = 0x90
};

enum _D3DTEXTURESTAGESTATETYPE { // NAME: proto-pdb:default.pdb
    D3DTSS_ADDRESSU = 0x0,
    D3DTSS_ADDRESSV = 0x1,
    D3DTSS_MAGFILTER = 0x3,
    D3DTSS_MINFILTER = 0x4,
    D3DTSS_MAX = 0x20
};

class SwampRenderer { // NAME: proto-pdb:default.pdb
public:
    void SetRenderState(_D3DRENDERSTATETYPE state, unsigned long value);
    void SetTextureStageState(unsigned long stage, _D3DTEXTURESTAGESTATETYPE type, unsigned long value);
    void SetTexture(unsigned long stage, const ResourceHandle<TextureResource>& tex);
    void SetEmptyTexture(unsigned long stage);
    void ReverseCullMode();
    void SetVertexShaderConstant(int regnum, const Vector4* data, int count) const;
    void GetProjectionTransform(Matrix& m) const;
    float GetProjectionScaleFactor() const { return _projectionScaleFactor; }
    long SetVertexShader(const ResourceHandle<VertexShaderResource>& handle);
    long SetPixelShader(const ResourceHandle<PixelShaderResource>& handle);
    void SetBasicVertexShader(const _D3DVERTEXATTRIBUTEFORMAT* declaration);
    void SetBasicPixelShader();

    char field_0[0x74];                // 0x00
    float _projectionScaleFactor;      // 0x74
    char field_78[0x38C - 0x78];       // 0x78
};
DECOMP_SIZE_ASSERT(SwampRenderer, 0x38C);

struct D3DResource { // NAME: proto-pdb:default.pdb
    unsigned long Release();

    unsigned long Common;              // 0x00
    unsigned long Data;                // 0x04
    unsigned long Lock;                // 0x08
};
DECOMP_SIZE_ASSERT(D3DResource, 0xC);

struct D3DPixelContainer : public D3DResource { // NAME: proto-pdb:default.pdb
    unsigned long Format;              // 0x0C
    unsigned long Size;                // 0x10
};
DECOMP_SIZE_ASSERT(D3DPixelContainer, 0x14);

struct D3DBaseTexture; // NAME: proto-pdb:default.pdb

struct D3DSurface : public D3DPixelContainer { // NAME: proto-pdb:default.pdb
    D3DBaseTexture* Parent;            // 0x14
};
DECOMP_SIZE_ASSERT(D3DSurface, 0x18);

enum _D3DFORMAT { // NAME: proto-pdb:default.pdb
    D3DFMT_LIN_A8R8G8B8 = 0x12,
    D3DFMT_LIN_D24S8 = 0x2E
};

enum _D3DPRIMITIVETYPE { // NAME: proto-pdb:default.pdb
    D3DPT_TRIANGLESTRIP = 6,
    D3DPT_TRIANGLEFAN = 7
};

enum _D3DTRANSFORMSTATETYPE { // NAME: proto-pdb:default.pdb
    D3DTS_VIEW = 0
};

struct _D3DMATRIX; // NAME: proto-pdb:default.pdb

extern "C" D3DSurface* __stdcall D3DDevice_GetDepthStencilSurface2(); // NAME: proto-pdb:default.pdb
extern "C" unsigned long __stdcall D3DResource_Release(D3DResource* pResource); // NAME: proto-pdb:default.pdb
inline unsigned long D3DResource::Release() { return D3DResource_Release(this); }

struct D3DDevice { // NAME: proto-pdb:default.pdb
    static long GetDepthStencilSurface(D3DSurface** ppZStencilSurface) { *ppZStencilSurface = D3DDevice_GetDepthStencilSurface2(); return 0; }
};

extern "C" long __stdcall D3DDevice_GetTransform(_D3DTRANSFORMSTATETYPE, _D3DMATRIX*); // NAME: proto-pdb:default.pdb
extern "C" void __fastcall D3DDevice_SetVertexShaderConstant1(int, const void*); // NAME: proto-pdb:default.pdb
extern "C" void __fastcall D3DDevice_SetVertexShaderConstant4(int, const void*); // NAME: proto-pdb:default.pdb
extern "C" void __fastcall D3DDevice_SetRenderState_Simple(unsigned long, unsigned long); // NAME: proto-pdb:default.pdb
extern "C" void __stdcall D3DDevice_SetRenderState_StencilEnable(unsigned long); // NAME: proto-pdb:default.pdb
extern "C" void __stdcall D3DDevice_SetRenderState_FogColor(unsigned long); // NAME: proto-pdb:default.pdb
extern "C" void __stdcall D3DDevice_SetRenderState_RopZCmpAlwaysRead(unsigned long); // NAME: proto-pdb:default.pdb
extern "C" void __stdcall D3DDevice_SetTexture(unsigned long, D3DBaseTexture*); // NAME: proto-pdb:default.pdb
extern "C" void __stdcall D3DDevice_DrawVerticesUP(_D3DPRIMITIVETYPE, unsigned int, const void*, unsigned int); // NAME: proto-pdb:default.pdb
extern "C" void __stdcall D3DDevice_DrawIndexedVerticesUP(_D3DPRIMITIVETYPE, unsigned int, const void*, const void*, unsigned int); // NAME: proto-pdb:default.pdb
extern "C" unsigned long D3D__DirtyFlags; // NAME: proto-pdb:default.pdb
extern "C" unsigned long D3D__RenderState[]; // NAME: proto-pdb:default.pdb
extern "C" unsigned long D3D__TextureState[4][D3DTSS_MAX]; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x000D0BA2
// PROTOTYPE: PREVIEW 0x004BBE5D identical
// NAME: proto-pdb:default.pdb
bool FogZone::IsPointInside(const Vector3& loc, const Vector3* verts, unsigned int numIndices,
                            const unsigned short* indices)
{
    for (unsigned int i = 2; i < numIndices; i++) {
        // !FAKE: provenance; neutral stand-ins p (strip vertex i), v0 (first strip edge), v1 (loc - p); register-only
        // in retail; the PDB records only edge1, norm
        const Vector3& p = verts[indices[i]];
        Vector3 v0(p.x - verts[indices[i - 2]].x, p.y - verts[indices[i - 2]].y, p.z - verts[indices[i - 2]].z);
        Vector3 edge1(p.x - verts[indices[i - 1]].x, p.y - verts[indices[i - 1]].y, p.z - verts[indices[i - 1]].z);
        // !FAKE: x87 operand order; reference stand-in b for edge1 in the norm.z first product sets retail's
        // fld [edge1.y] / fld [edge1.x] operand choice in norm.x and norm.z (no PDB local)
        const Vector3& b = edge1;
        Vector3 norm(v0.y * edge1.z - v0.z * edge1.y, v0.z * edge1.x - v0.x * edge1.z,
                     v0.x * b.y - v0.y * edge1.x);
        Vector3 v1(loc.x - p.x, loc.y - p.y, loc.z - p.z);
        if ((norm.x * v1.x + norm.y * v1.y + norm.z * v1.z) * (int)(1 - (i & 1) * 2) >= 0.0f)
            return false;
    }
    return true;
}

// FUNCTION: USA 0x000D0C95
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: free probe, no match_one (7.4 T20.c4, 3 probes): 1622 B vs 1609 B, first diff +0x5 (frame 0x27C vs 0x240);
// g_swamp not reloaded after the four fogParams stores (stores into an address-passed local are no kill for cl)
// 7.4 T20 M17: WALL D116 (both models): reload needs the barred volatile read
void FogZone::Render(const Matrix& m) const
{
    if (DrawLevel::AreWeMirroring())
        return;
    SwampRenderer& renderer = g_swamp->GetRenderer();
    D3DSurface mySurface;
    // !FAKE: c1xx front end; stand-in local; the PDB records no local for the depth surface
    D3DSurface* tmp;
    D3DDevice::GetDepthStencilSurface(&tmp);
    mySurface = *tmp;
    tmp->Release();
    if ((mySurface.Format & 0xFF00) != D3DFMT_LIN_D24S8 << 8)
        return;
    mySurface.Format &= ~0xFF00;
    mySurface.Format |= D3DFMT_LIN_A8R8G8B8 << 8;
    const unsigned short indices[14] = {1, 5, 2, 6, 7, 5, 4, 1, 0, 2, 3, 7, 0, 4};
    Matrix view;
    D3DDevice_GetTransform(D3DTS_VIEW, (_D3DMATRIX*)&view);
    Matrix proj;
    renderer.GetProjectionTransform(proj);
    // !FAKE: inliner; hand form of the retail-inlined Matrix product by value: stand-ins v0-v2 for its result and copy temps (as Decal::Render); no before/after recorded
    Matrix v0;
    m.Multiply(view, v0);
    Matrix v1 = v0;
    Matrix v2;
    v1.Multiply(proj, v2);
    Matrix viewproj = v2;
    // retail: register 0 biased by 96 (the XDK inline SetVertexShaderConstant form)
    D3DDevice_SetVertexShaderConstant4(0x60, &viewproj);
    renderer.ReverseCullMode();
    D3DDevice_SetRenderState_Simple(0x40358, 0);
    renderer.SetBasicVertexShader(&_vaf);
    renderer.SetBasicPixelShader();
    D3DDevice_SetRenderState_StencilEnable(1);
    D3DDevice_SetRenderState_Simple(0x40364, 0x207);
    D3DDevice_SetRenderState_Simple(0x40378, 0x1E01);
    D3DDevice_SetRenderState_Simple(0x40374, 0x1E01);
    D3DDevice_SetRenderState_Simple(0x40368, 0xFF);
    if (_model._Resource)
        _model._Resource->LowLevelRender(false);
    else
        D3DDevice_DrawIndexedVerticesUP(D3DPT_TRIANGLESTRIP, 14, indices, _points, sizeof(Vector3));
    D3DDevice_SetRenderState_Simple(0x40358, 0x1010101);
    renderer.ReverseCullMode();
    D3DDevice_SetRenderState_RopZCmpAlwaysRead(0);
    renderer.SetPixelShader(_pshader);
    renderer.SetVertexShader(_vshader);
    Vector4 fogParams(1.0f / _visibilityDistance * g_swamp->GetCamera()->GetFarPlane(),
                      1.0f / renderer.GetProjectionScaleFactor() * (1.0f / _visibilityDistance), 0.0f, 0.0f);
    // !FAKE: provenance; stand-in local; the PDB records no local for the root node (esi in retail)
    RootNode* root = g_swamp->GetScene().GetRootNode();
    // !FAKE: inliner; hand form of the XDK inline D3DDevice_SetRenderState(D3DRS_FOGENABLE, TRUE); retail constant-folds it
    D3D__DirtyFlags |= 0x2000;
    D3D__RenderState[D3DRS_FOGENABLE] = 1;
    D3DDevice_SetRenderState_FogColor(root->GetFogColor());
    root->GetFogShaderParameters(&fogParams.z, &fogParams.w);
    // !FAKE: x87 stack; stand-in local; the PDB records no local for the noise phase (st(0) in retail)
    double t = _noiseSpeed * g_swamp->GetInput().GetSessionTimeAccurate();
    Vector4 woobily(sin(t), -t, cos(t), _noiseScale);
    // retail: registers 4-6 biased by 96
    D3DDevice_SetVertexShaderConstant1(0x64, &fogParams);
    D3DDevice_SetVertexShaderConstant1(0x65, &_color);
    D3DDevice_SetVertexShaderConstant1(0x66, &woobily);
    D3DDevice_SetTexture(0, (D3DBaseTexture*)&mySurface);
    renderer.SetTexture(2, g_swamp->GetTextureManager().GetGradientTexture());
    // !FAKE: inliner; hand form of the XDK inline D3DDevice_SetTextureStageState bodies; retail constant-folds them
    D3D__DirtyFlags |= 1 << 0;
    D3D__TextureState[0][D3DTSS_ADDRESSU] = 3; // retail
    D3D__TextureState[0][D3DTSS_ADDRESSV] = 3; // retail
    D3D__TextureState[0][D3DTSS_MAGFILTER] = 1; // retail
    D3D__TextureState[0][D3DTSS_MINFILTER] = 1; // retail
    D3D__DirtyFlags |= 1 << 2;
    D3D__TextureState[2][D3DTSS_ADDRESSU] = 3; // retail
    D3D__TextureState[2][D3DTSS_ADDRESSV] = 3; // retail
    renderer.SetTexture(3, g_swamp->GetTextureManager().GetVolumeNoise());
    D3DDevice_SetRenderState_Simple(0x4035C, 0);
    D3DDevice_SetRenderState_Simple(0x40304, 1);
    D3DDevice_SetRenderState_Simple(0x40344, 0x302);
    D3DDevice_SetRenderState_Simple(0x40348, _destAlphaBlend);
    renderer.SetRenderState(D3DRS_STENCILFUNC, 0x202);
    renderer.SetRenderState(D3DRS_STENCILPASS, 0);
    renderer.SetRenderState(D3DRS_STENCILZFAIL, 0);
    const SwampCamera* camera = g_swamp->GetCamera();
    Vector3 camLoc = camera->GetWorldPosition();
    // !FAKE: provenance; stand-in local; the PDB records no local for the bounds (no AABox center accessor in the PDB)
    const AABox& bounds = GetBounds();
    Vector3 toCenter((bounds.high.x + bounds.low.x) * 0.5f, (bounds.high.y + bounds.low.y) * 0.5f,
                     (bounds.high.z + bounds.low.z) * 0.5f);
    // !FAKE: provenance; stand-in local; the PDB records no local for the node position (Vector3 has no binary +)
    Vector3 pos = GetWorldPosition();
    toCenter.Set(toCenter.x + pos.x - camLoc.x, toCenter.y + pos.y - camLoc.y, toCenter.z + pos.z - camLoc.z);
    if (!(fabs(toCenter.x * toCenter.x + toCenter.y * toCenter.y + toCenter.z * toCenter.z) < 1e-9f)) {
        toCenter.Normalize();
        // !FAKE: provenance; stand-in local; the PDB records no local for the scale (st(0) in retail)
        float d = camera->GetNearPlane() * 5.0f;
        camLoc.Set(camLoc.x + toCenter.x * d, camLoc.y + toCenter.y * d, camLoc.z + toCenter.z * d);
    }
    Matrix world2Local = m;
    world2Local.FullInvert();
    // !FAKE: provenance; stand-in local; the PDB records no local for the transformed point (copied back in retail)
    Vector3 local;
    world2Local.Apply(camLoc, local);
    camLoc = local;
    bool inside;
    if (_model._Resource)
        inside = _model._Resource->IsPointInsideBaseModel(camLoc);
    else
        inside = IsPointInside(camLoc, _points, 14, indices);
    if (inside) {
        float z = camera->GetNearPlane() + 0.0001f;
        const float overlayVerts[4][3] = {{-1.0f, 1.0f, z}, {1.0f, 1.0f, z}, {1.0f, -1.0f, z}, {-1.0f, -1.0f, z}};
        renderer.SetVertexShaderConstant(0, proj.row, 4);
        D3DDevice_DrawVerticesUP(D3DPT_TRIANGLEFAN, 4, overlayVerts, 12);
    } else if (_model._Resource) {
        _model._Resource->LowLevelRender(false);
    } else {
        D3DDevice_DrawIndexedVerticesUP(D3DPT_TRIANGLESTRIP, 14, indices, _points, sizeof(Vector3));
    }
    D3DDevice_SetTexture(0, 0);
    renderer.SetEmptyTexture(2);
    renderer.SetEmptyTexture(3);
    renderer.SetTextureStageState(0, D3DTSS_ADDRESSU, 1);
    renderer.SetTextureStageState(0, D3DTSS_ADDRESSV, 1);
    renderer.SetTextureStageState(0, D3DTSS_MAGFILTER, 2);
    renderer.SetTextureStageState(0, D3DTSS_MINFILTER, 2);
    renderer.SetTextureStageState(2, D3DTSS_ADDRESSU, 1);
    renderer.SetTextureStageState(2, D3DTSS_ADDRESSV, 1);
    renderer.SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    renderer.SetRenderState(D3DRS_ZWRITEENABLE, 1);
    renderer.SetRenderState(D3DRS_FOGENABLE, 0);
    renderer.SetRenderState(D3DRS_STENCILENABLE, 0);
    renderer.SetRenderState(D3DRS_STENCILFUNC, 0x207);
    renderer.SetRenderState(D3DRS_STENCILPASS, 0x1E00);
    renderer.SetRenderState(D3DRS_STENCILZFAIL, 0x1E00);
    renderer.SetRenderState(D3DRS_STENCILREF, 0);
}
#endif

// FUNCTION: USA 0x000D12DE
// PROTOTYPE: PREVIEW 0x004BC599 identical
// NAME: proto-pdb:default.pdb
void FogZone::InitShaders()
{
    if (_vaf.Input[0].Format == 0) {
        InitVAF(_vaf);
        _vaf.Input[0].StreamIndex = 0;
        _vaf.Input[0].Offset = 0;
        _vaf.Input[0].Format = 0x32; // retail
    }
    _pshader = g_swamp->GetPixelShaderManager().Load("FogZone");
    _vshader = g_swamp->GetVertexShaderManager().CreateShader("FogZone", &_vaf);
}

// FUNCTION: USA 0x000D1920
// NAME: proto-pdb:default.pdb
FogZone::FogZone(const ResourceHandle<ModelResource>& volume, const Vector3& color, float visibilityDistance)
    : SwampSceneNode(Effect), _model(volume), _color(color), _destAlphaBlend(0x303), // retail
      _visibilityDistance(visibilityDistance), _noiseSpeed(0.0f), _noiseScale(0.0f)
{
    if (_model._Resource) {
        _BoundingBox = _model._Resource->GetBounds();
        SetOption(SortedRender, true, false);
        _Name = _model._Resource->_Name;
    } else {
        SetOption(DontDraw, true, false);
    }
    InitShaders();
}

// FUNCTION: USA 0x000D13A0
// NAME: proto-pdb:default.pdb
FogZone::FogZone(const BeepTDF* def)
    : SwampSceneNode(Effect), _color(Vector3(0.0f, 0.0f, 0.0f)), _destAlphaBlend(0x303), // retail
      _visibilityDistance(0.0f)
{
    unsigned int type = def->GetIntRecord("Type", 0);
    switch (type) {
    case 0: {
        Vector3 sc(1.0f, 1.0f, 1.0f);
        sscanf(def->GetStringRecord("Scale", "").c_str(), "%f %f %f", &sc.x, &sc.y, &sc.z);
        sc.x *= 0.5f;
        sc.y *= 0.5f;
        sc.z *= 0.5f;
        _points[0].Set(-sc.x, sc.y, sc.z);
        _points[1].Set(sc.x, sc.y, sc.z);
        _points[2].Set(sc.x, sc.y, -sc.z);
        _points[3].Set(-sc.x, sc.y, -sc.z);
        _points[4].Set(-sc.x, -sc.y, sc.z);
        _points[5].Set(sc.x, -sc.y, sc.z);
        _points[6].Set(sc.x, -sc.y, -sc.z);
        _points[7].Set(-sc.x, -sc.y, -sc.z);
        for (unsigned int i = 0; i < 8; i++)
            _BoundingBox.AddPoint(_points[i]);
        SetOption(SortedRender, true, false);
        _Name = "Cube-like fog zone";
        break;
    }
    case 1: {
        SwampString modelName = def->GetStringRecord("Model", "");
        _model = g_swamp->GetModelManager().Load(modelName);
        if (_model._Resource) {
            _BoundingBox = _model._Resource->GetBounds();
            SetOption(SortedRender, true, false);
            _Name = _model._Resource->_Name;
        } else {
            SetOption(DontDraw, true, false);
        }
        break;
    }
    default:
        SetOption(DontDraw, true, false);
        break;
    }
    Vector3 loc;
    sscanf(def->GetStringRecord("Location", "").c_str(), "%f %f %f", &loc.x, &loc.y, &loc.z);
    SetLocation(loc);
    Quaternion q;
    sscanf(def->GetStringRecord("Rotation", "").c_str(), "%f %f %f %f", &q.v.x, &q.v.y, &q.v.z, &q.w);
    SetRotation(q);
    _color.w = 1.0f;
    sscanf(def->GetStringRecord("Color", "").c_str(), "%f %f %f", &_color.x, &_color.y, &_color.z);
    _noiseSpeed = (float)def->GetFloatRecord("noisespeed", 0.0);
    _noiseScale = (float)def->GetFloatRecord("noisescale", 0.0);
    if (!_BoundingBox.Empty()) {
        float density = (float)def->GetFloatRecord("Density", 1.0);
        // !FAKE: inliner; v0..v3 (neutral names) are a hand form of an inlined minimum of the box extents; no PDB local (D78), no before/after recorded
        float v0 = _BoundingBox.high.x - _BoundingBox.low.x;
        float v1 = _BoundingBox.high.y - _BoundingBox.low.y; // !FAKE: inliner; neutral stand-in; minimum operand (no PDB local)
        float v3 = v0 < v1 ? v0 : v1;
        float v2 = _BoundingBox.high.z - _BoundingBox.low.z; // !FAKE: inliner; neutral stand-in; minimum operand (no PDB local)
        v3 = v3 < v2 ? v3 : v2;
        _visibilityDistance = v3 / density;
    }
    InitShaders();
}
