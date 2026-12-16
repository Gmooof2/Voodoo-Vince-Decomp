#include "../../../include/decomp.h"
// EyeCam: the PDB has two records; the first (size 0x13C, _ui 0x128) matches retail's offsets.

struct Matrix; // NAME: proto-pdb:default.pdb
struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion() {}

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);
struct AABox; // NAME: proto-pdb:default.pdb
class SwampSceneNode; // NAME: proto-pdb:default.pdb
class Critter; // NAME: proto-pdb:default.pdb

namespace std { // NAME: proto-pdb:default.pdb
template <class _Ty> class allocator {
};
template <class E> struct char_traits;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* _Ptr);
    ~basic_string() { _Tidy(true); }

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    unsigned int _pad00[0x1C / 4];
};
template <class _Ty, class _Ax = allocator<_Ty> > class vector {
public:
    class const_iterator {
    public:
        const_iterator(_Ty* _Ptr) { _Myptr = _Ptr; }
        const _Ty& operator*() const { return (*_Myptr); }
        const_iterator& operator++() { ++_Myptr; return (*this); }
        const_iterator& operator+=(int _Off) { _Myptr += _Off; return (*this); }
        const_iterator& operator-=(int _Off) { return (*this += -_Off); }
        bool operator==(const const_iterator& _Right) const { return (_Myptr == _Right._Myptr); }
        bool operator!=(const const_iterator& _Right) const { return (!(*this == _Right)); }

        _Ty* _Myptr;                   // 0x00
    };
    class iterator : public const_iterator {
    public:
        iterator(_Ty* _Ptr) : const_iterator(_Ptr) {}
        _Ty& operator*() const { return ((_Ty&)**(const_iterator*)this); }
        iterator& operator++() { ++(*(const_iterator*)this); return (*this); }
        iterator& operator-=(int _Off) { (*(const_iterator*)this) -= _Off; return (*this); }
        iterator operator-(int _Off) const { iterator _Tmp = *this; return (_Tmp -= _Off); }
    };
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~vector() { _Tidy(); }
    void push_back(const _Ty& _Val);
    iterator begin() { return (iterator(_Myfirst)); }
    iterator end() { return (iterator(_Mylast)); }
    _Ty& back() { return (*(end() - 1)); }
protected:
    void _Tidy();
private:
    _Ax _Alval;                        // 0x00
    _Ty* _Myfirst;                     // 0x04
    _Ty* _Mylast;                      // 0x08
    _Ty* _Myend;                       // 0x0C
};
template <class _Ty, class _Container = vector<_Ty> > class stack {
public:
    _Ty& top() { return (c.back()); }
protected:
    _Container c;                      // 0x00
};
}

class SwampSceneNodeStack { // NAME: proto-pdb:default.pdb
public:
    void ReturnToPool() { _inUse = false; }

    std::stack<SwampSceneNode*, std::vector<SwampSceneNode*, std::allocator<SwampSceneNode*> > > _stack; // 0x00
    bool _inUse;                       // 0x10
};
DECOMP_SIZE_ASSERT(SwampSceneNodeStack, 0x14);

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        DontDraw = 0x2
    };
    class iterator { // NAME: proto-pdb:default.pdb
    public:
        iterator();
        iterator(SwampSceneNode* node, int type);
        ~iterator() { _nodeStack->ReturnToPool(); }
        int operator!=(const iterator& other);
        SwampSceneNode*& operator*() { return _nodeStack->_stack.top(); }
        iterator& operator++();

        int _type;                     // 0x00
        SwampSceneNodeStack* _nodeStack; // 0x04
    };
    iterator begin(int type) const { return iterator(const_cast<SwampSceneNode*>(this), type); }
    iterator end() const { return iterator(); }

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

    void RemoveTreeFromScene();
    void SetOption(unsigned int option, bool value, bool recursive);
    bool GetOption(unsigned int option) const { return (_RenderingOptions & option) != 0; }
    void SetVisible(bool visible, bool recursive);
    bool IsVisible() const { return !GetOption(DontDraw); }
    const Vector3& GetLocation() const { return _Location; }
    const Vector3& SetLocation(const Vector3& loc);
    const Quaternion& GetRotation() const { return _Rotation; }
    const Quaternion& SetRotation(const Quaternion&);

    char field_4[0x34 - 0x4];          // 0x04
    Vector3 _Location;                 // 0x34
    Quaternion _Rotation;              // 0x40
    char field_50[0x88 - 0x50];        // 0x50
    unsigned int _RenderingOptions;    // 0x88
    char field_8C[0xA4 - 0x8C];        // 0x8C
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class UINode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    UINode();
    virtual void Update();
    virtual void Render(const Matrix& m) const;

    char field_A4[0xD4 - 0xA4];        // 0xA4
};
DECOMP_SIZE_ASSERT(UINode, 0xD4);

// FUNCTION: USA 0x00136E7C
// NAME: proto-pdb:default.pdb
// ??_GEyeUI: compiler-generated with the vtable EyeUI's ctor emits (C0024)
class EyeUI : public UINode { // NAME: proto-pdb:default.pdb
public:
    EyeUI();
    virtual ~EyeUI();
    virtual void Update();
    virtual void Render(const Matrix& m) const;

    std::vector<const Critter*, std::allocator<const Critter*> > _items; // 0xD4
    std::vector<const SwampSceneNode*, std::allocator<const SwampSceneNode*> > _invisibleHUDs; // 0xE4
};
DECOMP_SIZE_ASSERT(EyeUI, 0xF4);

class SwampCamera : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual Vector3 GetViewPosition() const;                       // vtable+0x24
    virtual Matrix GetViewMatrix() const;                          // vtable+0x28
    virtual const Matrix& GetProjectionMatrix() const;             // vtable+0x2C
    void SetFOV(float fov);

    char field_A4[0x10C - 0xA4];       // 0xA4
};
DECOMP_SIZE_ASSERT(SwampCamera, 0x10C);

class GameCam : public SwampCamera { // NAME: proto-pdb:default.pdb
public:
    bool IsCurrentCamera() const { return _isCurrentCamera; }
    virtual Vector3 GetViewPosition() const;                       // vtable+0x24
    virtual void Activate();                                       // vtable+0x30
    virtual void LosingControl();                                  // vtable+0x34

    char field_10C[0x118 - 0x10C];     // 0x10C
    bool _isCurrentCamera;             // 0x118
    char field_119[0x11C - 0x119];     // 0x119
};
DECOMP_SIZE_ASSERT(GameCam, 0x11C);

class AnimCam : public GameCam { // NAME: proto-pdb:default.pdb
public:
    AnimCam();
    virtual ~AnimCam();

    char field_11C[0x128 - 0x11C];     // 0x11C
};
DECOMP_SIZE_ASSERT(AnimCam, 0x128);

// FUNCTION: USA 0x00136A64
// NAME: proto-pdb:default.pdb
// ??_GEyeCam: compiler-generated with the vtable EyeCam's ctor emits
class EyeCam : public AnimCam { // NAME: proto-pdb:default.pdb
public:
    EyeCam();
    virtual ~EyeCam();
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix& m) const;
    virtual void Activate();                                       // vtable+0x30
    virtual void LosingControl();                                  // vtable+0x34

private:
    void ReleaseUI() const;

    mutable EyeUI* _ui;                // 0x128
    Vector3 _offset;                   // 0x12C
    bool _oldVisible;                  // 0x138
};
DECOMP_SIZE_ASSERT(EyeCam, 0x13C);

// FUNCTION: USA 0x001369AE
// PROTOTYPE: PREVIEW 0x00520B74 identical
// NAME: proto-pdb:default.pdb
void EyeCam::ReleaseUI() const
{
    if (_ui) {
        _ui->RemoveTreeFromScene();
        _ui->Invalidate();
        _ui = 0;
    }
}

// FUNCTION: USA 0x001369D4
// PROTOTYPE: PREVIEW 0x00520BBD identical
// NAME: proto-pdb:default.pdb
EyeCam::EyeCam() : _ui(0), _offset(0.0f, 0.0f, 0.0f)
{
}

// FUNCTION: USA 0x00136A01
// PROTOTYPE: PREVIEW 0x00520BEA ambiguous
// NAME: proto-pdb:default.pdb
EyeCam::~EyeCam()
{
    ReleaseUI();
}

// FUNCTION: USA 0x00136A4A
// PROTOTYPE: PREVIEW 0x00520C33 identical
// NAME: proto-pdb:default.pdb
void EyeCam::Render(const Matrix& m) const
{
    if (!IsCurrentCamera() && _ui) {
        ReleaseUI();
    }
}

class RootNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class SwampScene { // NAME: proto-pdb:default.pdb
public:
    RootNode* GetRootNode() const { return _root; }

    RootNode* _root;                   // 0x00
    char field_4[0x14 - 0x4];          // 0x04
};
DECOMP_SIZE_ASSERT(SwampScene, 0x14);

class Swamp { // NAME: proto-pdb:default.pdb
public:
    char field_0[0xC];                 // 0x00
    SwampScene* _scene;                // 0x0C
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampScript();

    char field_4[0x20 - 0x4];          // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~CritterMain();

    char field_4C[0xBC - 0x4C];        // 0x4C
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class PotionOfKnowledgeMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    PotionOfKnowledgeMain(SwampSceneNode* node);
    virtual ~PotionOfKnowledgeMain();

    char field_BC[0xF4 - 0xBC];        // 0xBC
    int _move;                         // 0xF4
};
DECOMP_SIZE_ASSERT(PotionOfKnowledgeMain, 0xF8);

class AllSeeingEyeMain : public PotionOfKnowledgeMain { // NAME: proto-pdb:default.pdb
public:
    AllSeeingEyeMain(SwampSceneNode* node);
};

class ModelResource; // NAME: proto-pdb:default.pdb

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }

    T* _Resource;                      // 0x00
};

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetEdgeGlowParams(const ResourceHandle<ModelResource>& mh, const Vector3& color, float sizeMin, float sizeMax, float pulseFactor);
    void GetBoneOrientation(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, Quaternion&, Vector3&) const;
    float GetHeight() const { return _height; } // CollidableCylinder (base not modelled)

    char field_A4[0xAC - 0xA4];        // 0xA4
    float _height;                     // 0xAC CollidableCylinder
    char field_B0[0xC5 - 0xB0];        // 0xB0
    bool _edgeGlow;                    // 0xC5
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
};

class CarriedObject : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_C8[0x2E9 - 0xC8];       // 0xC8 (not reached)
    bool _wearable;                    // 0x2E9 proto 0x2D9
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    CarriedObject* GetCarriedObject() const { return _carriedObject; }

    char field_C8[0x300 - 0xC8];       // 0xC8 (not reached)
    CarriedObject* _carriedObject;     // 0x300 (proto 0x2F0)
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class Globals { // NAME: proto-pdb:default.pdb
public:
    float GetFOV() const { return FOV; }

    char field_0[0x38];                // 0x00
    float FOV;                         // 0x38
};

extern Globals gSettings; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x00136A17
// PROTOTYPE: PREVIEW 0x00520C00 near-identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 69.12, bytes mismatch +0x8 (retail keeps the carried object in eax and saves esi after the test; ours loads it into ecx after push esi; local, assign-in-if, ternary, hand-inlined SetVisible, in-class SetVisible all same)
// need: a source form that keeps the carried object out of ecx (c2 register allocation); no PDB local to steer it
void EyeCam::LosingControl()
{
    if (pManager->GetVince()->GetCarriedObject())
        pManager->GetVince()->GetCarriedObject()->SetOption(SwampSceneNode::DontDraw, !_oldVisible, false);
    ReleaseUI();
}
#endif

// FUNCTION: USA 0x00136C72
// PROTOTYPE: PREVIEW 0x00520E82 identical
// NAME: proto-pdb:default.pdb
AllSeeingEyeMain::AllSeeingEyeMain(SwampSceneNode* node) : PotionOfKnowledgeMain(node)
{
    _move = 6;
    GatorNode* p = (GatorNode*)_node;
    p->SetEdgeGlowParams(ResourceHandle<ModelResource>(), Vector3(1.0f, 1.0f, 1.0f), 0.025f, 0.025f, 0.0f);
    p->_edgeGlow = true;
}

// FUNCTION: USA 0x00136CEE
// PROTOTYPE: PREVIEW 0x00520F1A identical
// NAME: proto-pdb:default.pdb
EyeUI::~EyeUI()
{
    for (SwampSceneNode::iterator hit = g_swamp->_scene->GetRootNode()->begin(9);
         hit != g_swamp->_scene->GetRootNode()->end(); ++hit) {
        if (*hit != this) {
            // !FAKE: inliner; hand form of a find loop with a dummy flag local; std::find stays out of line under /O1;
            // retail branches from the hit straight past SetOption (match_one 76.84 call -> 87.86 -> 98.21 -> 100.0
            // with the PDB begin/end)
            std::vector<const SwampSceneNode*, std::allocator<const SwampSceneNode*> >::iterator v0 = _invisibleHUDs.begin();
            bool v1 = false;
            for (; v0 != _invisibleHUDs.end(); ++v0) {
                if (*v0 == *hit) {
                    v1 = true;
                    break;
                }
            }
            if (!v1)
                (*hit)->SetOption(SwampSceneNode::DontDraw, false, false);
        }
    }
}

// FUNCTION: USA 0x00136DC1
// NAME: proto-pdb:default.pdb
void EyeCam::Activate()
{
    SetFOV(gSettings.GetFOV());
    // !FAKE: provenance; neutral stand-in local; the PDB records no local for the Vince (esi in retail)
    Vince* v0 = pManager->GetVince();
    SetLocation(Vector3(v0->GetLocation().x, v0->GetLocation().y + v0->GetHeight(), v0->GetLocation().z));
    SetRotation(v0->GetRotation());
    Quaternion rot;
    Vector3 pos;
    v0->GetBoneOrientation("pupil", rot, pos);
    // !FAKE: provenance; neutral stand-in local; the PDB records no local for the carried object (ecx in retail)
    CarriedObject* v1 = v0->GetCarriedObject();
    if (v1) {
        _oldVisible = v1->IsVisible();
        if (v1->_wearable)
            v1->SetOption(SwampSceneNode::DontDraw, true, false);
    }
    _offset = pos;
}

// FUNCTION: USA 0x00137308
// PROTOTYPE: PREVIEW 0x00521534 identical
// NAME: proto-pdb:default.pdb
EyeUI::EyeUI()
{
    for (SwampSceneNode::iterator hit = g_swamp->_scene->GetRootNode()->begin(9);
         hit != g_swamp->_scene->GetRootNode()->end(); ++hit) {
        if ((*hit)->IsVisible()) {
            // !FAKE: inliner; hand form of the inlined SwampSceneNode::SetVisible(false, false); its in-class body emits a
            // COMDAT named like CrawdadJimmys' matched row 0x00019DA1 (relink LNK2005), as in Hannah.cpp
            (*hit)->SetOption(SwampSceneNode::DontDraw, true, false);
        } else {
            _invisibleHUDs.push_back(*hit);
        }
    }
}
