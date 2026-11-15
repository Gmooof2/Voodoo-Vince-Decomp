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

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _pad00[0x1C];
};
}

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Vector2 { // NAME: proto-pdb:default.pdb
    Vector2() {}                       // retail ??_H ctor arg: fold 0x0002DE9D
    void Set(float u_, float v_) { u = u_; v = v_; }

    float u;                           // 0x00
    float v;                           // 0x04
};
DECOMP_SIZE_ASSERT(Vector2, 0x8);

struct AABox { // NAME: proto-pdb:default.pdb
    void AddPoint(const Vector3&);

    Vector3 low;                       // 0x00
    Vector3 high;                      // 0x0C
};
DECOMP_SIZE_ASSERT(AABox, 0x18);

struct Quaternion; // NAME: proto-pdb:default.pdb
struct Matrix;     // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum SwampSceneNodeTypes { Effect = 0xD };
    enum NodeOptions { SortedRender = 0x10 };

    SwampSceneNode(int type);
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
    void SetOption(unsigned int option, bool value, bool recursive);
    void SetName(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& name) { _Name = name; }

    int _Type;                         // 0x04
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > _Name; // 0x08
    char field_24[0x6C - 0x24];        // 0x24
    AABox _BoundingBox;                // 0x6C
    char field_84[0xA4 - 0x84];        // 0x84
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

// FUNCTION: USA 0x000D0769
// NAME: proto-pdb:default.pdb
class HeatShimmer : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    HeatShimmer(const Vector3& ellipsoidRadius);
    virtual ~HeatShimmer() {}
    void SetEllipsoidRadius(const Vector3& ellipsoidRadius);
    virtual void Render(const Matrix&) const;

private:
    static void InitShaders();

public:
    Vector3 _ellipsoidRadius;          // 0xA4
    Vector2 _noiseTextureScaling[2];   // 0xB0
    Vector2 _noiseTextureOffsetRate[2]; // 0xC0
    Vector2 _noisePerturbRange[2];     // 0xD0
};
DECOMP_SIZE_ASSERT(HeatShimmer, 0xE0);

// FUNCTION: USA 0x000CFF08
// PROTOTYPE: PREVIEW 0x004BB1C8 identical
// NAME: proto-pdb:default.pdb
void HeatShimmer::SetEllipsoidRadius(const Vector3& ellipsoidRadius)
{
    _ellipsoidRadius = ellipsoidRadius;
    // !FAKE: inliner; hand form of AABox::Clear through a pointer local; /O1 keeps the inline Clear out of line,
    // retail inlines it with the box in esi (match_one 76.19 -> 77.52 hand form -> 100.0 with the local)
    AABox* p = &_BoundingBox;
    p->low.z = p->low.y = p->low.x = 3.402823466e+38F;
    p->high.z = p->high.y = p->high.x = -3.402823466e+38F;
    p->AddPoint(ellipsoidRadius);
    p->AddPoint(Vector3(-ellipsoidRadius.x, -ellipsoidRadius.y, -ellipsoidRadius.z));
}

// FUNCTION: USA 0x000D063F
// NAME: proto-pdb:default.pdb
HeatShimmer::HeatShimmer(const Vector3& ellipsoidRadius) : SwampSceneNode(Effect), _ellipsoidRadius(ellipsoidRadius)
{
    _BoundingBox.AddPoint(ellipsoidRadius);
    _BoundingBox.AddPoint(Vector3(-ellipsoidRadius.x, -ellipsoidRadius.y, -ellipsoidRadius.z));
    SetOption(SortedRender, true, false);
    SetName("Heat shimmer");
    InitShaders();
    _noiseTextureScaling[0].Set(1.0f, 1.0f);
    _noiseTextureScaling[1].Set(10.0f, 10.0f);
    _noiseTextureOffsetRate[0].Set(0.0f, -0.87f);
    _noiseTextureOffsetRate[1].Set(0.0f, 0.87f);
    _noisePerturbRange[0].Set(1.0f, 1.0f);
    _noisePerturbRange[1].Set(2.0f, 2.0f);
}

// !FAKE: c1xx front end; scaffold call; retail emits the HeatShimmer vtable and its scalar deleting dtor in this unit
// (the ctor is not matched); this qualified call stores the vptr and odr-uses them instead (matched_set [[emitter]] row)
void pin_emit_HeatShimmer_dtor(HeatShimmer* p)
{
    p->HeatShimmer::~HeatShimmer();
}
