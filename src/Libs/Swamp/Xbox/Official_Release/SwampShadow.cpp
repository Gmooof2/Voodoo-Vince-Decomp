#include "../../../../include/decomp.h"
#ifdef NON_MATCHING
#include <xmmintrin.h> // _mm_rsqrt_ss for the guarded RenderNow draft
#endif

namespace std { // NAME: proto-pdb:default.pdb
template <class T> class allocator;
template <class T, class A> class vector;
template <class E> struct char_traits;
template <class E, class T, class A> class basic_string {
public:
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& r) { return assign(r, 0, (unsigned int)-1); }
    basic_string& assign(const basic_string& r, unsigned int pos, unsigned int n);

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _pad00[0x1C];
};
template <class E, class T, class A> basic_string<E, T, A> operator+(const E* l, const basic_string<E, T, A>& r);
}

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float _x, float _y, float _z) { x = _x; y = _y; z = _z; }
    void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    Vector3& operator+=(const Vector3& v) { x += v.x; y += v.y; z += v.z; return *this; }

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

class ModelResource;                   // NAME: proto-pdb:default.pdb
template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource)
    {
        if (_Resource)
            _Resource->AddRef();
    }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }

    T* _Resource;                      // 0x00
};
struct AABox;                          // NAME: proto-pdb:default.pdb

class ProjectModelShadow { // NAME: proto-pdb:default.pdb
public:
    ProjectModelShadow(const ResourceHandle<ModelResource>& model, const AABox& bounds,
                       const std::vector<bool, std::allocator<bool> >& stripControl);

    Vector3 _lightLoc;                 // 0x00
    Vector3 _lightColor;               // 0x0C
    Vector3 _lightDir;                 // 0x18
    float _lightConeCos;               // 0x24
    const ResourceHandle<ModelResource>& _model; // 0x28
    const AABox& _bounds;              // 0x2C
    const std::vector<bool, std::allocator<bool> >& _stripControl; // 0x30
};
DECOMP_SIZE_ASSERT(ProjectModelShadow, 0x34);

struct Vector4 { // NAME: proto-pdb:default.pdb
    void Set(const Vector3& v) { x = v.x; y = v.y; z = v.z; w = 1.0f; }
    void Set(float x_, float y_, float z_, float w_) { x = x_; y = y_; z = z_; w = w_; }

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Vector4, 0x10);

struct Matrix { // NAME: proto-pdb:default.pdb
    void Scaling(float s);
    void Multiply(const Matrix& m, Matrix& result) const;

    Vector4 row[4];                    // 0x00
};
DECOMP_SIZE_ASSERT(Matrix, 0x40);

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { _RefCount++; }
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00 std::string _Name
    unsigned int _RefCount;            // 0x1C
};

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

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
struct _D3DMATRIX;                // NAME: proto-pdb:default.pdb

enum _D3DPRIMITIVETYPE { // NAME: proto-pdb:default.pdb
    D3DPT_QUADLIST = 8
};

enum _D3DTRANSFORMSTATETYPE { // NAME: proto-pdb:default.pdb
    D3DTS_VIEW = 0
};

extern "C" long __stdcall D3DDevice_GetTransform(_D3DTRANSFORMSTATETYPE, _D3DMATRIX*); // NAME: proto-pdb:default.pdb
extern "C" void __fastcall D3DDevice_SetVertexShaderConstant4(int, const void*); // NAME: proto-pdb:default.pdb
extern "C" void __fastcall D3DDevice_SetRenderState_Simple(unsigned long, unsigned long); // NAME: proto-pdb:default.pdb

class SwampRenderer { // NAME: proto-pdb:default.pdb
public:
    void DrawPrimitiveUP(_D3DPRIMITIVETYPE, unsigned int, const void*, unsigned int) const;
    void SetEmptyTexture(unsigned long);
    void GetProjectionTransform(Matrix&) const;
    void SetBasicPixelShader();
    void SetTexture(unsigned long, const ResourceHandle<TextureResource>&);
    void SetBasicVertexShader(const _D3DVERTEXATTRIBUTEFORMAT*);
};

class TextureManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<TextureResource> GetCircleTexture() const { return _circleTexture; }

    char field_0[0x5C];                // 0x00
    ResourceHandle<TextureResource> _circleTexture; // 0x5C
};

struct Quaternion; // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum SwampSceneNodeTypes { Unknown = 0x0 }; // NAME: proto-pdb:default.pdb (enumerators not reached omitted)
    enum NodeOptions { DontDraw = 0x2, UseAlpha = 0x8 }; // NAME: proto-pdb:default.pdb (enumerators not reached omitted)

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
    virtual void Render(const Matrix&) const;                      // vtable+0x20
public:
    bool GetRenderingOption(unsigned int option) const { return (_RenderingOptions & option) != 0; }
    const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& GetName() const { return _Name; }
    void SetName(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& name) { _Name = name; }
    void SetOption(unsigned int option, bool value, bool recursive);

    int _Type;                         // 0x04
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > _Name; // 0x08
    char field_24[0x88 - 0x24];        // 0x24
    unsigned int _RenderingOptions;    // 0x88
    char field_8C[0xA4 - 0x8C];        // 0x8C
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class SwampCamera : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampCamera* GetCamera() const { return _currentCamera; }
    SwampRenderer& GetRenderer() const { return *_renderer; }
    TextureManager& GetTextureManager() const { return *_textureManager; }

    char field_0[0x8];                 // 0x00
    SwampRenderer* _renderer;          // 0x08
    char field_C[0x38 - 0xC];          // 0x0C
    TextureManager* _textureManager;   // 0x38
    char field_3C[0x40 - 0x3C];        // 0x3C
    SwampCamera* _currentCamera;       // 0x40
    char field_44[0x68 - 0x44];        // 0x44
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};
class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
public:
    float GetRadius() const { return _radius; }

    char field_A4[0xB0 - 0xA4];        // 0xA4
    float _radius;                     // 0xB0
};
class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
};

struct ShadowVertex { // NAME: proto-pdb:default.pdb
    ShadowVertex() {}                  // retail ??_H ctor arg: fold 0x0002DE9D
    static const _D3DVERTEXATTRIBUTEFORMAT* GetVAF();
    static _D3DVERTEXATTRIBUTEFORMAT vaf;

    Vector3 loc;                       // 0x00
    short u;                           // 0x0C
    short v;                           // 0x0E
    Vector4 color;                     // 0x10
};
DECOMP_SIZE_ASSERT(ShadowVertex, 0x20);

class SwampShadow : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    SwampShadow(GatorNode* parent, float radius);
    void RenderNow(ResourceHandle<TextureResource> tex, float alphaFactor) const;

    GatorNode* _parent;                // 0xA4
    float _radius;                     // 0xA8
    float _scale;                      // 0xAC
    float _opacity;                    // 0xB0
    mutable ShadowVertex _verts[4];    // 0xB4
};
DECOMP_SIZE_ASSERT(SwampShadow, 0x134);

// FUNCTION: USA 0x000D6E2C
// NAME: proto-pdb:default.pdb
const _D3DVERTEXATTRIBUTEFORMAT* ShadowVertex::GetVAF()
{
    if (vaf.Input[0].Format == 0) {
        InitVAF(vaf);
        vaf.Input[0].StreamIndex = 0;
        vaf.Input[0].Offset = 0;
        vaf.Input[0].Format = 0x32; // retail
        vaf.Input[3].StreamIndex = 0;
        vaf.Input[3].Offset = 0x10;
        vaf.Input[3].Format = 0x42; // retail
        vaf.Input[9].StreamIndex = 0;
        vaf.Input[9].Offset = 0xC;
        vaf.Input[9].Format = 0x25; // retail
    }
    return &vaf;
}

// FUNCTION: USA 0x000D6E93
// PROTOTYPE: PREVIEW 0x004C2424 identical
// NAME: proto-pdb:default.pdb
ProjectModelShadow::ProjectModelShadow(const ResourceHandle<ModelResource>& model, const AABox& bounds,
                                       const std::vector<bool, std::allocator<bool> >& stripControl)
    : _lightDir(0.0f, 0.0f, 1.0f), _lightConeCos(-1.0f), _model(model), _bounds(bounds), _stripControl(stripControl)
{
}

// FUNCTION: USA 0x000D701B
// PROTOTYPE: PREVIEW 0x004C25AC identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 83.58, bytes mismatch; wall: retail's inlined Vector3::ApproxNormalize is inline asm rsqrtss
// (no `and esp,-16`; the _mm_rsqrt_ss intrinsic draft adds it), D116 forbids __asm (C0219); out of line 81.65
void SwampShadow::RenderNow(ResourceHandle<TextureResource> tex, float alphaFactor) const
{
    SwampRenderer& renderer = g_swamp->GetRenderer();
    if (_scale != 0.0f) {
        Vector3 loc = GetWorldPosition();
        // !FAKE: inliner; pointer local to the call, hand form of the inlined free operator- (no PDB record of a free operator, D78); no before/after recorded
        const Vector3* p = &g_swamp->GetCamera()->GetWorldPosition();
        Vector3 dir2cam;
        dir2cam.x = p->x - loc.x;
        dir2cam.y = p->y - loc.y;
        dir2cam.z = p->z - loc.z;
        {
            // !FAKE: inliner; stand-in locals, hand form of the inlined Vector3::ApproxNormalize (/O1 calls it); no before/after recorded
            float v5 = dir2cam.LengthSquared();
            if (v5 > 0.0f) {
                float v6;
                _mm_store_ss(&v6, _mm_rsqrt_ss(_mm_load_ss(&v5)));
                dir2cam.x *= v6;
                dir2cam.y *= v6;
                dir2cam.z *= v6;
            }
        }
        // !FAKE: inliner; stand-in local, hand form of the inlined free operator* (no PDB record of a free operator, D78); no before/after recorded
        const Vector3& v1 = Vector3(dir2cam.x * 0.02f, dir2cam.y * 0.02f, dir2cam.z * 0.02f);
        loc += v1;
        Matrix scaleAndLoc;
        scaleAndLoc.Scaling(_radius * _scale);
        scaleAndLoc.row[3].Set(loc);
        Matrix view;
        D3DDevice_GetTransform(D3DTS_VIEW, (_D3DMATRIX*)&view);
        Matrix proj;
        renderer.GetProjectionTransform(proj);
        // !FAKE: inliner; hand form of the retail-inlined Matrix product by value: stand-ins v2-v4 for its result and copy temps (as Decal::Render); no before/after recorded
        Matrix v2;
        scaleAndLoc.Multiply(view, v2);
        Matrix v3 = v2;
        Matrix v4;
        v3.Multiply(proj, v4);
        Matrix transform = v4;
        // retail: register 0 biased by 96 (the XDK inline SetVertexShaderConstant form)
        D3DDevice_SetVertexShaderConstant4(0x60, &transform);
        renderer.SetBasicVertexShader(ShadowVertex::GetVAF());
        renderer.SetBasicPixelShader();
        float clr = 0.0f;
        if (tex._Resource) {
            renderer.SetTexture(0, tex);
            clr = 1.0f;
        } else
            renderer.SetTexture(0, g_swamp->GetTextureManager().GetCircleTexture());
        D3DDevice_SetRenderState_Simple(0x40304, 1);
        D3DDevice_SetRenderState_Simple(0x40344, 0x302);
        D3DDevice_SetRenderState_Simple(0x40348, 0x303);
        D3DDevice_SetRenderState_Simple(0x4035C, 0);
        for (int i = 0; i < 4; i++)
            _verts[i].color.Set(clr, clr, clr, alphaFactor * _opacity);
        renderer.DrawPrimitiveUP(D3DPT_QUADLIST, 1, _verts, sizeof(ShadowVertex));
        renderer.SetEmptyTexture(0);
        D3DDevice_SetRenderState_Simple(0x4035C, 1);
        if (_parent->GetRenderingOption(SwampSceneNode::UseAlpha)) {
            D3DDevice_SetRenderState_Simple(0x40344, 0x8003);
            D3DDevice_SetRenderState_Simple(0x40348, 0x8004);
        } else
            D3DDevice_SetRenderState_Simple(0x40304, 0);
    }
}
#endif

// FUNCTION: USA 0x000D7B74
// NAME: proto-pdb:default.pdb
SwampShadow::SwampShadow(GatorNode* parent, float radius)
    : SwampSceneNode(Unknown), _parent(parent), _radius(radius), _scale(0.0f), _opacity(0.85f)
{
    if (_radius == 0.0f)
        _radius = parent->GetRadius();
    _verts[0].loc.Set(-1.0f, 0.0f, 1.0f);
    _verts[1].loc.Set(1.0f, 0.0f, 1.0f);
    _verts[2].loc.Set(1.0f, 0.0f, -1.0f);
    _verts[3].loc.Set(-1.0f, 0.0f, -1.0f);
    for (int i = 0; i < 4; i++) {
        _verts[i].u = _verts[i].loc.x > 0.0f;
        _verts[i].v = _verts[i].loc.z > 0.0f;
    }
    SetOption(DontDraw, true, false);
    SetName("Drop shadow for " + parent->GetName());
}
