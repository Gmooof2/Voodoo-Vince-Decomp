#include "../../../../include/decomp.h"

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

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Vector4 { // NAME: proto-pdb:default.pdb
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
struct Matrix;     // NAME: proto-pdb:default.pdb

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

class Swamp { // NAME: proto-pdb:default.pdb
public:
    ModelManager& GetModelManager() const { return *_modelManager; }
    PixelShaderManager& GetPixelShaderManager() const { return *_pixelShaderManager; }
    VertexShaderManager& GetVertexShaderManager() const { return *_vertexShaderManager; }

    char field_0[0x28];                // 0x00
    ModelManager* _modelManager;       // 0x28
    PixelShaderManager* _pixelShaderManager;   // 0x2C
    char field_30[0x3C - 0x30];        // 0x30
    VertexShaderManager* _vertexShaderManager; // 0x3C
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
