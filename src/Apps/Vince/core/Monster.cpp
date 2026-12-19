#include "../../../include/decomp.h"
#include <xmmintrin.h>
#include <string.h>
// !FAKE: c2 intrinsic; file-scope pragma; retail inlines Matrix::Zero's memset as rep stosd in the MonsterGiblets ctor (as Blender.cpp)
#pragma intrinsic(memset)

inline void* operator new(unsigned int, void* p) { return p; }

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> inline void _Destroy(T* _Ptr) { (_Ptr)->~T(); } // NAME: proto-pdb:default.pdb
template <class _T1, class _T2> inline void _Construct(_T1* _Ptr, const _T2& _Val) { new ((void*)_Ptr) _T1(_Val); }
template <class T> class allocator { // VC 7.1 xmemory, the members the vector and _Tree rows use
public:
    template <class U> struct rebind {
        typedef allocator<U> other;
    };
    void construct(T* _Ptr, const T& _Val) { _Construct(_Ptr, _Val); }
    void destroy(T* _Ptr) { _Destroy(_Ptr); }
};
struct _Nonscalar_ptr_iterator_tag {};
template <class _Ty, class _Alloc> inline void _Destroy_range(_Ty* _First, _Ty* _Last, _Alloc& _Al, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_First)
        _Al.destroy(_First);
}
template <class _FwdIt, class _Ty> inline void fill(_FwdIt _First, _FwdIt _Last, const _Ty& _Val)
{
    for (; _First != _Last; ++_First)
        *_First = _Val;
}
template <class _InIt, class _OutIt> inline _OutIt _Copy_opt(_InIt _First, _InIt _Last, _OutIt _Dest, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        *_Dest = *_First;
    return (_Dest);
}
template <class _BidIt1, class _BidIt2> inline _BidIt2 _Copy_backward_opt(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest, _Nonscalar_ptr_iterator_tag)
{
    while (_First != _Last)
        *--_Dest = *--_Last;
    return (_Dest);
}
template <class _Ty, class _Alloc> inline void _Destroy_range(_Ty* _First, _Ty* _Last, _Alloc& _Al)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (C0024)
    // Stands in for: _Destroy_range(_First, _Last, _Al, _Ptr_cat(_First, _Last)); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    _Destroy_range(_First, _Last, _Al, tmp);
}
template <class _InIt, class _OutIt> inline _OutIt copy(_InIt _First, _InIt _Last, _OutIt _Dest)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (C0024)
    // Stands in for: return (_Copy_opt(_First, _Last, _Dest, _Ptr_cat(_First, _Dest))); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    return (_Copy_opt(_First, _Last, _Dest, tmp));
}
template <class _BidIt1, class _BidIt2> inline _BidIt2 copy_backward(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (C0024)
    // Stands in for: return (_Copy_backward_opt(_First, _Last, _Dest, _Ptr_cat(_First, _Dest))); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    return (_Copy_backward_opt(_First, _Last, _Dest, tmp));
}
template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc& _Al, _Nonscalar_ptr_iterator_tag); // body not modelled (try/catch funclet needs a pin, C0025)
template <class _InIt, class _FwdIt, class _Alloc> inline _FwdIt _Uninitialized_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc& _Al)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (C0024)
    // Stands in for: return (_Uninit_copy(_First, _Last, _Dest, _Al, _Ptr_cat(_First, _Dest))); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    return (_Uninit_copy(_First, _Last, _Dest, _Al, tmp));
}
template <class _FwdIt, class _Diff, class _Tval, class _Alloc>
void _Uninit_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al, _Nonscalar_ptr_iterator_tag); // body not modelled (try/catch funclet needs a pin, C0025)
template <class _FwdIt, class _Diff, class _Tval, class _Alloc> inline void _Uninitialized_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (C0024)
    // Stands in for: _Uninit_fill_n(_First, _Count, _Val, _Al, _Ptr_cat(_First, _First)); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    _Uninit_fill_n(_First, _Count, _Val, _Al, tmp);
}
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* _Ptr);
    basic_string(const basic_string& _Right);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, npos); }
    basic_string& operator=(const E* _Ptr) { return assign(_Ptr); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    basic_string& assign(const E* _Ptr);
    static const unsigned int npos = (unsigned int)(-1);

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _Alval;                       // 0x00
    union {
        E _Buf[16];
        E* _Ptr;
    } _Bx;                             // 0x04
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
template <class T, class A = allocator<T> > class vector {
public:
    class iterator {
    public:
        iterator(T* _Ptr) : _Myptr(_Ptr) {}
        T& operator*() const { return *_Myptr; }
        T* operator->() const { return (&**this); }
        iterator& operator++() { ++_Myptr; return *this; }
        bool operator!=(const iterator& _Right) const { return _Myptr != _Right._Myptr; }
        iterator operator+(int _Off) const { return iterator(_Myptr + _Off); }
        T* _Myptr;
    };
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~vector() { _Tidy(); }
    unsigned int capacity() const { return (_Myfirst == 0 ? 0 : _Myend - _Myfirst); }
    iterator begin() { return iterator(_Myfirst); }
    iterator end() { return iterator(_Mylast); }
    void resize(unsigned int _Newsize) { resize(_Newsize, T()); }
    void resize(unsigned int _Newsize, T _Val)
    {
        if (size() < _Newsize)
            _Insert_n(end(), _Newsize - size(), _Val);
        else if (_Newsize < size())
            erase(begin() + _Newsize, end());
    }
    unsigned int size() const { return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst); }
    iterator erase(iterator _First, iterator _Last)
    {
        if (_First != _Last) {
            T* _Ptr = copy(_Last._Myptr, _Mylast, _First._Myptr);
            _Destroy(_Ptr, _Mylast);
            _Mylast = _Ptr;
        }
        return (_First);
    }

protected:
    void _Destroy(T* _First, T* _Last) { _Destroy_range(_First, _Last, this->_Alval); }
    void _Tidy();
    void _Insert_n(iterator _Where, unsigned int _Count, const T& _Val);
    template <class _Iter> T* _Ucopy(_Iter _First, _Iter _Last, T* _Ptr)
    {
        return (_Uninitialized_copy(_First, _Last, _Ptr, this->_Alval));
    }
    T* _Ufill(T* _Ptr, unsigned int _Count, const T& _Val)
    {
        _Uninitialized_fill_n(_Ptr, _Count, _Val, this->_Alval);
        return (_Ptr + _Count);
    }

private:
    A _Alval;                          // 0x00
    T* _Myfirst;                       // 0x04
    T* _Mylast;                        // 0x08
    T* _Myend;                         // 0x0C
};
template <class E, class T, class A>
bool operator<(const basic_string<E, T, A>& _Left, const basic_string<E, T, A>& _Right);
template <class T1, class T2> struct pair {
    pair(const T1& _Val1, const T2& _Val2);

    T1 first;                          // 0x00
    T2 second;
};
// !FAKE: inliner; VC 7.1 <utility> body defined out of class (in-class it is inline); retail calls the ctor out of line
// and this unit must emit its own byte-equal alias of the fold 0x00100D84 (C0233 Fix 1): declared only, the call
// binds to Whammy.obj's unmatched inline copy at relink (.text vsize +0x1E)
// Stands in for: pair(const T1& _Val1, const T2& _Val2) : first(_Val1), second(_Val2) {} (in class)
template <class T1, class T2> pair<T1, T2>::pair(const T1& _Val1, const T2& _Val2) : first(_Val1), second(_Val2) {}
template <class T> struct less {
    bool operator()(const T& _Left, const T& _Right) const { return (_Left < _Right); }
};
template <class K, class T, class Pr, class A, bool Mfl> class _Tmap_traits { // VC 7.1 <map>, the members _Lbound uses
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
    typedef Pr key_compare;
    typedef typename A::template rebind<value_type>::other allocator_type;
    static const K& _Kfn(const value_type& _Val) { return (_Val.first); }
    Pr comp;                           // 0x00
};
template <class Traits> class _Tree_nod : public Traits {
protected:
    typedef typename Traits::value_type value_type;

public:
    struct _Node;
    typedef _Node* _Genptr;
    struct _Node {
        _Genptr _Left;                 // 0x00
        _Genptr _Parent;               // 0x04
        _Genptr _Right;                // 0x08
        value_type _Myval;             // 0x0C
        char _Color;
        char _Isnil;
    };
    typename Traits::allocator_type::template rebind<_Node>::other _Alnod; // 0x01
};
template <class Traits> class _Tree_ptr : public _Tree_nod<Traits> {
protected:
    typedef typename _Tree_nod<Traits>::_Node _Node;
    typename Traits::allocator_type::template rebind<_Node*>::other _Alptr; // 0x02
};
template <class Traits> class _Tree_val : public _Tree_ptr<Traits> {
protected:
    typename Traits::allocator_type _Alval; // 0x03
};
template <class Traits> class _Tree : public _Tree_val<Traits> {
public:
    typedef _Tree_val<Traits> _Mybase;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

protected:
    typedef typename _Tree_nod<Traits>::_Node _Node;
    typedef _Node* _Nodeptr;

    static char& _Isnil(_Nodeptr _Pnode) { return ((char&)(*_Pnode)._Isnil); }
    static const key_type& _Key(_Nodeptr _Pnode) { return (_Mybase::_Kfn(_Myval(_Pnode))); }
    static _Nodeptr& _Left(_Nodeptr _Pnode) { return ((_Nodeptr&)(*_Pnode)._Left); }
    static _Nodeptr& _Parent(_Nodeptr _Pnode) { return ((_Nodeptr&)(*_Pnode)._Parent); }
    static _Nodeptr& _Right(_Nodeptr _Pnode) { return ((_Nodeptr&)(*_Pnode)._Right); }
    static value_type& _Myval(_Nodeptr _Pnode) { return ((value_type&)(*_Pnode)._Myval); }

    _Nodeptr _Lbound(const key_type& _Keyval) const
    {
        _Nodeptr _Pnode = _Root();
        _Nodeptr _Wherenode = _Myhead;

        while (!_Isnil(_Pnode))
            if (this->comp(_Key(_Pnode), _Keyval))
                _Pnode = _Right(_Pnode);
            else {
                _Wherenode = _Pnode;
                _Pnode = _Left(_Pnode);
            }

        return (_Wherenode);
    }
    _Nodeptr& _Root() const { return (_Parent(_Myhead)); }

public:
    // VC 7.1 <xtree> iterators and find, the members MonsterMain::OverrideTexture uses; find's body stays visible:
    // declared only, cl copies the result through the returned pointer (mov eax,[eax]; retail reads [ebp-4])
    class const_iterator {
    public:
        const_iterator() : _Ptr(0) {}
        const_iterator(_Nodeptr _Pnode) : _Ptr(_Pnode) {}
        const value_type& operator*() const { return (_Myval(_Ptr)); }
        bool operator==(const const_iterator& _Right) const { return (_Ptr == _Right._Ptr); }
        bool operator!=(const const_iterator& _Right) const { return (!(*this == _Right)); }
        _Nodeptr _Mynode() const { return (_Ptr); }
        _Nodeptr _Ptr;
    };
    class iterator : public const_iterator {
    public:
        iterator() {}
        iterator(_Nodeptr _Pnode) : const_iterator(_Pnode) {}
        value_type& operator*() const { return ((value_type&)**(const_iterator*)this); }
        value_type* operator->() const { return (&**this); }
    };
    typedef pair<iterator, bool> _Pairib;

    _Tree() { _Init(); }
    iterator end() { return (iterator(_Myhead)); }
    _Pairib insert(const value_type& _Val);
    iterator find(const key_type& _Keyval)
    {
        iterator _Where = lower_bound(_Keyval);
        return (_Where == end() || this->comp(_Keyval, _Key(_Where._Mynode())) ? end() : _Where);
    }
    iterator lower_bound(const key_type& _Keyval) { return (iterator(_Lbound(_Keyval))); }

protected:
    void _Init();

    _Nodeptr _Myhead;                  // 0x04
    unsigned int _Mysize;              // 0x08
};
template <class K, class T, class Pr = less<K>, class A = allocator<pair<const K, T> > >
class map : public _Tree<_Tmap_traits<K, T, Pr, A, false> > { // VC 7.1 <map>, the members the MonsterMain ctor uses
};
template <class T, class A = allocator<T> > class deque { // VC 7.1 <deque>, the members the MonsterMain ctor uses
public:
    deque() : _Map(0), _Mapsize(0), _Myoff(0), _Mysize(0) {}

    A _Alval;                          // 0x00
    T** _Map;                          // 0x04
    unsigned int _Mapsize;             // 0x08
    unsigned int _Myoff;               // 0x0C
    unsigned int _Mysize;              // 0x10
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
class SwampSceneNode;        // NAME: proto-pdb:default.pdb

class DumbBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { --_RefCount; }

    unsigned int _RefCount;            // 0x00
};

template <class T> class Ptr { // NAME: proto-pdb:default.pdb
public:
    ~Ptr()
    {
        if (_Object)
            _Object->SubRef();
    }
    bool IsValid() const { return _Object != 0; }
    const T* operator->() const { return _Object; }

    T* _Object;                        // 0x00
};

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
    void RegisterTimerEvent(unsigned int, float, bool);
    void RemoveTimerEvents();
protected:
    SwampScript(SwampSceneNode* node);
public:

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    SwampScript* _parent;              // 0x24
    char field_28[0x24];               // 0x28
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Normalize();
    Vector3& operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
    Vector3& operator+=(const Vector3& v) { x += v.x; y += v.y; z += v.z; return *this; }

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

// !FAKE: inliner; free inline Vector3 operator+, unit-local (D157); MonsterFall::FrameTick 0x000F3786 84.18 -> 100 (retail inlines the sum; one Vector3 temporary in its frame, V7.3-B3)
inline Vector3 operator+(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
#ifdef NON_MATCHING // D78: no PDB record for these operators; only the guarded Giblet::Update draft uses them
// !FAKE: inliner; hand forms of the inlined Vector3 free operators; retail Giblet::Update shows them (no PDB record), no before/after recorded
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Vector3 operator*(const Vector3& v, float f) { return Vector3(v.x * f, v.y * f, v.z * f); }
#endif

struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion() {}
    Quaternion(float x, float y, float z, float w_) : v(x, y, z), w(w_) {}
    void Apply(const Vector3& in, Vector3& out) const;
    void Set(const Vector3& axis, float angle);
    Quaternion& operator*=(const Quaternion& qp);

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

struct AABox { // NAME: proto-pdb:default.pdb
    Vector3 low;                       // 0x00
    Vector3 high;                      // 0x0C
};
DECOMP_SIZE_ASSERT(AABox, 0x18);
class Vector4 { // NAME: proto-pdb:default.pdb
public:
    void Set(const Vector3& v) { x = v.x; y = v.y; z = v.z; w = 1.0f; }
    operator Vector3() const { return *(const Vector3*)this; }

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Vector4, 0x10);

struct Matrix { // NAME: proto-pdb:default.pdb
    Matrix() {}
    Matrix(const Quaternion& q, const Vector3& t) { Rotation(q); row[3].Set(t); }
    void Zero() { memset(this, 0, sizeof(Matrix)); }
    void Rotation(const Quaternion&);

    Vector4 row[4];                    // 0x00
};
DECOMP_SIZE_ASSERT(Matrix, 0x40);

class BSPQueryResultObject : public DumbBase { // NAME: proto-pdb:default.pdb
public:
    unsigned int HitTag() const { return _tag; }
    float HitDistance() const { return _pct; }
    const Vector4& ImpactPlane() const { return _plane; }

    unsigned int _tag;                 // 0x04
    float _pct;                        // 0x08
    const void* _blindData;            // 0x0C
    Vector4 _plane;                    // 0x10
};

class CollisionResultObject : public BSPQueryResultObject { // NAME: proto-pdb:default.pdb
public:
    bool HitSomething() const { return _tag != 0 || _blindData != 0; }
};

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20
    SwampScript* GetScript() const;
    Vector3 GetFacing() const;
    const Quaternion& SetFacing(const Vector3&);
    void SetOption(unsigned int, bool, bool);
    void SetRenderingSetting(unsigned int, unsigned int, bool);
    void SetScript(const SwampString&);
    void SetScale(Vector3);
    const Vector3& GetScale() const { return _Scale; }
    void SetName(const SwampString& name) { _Name = name; }

    char field_4[0x8 - 0x4];           // 0x04
    SwampString _Name;                 // 0x08
    char field_24[0x40 - 0x24];        // 0x24
    Quaternion _Rotation;              // 0x40
    Vector3 _Scale;                    // 0x50
    char field_5C[0x6C - 0x5C];        // 0x5C
    AABox _BoundingBox;                // 0x6C
    char field_84[0xA4 - 0x84];        // 0x84
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C
    void SetCollidable(bool b) { _collidable = b; }

    char field_A4[0xA8 - 0xA4];        // 0xA4
    bool _collidable;                  // 0xA8
    char field_A9[0xAC - 0xA9];        // 0xA9
};
DECOMP_SIZE_ASSERT(CollidableNode, 0xAC);

class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    float GetRadius() const { return _radius; }

    float _height;                     // 0xAC
    float _radius;                     // 0xB0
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

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    unsigned int GetBoneCount() const;
    const AABox& GetBounds() const;
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle& h);
    T& operator()() { return *_Resource; }

    T* _Resource;                      // 0x00
};

// visible body: cl 13.10 /O1 keeps a handle local in a register only with it (C0136, C0330)
template <class T> ResourceHandle<T>& ResourceHandle<T>::operator=(const ResourceHandle& h)
{
    if (_Resource)
        _Resource->SubRef();
    _Resource = h._Resource;
    if (_Resource)
        _Resource->AddRef();
    return *this;
}

template <class T> class SwampShuffleQueue { // NAME: proto-pdb:default.pdb
public:
    T Fetch();

    std::deque<T> _queue;              // 0x00
};

class MultiAnimation { // NAME: proto-pdb:default.pdb
public:
    SwampShuffleQueue<ResourceHandle<AnimationResource> > _animQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiAnimation, 0x14);

class MultiModel { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<ModelResource> FetchModel() { return _modelQueue.Fetch(); }

    SwampShuffleQueue<ResourceHandle<ModelResource> > _modelQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiModel, 0x14);

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    GatorNode(const ResourceHandle<ModelResource>& mh);
    virtual ~GatorNode();
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Render(const Matrix&) const;                      // vtable+0x20
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30

    void CalcBounds(unsigned int) const;
    void OverrideTexture(const SwampString& original, const SwampString& replacement);

    ResourceHandle<ModelResource> _model; // 0xB4
    char field_B8[0x16C - 0xB8];       // 0xB8
    std::vector<Matrix, std::allocator<Matrix> > _deformMatrices; // 0x16C
    char field_17C[0x200 - 0x17C];     // 0x17C
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

enum CritterType { // NAME: proto-pdb:default.pdb
    CRITTER_TYPE_ENEMY = 0x2
};

// Retail layout (C0147): _deathTemporary 0x252 -> 0x260, _CritterType 0x258 -> 0x268, _health 0x25C -> 0x26C.
class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    virtual void Load(const BeepTDF&);                             // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40
    void MakeDead(bool);
    void PlaySound(const SwampString&, unsigned int, bool, float, float);

    char field_200[0x20C - 0x200];     // 0x200
    Vector3 _Velocity;                 // 0x20C
    SwampString _species;              // 0x218
    char field_234[0x260 - 0x234];     // 0x234
    bool _deathTemporary;              // 0x260 proto 0x252
    char field_261[0x268 - 0x261];     // 0x261
    CritterType _CritterType;          // 0x268 proto 0x258
    int _health;                       // 0x26C proto 0x25C
    char field_270[0x284 - 0x270];     // 0x270
    bool _respectsMonsterGeometry;     // 0x284 proto 0x274
    char field_285[0x2C5 - 0x285];     // 0x285
    bool _pauseDuringWhammy;           // 0x2C5 proto 0x2B5
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
DECOMP_SIZE_ASSERT(CritterManager, 0x2C);

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetElapsedTime() const { return _elapsed; }

    float _elapsed;                    // 0x00
};

class SwampScene { // NAME: proto-pdb:default.pdb
public:
    void AddNode(SwampSceneNode* node, unsigned int);
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }
    SwampScene& GetScene() const { return *_scene; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0x4];                 // 0x08
    SwampScene* _scene;                // 0x0C
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class Globals { // NAME: proto-pdb:default.pdb
public:
    float GetGravity() const { return Gravity; }

    char field_0[0x8C];                // 0x00
    float Gravity;                     // 0x8C
};

extern Globals gSettings; // NAME: proto-pdb:default.pdb

namespace BeepLib { // NAME: proto-pdb:default.pdb
double RandomFloat(float, float);
}

namespace Particle { // NAME: proto-pdb:default.pdb
void MonsterDeath(const Vector3&);
}

struct DamageSourceInfo { // NAME: proto-pdb:default.pdb
    DamageSourceInfo();
    ~DamageSourceInfo();

    SwampString sourceType;            // 0x00
    SwampString attackType;            // 0x1C
    float _multiplier;                 // 0x38
    bool _canBlock;                    // 0x3C
};
DECOMP_SIZE_ASSERT(DamageSourceInfo, 0x40);

class SwampCollide { // NAME: proto-pdb:default.pdb
public:
    static Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float, const GatorNode*, unsigned int);
};

class MonsterGiblets : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    struct Giblet { // NAME: proto-pdb:default.pdb
        void Init(GatorNode*);
        bool Update();

        GatorNode* owner;              // 0x00
        Vector3 location;              // 0x04
        Quaternion rot;                // 0x10
        Vector3 velocity;              // 0x20
        Vector3 rotaxis;               // 0x2C
        bool active;                   // 0x38
    };

    MonsterGiblets(const ResourceHandle<ModelResource>& mh);
    virtual void Update();
    void Explode();

    std::vector<Giblet, std::allocator<Giblet> > _giblets; // 0x200
    int _alive;                        // 0x210
    float _age;                        // 0x214
};
DECOMP_SIZE_ASSERT(MonsterGiblets, 0x218);

class WaitForWhammyMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    WaitForWhammyMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual ~WaitForWhammyMain();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class MonsterFall : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    MonsterFall(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void TimerEvent(unsigned int timerId);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    Critter* GetCritter() { return (Critter*)_node; }
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58

    int _state;                        // 0x4C
    Vector3 _wanderPatrolCenter;       // 0x50
    char field_5C[0xBC - 0x5C];        // 0x5C
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

// FUNCTION: USA 0x000F51F5
// NAME: proto-pdb:default.pdb
// ??_GMonsterMain: compiler-generated with the vtable MonsterMain's ctor emits
class MonsterMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum StandardModelTypes { // NAME: proto-pdb:default.pdb
        STANDARD_MODEL_DISINTEGRATE = 0,
        STANDARD_MODEL_CUT_HORIZONTAL = 1,
        STANDARD_MODEL_CUT_VERTICAL = 2,
        STANDARD_MODEL_GIBLETS = 3
    };
    enum AttackDirection { // NAME: proto-pdb:default.pdb
        ATTACKDIR_NONE = 0,
        ATTACKDIR_STRAIGHT = 1,
        ATTACKDIR_LEFT = 2,
        ATTACKDIR_RIGHT = 3
    };
    virtual void InvalidateScript();                               // vtable+0x60
    virtual void DeathFX();                                        // vtable+0x70
    virtual Vector3 GetAttackVectorStraight();                     // vtable+0x74
    virtual Vector3 GetAttackVectorRight();                        // vtable+0x78
    virtual Vector3 GetAttackVectorLeft();                         // vtable+0x7C
    virtual float GetAttackVectorTolerance();                      // vtable+0x80
    AttackDirection CheckAttackDir();
    virtual void CollidedWith(CollisionType type, SwampSceneNode* critterHit, const Ptr<CollisionResultObject>& cr);
    virtual void HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr);
    ResourceHandle<ModelResource> GetStandardModel(int modelType);
    void UpdateKnockBack();
    void KnockBack(float amount);
    virtual ~MonsterMain();
    MonsterMain(SwampSceneNode* node);
    virtual void Message(SwampScript*, int, void*);
protected:
    void OverrideTexture(const SwampString& name, const SwampString& newtexname);
public:

    ResourceHandle<AnimationResource> _animDamage; // 0xBC
    MultiAnimation _multiAnimScared;   // 0xC0
    MultiAnimation _multiAnimDamageSpin; // 0xD4
    MultiAnimation _multiAnimDamagePunch; // 0xE8
    MultiAnimation _multiAnimDamageDeath; // 0xFC
    MultiAnimation _multiAnimDamageHeadSlam; // 0x110
    MultiAnimation _multiAnimFlatten;  // 0x124
    MultiAnimation _multiAnimFrozen;   // 0x138
    MultiAnimation _multiAnimFrozenRecover; // 0x14C
    MultiAnimation _multiAnimTwister;  // 0x160
    MultiAnimation _multiAnimToxic;    // 0x174
    MultiAnimation _multiAnimJackhammer; // 0x188
    MultiAnimation _multiAnimPoked;    // 0x19C
    ResourceHandle<ModelResource> _modelDisintegrate; // 0x1B0
    MultiAnimation _multiAnimDisintegrate; // 0x1B4
    ResourceHandle<ModelResource> _modelCutHorizontal; // 0x1C8
    MultiAnimation _multiAnimCutHorizontal; // 0x1CC
    ResourceHandle<ModelResource> _modelCutVertical; // 0x1E0
    MultiAnimation _multiAnimCutVertical; // 0x1E4
    MultiModel _multiModelGiblets;     // 0x1F8
    MultiAnimation _multiAnimCelebrate; // 0x20C
    std::map<SwampString, SwampString> _texRemaps; // 0x220
    bool _kickClusters;                // 0x22C
    float _knockBackAmount;            // 0x230
    float _knockBackTimer;             // 0x234
    int _whammyType;                   // 0x238
    ResourceHandle<ModelResource> _modelRestore; // 0x23C
};
DECOMP_SIZE_ASSERT(MonsterMain, 0x240);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

// FUNCTION: USA 0x000F3786
// PROTOTYPE: PREVIEW 0x004DEA06 identical
// NAME: proto-pdb:default.pdb
void MonsterFall::FrameTick()
{
    float elapsed = g_swamp->GetInput().GetElapsedTime();
    Critter* critter = (Critter*)_node;
    Vector3 vel = critter->_Velocity;
    vel.z = 0.0f;
    vel.x = 0.0f;
    vel.y -= critter->GetGravity() * elapsed;
    critter->_Velocity = vel;
    critter->SetWorldPosition(critter->GetWorldPosition() + Vector3(0.0f, vel.y * elapsed, 0.0f));
}

// FUNCTION: USA 0x000F3809
// PROTOTYPE: PREVIEW 0x004DEA89 identical
// NAME: proto-pdb:default.pdb
SwampScript* WaitForWhammyMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("core\\Monster.cpp", 66) WaitForWhammyMain(node);
}

// FUNCTION: USA 0x000F382D
// PROTOTYPE: PREVIEW 0x004DEAAD identical
// NAME: proto-pdb:default.pdb
void WaitForWhammyMain::Message(SwampScript* source, int message, void* data)
{
    if (message == 10) {
        SwampScript* parent = _parent;
        InvalidateScript();
        parent->Message(source, message, data);
    }
}

// FUNCTION: USA 0x000F3852
// PROTOTYPE: PREVIEW 0x004DEAD2 identical
// NAME: proto-pdb:default.pdb
void MonsterMain::UpdateKnockBack()
{
    if (_knockBackTimer > 0.0f) {
        Vector3 vel = ((Critter*)_node)->_Velocity;
        _knockBackTimer -= g_swamp->GetInput().GetElapsedTime();
        if (_knockBackTimer < 0.0f) {
            _knockBackTimer = 0.0f;
            vel.z = 0.0f;
            vel.x = 0.0f;
        } else {
            float move = _knockBackTimer * _knockBackAmount * -2.0f;
            vel.x = move * _node->GetFacing().x;
            vel.z = move * _node->GetFacing().z;
        }
        ((Critter*)_node)->_Velocity = vel;
    }
}

// FUNCTION: USA 0x000F3905
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 84.41, bytes mismatch; wall-d116 (C0324): retail's rsqrtss is inline asm (ebp frame, no and esp,-16); the intrinsic aligns the frame
MonsterMain::AttackDirection MonsterMain::CheckAttackDir()
{
    Vince* vince = pManager->_vinceCache;
    // !FAKE: inliner; pointer locals to the two results, as KnockBack (D117)
    const Vector3* p0 = &_node->GetWorldPosition();
    const Vector3* p1 = &vince->GetWorldPosition();
    Vector3 tovince;
    tovince.x = p1->x - p0->x;
    tovince.z = p1->z - p0->z;
    tovince.y = 0.0f;
    if (tovince.x * tovince.x + tovince.y * tovince.y + tovince.z * tovince.z
        > ((CollidableCylinder*)_node)->GetRadius() * ((CollidableCylinder*)_node)->GetRadius()) {
        float lensq = tovince.x * tovince.x + tovince.y * tovince.y + tovince.z * tovince.z;
        float inv;
        _mm_store_ss(&inv, _mm_rsqrt_ss(_mm_load_ss(&lensq)));
        tovince *= inv;
        {
            // !FAKE: inliner; retail inlines Quaternion::Apply(const Vector3&): node read first, out after the call
            SwampSceneNode* node = _node;
            const Vector3* in = &GetAttackVectorStraight();
            Vector3 r;
            node->_Rotation.Apply(*in, r);
            Vector3 straight = r;
            float d = straight.z * tovince.z + straight.x * tovince.x; // !FAKE: partial-sum stand-in sets the dot order (C0341)
            if (d + straight.y * tovince.y >= GetAttackVectorTolerance())
                return ATTACKDIR_STRAIGHT;
        }
        {
            SwampSceneNode* node = _node;
            const Vector3* in = &GetAttackVectorRight();
            Vector3 r;
            node->_Rotation.Apply(*in, r);
            Vector3 right = r;
            float d = right.z * tovince.z + right.x * tovince.x; // !FAKE: partial-sum stand-in sets the dot order (C0341)
            if (d + right.y * tovince.y >= GetAttackVectorTolerance())
                return ATTACKDIR_RIGHT;
        }
        {
            SwampSceneNode* node = _node;
            const Vector3* in = &GetAttackVectorLeft();
            Vector3 r;
            node->_Rotation.Apply(*in, r);
            Vector3 left = r;
            float d = left.z * tovince.z + left.x * tovince.x; // !FAKE: partial-sum stand-in sets the dot order (C0341)
            if (d + left.y * tovince.y >= GetAttackVectorTolerance())
                return ATTACKDIR_LEFT;
        }
    }
    return ATTACKDIR_NONE;
}
#endif

// FUNCTION: USA 0x000F3AA9
// PROTOTYPE: PREVIEW 0x004DED29 identical
// NAME: proto-pdb:default.pdb
void MonsterGiblets::Giblet::Init(GatorNode* o)
{
    owner = o;
    location = Vector3(0.0f, 0.0f, 0.0f);
    velocity.x = BeepLib::RandomFloat(-0.75f, 0.75f);
    velocity.y = gSettings.GetGravity() * BeepLib::RandomFloat(0.25f, 0.75f);
    velocity.z = BeepLib::RandomFloat(-0.75f, 0.75f);
    rot = Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
    rotaxis.x = BeepLib::RandomFloat(-1.0f, 1.0f);
    rotaxis.y = BeepLib::RandomFloat(-1.0f, 1.0f);
    rotaxis.z = BeepLib::RandomFloat(-1.0f, 1.0f);
    active = true;
}

// FUNCTION: USA 0x000F3C01
// PROTOTYPE: PREVIEW 0x004DEE69 identical
// NAME: proto-pdb:default.pdb
void MonsterMain::KnockBack(float amount)
{
    Vince* vince = pManager->_vinceCache;
    if (vince) {
        // !FAKE: inliner; pointer locals to the calls and the node read first; retail reads both results through
        // the returned eax and loads _node before the first call (D117)
        SwampSceneNode* v0 = _node;
        const Vector3* v1 = &vince->GetWorldPosition();
        const Vector3* v2 = &v0->GetWorldPosition();
        Vector3 totarget;
        totarget.x = v2->x - v1->x;
        totarget.z = v2->z - v1->z;
        totarget.y = 0.0f;
        totarget.Normalize();
        _node->SetFacing(Vector3(-totarget.x, -totarget.y, -totarget.z));
        _knockBackTimer = 0.5f;
        _knockBackAmount = amount;
    }
}

// FUNCTION: USA 0x000F3C8C
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 99.07407, bytes mismatch +0x135 (544 B, size equal); codegen class: x87 scheduling, one lea esi
// of the reflect's copy lands one fmul early; follows from the operator+ hand form below (retail inlines it, ours won't)
// T11.c1 (7.1): 11 free probes (dot term operand orders, 2.0f placement, v2/v3 order, const v3, split/temp/pointer forms of
// the reflect statement) leave lea esi one fmul early or worsen
bool MonsterGiblets::Giblet::Update()
{
    if (!active)
        return true;
    const float elapsedTime = g_swamp->GetInput().GetElapsedTime();
    Vector3 vel = velocity;
    // !FAKE: inliner; neutral locals v0, v1, p; hand form of the inline operator+ on the returned position, which
    // cl 13.10 /O1 keeps out of line here (retail inlines it and reads the result through eax); the two pointers to
    // location set the x87 operand order (x reads the result first, y and z read location first)
    // Stands in for: Vector3 loc = owner->GetWorldPosition() + location;
    const Vector3* v1 = &location;
    const Vector3* p = &owner->GetWorldPosition();
    const Vector3* v0 = &location;
    Vector3 loc(p->x + v1->x, p->y + v0->y, p->z + v0->z);
    vel.y -= gSettings.GetGravity() * elapsedTime;
    Vector3 deltaV = vel * elapsedTime;
    Ptr<CollisionResultObject> cr = SwampCollide::CheckLine(loc, loc + deltaV, 0.005f, 0, 0);
    loc += deltaV * cr->HitDistance();
    if (cr->HitSomething()) {
        if (cr->HitTag() & 0x400) {
            active = false;
            return false;
        }
        // !FAKE: inliner; neutral locals v2, v3; retail copies the impact plane twice (-0x2C, -0x38) and reads the
        // dot product from the second copy
        Vector3 v2 = cr->ImpactPlane();
        Vector3 v3 = cr->ImpactPlane();
        vel = (vel - v2 * (2.0f * (vel.x * v3.x + v3.y * vel.y + vel.z * v3.z))) * 0.7f;
        if (vel.y < 0.1f) {
            active = false;
            return true;
        }
    }
    velocity = vel;
    location = loc - owner->GetWorldPosition();
    Quaternion q;
    q.Set(rotaxis, elapsedTime * 1.5f);
    rot *= q;
    return true;
}
#endif

// FUNCTION: USA 0x000F3EFE
// PROTOTYPE: PREVIEW 0x004DF17E identical
// NAME: proto-pdb:default.pdb
void MonsterGiblets::Explode()
{
    _alive = _model().GetBoneCount();
    for (std::vector<Giblet, std::allocator<Giblet> >::iterator it = _giblets.begin(); it != _giblets.end(); ++it)
        it->Init(this);
}

// FUNCTION: USA 0x000F4E73
// NAME: proto-pdb:default.pdb
MonsterGiblets::MonsterGiblets(const ResourceHandle<ModelResource>& mh) : GatorNode(mh), _age(0.0f)
{
    SetName("MonsterGiblets");
    SetCollidable(false);
    _deformMatrices.resize(_model().GetBoneCount());
    for (std::vector<Matrix, std::allocator<Matrix> >::iterator it = _deformMatrices.begin(); it != _deformMatrices.end(); ++it) {
        // !FAKE: inliner; hand-inlined call; Matrix::Identity stays out of line at /O1 x87, retail inlines it (as the VinceGiblets ctor, Blender.cpp)
        // Stands in for: it->Identity()
        it->Zero();
        it->row[0].x = it->row[1].y = it->row[2].z = it->row[3].w = 1.0f;
    }
    _BoundingBox = _model().GetBounds();
    _giblets.resize(_model().GetBoneCount());
}

// FUNCTION: USA 0x000F5020
// NAME: proto-pdb:default.pdb
MonsterMain::MonsterMain(SwampSceneNode* node) : CritterMain(node), _kickClusters(true), _knockBackAmount(0.0f), _knockBackTimer(0.0f)
{
    GetCritter()->_CritterType = CRITTER_TYPE_ENEMY;
    GetCritter()->_pauseDuringWhammy = true;
    GetCritter()->_deathTemporary = true;
    GetCritter()->_respectsMonsterGeometry = true;
    _wanderPatrolCenter = _node->GetWorldPosition();
}

// FUNCTION: USA 0x000F3F35
// PROTOTYPE: PREVIEW 0x004DF1B5 identical
// NAME: proto-pdb:default.pdb
void MonsterGiblets::Update()
{
    for (std::vector<Giblet, std::allocator<Giblet> >::iterator it = _giblets.begin(); it != _giblets.end(); ++it) {
        if (it->active && !it->Update())
            --_alive;
    }
    if (_alive == 0)
        Invalidate();

    std::vector<Giblet, std::allocator<Giblet> >::iterator git = _giblets.begin() + 2;
    std::vector<Matrix, std::allocator<Matrix> >::iterator dit = _deformMatrices.begin() + 2;
    for (; git != _giblets.end(); ++git, ++dit) {
        // !FAKE: inliner; hand form of the inline Matrix(const Quaternion&, const Vector3&) ctor (C0191); retail
        // inlines it, cl 13.10 /O1 keeps the ctor out of line; neutral local
        Matrix v0;
        v0.Rotation(git->rot);
        v0.row[3].Set(git->location);
        *dit = v0;
    }

    _age += g_swamp->GetInput().GetElapsedTime();
    float alpha = 1.0f - _age;
    if (alpha < 0.0f)
        Invalidate();
    SetOption(8, true, true);
    SetRenderingSetting(0, (unsigned int)(alpha * 255.0f), true);
    CalcBounds(0);
}

// FUNCTION: USA 0x000F41B9
// PROTOTYPE: PREVIEW 0x004DF439 identical
// NAME: proto-pdb:default.pdb
void MonsterFall::TimerEvent(unsigned int timerId)
{
    InvalidateScript();
    Critter* critter = (Critter*)_node;
    critter->GetScript()->Message(this, 20, (void*)-1);
    critter->MakeDead(false);
}

// FUNCTION: USA 0x000F41E6
// NAME: proto-pdb:default.pdb
MonsterFall::MonsterFall(SwampSceneNode* node)
    : SwampScript(node)
{
    RegisterFrameTick();
    RegisterTimerEvent(0, 2.0f, false);
    // !FAKE: c2 register allocation; dummy local; retail loads _node into edi before the string temp (82.33 -> 100.0)
    // Stands in for: ((Critter*)_node)->PlaySound("monsterpush", 0x28, true, 0.0f, 0.0f);
    Critter* p = (Critter*)_node;
    p->PlaySound("monsterpush", 0x28, true, 0.0f, 0.0f);
}

// FUNCTION: USA 0x000F425A
// PROTOTYPE: PREVIEW 0x004DF4DA near-identical
// NAME: proto-pdb:default.pdb
void MonsterMain::HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr)
{
    if (((Critter*)_node)->_health > 0) {
        Vince* vince = pManager->_vinceCache;
        if (vince == critterHitBy) {
            DamageSourceInfo dsi;
            dsi.attackType = "bump";
            dsi.sourceType = ((Critter*)_node)->_species;
            vince->GetScript()->Message(this, 0, &dsi);
        }
    }
}

// FUNCTION: USA 0x000F42CA
// NAME: proto-pdb:default.pdb
void MonsterMain::CollidedWith(CollisionType type, SwampSceneNode* critterHit, const Ptr<CollisionResultObject>& cr)
{
    if (cr.IsValid() && (cr->HitTag() & 0x400)) {
        UnRegisterFrameTick();
        RemoveTimerEvents();
        _node->SetScript("monsterfall");
        return;
    }
    if (pManager->_vinceCache == critterHit)
        HitBy(type, critterHit, cr);
    CritterMain::CollidedWith(type, critterHit, cr);
}

// FUNCTION: USA 0x000F4343
// PROTOTYPE: PREVIEW 0x004DF5C3 identical
// NAME: proto-pdb:default.pdb
SwampScript* MonsterFall::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("core\\Monster.cpp", 21) MonsterFall(node);
}

// FUNCTION: USA 0x000F4C7B
// PROTOTYPE: PREVIEW 0x004DFF80 identical
// NAME: proto-pdb:default.pdb
ResourceHandle<ModelResource> MonsterMain::GetStandardModel(int modelType)
{
    ResourceHandle<ModelResource> mh;
    switch (modelType) {
    case STANDARD_MODEL_DISINTEGRATE:
        mh = _modelDisintegrate;
        break;
    case STANDARD_MODEL_CUT_HORIZONTAL:
        mh = _modelCutHorizontal;
        break;
    case STANDARD_MODEL_CUT_VERTICAL:
        mh = _modelCutVertical;
        break;
    case STANDARD_MODEL_GIBLETS:
        mh = _multiModelGiblets.FetchModel();
        break;
    }
    return mh;
}

// FUNCTION: USA 0x000F4CF0
// NAME: proto-pdb:default.pdb
void MonsterMain::OverrideTexture(const SwampString& name, const SwampString& newtexname)
{
    std::map<SwampString, SwampString>::iterator it = _texRemaps.find(name);
    if (it != _texRemaps.end())
        it->second = newtexname;
    else
        _texRemaps.insert(std::map<SwampString, SwampString>::value_type(name, newtexname));
    GetCritter()->OverrideTexture(name, newtexname);
}

// FUNCTION: USA 0x000F4F77
// NAME: proto-pdb:default.pdb
void MonsterMain::DeathFX()
{
    Particle::MonsterDeath(_node->GetWorldPosition());
    ResourceHandle<ModelResource> mh = GetStandardModel(STANDARD_MODEL_GIBLETS);
    if (mh._Resource) {
        // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
        MonsterGiblets* p = new("core\\Monster.cpp", 451) MonsterGiblets(mh);
        p->SetWorldPosition(_node->GetWorldPosition());
        p->SetScale(_node->GetScale());
        p->Explode();
        g_swamp->GetScene().AddNode(p, 0);
    }
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x000F5211
// NAME: proto-pdb:default.pdb
MonsterFall::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("MonsterFall", creationFunc);
}

// FUNCTION: USA 0x000F524D
// NAME: proto-pdb:default.pdb
WaitForWhammyMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WaitForWhammyMain", creationFunc);
}

// FUNCTION: USA 0x000F36DE
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff None, bytes match (masked 0) (6.5 T12.c9): fold-name wall; the delinked cut names this VA
// ?InvalidateScript@VinceBlowBack@@UAEXXZ (another class's member, not definable here); claim waits on the cut name
// need: a delinked cut that names 0x000F36DE by this unit's own fold alias ?InvalidateScript@MonsterMain@@UAEXXZ
// (symbols_pin.txt holds both aliases, both disasm-verified); 9.1 T6.c4 screen, not re-drafted
void MonsterMain::InvalidateScript()
{
    SwampScript::InvalidateScript();
}
#endif

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

// FUNCTION: USA 0x000F3B9F
// NAME: proto-pdb:default.pdb
template void std::_Construct<ResourceHandle<TextureResource>,ResourceHandle<TextureResource> >(ResourceHandle<TextureResource> *,ResourceHandle<TextureResource> const &);

// FUNCTION: USA 0x000F3BEB
// NAME: proto-pdb:default.pdb
template void std::_Construct<MonsterGiblets::Giblet,MonsterGiblets::Giblet>(MonsterGiblets::Giblet *,MonsterGiblets::Giblet const &);

// FUNCTION: USA 0x000F36E3
// NAME: proto-pdb:default.pdb
template unsigned int std::vector<MonsterGiblets::Giblet,std::allocator<MonsterGiblets::Giblet> >::size()const;

// FUNCTION: USA 0x000F36F9
// NAME: proto-pdb:default.pdb
template unsigned int std::vector<MonsterGiblets::Giblet,std::allocator<MonsterGiblets::Giblet> >::capacity()const;

// FUNCTION: USA 0x000F370F
// NAME: proto-pdb:default.pdb
template void std::fill<MonsterGiblets::Giblet *,MonsterGiblets::Giblet>(MonsterGiblets::Giblet *,MonsterGiblets::Giblet *,MonsterGiblets::Giblet const &);

// FUNCTION: USA 0x000F3732
// NAME: proto-pdb:default.pdb
template MonsterGiblets::Giblet * std::_Copy_opt<MonsterGiblets::Giblet *,MonsterGiblets::Giblet *>(MonsterGiblets::Giblet *,MonsterGiblets::Giblet *,MonsterGiblets::Giblet *,std::_Nonscalar_ptr_iterator_tag);

// FUNCTION: USA 0x000F375C
// NAME: proto-pdb:default.pdb
template MonsterGiblets::Giblet * std::_Copy_backward_opt<MonsterGiblets::Giblet *,MonsterGiblets::Giblet *>(MonsterGiblets::Giblet *,MonsterGiblets::Giblet *,MonsterGiblets::Giblet *,std::_Nonscalar_ptr_iterator_tag);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x000F3BB7
// NAME: proto-pdb:default.pdb
template MonsterGiblets::Giblet * std::copy<MonsterGiblets::Giblet *,MonsterGiblets::Giblet *>(MonsterGiblets::Giblet *,MonsterGiblets::Giblet *,MonsterGiblets::Giblet *);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x000F3BD1
// NAME: proto-pdb:default.pdb
template MonsterGiblets::Giblet * std::copy_backward<MonsterGiblets::Giblet *,MonsterGiblets::Giblet *>(MonsterGiblets::Giblet *,MonsterGiblets::Giblet *,MonsterGiblets::Giblet *);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x000F4053
// NAME: proto-pdb:default.pdb
template MonsterGiblets::Giblet * std::_Uninitialized_copy<MonsterGiblets::Giblet *,MonsterGiblets::Giblet *,std::allocator<MonsterGiblets::Giblet> >(MonsterGiblets::Giblet *,MonsterGiblets::Giblet *,MonsterGiblets::Giblet *,std::allocator<MonsterGiblets::Giblet> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x000F414E
// NAME: proto-pdb:default.pdb
template void std::_Uninitialized_fill_n<MonsterGiblets::Giblet *,unsigned int,MonsterGiblets::Giblet,std::allocator<MonsterGiblets::Giblet> >(MonsterGiblets::Giblet *,unsigned int,MonsterGiblets::Giblet const &,std::allocator<MonsterGiblets::Giblet> &);

// FUNCTION: USA 0x000F4136
// NAME: proto-pdb:default.pdb
template MonsterGiblets::Giblet * std::vector<MonsterGiblets::Giblet,std::allocator<MonsterGiblets::Giblet> >::_Ucopy<MonsterGiblets::Giblet *>(MonsterGiblets::Giblet *,MonsterGiblets::Giblet *,MonsterGiblets::Giblet *);

// FUNCTION: USA 0x000F4197
// NAME: proto-pdb:default.pdb
template MonsterGiblets::Giblet * std::vector<MonsterGiblets::Giblet,std::allocator<MonsterGiblets::Giblet> >::_Ufill(MonsterGiblets::Giblet *,unsigned int,MonsterGiblets::Giblet const &);

// FUNCTION: USA 0x000F416B
// NAME: proto-pdb:default.pdb
template std::vector<MonsterGiblets::Giblet,std::allocator<MonsterGiblets::Giblet> >::iterator std::vector<MonsterGiblets::Giblet,std::allocator<MonsterGiblets::Giblet> >::erase(std::vector<MonsterGiblets::Giblet,std::allocator<MonsterGiblets::Giblet> >::iterator,std::vector<MonsterGiblets::Giblet,std::allocator<MonsterGiblets::Giblet> >::iterator);

// FUNCTION: USA 0x000F4593
// NAME: proto-pdb:default.pdb
template void std::vector<MonsterGiblets::Giblet,std::allocator<MonsterGiblets::Giblet> >::resize(unsigned int);

// FUNCTION: USA 0x000F453E
// NAME: proto-pdb:default.pdb
template void std::vector<MonsterGiblets::Giblet,std::allocator<MonsterGiblets::Giblet> >::resize(unsigned int,MonsterGiblets::Giblet);

// FUNCTION: USA 0x000F4101
// NAME: proto-pdb:default.pdb
template std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::_Node * std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::_Lbound(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &)const;
