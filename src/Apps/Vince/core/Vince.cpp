// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Apps/Vince/core/CritterMain.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Libs/BeepLib/include/BeepLib.h"

class CarriedObject;
class FireFlyNode;
class SoundNode;
class SoundResource;

struct Vector2 {
    float u;                           // 0x00
    float v;                           // 0x04
};
DECOMP_SIZE_ASSERT(Vector2, 0x8);

struct _XINPUT_GAMEPAD {
    unsigned short wButtons;           // 0x00
    unsigned char bAnalogButtons[8];   // 0x02
    short sThumbLX;                    // 0x0A
    short sThumbLY;                    // 0x0C
    short sThumbRX;                    // 0x0E
    short sThumbRY;                    // 0x10
};
DECOMP_SIZE_ASSERT(_XINPUT_GAMEPAD, 0x12);

class SwampGamePad {
public:
    Vector2 GetRightStick() const;

private:
    static void AdjustForDeadzone(Vector2&);

public:
    char field_0[0x2C];                // 0x00 (_handle .. _rumblePattern; not reached)
    _XINPUT_GAMEPAD _current;          // 0x2C
    _XINPUT_GAMEPAD _previous;         // 0x3E
    char field_50[0x98 - 0x50];        // 0x50 (not reached)
};
DECOMP_SIZE_ASSERT(SwampGamePad, 0x98);

class SoundManager {
public:
    static void PlaySound(const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach, float minDist3D, float maxDist3D);
    static SoundNode* CreateSound(const ResourceHandle<SoundResource>& sh, const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach);
    static SoundNode* CreateSound(const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach);
};

enum {
    MESSAGE_GAMESTART = 0x6,
    MESSAGE_WHAMMY_START = 0x9,
    MESSAGE_ENEMY_KILLED = 0xB
};

enum VinceAnimState {
    ANIM_STATE_THROW = 0x14,
    STATE_PICKINGUP = 0x15,
    STATE_DROPPING = 0x16,
    ANIM_STATE_NONE = 0x17
};

class FireFlyNode : public SwampSceneNode {
public:
    void StopSpawning();
    void SetUseParentBone(int bone) { _useParentBoneIndex = bone; }

    char field_A4[0xCE - 0xA4];        // 0xA4 (_spawnTime .. _playing; not reached)
    bool _deleteWhenDone;              // 0xCE
    char field_CF[0xD4 - 0xCF];        // 0xCF (_live; not reached)
    int _useParentBoneIndex;           // 0xD4
    char field_D8[0xE8 - 0xD8];        // 0xD8 (not reached)
};
DECOMP_SIZE_ASSERT(FireFlyNode, 0xE8);

class SwampParticleManager { // NAME: proto-pdb:default.pdb
public:
    FireFlyNode* Create(const SwampString& s, const SwampString& type, bool autostart);
};
extern SwampParticleManager* g_particleManager; // NAME: proto-pdb:default.pdb

inline void* operator new(unsigned int, void* _Where) { return _Where; }

namespace std {
// VC 7.1 <xmemory>/<memory>/<deque> bodies for the deque<Hint> rows (C0132); retail calls _Uninitialized_copy,
// fill_n and deque::_Xlen out of line at named fold VAs (0x0007F3FD, 0x00033F35, 0x0001D5C2): the first and the
// last declared only (as VinceSpring.cpp)
struct _Scalar_ptr_iterator_tag {};
template <class _T1, class _T2> inline void _Construct(_T1* _Ptr, const _T2& _Val)
{
    new ((void*)_Ptr) _T1(_Val);
}
template <class T> class allocator {
public:
    typedef T* pointer;
    typedef unsigned int size_type;
    template <class _Other> struct rebind {
        typedef allocator<_Other> other;
    };
    void deallocate(pointer _Ptr, size_type) { operator delete(_Ptr); }
    pointer allocate(size_type _Count)
    {
        // !FAKE: hand-inline; inliner; std::_Allocate has no PDB, public or symbols name (provenance untagged)
        // Stands in for: return (_Allocate(_Count, (pointer)0));
        return ((pointer)operator new(_Count * sizeof(T)));
    }
    void construct(pointer _Ptr, const T& _Val) { _Construct(_Ptr, _Val); }
    unsigned int max_size() const
    {
        unsigned int _Count = (unsigned int)(-1) / sizeof(T);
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
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged) (C0024)
    // Stands in for: _Uninit_fill_n(_First, _Count, _Val, _Al, _Ptr_cat(_First, _First));
    _Scalar_ptr_iterator_tag tmp;
    _Uninit_fill_n(_First, _Count, _Val, _Al, tmp);
}
template <class _Ty, class _Alloc>
inline void _Destroy_range(_Ty* _First, _Ty* _Last, _Alloc& _Al, _Scalar_ptr_iterator_tag)
{
}
template <class _Ty, class _Alloc> inline void _Destroy_range(_Ty* _First, _Ty* _Last, _Alloc& _Al)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged) (C0024)
    // Stands in for: _Destroy_range(_First, _Last, _Al, _Ptr_cat(_First, _Last));
    _Scalar_ptr_iterator_tag tmp;
    _Destroy_range(_First, _Last, _Al, tmp);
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
template <class T, class A = allocator<T> > class deque : public _Deque_val<T, A> {
public:
    unsigned int size() const { return _Mysize; }
    enum {
        _DEQUEMAPSIZ = 8,
        _DEQUESIZ = sizeof(T) <= 1 ? 16 : sizeof(T) <= 2 ? 8 : sizeof(T) <= 4 ? 4 : sizeof(T) <= 8 ? 2 : 1
    };
    typedef unsigned int size_type;
    typedef T* _Tptr;
    typedef _Tptr* _Mapptr;
    size_type max_size() const { return (this->_Alval.max_size()); }
    void push_back(const T& _Val)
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
    // !FAKE: c2 noreturn; declaration-only __declspec(noreturn) _Xlen; without: _Growmap<Hint> differs at +0xA -> with: byte-equal (6.5 T13.c2, as VinceSpring.cpp V6.3-N2)
    // retail calls the named fold VA 0x0001D5C2 out of line and _Growmap does not reload eax after it
    __declspec(noreturn) void _Xlen() const;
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

public:
    class const_iterator {
    public:
        const_iterator(unsigned int _Off, const deque* _Pdeque) : _Mycont(_Pdeque), _Myoff(_Off) {}
        const T& operator*() const
        {
            unsigned int _Block = _Myoff / _DEQUESIZ;
            unsigned int _Off = _Myoff - _Block * _DEQUESIZ;
            if (_Mycont->_Mapsize <= _Block)
                _Block -= _Mycont->_Mapsize;
            return ((_Mycont->_Map)[_Block][_Off]);
        }

        const deque* _Mycont;          // 0x00
        unsigned int _Myoff;           // 0x04
    };
    class iterator : public const_iterator {
    public:
        iterator(unsigned int _Off, const deque* _Pdeque) : const_iterator(_Off, _Pdeque) {}
        T& operator*() const { return ((T&)**(const_iterator*)this); }
    };
    iterator begin() { return (iterator(_Myoff, this)); }
    T& front() { return (*begin()); }

    T** _Map;                          // 0x04
    unsigned int _Mapsize;             // 0x08
    unsigned int _Myoff;               // 0x0C
    unsigned int _Mysize;              // 0x10
};
template <class T, class A = allocator<T> > class vector {
public:
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    unsigned int size() const;
    void push_back(const T& _Val);

    A _Alval;                          // 0x00
    T* _Myfirst;                       // 0x04
    T* _Mylast;                        // 0x08
    T* _Myend;                         // 0x0C
};
template <class E, class T, class A>
bool operator<(const basic_string<E, T, A>& _Left, const basic_string<E, T, A>& _Right);
template <class T> struct less {
    bool operator()(const T& _Left, const T& _Right) const { return (_Left < _Right); }
};
template <class K, class Pr, class A, bool Mfl> class _Tset_traits {
public:
    typedef K key_type;
    typedef K value_type;
    Pr comp;
};
template <class Tr> class _Tree_nod : public Tr {
protected:
    struct _Node {
        _Node* _Left;                  // 0x00
        _Node* _Parent;                // 0x04
        _Node* _Right;                 // 0x08
        typename Tr::value_type _Myval; // 0x0C
        char _Color;
        char _Isnil;
    };
};
template <class Tr> class _Tree : public _Tree_nod<Tr> {
    typedef typename _Tree_nod<Tr>::_Node _Node;
protected:
    typedef _Node* _Nodeptr;
    static char& _Isnil(_Nodeptr _Pnode) { return ((char&)(*_Pnode)._Isnil); }
    static const typename Tr::key_type& _Key(_Nodeptr _Pnode) { return ((*_Pnode)._Myval); }
    static _Nodeptr& _Left(_Nodeptr _Pnode) { return ((_Nodeptr&)(*_Pnode)._Left); }
    static _Nodeptr& _Parent(_Nodeptr _Pnode) { return ((_Nodeptr&)(*_Pnode)._Parent); }
    static _Nodeptr& _Right(_Nodeptr _Pnode) { return ((_Nodeptr&)(*_Pnode)._Right); }
    _Nodeptr& _Root() const { return (_Parent(_Myhead)); }

public:
    class const_iterator {
    public:
        const_iterator(_Nodeptr _Pnode) : _Ptr(_Pnode) {}
        bool operator==(const const_iterator& _Right) const { return (_Ptr == _Right._Ptr); }
        bool operator!=(const const_iterator& _Right) const { return (!(*this == _Right)); }
        _Nodeptr _Mynode() const { return (_Ptr); }
        _Nodeptr _Ptr;
    };
    class iterator : public const_iterator {
    public:
        iterator(_Nodeptr _Pnode) : const_iterator(_Pnode) {}
    };
    iterator end() { return (iterator(_Myhead)); }
    iterator lower_bound(const typename Tr::key_type& _Keyval) { return (iterator(_Lbound(_Keyval))); }
    iterator find(const typename Tr::key_type& _Keyval)
    {
        iterator _Where = lower_bound(_Keyval);
        return (_Where == end() || this->comp(_Keyval, _Key(_Where._Mynode())) ? end() : _Where);
    }

protected:
    _Nodeptr _Lbound(const typename Tr::key_type& _Keyval) const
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

private:
    char _Alval;                       // 0x01
    _Node* _Myhead;                    // 0x04
    unsigned int _Mysize;              // 0x08
};
template <class K, class Pr = less<K>, class A = allocator<K> > class set
    : public _Tree<_Tset_traits<K, Pr, A, false> > {
};
}

class MusicManager {
public:
    struct Overlay;

    void PopOverlay(const SwampString& name);
    void PushOverlay(const SwampString& name, bool loop, SwampScript* scriptToNotify);
    void ClearOverlays();

    char field_0[0x88];                // 0x00 (_stream1 .. ; not reached)
    std::vector<Overlay> _overlay;     // 0x88
    char field_98[0xC0 - 0x98];        // 0x98 (_time ..; not reached)
};
DECOMP_SIZE_ASSERT(MusicManager, 0xC0);
extern MusicManager* g_MusicManager; // NAME: proto-pdb:default.pdb

class HeatShimmer : public SwampSceneNode {
public:
    HeatShimmer(const Vector3& ellipsoidRadius);

    char field_A4[0xE0 - 0xA4];        // 0xA4 (not reached)
};
DECOMP_SIZE_ASSERT(HeatShimmer, 0xE0);

template <class T> class SwampShuffleQueue {
public:
    T Fetch();
    void PushBack(T v);
    unsigned int Size() const { return _queue.size(); }

    std::deque<T> _queue;              // 0x00
};

class Globals {
public:
    int GetWhammyBeads() const { return _whammyBeads; }
    float GetGravity() const { return Gravity; }
    float GetVinceSlopTime() const { return _vinceSlopTime; }
    int GetVinceQuipChanceDamage() const { return _vinceQuipChanceDamage; }
    int GetVinceQuipChancePickup() const { return _vinceQuipChancePickup; }
    int GetVinceQuipChanceResurrect() const { return _vinceQuipChanceResurrect; }
    int GetVinceQuipChanceMonsterKilled() const { return _vinceQuipChanceMonsterKilled; }

    char field_0[0x88];                // 0x00 (Settings .. _whammyFOVChangeTime; not reached)
    int _whammyBeads;                  // 0x88
    float Gravity;                     // 0x8C
    char field_90[0xF4 - 0x90];        // 0x90 (not reached)
    float _vinceSlopTime;              // 0xF4
    char field_F8[0x140 - 0xF8];       // 0xF8 (not reached)
    float _vinceQuietTime;             // 0x140
    int _vinceQuipChanceDamage;        // 0x144
    int _vinceQuipChancePickup;        // 0x148
    int _vinceQuipChanceResurrect;     // 0x14C
    int _vinceQuipChanceMonsterKilled; // 0x150
};
extern Globals gSettings;

class DumbBase {
public:
    void SubRef() { --_RefCount; }

    int _RefCount;                     // 0x00
};

class BSPQueryResultObject : public DumbBase {
public:
    char field_4[0x8 - 0x4];           // 0x04 (_tag; not reached)
    float _pct;                        // 0x08
};

class CollisionResultObject : public BSPQueryResultObject {
};

template <class T> class Ptr {
public:
    ~Ptr()
    {
        if (_Object)
            _Object->SubRef();
    }
    T* operator->() { return _Object; }

    T* _Object;                        // 0x00
};

class SwampCollide {
public:
    static Ptr<CollisionResultObject> CheckLine(const Vector3& start, const Vector3& end, float radius, const GatorNode* me, unsigned int flags);
};

class CritterCollision {
public:
    Ptr<CollisionResultObject> _wall;  // 0x00
    Ptr<CollisionResultObject> _floor; // 0x04
};
DECOMP_SIZE_ASSERT(CritterCollision, 0x8);

Quaternion Slerp(const Quaternion& qstart, const Quaternion& qend, float alpha);

class UINode : public SwampSceneNode {
};

class HUDUI {
public:
    static HUDUI& Instance() { return *_self; }
    UINode* FindUINode(const SwampString& name);
    void DeactivateCaption() { _captionActive = false; }
    void SetSubtitle(const unsigned short* text, float lifetime);

    char field_0[0x2B4];               // 0x00 (not reached)
    bool _captionActive;               // 0x2B4 (proto 0x2AC)

private:
    static HUDUI* _self;
};

class CarriedObjectMain : public CritterMain {
public:
    enum Messages {
        MESSAGE_PICKUP = 0x14
    };
public:
    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

// Retail layout: Critter grew by 0x10 (proto offsets in comments)
class CarriedObject : public Critter {
public:
    char field_2C8[0x2E8 - 0x2C8];     // 0x2C8 (not reached)
    bool _attached;                    // 0x2E8 (proto 0x2D8)
    char field_2E9[0x2F0 - 0x2E9];     // 0x2E9 (_wearable .. _tossDist; not reached)
    bool _twoHandedCarry;              // 0x2F0 (proto 0x2E0)
};

// Retail layout: Critter grew by 0x10 and Vince by 4 more above _whammySkills (proto offsets in comments)
class Vince : public Critter {
public:
    enum QuipTypes {
        QUIP_DAMAGE = 0x0,
        QUIP_PICKUP = 0x1,
        QUIP_RESURRECT = 0x2,
        QUIP_MONSTERKILLED = 0x3
    };
    bool DoQuip(int type);
    bool IsOnFire() const;
    void SetOnFire(float seconds, bool domusic);
    void PlayHint(const SwampString& name, const SwampString& onscreentext);
    bool IsUsingEyeCam() const;
    void SetWhammyReady(bool b);
    void AddWhammySkill(const SwampString& name, bool makeready);
    void PickUpObjectNow(CarriedObject* object);
    void DropObjectNow(bool respawn);
    void SetTrulyDead(bool b, bool killScripts);
    void ShowHairPins(bool show);
    void SetupShadows();
    void DoCelebration();
    struct Hint {
        // !FAKE: special-member; declared only (the PDB records Hint(const Hint&)); retail calls it out of line at
        // the fold VA 0x00100CA3 from deque<Hint>::push_back; the implicit one would emit that fold here
        Hint(const Hint& v1);

        SwampString name;              // 0x00
        SwampString onScreenText;      // 0x1C
    };

    void DisableInput() { _inputEnabled = false; }
    CarriedObject* GetCarriedObject() const { return _carriedObject; }

    char field_2C8[0x2F4 - 0x2C8];     // 0x2C8 (not reached)
    bool _readyToCelebrate;            // 0x2F4 (proto 0x2E4)
    bool _inputEnabled;                // 0x2F5 (proto 0x2E5)
    char field_2F6[0x2F7 - 0x2F6];     // 0x2F6 (_canUseEyeCam; not reached)
    bool _trulyDead;                   // 0x2F7 (proto 0x2E7)
    bool _trulyDeadScripts;            // 0x2F8 (proto 0x2E8)
    char field_2F9[0x2FB - 0x2F9];     // 0x2F9 (_doomed, _readyToRespawn; not reached)
    bool _readyToUseObject;            // 0x2FB (proto 0x2EB)
    char field_2FC[0x300 - 0x2FC];     // 0x2FC (_edgeGlowOverride; not reached)
    CarriedObject* _carriedObject;     // 0x300 (proto 0x2F0)
    char field_304[0x328 - 0x304];     // 0x304 (not reached)
    FireFlyNode* _flames;              // 0x328 (proto 0x318)
    float _fireTimer;                  // 0x32C (proto 0x31C)
    SoundNode* _fireSound;             // 0x330 (proto 0x320)
    HeatShimmer* _fireShimmer;         // 0x334 (proto 0x324)
    SoundNode* field_338;              // 0x338 (retail only: SetOnFire's "timertik" sound)
    char field_33C[0x3FC - 0x33C];     // 0x33C (not reached)
    int _beads;                        // 0x3FC (proto 0x3E8)
    int _maxBeads;                     // 0x400 (proto 0x3EC)
    char field_404[0x408 - 0x404];     // 0x404 (_maxSkulls; not reached)
    std::vector<SwampString> _allWhammySkills;    // 0x408 (proto 0x3F4)
    SwampShuffleQueue<SwampString> _whammySkills; // 0x418 (proto 0x404)
    SwampString _nextWhammy;           // 0x42C (proto 0x418)
    bool _whammyReady;                 // 0x448 (proto 0x434)
    char field_449[0x44A - 0x449];     // 0x449 (retail only; not reached)
    bool _quipsEnabled;                // 0x44A (proto 0x435)
    char field_44B[0x44C - 0x44B];     // 0x44B (_soundChannelBusy; not reached)
    SwampShuffleQueue<ResourceHandle<SoundResource> > _quipsDamage;        // 0x44C (proto 0x438)
    SwampShuffleQueue<ResourceHandle<SoundResource> > _quipsPickup;        // 0x460 (proto 0x44C)
    SwampShuffleQueue<ResourceHandle<SoundResource> > _quipsResurrect;     // 0x474 (proto 0x460)
    SwampShuffleQueue<ResourceHandle<SoundResource> > _quipsMonsterKilled; // 0x488 (proto 0x474)
    SoundNode* _quipSound;             // 0x49C (proto 0x488)
    SoundNode* _hintSound;             // 0x4A0 (proto 0x48C)
    float _quietTime;                  // 0x4A4 (proto 0x490)
    char field_4A8[0x5AC - 0x4A8];     // 0x4A8 (_pendingHints .. ; not reached)
    bool _playedFireHints;             // 0x5AC (proto 0x57C)
    char field_5AD[0x5B0 - 0x5AD];     // 0x5AD (not reached)
    bool _firstDeathQuip;              // 0x5B0 (proto 0x580)
};

class SwampCamera : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class CameraManager { // NAME: proto-pdb:default.pdb
public:
    void Remove(const SwampString& s);
};
extern CameraManager* g_CameraManager; // NAME: proto-pdb:default.pdb

class VinceShared : public CritterMain {
public:
    VinceShared(SwampSceneNode* node);
    Vince* GetVince() { return (Vince*)_node; }
    void BeginDropObject(bool respawn);
    void BeginPickUpObject(CarriedObject* object);
    virtual void Message(SwampScript* from, int message, void* data);
    // access: the retail symbol is public (?SetState@VinceShared@@UAEXH@Z)
    virtual void SetState(int state);
protected:
    void LoadFootPrints();

public:
    char field_BC[0xDC - 0xBC];        // 0xBC (_dropRespawn, _objectToPickUp; not reached)
    ResourceHandle<TextureResource> _footprintMud;   // 0xDC
    ResourceHandle<TextureResource> _footprintGrass; // 0xE0
};
DECOMP_SIZE_ASSERT(VinceShared, 0xE4);

// FUNCTION: USA 0x000F89C0
// NAME: proto-pdb:default.pdb
// ??_GVinceMain (alias ??_EVinceMain): compiler-generated with the vtable VinceMain's ctor emits
class VinceMain : public VinceShared {
public:
    VinceMain(SwampSceneNode* node, int dummy);
    virtual ~VinceMain();
    void ThrowBoomerang();
    void DoRaspberry();
    virtual void SetState(int state);
    virtual void CollidedWith(CollisionType type, SwampSceneNode* critterHit, const Ptr<CollisionResultObject>& cr);
    virtual void FrameTick();
    virtual void AnimationFinished();
    virtual void SoundFinished(const SwampString& name);
    virtual void InvalidateScript();
    virtual void SecondaryAnimationFinished();
    virtual void SecondaryAnimationInterrupted();
    virtual void AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone);
    virtual bool LosingControl(const SwampString& newname);
    virtual void Message(SwampScript* from, int message, void* data);
protected:
    void CreateFloatSparks();
    void DestroyFloatSparks();
    bool RecentlyOnFloor();
    void CacheAnims();

public:
    char field_E4[0xE8 - 0xE4];        // 0xE4 (_idleCount; not reached)
    ResourceHandle<AnimationResource> _animJump;              // 0xE8
    ResourceHandle<AnimationResource> _animFloat;             // 0xEC
    ResourceHandle<AnimationResource> _animWalk;              // 0xF0
    ResourceHandle<AnimationResource> _animRun;               // 0xF4
    ResourceHandle<AnimationResource> _animDamage[2];         // 0xF8
    ResourceHandle<AnimationResource> _animAirDamage[2];      // 0x100
    ResourceHandle<AnimationResource> _animDoubleJump;        // 0x108
    ResourceHandle<AnimationResource> _animFlourWalk;         // 0x10C
    ResourceHandle<AnimationResource> _animObjectWalk;        // 0x110
    ResourceHandle<AnimationResource> _animObjectWalkInjured; // 0x114
    ResourceHandle<AnimationResource> _animObjectRun;         // 0x118
    ResourceHandle<AnimationResource> _animFallOfDoom;        // 0x11C
    ResourceHandle<AnimationResource> _animFreeFall;          // 0x120
    ResourceHandle<AnimationResource> _animWalkInjured;       // 0x124
    ResourceHandle<AnimationResource> _animObjectIdle;        // 0x128
    ResourceHandle<AnimationResource> _animInjuredObjectIdle; // 0x12C
    ResourceHandle<AnimationResource> _animInjuredIdle;       // 0x130
    ResourceHandle<AnimationResource> _animNormalIdle;        // 0x134
    Vector3 _headslamStart;            // 0x138
    int _attackLevel;                  // 0x144
    bool _comboWindowOpen;             // 0x148
    bool _comboAttack;                 // 0x149
    FireFlyNode* _floatSparks;         // 0x14C
    SoundNode* _floatSound;            // 0x150
    float _timeInAir;                  // 0x154
    bool _readyToMove;                 // 0x158
    bool _inAttack;                    // 0x159
    bool _playingRaspberry;            // 0x15A
    std::basic_string<unsigned short, std::char_traits<unsigned short>, std::allocator<unsigned short> > _carryCaption; // 0x15C
    bool _wasInEyeCam;                 // 0x178
    std::vector<Critter*> _affectedCritters; // 0x17C
};
DECOMP_SIZE_ASSERT(VinceMain, 0x18C);

class SoundNode : public SwampSceneNode {
public:
    void Play();
    bool IsPlaying() const;
};

class SoundResource : public ResourceBase {
public:
    float GetPlaybackTime() const { return _playbackTime; }

    char field_24[0x38 - 0x24];        // 0x24 (not reached)
    float _playbackTime;               // 0x38
};
DECOMP_SIZE_ASSERT(SoundResource, 0x3C);

class LocalizedStrings {
public:
    static LocalizedStrings& Instance();
    const unsigned short* GetGameString(const SwampString& str);
};

namespace BeepLib {
unsigned int Random();
SwampString MakeLower(const SwampString& s);
}

class Level {
public:
    bool IsLevelWhammy(const SwampString& whammyName);

    char field_0[0x128];               // 0x00 (_zones .. _otherStats; not reached)
    std::set<SwampString> _levelWhammys; // 0x128
    char field_134[0x140 - 0x134];     // 0x134 (_vinceAmbient; not reached)
};
DECOMP_SIZE_ASSERT(Level, 0x140);

class LevelLoader {
public:
    static LevelLoader& Instance();
    Level* GetCurLevel() { return _curLevel; }

    char field_0[0x4];                 // 0x00 (not reached)
    Level* _curLevel;                  // 0x04
};

// FUNCTION: USA 0x000F5915
template std::_Tree<std::_Tset_traits<SwampString, std::less<SwampString>, std::allocator<SwampString>, false> >::_Nodeptr std::_Tree<std::_Tset_traits<SwampString, std::less<SwampString>, std::allocator<SwampString>, false> >::_Lbound(const SwampString&) const;

// FUNCTION: USA 0x000F5E12
template std::_Tree<std::_Tset_traits<SwampString, std::less<SwampString>, std::allocator<SwampString>, false> >::iterator std::_Tree<std::_Tset_traits<SwampString, std::less<SwampString>, std::allocator<SwampString>, false> >::find(const SwampString&);

// FUNCTION: USA 0x000F5E55
bool Level::IsLevelWhammy(const SwampString& whammyName)
{
    return _levelWhammys.end() != _levelWhammys.find(BeepLib::MakeLower(whammyName));
}

class CritterManager {
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager;

class VinceCelebrate : public CritterMain {
public:
    virtual void FrameTick();

    Quaternion _startRot;              // 0xBC
    Quaternion _destRot;               // 0xCC
    float _slerp;                      // 0xDC
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceCelebrate(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceCelebrate, 0xE0);

class VinceFallOfDoom : public CritterMain {
public:
    virtual void FrameTick();
    virtual void InvalidateScript();
    Vince* GetVince() { return pManager->GetVince(); }

    float _doomedTimer;                // 0xBC
    float _pushRadius;                 // 0xC0
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceFallOfDoom(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceFallOfDoom, 0xC4);

// FUNCTION: USA 0x000F562B
void VinceCelebrate::FrameTick()
{
    Vince* pvince = pManager->GetVince();
    // !FAKE: inliner; hand form of the Critter velocity accessor; Critter::_Velocity (0x20C) sits in Critter.h's opaque field_200 span
    // Stands in for: Vector3 vel = pvince->GetVelocity();
    Vector3 vel = *(Vector3*)(pvince->field_200 + 0xC);
    vel.z = 0.0f;
    vel.x = 0.0f;
    // !FAKE: inliner; hand form of the Critter velocity accessor; Critter::_Velocity (0x20C) sits in Critter.h's opaque field_200 span
    // Stands in for: pvince->SetVelocity(vel);
    *(Vector3*)(pvince->field_200 + 0xC) = vel;
    _slerp += g_swamp->GetInput().GetElapsedTime() * 4.0f;
    if (_slerp > 1.0f)
        _slerp = 1.0f;
    pvince->SetRotation(Slerp(_startRot, _destRot, _slerp));
    MoveMe(gSettings.GetGravity());
}

// FUNCTION: USA 0x000F52AF
// PROTOTYPE: PREVIEW 0x004E05B4 identical
void VinceMain::ThrowBoomerang()
{
    SetState(ANIM_STATE_THROW);
}

// FUNCTION: USA 0x000F52B7
// PROTOTYPE: PREVIEW 0x004E05BC near-identical
bool Vince::IsOnFire() const
{
    return _flames != 0;
}

// FUNCTION: USA 0x000F52DA
void Vince::DoCelebration()
{
    _readyToCelebrate = true;
}

// FUNCTION: USA 0x000F578A
void VinceMain::SoundFinished(const SwampString& name)
{
    if (_playingRaspberry && name == "intnowhammy")
        _playingRaspberry = false;
}

// FUNCTION: USA 0x000F5592
void VinceMain::SecondaryAnimationFinished()
{
    GetVince()->_readyToUseObject = true;
    GetVince()->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
}

// FUNCTION: USA 0x000F52F1
template const Vince::Hint& std::deque<Vince::Hint>::const_iterator::operator*() const;

// FUNCTION: USA 0x000F57AE
template Vince::Hint& std::deque<Vince::Hint>::front();

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std templates above); std::_Ptr_cat has no PDB, public or symbols name (C0024)
// FUNCTION: USA 0x000F8447
template void std::deque<Vince::Hint>::_Growmap(unsigned int);

// FUNCTION: USA 0x000F8861
template void std::deque<Vince::Hint>::push_back(const Vince::Hint&);

// FUNCTION: USA 0x000F88BB
VinceMain::VinceMain(SwampSceneNode* node, int dummy)
    : VinceShared(node), _attackLevel(0), _comboWindowOpen(false), _comboAttack(false), _floatSparks(0),
      _floatSound(0), _timeInAir(0.0f), _readyToMove(true), _inAttack(false), _playingRaspberry(false),
      _wasInEyeCam(false)
{
    LoadFootPrints();
}

// FUNCTION: USA 0x000F5381
// PROTOTYPE: PREVIEW 0x004E069C identical
bool VinceMain::RecentlyOnFloor()
{
    return _timeInAir < gSettings.GetVinceSlopTime();
}

// FUNCTION: USA 0x000F5466
// PROTOTYPE: PREVIEW 0x004E0781 identical
void VinceMain::DestroyFloatSparks()
{
    if (_floatSparks) {
        _floatSparks->StopSpawning();
        _floatSparks->_deleteWhenDone = true;
        _floatSparks = 0;
    }
    if (_floatSound) {
        _floatSound->Invalidate();
        _floatSound = 0;
    }
}

// FUNCTION: USA 0x000F5609
// PROTOTYPE: PREVIEW 0x004E0947 near-identical
void Vince::SetWhammyReady(bool b)
{
    if (_whammySkills.Size()) {
        if (_whammyReady != b) {
            _whammyReady = b;
            SetEdgeGlow(b);
        }
    }
}

// FUNCTION: USA 0x000F90FB
bool Vince::DoQuip(int type)
{
    if (!_quipsEnabled)
        return false;
    if (_quietTime > 0.0f)
        return false;
    if (_quipSound && _quipSound->IsValid()) {
        _quipSound->Invalidate();
        _quipSound = 0;
    }
    if (_hintSound && _hintSound->IsPlaying())
        return false;

    ResourceHandle<SoundResource> sh;
    // !FAKE: c2 register allocation; neutral local; the roll the four chances compare against (PDB records no local)
    int v0 = BeepLib::Random() % 0xFFFF * 100 / 0xFFFF;
    switch (type) {
    case QUIP_DAMAGE:
        if (gSettings.GetVinceQuipChanceDamage() && _quipsDamage.Size() && v0 < gSettings.GetVinceQuipChanceDamage())
            sh = _quipsDamage.Fetch();
        break;
    case QUIP_PICKUP:
        if (gSettings.GetVinceQuipChancePickup() && _quipsPickup.Size() && v0 < gSettings.GetVinceQuipChancePickup())
            sh = _quipsPickup.Fetch();
        break;
    case QUIP_RESURRECT:
        if (gSettings.GetVinceQuipChanceResurrect() && _quipsResurrect.Size()) {
            if (_firstDeathQuip || v0 < gSettings.GetVinceQuipChanceResurrect())
                sh = _quipsResurrect.Fetch();
            _firstDeathQuip = false;
        }
        break;
    case QUIP_MONSTERKILLED:
        if (gSettings.GetVinceQuipChanceMonsterKilled() && _quipsMonsterKilled.Size()
            && v0 < gSettings.GetVinceQuipChanceMonsterKilled())
            sh = _quipsMonsterKilled.Fetch();
        break;
    }
    if (sh.IsValid()) {
        _quipSound = SoundManager::CreateSound(sh, "quip", 0x100, 0, false);
        _quipSound->Play();
        _quietTime = gSettings._vinceQuietTime;
        // !FAKE: inliner; hand form of the inline ResourceBase::GetName; SwampResource.h keeps _Name (offset 0) as field_0
        // (a SwampString member would give ResourceBase a non-trivial ctor/dtor in every unit)
        // Stands in for: BeepLib::StripExtension(BeepLib::StripPath(sh().GetName()))
        SwampString soundName = BeepLib::StripExtension(BeepLib::StripPath(*(const SwampString*)&sh()));
        HUDUI::Instance().SetSubtitle(LocalizedStrings::Instance().GetGameString(soundName), sh().GetPlaybackTime());
        return true;
    }
    return false;
}

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class WeaponMain : public CarriedObjectMain {

    char field_F8[0x180 - 0xF8];       // 0xF8 (not reached)
};
DECOMP_SIZE_ASSERT(WeaponMain, 0x180);

class HeadslamWeaponMain : public WeaponMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    HeadslamWeaponMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(HeadslamWeaponMain, 0x180);

// FUNCTION: USA 0x000F5735
bool Vince::IsUsingEyeCam() const
{
    SwampCamera* cam = g_swamp->_currentCamera;
    return cam && cam->_Name == "eyecam";
}

// FUNCTION: USA 0x000F594A
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x000F57E2 ??0VinceCelebrate is site-corr (9.2.2 T7.c3 precheck; C0571)
SwampScript* VinceCelebrate::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Vince.h", 590) VinceCelebrate(node);
}
#endif

// FUNCTION: USA 0x000F58CA
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes provisional (masked 1): the vptr store's ??_7VinceFallOfDoom@@6B@ (retail 0x001EE490) has
// no pin (6.5 T12.c7); pin wall
VinceFallOfDoom::VinceFallOfDoom(SwampSceneNode* node) : CritterMain(node)
{
    // !FAKE: inliner; hand form of the Critter speed accessor; Critter::_CurSpeed (0x204) sits in Critter.h's opaque field_200 span
    // Stands in for: GetCritter()->SetCurSpeed(0.0f);
    *(float*)(GetCritter()->field_200 + 0x4) = 0.0f;
    GetVince()->DisableInput();
    RegisterFrameTick();
    _pushRadius = 0.0f;
    _doomedTimer = 3.0f;
}
#endif

// FUNCTION: USA 0x000F5974
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x000F58CA ??0VinceFallOfDoom is site-corr (9.2.2 T7.c3 precheck; C0571)
SwampScript* VinceFallOfDoom::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Vince.h", 609) VinceFallOfDoom(node);
}
#endif

// FUNCTION: USA 0x000F5C79
// PROTOTYPE: PREVIEW 0x004E1139 near-identical
void Vince::PickUpObjectNow(CarriedObject* object)
{
    if (!object->_attached) {
        _carriedObject = object;
        object->RemoveTreeFromScene();
        AddChild(object);
        object->_attached = true;
        object->SetLocation(Vector3(0.0f, 0.0f, 0.0f));
        object->SetRotation(Quaternion(0.0f, 0.0f, 0.0f, 1.0f));
        object->GetScript()->Message(GetScript(), CarriedObjectMain::MESSAGE_PICKUP, 0);
        // !FAKE: inliner; hand form of CollidableNode::SetCollidable; _collidable (0xA8) sits in SwampGatorNode.h's opaque field_A4 span
        // Stands in for: object->SetCollidable(false);
        object->field_A4[4] = false;
        _readyToUseObject = true;
        HUDUI::Instance().DeactivateCaption();
    }
}

// FUNCTION: USA 0x000F5FD4
// PROTOTYPE: PREVIEW 0x004E15F9 identical
void VinceMain::CacheAnims()
{
    _animJump = g_swamp->GetAnimationManager().Load("vince_jumpstart");
    _animFloat = g_swamp->GetAnimationManager().Load("vince_jumpfloat");
    _animWalk = g_swamp->GetAnimationManager().Load("vince_walk");
    _animRun = g_swamp->GetAnimationManager().Load("vince_run");
    _animDamage[0] = g_swamp->GetAnimationManager().Load("vince_damage01");
    _animDamage[1] = g_swamp->GetAnimationManager().Load("vince_damage02");
    _animAirDamage[0] = g_swamp->GetAnimationManager().Load("vince_airdamage01");
    _animAirDamage[1] = g_swamp->GetAnimationManager().Load("vince_airdamage02");
    _animDoubleJump = g_swamp->GetAnimationManager().Load("vince_flip");
    _animFallOfDoom = g_swamp->GetAnimationManager().Load("vince_tumblefall");
    _animFreeFall = g_swamp->GetAnimationManager().Load("vince_freefall");
    _animObjectWalk = g_swamp->GetAnimationManager().Load("vince_weapon_walk");
    _animObjectWalkInjured = g_swamp->GetAnimationManager().Load("vince_injured_weapon_walk");
    _animObjectRun = g_swamp->GetAnimationManager().Load("vince_weapon_run");
    _animWalkInjured = g_swamp->GetAnimationManager().Load("vince_injured_walk001");
    _animObjectIdle = g_swamp->GetAnimationManager().Load("vince_weapon_idle");
    _animInjuredObjectIdle = g_swamp->GetAnimationManager().Load("vince_injured_weapon_idle");
    _animNormalIdle = g_swamp->GetAnimationManager().Load("vince_idle01");
    _animInjuredIdle = g_swamp->GetAnimationManager().Load("vince_injured_idle001");
    GetVince()->SetDefaultIdleAnim(_animNormalIdle);
}

// FUNCTION: USA 0x000F6814
void VinceShared::SetState(int state)
{
    switch (state) {
    case STATE_PICKINGUP:
        if (GetVince()->GetCarriedObject()->_twoHandedCarry)
            GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_pickupobject"), false, false);
        else
            GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_pickupobject_light"), false, false);
        break;
    case STATE_DROPPING:
        GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_dropobject"), false, false);
        break;
    }
    _state = state;
}

// FUNCTION: USA 0x000F6913
void VinceShared::LoadFootPrints()
{
    _footprintMud = g_swamp->GetTextureManager().Load("footprint_mud");
    _footprintGrass = g_swamp->GetTextureManager().Load("footprint_mossgrass");
}

// FUNCTION: USA 0x000F6A36
void Vince::ShowHairPins(bool show)
{
    SetStripControl("pinA", show);
    SetStripControl("pinB", show);
    SetStripControl("pinC", show);
    SetStripControl("hair", show);
}

// FUNCTION: USA 0x000F6ADD
// PROTOTYPE: PREVIEW 0x004E1EE8 near-identical
void Vince::SetTrulyDead(bool b, bool killScripts)
{
    _trulyDead = b;
    _trulyDeadScripts = killScripts;
    // !FAKE: inliner; hand form of GetModel()->GetName() and operator!=; GatorNode::_model (0xB4) and ResourceBase::_Name
    // (0x00) sit in opaque spans of the shared headers, std::operator!= is not declared in SwampString.h
    // Stands in for: if (BeepLib::StripExtension(BeepLib::StripPath(GetModel()->GetName())) != "vince_base") {
    if (!(BeepLib::StripExtension(BeepLib::StripPath(*(SwampString*)(*(ResourceHandle<ModelResource>*)field_B4)._Resource->field_0)) == "vince_base")) {
        SetModel(g_swamp->GetModelManager().Load("vince_base"));
        StartAnimation(ResourceHandle<AnimationResource>(), false, false);
        StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
    }
}

// FUNCTION: USA 0x000F7552
void Vince::SetupShadows()
{
    SetShadow(true, 0.0f);
    SetShadowTexture(g_swamp->GetTextureManager().Load("vinceShadow"));
    // !FAKE: inliner; hand form of GetModel()(); GatorNode::_model (0xB4) sits in SwampGatorNode.h's opaque field_B4 span
    // Stands in for: _shadowBone = GetModel()().GetBoneIndex("body", false);
    _shadowBone = (*(ResourceHandle<ModelResource>*)field_B4)._Resource->GetBoneIndex("body", false);
    ResourceHandle<ModelResource> shadowModel = g_swamp->GetModelManager().Load("Vince_shadow_base");
    SetProjectedShadow(shadowModel);
    _acceptsShadows = true;
}

// FUNCTION: USA 0x000FA9AA
void Vince::SetOnFire(float seconds, bool domusic)
{
    if (!IsOnFire()) {
        _flames = g_particleManager->Create("vincefire", "vinceonfire", true);
        // !FAKE: inliner; hand form of GetModel()(); GatorNode::_model (0xB4) sits in SwampGatorNode.h's opaque field_B4 span
        // Stands in for: _flames->SetUseParentBone(GetModel()().GetBoneIndex("head", false));
        _flames->SetUseParentBone((*(ResourceHandle<ModelResource>*)field_B4)._Resource->GetBoneIndex("head", false));
        AddChild(_flames);
        SoundManager::PlaySound("qms_vignite", 0x20, this, true, 0.0f, 0.0f);
        _fireSound = SoundManager::CreateSound("qms_vburn", 5, 0, false);
        // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__, ours differs
        _fireShimmer = new("core\\Vince.cpp", 2276) HeatShimmer(Vector3(0.125f, 0.125f, 0.125f));
        _fireShimmer->SetLocation(Vector3(0.0f, GetHeight() + 0.125f, 0.0f));
        AddChild(_fireShimmer);
        if (!_playedFireHints)
            PlayHint("vince_q_ms_02", "");
        if (domusic) {
            g_MusicManager->PopOverlay("");
            g_MusicManager->PushOverlay("FlamePuzzleSongLOOP", true, 0);
        }
    }
    if (seconds > _fireTimer)
        _fireTimer = seconds;
    if (seconds < 3.0f) {
        if (!field_338)
            field_338 = SoundManager::CreateSound("timertik", 5, this, true);
    } else if (field_338) {
        field_338->Invalidate();
        field_338 = 0;
    }
}

// FUNCTION: USA 0x000F64E9
// PROTOTYPE: PREVIEW 0x004E1B0E identical
void VinceMain::CreateFloatSparks()
{
    DestroyFloatSparks();
    // !FAKE: c2 register allocation; neutral local; retail loads _node into ebx before Create and reuses it (PDB records no local; match_one 91.67 -> 100.0)
    Vince* p = GetVince();
    _floatSparks = g_particleManager->Create("vinceFloat", "vinceFloat", true);
    p->AddChild(_floatSparks);
    _floatSound = SoundManager::CreateSound("vhover", 5, p, true);
}

// FUNCTION: USA 0x000F7782
// PROTOTYPE: PREVIEW 0x004E2B13 identical
void VinceMain::InvalidateScript()
{
    SetState(ANIM_STATE_NONE);
    // !FAKE: inliner; hand form of IsValid() and GetName(); SwampScript::_valid (0x2C) and _name (0x04) sit in SwampScript.h's opaque field_28 and field_4 spans
    // Stands in for: if (IsValid() && GetName() == "vincemain") {
    if (*(bool*)&field_28[0x2C - 0x28] && *(SwampString*)field_4 == "vincemain") {
        DestroyFloatSparks();
        GetVince()->DropObjectNow(true);
        g_CameraManager->Remove("EYECAM");
    }
    VinceShared::InvalidateScript();
}

// FUNCTION: USA 0x000F5D28
// PROTOTYPE: PREVIEW 0x004E11E8 identical
void VinceShared::BeginDropObject(bool respawn)
{
    if (_state != STATE_DROPPING) {
        SetState(STATE_DROPPING);
        GetVince()->DropObjectNow(respawn);
    }
}

// FUNCTION: USA 0x000F5D48
// PROTOTYPE: PREVIEW 0x004E1208 identical
void VinceShared::BeginPickUpObject(CarriedObject* object)
{
    if (_state != STATE_PICKINGUP) {
        GetVince()->PickUpObjectNow(object);
        if (GetVince()->GetScript() == this) {
            SetState(STATE_PICKINGUP);
        }
    }
}

// FUNCTION: USA 0x000F530F
// PROTOTYPE: PREVIEW 0x004E062A identical
Vector2 SwampGamePad::GetRightStick() const
{
    Vector2 result;
    result.u = _current.sThumbRX * (1.0f / 32767.0f);
    result.v = _current.sThumbRY * (1.0f / 32767.0f);
    AdjustForDeadzone(result);
    return result;
}

// FUNCTION: USA 0x000F5EBF
// PROTOTYPE: PREVIEW 0x004E14C8 identical
void MusicManager::ClearOverlays()
{
    while (_overlay.size()) {
        PopOverlay("");
    }
}

// FUNCTION: USA 0x000F7AD0
// PROTOTYPE: PREVIEW 0x004E2D70 identical
void VinceMain::DoRaspberry()
{
    if (!_playingRaspberry) {
        _playingRaspberry = true;
        SoundManager::PlaySound("intnowhammy", 0x20, _node, true, 0.0f, 0.0f);
    }
}

// FUNCTION: USA 0x000F82B5
SwampScript* HeadslamWeaponMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("core\\Vince.cpp", 819) HeadslamWeaponMain(node);
}

// FUNCTION: USA 0x000FA22C
// PROTOTYPE: PREVIEW 0x004E53F1 identical
void VinceShared::Message(SwampScript* from, int message, void* data)
{
    switch (message) {
    case MESSAGE_GAMESTART:
        CritterMain::Message(from, MESSAGE_GAMESTART, data);
        LoadFootPrints();
        break;
    case MESSAGE_WHAMMY_START:
        break;
    case MESSAGE_ENEMY_KILLED:
        GetVince()->DoQuip(Vince::QUIP_MONSTERKILLED);
        break;
    default:
        CritterMain::Message(from, message, data);
        break;
    }
}

// FUNCTION: USA 0x000F8041
void VinceFallOfDoom::FrameTick()
{
    Vince* pvince = GetVince();
    float elapsed = g_swamp->GetInput().GetElapsedTime();
    // !FAKE: inliner; hand form of the Critter velocity accessor; Critter::_Velocity (0x20C) sits in Critter.h's opaque field_200 span
    // Stands in for: Vector3 vel = pvince->GetVelocity();
    Vector3 vel = *(Vector3*)(pvince->field_200 + 0xC);
    vel.z = 0.0f;
    vel.x = 0.0f;
    vel.y -= gSettings.GetGravity() * elapsed;
    // !FAKE: inliner; hand form of the free operator* and operator+; free inline operators have no PDB record (I52)
    // Stands in for: Vector3 newloc = pvince->GetWorldPosition() + vel * elapsed;
    Vector3 v0(vel.x * elapsed, vel.y * elapsed, vel.z * elapsed);
    // !FAKE: inliner; pointer local to the by-value return; GetWorldPosition returns Vector3 by value (D117 allowed form)
    const Vector3* v1 = &pvince->GetWorldPosition();
    Vector3 newloc(v0.x + v1->x, v0.y + v1->y, v0.z + v1->z);
    // !FAKE: inliner; hand form of the Critter velocity accessor; Critter::_Velocity (0x20C) sits in Critter.h's opaque field_200 span
    // Stands in for: pvince->SetVelocity(vel);
    *(Vector3*)(pvince->field_200 + 0xC) = vel;
    _pushRadius += elapsed * 0.1f;
    if (_pushRadius > 0.1f)
        _pushRadius = 0.1f;
    float angle = 0.0f;
    for (int i = 0; i < 8; i++) {
        Vector3 delta;
        {
            // !FAKE: inliner; hand form of Quaternion(axis, angle).Apply(v); SwampVector.h has neither body and takes declarations only
            // Stands in for: delta = Quaternion(Vector3(0.0f, 1.0f, 0.0f), angle).Apply(Vector3(0.0f, 0.0f, _pushRadius));
            Vector3 v2(0.0f, 0.0f, _pushRadius);
            // !FAKE: provenance; neutral stand-in v6 for the hand form's Quaternion (no PDB local); no before/after recorded
            Quaternion v6;
            v6.Set(Vector3(0.0f, 1.0f, 0.0f), angle);
            // !FAKE: provenance; neutral stand-in v3 for Apply's result (no PDB local); no before/after recorded
            Vector3 v3;
            v6.Apply(v2, v3);
            delta = v3;
        }
        // !FAKE: inliner; hand form of the free operator+; free inline operators have no PDB record (I52)
        // Stands in for: newloc + delta
        Ptr<CollisionResultObject> result1 = SwampCollide::CheckLine(newloc, Vector3(newloc.x + delta.x, newloc.y + delta.y, newloc.z + delta.z), _pushRadius, pvince, 0);
        {
            // !FAKE: inliner; hand form of Vector3::operator-= and the free operator*; SwampVector.h has no body for either
            // Stands in for: newloc -= delta * (1.0f - result1->_pct);
            // !FAKE: c2 x87 operand order; double stand-in v4 for the operator*'s by-value scale (retail fld [delta.y]; fmul st(2)); match_one 98.63 -> 100
            double v4 = 1.0f - result1->_pct;
            // !FAKE: provenance; neutral stand-in v5 for the operator*'s product (no PDB local); no before/after recorded
            Vector3 v5(delta.x * v4, delta.y * v4, delta.z * v4);
            newloc.x -= v5.x;
            newloc.y -= v5.y;
            newloc.z -= v5.z;
        }
        angle += 0.7853982f;
    }
    pvince->SetWorldPosition(newloc);
    _doomedTimer -= elapsed;
    if (_doomedTimer < 0.0f) {
        pvince->InvalidateAllSubScripts();
        pvince->SetTrulyDead(true, true);
    }
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x000FC372
VinceCelebrate::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceCelebrate", creationFunc);
}

// FUNCTION: USA 0x000FC3AE
VinceFallOfDoom::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceFallOfDoom", creationFunc);
}

class HeadslamWeapon {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

class SwampNodeManager {
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*creationFunc)());
};

// FUNCTION: USA 0x000FC3EA
HeadslamWeapon::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("HeadslamWeapon", creationFunc);
}

// FUNCTION: USA 0x000FC426
HeadslamWeaponMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("HeadslamWeaponMain", creationFunc);
}

// FUNCTION: USA 0x000FD390
void Vince::AddWhammySkill(const SwampString& name, bool makeready)
{
    SwampString whammyName = BeepLib::MakeLower(name);
    _allWhammySkills.push_back(whammyName);
    if (LevelLoader::Instance().GetCurLevel()->IsLevelWhammy(whammyName)) {
        _whammySkills.PushBack(whammyName);
        _nextWhammy = whammyName;
    // !FAKE: c2 block layout; redundant test; retail tests makeready before clearing it (match_one 97.85 -> 100.0)
    // Stands in for: } else { makeready = false; }
    } else if (makeready) {
        makeready = false;
    }
    if (makeready) {
        SetWhammyReady(true);
        if (_beads < _maxBeads) {
            // !FAKE: provenance; stand-in local; the new bead count kept in edi (no PDB local)
            int v0 = _beads + gSettings.GetWhammyBeads() + 1;
            if (v0 < _maxBeads)
                v0 -= v0 % gSettings.GetWhammyBeads();
            else
                v0 = _maxBeads;
            HUDUI::Instance().FindUINode("beads")->GetScript()->Message(GetScript(), 0x19, (void*)v0);
            _beads = v0;
        }
    }
}
