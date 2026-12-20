#include "../../../../include/decomp.h"

// Class records: VoodooShopLevelMain, LevelScript, LevelScript::ProgressHint and AnimCam have two PDB records each;
// the later ones (0x98, 0x64, ti 0x1408f, 0x128) match retail's offsets (_frontEndUI 0x88, _errorState 0x8C).

inline void* operator new(unsigned int, void* _Where) { return (_Where); }

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T = char_traits<E>, class A = allocator<E> > class basic_string {
public:
    basic_string();
    basic_string(const E* _Ptr);
    basic_string(const basic_string& _Right);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, npos); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    static const unsigned int npos = (unsigned int)(-1);

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    unsigned int _pad00[5];            // 0x00
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
template <class E, class T, class A>
basic_string<E, T, A> operator+(const E* _Left, const basic_string<E, T, A>& _Right); // retail out of line (0x000223D6)
template <class T> inline void _Destroy(T* _Ptr) { (_Ptr)->~T(); }
template <class _T1, class _T2> inline void _Construct(_T1* _Ptr, const _T2& _Val) { new ((void*)_Ptr) _T1(_Val); }
template <class T> class allocator { // VC 7.1 xmemory, the members the rows use
public:
    typedef T* pointer;
    typedef unsigned int size_type;
    typedef int difference_type;
    void deallocate(pointer _Ptr, size_type) { operator delete(_Ptr); }
    void construct(pointer _Ptr, const T& _Val) { _Construct(_Ptr, _Val); }
    void destroy(pointer _Ptr) { _Destroy(_Ptr); }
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
template <class _BidIt1, class _BidIt2> inline _BidIt2 copy_backward(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (C0024)
    // Stands in for: return (_Copy_backward_opt(_First, _Last, _Dest, _Ptr_cat(_First, _Dest))); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    return (_Copy_backward_opt(_First, _Last, _Dest, tmp));
}
template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc& _Al, _Nonscalar_ptr_iterator_tag); // body not modelled (try/catch)
template <class _InIt, class _FwdIt, class _Alloc> inline _FwdIt _Uninitialized_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc& _Al)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (C0024)
    // Stands in for: return (_Uninit_copy(_First, _Last, _Dest, _Al, _Ptr_cat(_First, _Dest))); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    return (_Uninit_copy(_First, _Last, _Dest, _Al, tmp));
}
template <class _FwdIt, class _Diff, class _Tval, class _Alloc>
void _Uninit_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al, _Nonscalar_ptr_iterator_tag); // body not modelled (try/catch)
// retail calls it out of line (0x0013A09C)
template <class _FwdIt, class _Diff, class _Tval, class _Alloc> inline void _Uninitialized_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (C0024)
    // Stands in for: _Uninit_fill_n(_First, _Count, _Val, _Al, _Ptr_cat(_First, _First)); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    _Uninit_fill_n(_First, _Count, _Val, _Al, tmp);
}
template <class _Ty, class _Ax = allocator<_Ty> > class vector {
public:
    typedef typename _Ax::size_type size_type;
    typedef typename _Ax::difference_type difference_type;
    typedef typename _Ax::pointer pointer;

    class const_iterator {
    public:
        const_iterator(pointer _Ptr) { _Myptr = _Ptr; }
        difference_type operator-(const const_iterator& _Right) const { return (_Myptr - _Right._Myptr); }
        pointer _Myptr;
    };
    class iterator : public const_iterator {
    public:
        iterator(pointer _Ptr) : const_iterator(_Ptr) {}
        _Ty& operator*() const { return (*this->_Myptr); }
        iterator& operator+=(difference_type _Off) { this->_Myptr += _Off; return (*this); }
        iterator operator+(difference_type _Off) const
        {
            iterator _Tmp = *this;
            return (_Tmp += _Off);
        }
        difference_type operator-(const const_iterator& _Right) const { return ((const_iterator)*this - _Right); }
    };

    ~vector() { _Tidy(); }
    iterator begin() { return (iterator(_Myfirst)); }
    iterator end() { return (iterator(_Mylast)); }
    size_type capacity() const
    {
        return (_Myfirst == 0 ? 0 : _Myend - _Myfirst);
    }
    size_type size() const
    {
        return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst);
    }
    void push_back(const _Ty& _Val) // retail calls it out of line
    {
        if (size() < capacity())
            _Mylast = _Ufill(_Mylast, 1, _Val);
        else
            insert(end(), _Val);
    }
    void clear() { _Tidy(); }
    _Ty& operator[](size_type _Pos) { return (*(begin() + _Pos)); }
    iterator insert(iterator _Where, const _Ty& _Val)
    {
        size_type _Off = size() == 0 ? 0 : _Where - begin();
        _Insert_n(_Where, (size_type)1, _Val);
        return (begin() + _Off);
    }

protected:
    void _Insert_n(iterator _Where, size_type _Count, const _Ty& _Val);
    void _Destroy(pointer _First, pointer _Last) { _Destroy_range(_First, _Last, this->_Alval); }
    void _Tidy()
    {
        if (_Myfirst != 0) {
            _Destroy(_Myfirst, _Mylast);
            this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
        }
        _Myfirst = 0, _Mylast = 0, _Myend = 0;
    }
    template <class _Iter> pointer _Ucopy(_Iter _First, _Iter _Last, pointer _Ptr)
    {
        return (_Uninitialized_copy(_First, _Last, _Ptr, this->_Alval));
    }
    pointer _Ufill(pointer _Ptr, size_type _Count, const _Ty& _Val)
    {
        _Uninitialized_fill_n(_Ptr, _Count, _Val, this->_Alval);
        return (_Ptr + _Count);
    }

    _Ax _Alval;                        // 0x00
    pointer _Myfirst;                  // 0x04
    pointer _Mylast;                   // 0x08
    pointer _Myend;                    // 0x0C
};
}

typedef std::basic_string<char> SwampString;
typedef std::basic_string<unsigned short> SwampWString;

struct _FILETIME { // NAME: proto-pdb:default.pdb
    unsigned long dwLowDateTime;       // 0x00
    unsigned long dwHighDateTime;      // 0x04
};
DECOMP_SIZE_ASSERT(_FILETIME, 0x8);

struct AABox;      // NAME: proto-pdb:default.pdb
struct Vector3;    // NAME: proto-pdb:default.pdb
struct Quaternion; // NAME: proto-pdb:default.pdb
struct Matrix;    // NAME: proto-pdb:default.pdb
class CXBFont;    // NAME: proto-pdb:default.pdb

class SwampRenderer { // NAME: proto-pdb:default.pdb
public:
    int GetScreenHeight() const { return _screenHeight; }

    char field_0[0x30];                // 0x00 (not reached)
    int _screenHeight;                 // 0x30
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampRenderer& GetRenderer() const { return *_renderer; }

    char field_0[0x8];                 // 0x00 (not reached)
    SwampRenderer* _renderer;          // 0x08
};
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                             // vtable+0x00
    virtual const AABox& GetBounds() const;                // vtable+0x04
    virtual Vector3 GetWorldPosition() const;              // vtable+0x08
    virtual Quaternion GetWorldRotation() const;           // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);         // vtable+0x10
    virtual void Invalidate();                             // vtable+0x14
protected:
    virtual void UpdateAnimation(unsigned int);            // vtable+0x18
    virtual void Update();                                 // vtable+0x1C
    virtual void Render(const Matrix&) const;              // vtable+0x20
public:
    void RemoveTreeFromScene();

    char field_4[0xA4 - 0x4];          // 0x04
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class FrontEndMenu : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    // FUNCTION: USA 0x00138DBB
    // NAME: proto-pdb:default.pdb
    // FUNCTION: USA 0x00138FA3
    // NAME: proto-pdb:default.pdb
    // ??_G and ??4 CaptionLine: compiler-generated, emitted by pin_emit_CaptionLine_delete/_assign (5.3 T6.c12)
    struct CaptionLine { // NAME: proto-pdb:default.pdb
        CaptionLine(const unsigned short* wstr, unsigned int flags) : _wstr(wstr), _flags(flags) {}

        SwampWString _wstr;            // 0x00
        unsigned int _flags;           // 0x1C
    };

    virtual ~FrontEndMenu();
    void ClearCaption() { _captions.clear(); }
    void PushCaption(const unsigned short*, unsigned int);
    void SetCaption(const unsigned short*, unsigned int);

    char field_A4[0xEC - 0xA4];        // 0xA4
    std::vector<CaptionLine> _captions; // 0xEC
};
DECOMP_SIZE_ASSERT(FrontEndMenu::CaptionLine, 0x20);
DECOMP_SIZE_ASSERT(FrontEndMenu, 0xFC);
// push_back<CaptionLine> and insert<CaptionLine> call these out of line at their pins (size 0x00138829 and capacity
// 0x00138816, folds the delink object names size/capacity<ProgressHint>, matched under those names); declared only:
// their bodies are not emitted here (C0132, C0331)
template <> std::vector<FrontEndMenu::CaptionLine>::size_type std::vector<FrontEndMenu::CaptionLine>::size() const;
template <> std::vector<FrontEndMenu::CaptionLine>::size_type std::vector<FrontEndMenu::CaptionLine>::capacity() const;

// FUNCTION: USA 0x0013A0D1
// NAME: proto-pdb:default.pdb
template std::vector<FrontEndMenu::CaptionLine>::iterator std::vector<FrontEndMenu::CaptionLine>::insert(std::vector<FrontEndMenu::CaptionLine>::iterator, const FrontEndMenu::CaptionLine&);

class FrontEndUI : public FrontEndMenu { // NAME: proto-pdb:default.pdb
public:
    void EndMenu();

    FrontEndMenu* _menu;               // 0xFC
};
DECOMP_SIZE_ASSERT(FrontEndUI, 0x100);

// FUNCTION: USA 0x001385A4
// PROTOTYPE: PREVIEW 0x005227F7 identical
// NAME: proto-pdb:default.pdb
void FrontEndUI::EndMenu()
{
    if (_menu) {
        delete _menu;
        _menu = 0;
    }
}

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }

    T* _Resource;                      // 0x00
};

class Sprite { // NAME: proto-pdb:default.pdb
public:
    void SetTexture(const SwampString&);

    char field_0[0x18];                // 0x00
    ResourceHandle<TextureResource> _texture; // 0x18
    char field_1C[0x4C - 0x1C];        // 0x1C
};
DECOMP_SIZE_ASSERT(Sprite, 0x4C);

class UINode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    UINode();
protected:
    static CXBFont* _font;
public:
    char field_A4[0xD4 - 0xA4];        // 0xA4
};
DECOMP_SIZE_ASSERT(UINode, 0xD4);

class ChaptersMenu; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0013B7D3
// PROTOTYPE: PREVIEW 0x005254FB identical
// NAME: proto-pdb:default.pdb
class SavedGamesScreen : public UINode { // NAME: proto-pdb:default.pdb
public:
    // FUNCTION: USA 0x00138D27
    // PROTOTYPE: PREVIEW 0x00522DB7 identical
    // NAME: proto-pdb:default.pdb
    // FUNCTION: USA 0x00138D43
    // PROTOTYPE: PREVIEW 0x00522DD3 identical
    // NAME: proto-pdb:default.pdb
    // FUNCTION: USA 0x00139AB1
    // PROTOTYPE: PREVIEW 0x0052398E identical
    // NAME: proto-pdb:default.pdb
    class SavedGameInfo { // NAME: proto-pdb:default.pdb
    public:
        SwampString _area;             // 0x00
        SwampString _level;            // 0x1C
        float _gameTime;               // 0x38
        _FILETIME _timeOfDay;          // 0x3C
        SwampWString _gameName;        // 0x44
    };

    virtual void Invalidate();

    char field_D4[0xE4 - 0xD4];        // 0xD4
private:
    void UpdatePics();
public:

    Sprite _pictures[3];              // 0xE4
    bool _updatePics;                  // 0x1C8
    int _topSel;                       // 0x1CC
    int _lastSel;                      // 0x1D0
    Sprite _selectBar;                // 0x1D4
    Sprite _highlight;                 // 0x220
    char field_26C[0x27C - 0x26C];     // 0x26C
    Sprite _subSelectBar;              // 0x27C
    Sprite _upArrow;                   // 0x2C8
    Sprite _downArrow;                 // 0x314
    ChaptersMenu* _chaptersMenu;       // 0x360
    std::vector<SavedGameInfo> _games; // 0x364
};
DECOMP_SIZE_ASSERT(SavedGamesScreen::SavedGameInfo, 0x60);
DECOMP_SIZE_ASSERT(SavedGamesScreen, 0x374);

// FUNCTION: USA 0x00138800
// PROTOTYPE: PREVIEW 0x00522A51 identical
// NAME: proto-pdb:default.pdb
template unsigned int std::vector<SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >::size()const;

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;

class SwampScript { // NAME: proto-pdb:default.pdb
public:
    enum CollisionType { // NAME: proto-pdb:default.pdb
        HorizontalCollision = 0,
        VerticalCollision = 1
    };
    virtual ~SwampScript();                                // vtable+0x00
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

    char field_4[0x4C - 0x4];          // 0x04
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class LevelScript : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~LevelScript();
    virtual void TimerEvent(unsigned int);
    virtual void LeavingRegion(SwampSceneNode*);
    virtual void Load(const BeepTDF&);
    virtual SwampString Save();
    virtual bool DoProgressHint(int, const SwampString&);          // vtable+0x64
    struct ProgressHint { // NAME: proto-pdb:default.pdb
        SwampString _name;             // 0x00
        unsigned int _time;            // 0x1C
    };

    char field_4C[0x54 - 0x4C];        // 0x4C
    std::vector<ProgressHint> _progressHints; // 0x54
};
DECOMP_SIZE_ASSERT(LevelScript::ProgressHint, 0x20);
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

// FUNCTION: USA 0x00138829
// PROTOTYPE: PREVIEW 0x00522A7A identical
// NAME: proto-pdb:default.pdb
template unsigned int std::vector<LevelScript::ProgressHint,std::allocator<LevelScript::ProgressHint> >::size()const;

// row capacity<CaptionLine>: the delink object names this fold VA capacity<ProgressHint>
// FUNCTION: USA 0x00138816
// NAME: proto-pdb:default.pdb
template unsigned int std::vector<LevelScript::ProgressHint,std::allocator<LevelScript::ProgressHint> >::capacity()const;

// FUNCTION: USA 0x0013883C
// PROTOTYPE: PREVIEW 0x00522A8D identical
// NAME: proto-pdb:default.pdb
template unsigned int std::vector<SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >::capacity()const;

// FUNCTION: USA 0x00138C71
// PROTOTYPE: PREVIEW 0x00522DAA identical
// NAME: proto-pdb:default.pdb
struct Transition { // NAME: proto-pdb:default.pdb
    int stateNext;                     // 0x00
    SwampString camNext;               // 0x04
    bool reverseCamera;                // 0x20
};
DECOMP_SIZE_ASSERT(Transition, 0x24);

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ~Transition in this unit (no matched function
// odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_Transition_dtor(Transition* p)
{
    p->Transition::~Transition();
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit SavedGameInfo default ctor in this unit (no
// matched function odr-uses it); this placement new odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_SavedGameInfo_ctor(void* p)
{
    new (p) SavedGamesScreen::SavedGameInfo;
}

// The compiler generates the SavedGameInfo copy constructor here; it has no body in source.
// FUNCTION: USA 0x00138F64
// PROTOTYPE: PREVIEW 0x00522F62 identical
// NAME: proto-pdb:default.pdb
// !FAKE: c1xx front end; scaffold call; retail emits the implicit SavedGameInfo copy ctor in this unit (no
// matched function odr-uses it); this placement new odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_SavedGameInfo_copy(void* p, const SavedGamesScreen::SavedGameInfo& v)
{
    new (p) SavedGamesScreen::SavedGameInfo(v);
}

// !FAKE: c1xx front end; scaffold delete; retail emits ??_GCaptionLine@FrontEndMenu@@QAEPAXI@Z in this unit (no
// matched function deletes a CaptionLine); this delete-expression emits it instead (matched_set [[emitter]] row)
void pin_emit_CaptionLine_delete(FrontEndMenu::CaptionLine* p)
{
    delete p;
}

// ??0Subtitle@HUDUI@@QAE@ABU01@@Z row (fold alias ??0CaptionLine@FrontEndMenu@@QAE@ABU01@@Z at 0x00138EA1):
// fold-name wall (C0320, C0377). Subtitle@HUDUI belongs to HUDUI.cpp: match_one `not defined in VoodooShop.obj`.
// Lift: re-cut 0x00138EA1 in the delink object under ??0CaptionLine (or move the row to that name).
#ifdef NON_MATCHING
// best: match_one ??0CaptionLine objdiff None (delink object names the VA ??0Subtitle), bytes match (masked 0); T19.c6 (7.4) same
// need: delink re-cut of 0x00138EA1 under ??0CaptionLine@FrontEndMenu (fold-name wall), and an [[emitter]] row for pin_emit_CaptionLine_copy
// !FAKE: c1xx front end; scaffold call; retail emits the implicit CaptionLine copy ctor in this unit (no matched
// function odr-uses it); this placement new odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_CaptionLine_copy(void* p, const FrontEndMenu::CaptionLine& v)
{
    new (p) FrontEndMenu::CaptionLine(v);
}
#endif

// !FAKE: c1xx front end; scaffold call; retail emits the implicit CaptionLine copy assignment in this unit (no
// matched function odr-uses it); this assignment odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_CaptionLine_assign(FrontEndMenu::CaptionLine* p, const FrontEndMenu::CaptionLine& v)
{
    *p = v;
}

class SwampCamera : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    char field_A4[0xC4 - 0xA4];        // 0xA4
    float _speed;                      // 0xC4
    char field_C8[0x10C - 0xC8];       // 0xC8
};
DECOMP_SIZE_ASSERT(SwampCamera, 0x10C);

class GameCam : public SwampCamera { // NAME: proto-pdb:default.pdb
public:
    char field_10C[0x11C - 0x10C];     // 0x10C
};
DECOMP_SIZE_ASSERT(GameCam, 0x11C);

class AnimCam : public GameCam { // NAME: proto-pdb:default.pdb
public:
    static AnimCam* SwitchTo(const SwampString&, float, bool, float);
    static void Return(float);

    char field_11C[0x128 - 0x11C];     // 0x11C
};
DECOMP_SIZE_ASSERT(AnimCam, 0x128);

// FUNCTION: USA 0x0013A54A
// NAME: proto-pdb:default.pdb
// ??_GVoodooShopLevelMain (alias ??_EVoodooShopLevelMain) unmatched, no draft; wall: a virtual ??_G is emitted only with
// the class vtable, i.e. with its ctor ??0VoodooShopLevelMain 0x0013AAE9 (0x3A9, not a candidate row; ??1 0x0013A51E a
// fail row) (C0320, C0377); match_one: `not defined in VoodooShop.obj`. Lift: match the ctor (and ??1) as companions.
class VoodooShopLevelMain : public LevelScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~VoodooShopLevelMain();
    virtual void FrameTick();
    virtual void Message(SwampScript*, int, void*);
    virtual void EnteringRegion(SwampSceneNode*);
    void SetCamera(const char* name, bool reverse);

private:
    void EnterErrorState(unsigned int errorState, const unsigned short* message);

    char field_64[0x88 - 0x64];        // 0x64
    FrontEndUI* _frontEndUI;           // 0x88
    unsigned int _errorState;          // 0x8C
    char field_90[0x98 - 0x90];        // 0x90
    static bool _controlOff;
};
DECOMP_SIZE_ASSERT(VoodooShopLevelMain, 0x98);

// FUNCTION: USA 0x0013A51E
// NAME: proto-pdb:default.pdb
VoodooShopLevelMain::~VoodooShopLevelMain()
{
    _frontEndUI->RemoveTreeFromScene();
    delete _frontEndUI;
}

// FUNCTION: USA 0x001390B7
// PROTOTYPE: PREVIEW 0x00523109 identical
// NAME: proto-pdb:default.pdb
void VoodooShopLevelMain::SetCamera(const char* name, bool reverse)
{
    AnimCam::Return(0.0f);
    AnimCam* cam = AnimCam::SwitchTo(name, 0.0f, reverse, 0.0f);
    cam->_speed = reverse ? -3 : 3;
    _controlOff = true;
}

// FUNCTION: USA 0x00139123
// PROTOTYPE: PREVIEW 0x00523175 identical
// NAME: proto-pdb:default.pdb
void SavedGamesScreen::Invalidate()
{
    for (int i = 0; i < 3; i++)
        _pictures[i].SetTexture("");
    _selectBar.SetTexture("");
    UINode::Invalidate();
}

// FUNCTION: USA 0x00139B9E
// PROTOTYPE: PREVIEW 0x00523A7B identical
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >(SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *,std::allocator<SavedGamesScreen::SavedGameInfo> &,std::_Nonscalar_ptr_iterator_tag);

// FUNCTION: USA 0x00139BB7
// PROTOTYPE: PREVIEW 0x00523A94 identical
// NAME: proto-pdb:default.pdb
template SavedGamesScreen::SavedGameInfo * std::_Copy_backward_opt<SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *>(SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *,std::_Nonscalar_ptr_iterator_tag);

// FUNCTION: USA 0x00139C60
// NAME: proto-pdb:default.pdb
void SavedGamesScreen::UpdatePics()
{
    int i;
    Sprite* pic = _pictures;
    for (i = _topSel; i <= _lastSel; i++, pic++) {
        if (_games[i]._gameTime >= 0.0f)
            pic->SetTexture("savescreen_" + _games[i]._area);
        else
            pic->SetTexture("");
    }
    for (i = _lastSel + 1; i < 3; i++)
        _pictures[i].SetTexture("");
    _updatePics = false;
}

// FUNCTION: USA 0x00139DAF
// PROTOTYPE: PREVIEW 0x00523C8C identical
// NAME: proto-pdb:default.pdb
template void std::fill<SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo>(SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo const &);

// FUNCTION: USA 0x0013A168
// PROTOTYPE: PREVIEW 0x00524045 identical
// NAME: proto-pdb:default.pdb
template SavedGamesScreen::SavedGameInfo * std::vector<SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >::_Ufill(SavedGamesScreen::SavedGameInfo *,unsigned int,SavedGamesScreen::SavedGameInfo const &);

// FUNCTION: USA 0x0013A400
// PROTOTYPE: PREVIEW 0x005242DD identical
// NAME: proto-pdb:default.pdb
template std::vector<SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >::iterator std::vector<SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >::insert(std::vector<SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >::iterator,SavedGamesScreen::SavedGameInfo const &);

// FUNCTION: USA 0x00139BDE
// NAME: proto-pdb:default.pdb
template void std::allocator<SavedGamesScreen::SavedGameInfo>::construct(SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo const &);

// FUNCTION: USA 0x00139D7D
// NAME: proto-pdb:default.pdb
template FrontEndMenu::CaptionLine * std::vector<FrontEndMenu::CaptionLine,std::allocator<FrontEndMenu::CaptionLine> >::_Ucopy<FrontEndMenu::CaptionLine *>(FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *);

// FUNCTION: USA 0x0013A0B9
// NAME: proto-pdb:default.pdb
template SavedGamesScreen::SavedGameInfo * std::vector<SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >::_Ucopy<SavedGamesScreen::SavedGameInfo *>(SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *);

// FUNCTION: USA 0x00139A7A
// NAME: proto-pdb:default.pdb
template void std::fill<FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine>(FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine const &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x00139A97
// NAME: proto-pdb:default.pdb
template FrontEndMenu::CaptionLine * std::copy_backward<FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *>(FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x00139DCC
// NAME: proto-pdb:default.pdb
template SavedGamesScreen::SavedGameInfo * std::copy_backward<SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *>(SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *);

// FUNCTION: USA 0x00139B66
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<FrontEndMenu::CaptionLine,std::allocator<FrontEndMenu::CaptionLine> >(FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *,std::allocator<FrontEndMenu::CaptionLine> &,std::_Nonscalar_ptr_iterator_tag);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x00139D63
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<FrontEndMenu::CaptionLine,std::allocator<FrontEndMenu::CaptionLine> >(FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *,std::allocator<FrontEndMenu::CaptionLine> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x00139D95
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >(SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *,std::allocator<SavedGamesScreen::SavedGameInfo> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x00139B81
// NAME: proto-pdb:default.pdb
template FrontEndMenu::CaptionLine * std::_Uninitialized_copy<FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *,std::allocator<FrontEndMenu::CaptionLine> >(FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *,std::allocator<FrontEndMenu::CaptionLine> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x00139E50
// NAME: proto-pdb:default.pdb
template SavedGamesScreen::SavedGameInfo * std::_Uninitialized_copy<SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *,std::allocator<SavedGamesScreen::SavedGameInfo> >(SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *,SavedGamesScreen::SavedGameInfo *,std::allocator<SavedGamesScreen::SavedGameInfo> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x00139D46
// NAME: proto-pdb:default.pdb
template void std::_Uninitialized_fill_n<FrontEndMenu::CaptionLine *,unsigned int,FrontEndMenu::CaptionLine,std::allocator<FrontEndMenu::CaptionLine> >(FrontEndMenu::CaptionLine *,unsigned int,FrontEndMenu::CaptionLine const &,std::allocator<FrontEndMenu::CaptionLine> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x0013A09C
// NAME: proto-pdb:default.pdb
template void std::_Uninitialized_fill_n<SavedGamesScreen::SavedGameInfo *,unsigned int,SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >(SavedGamesScreen::SavedGameInfo *,unsigned int,SavedGamesScreen::SavedGameInfo const &,std::allocator<SavedGamesScreen::SavedGameInfo> &);

// FUNCTION: USA 0x00139E6D
// NAME: proto-pdb:default.pdb
template FrontEndMenu::CaptionLine * std::vector<FrontEndMenu::CaptionLine,std::allocator<FrontEndMenu::CaptionLine> >::_Ufill(FrontEndMenu::CaptionLine *,unsigned int,FrontEndMenu::CaptionLine const &);

// FUNCTION: USA 0x00138FC2
// NAME: proto-pdb:default.pdb
template FrontEndMenu::CaptionLine * std::_Copy_backward_opt<FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *>(FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *,FrontEndMenu::CaptionLine *,std::_Nonscalar_ptr_iterator_tag);

// FUNCTION: USA 0x0013A10E
// NAME: proto-pdb:default.pdb
template void std::vector<FrontEndMenu::CaptionLine,std::allocator<FrontEndMenu::CaptionLine> >::_Tidy();

// FUNCTION: USA 0x0013A13B
// NAME: proto-pdb:default.pdb
template void std::vector<SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >::_Tidy();

// FUNCTION: USA 0x0013A3C0
// NAME: proto-pdb:default.pdb
template void std::vector<FrontEndMenu::CaptionLine,std::allocator<FrontEndMenu::CaptionLine> >::push_back(FrontEndMenu::CaptionLine const &);

// FUNCTION: USA 0x0013A4DE
// NAME: proto-pdb:default.pdb
template void std::vector<SavedGamesScreen::SavedGameInfo,std::allocator<SavedGamesScreen::SavedGameInfo> >::push_back(SavedGamesScreen::SavedGameInfo const &);

// FUNCTION: USA 0x0013A445
// PROTOTYPE: PREVIEW 0x00524322 identical
// NAME: proto-pdb:default.pdb
void FrontEndMenu::PushCaption(const unsigned short* caption, unsigned int flags)
{
    CaptionLine line(caption, flags);
    _captions.push_back(line);
}

// FUNCTION: USA 0x0013A47F
// PROTOTYPE: PREVIEW 0x0052435C identical
// NAME: proto-pdb:default.pdb
void FrontEndMenu::SetCaption(const unsigned short* caption, unsigned int flags)
{
    ClearCaption();
    CaptionLine line(caption, flags);
    _captions.push_back(line);
}

// FUNCTION: USA 0x0013A4C0
// PROTOTYPE: PREVIEW 0x0052439D identical
// NAME: proto-pdb:default.pdb
void VoodooShopLevelMain::EnterErrorState(unsigned int errorState, const unsigned short* message)
{
    _errorState = errorState;
    _frontEndUI->SetCaption(message, 6);
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1SavedGamesScreen@@UAE@XZ in this unit (no vptr
// store, so no declared dtor; no matched function odr-uses it); this qualified call odr-uses it instead
// (matched_set [[emitter]] row)
void pin_emit_SavedGamesScreen_dtor(SavedGamesScreen* p)
{
    p->SavedGamesScreen::~SavedGamesScreen();
}

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;

class VoodooShopCameraMain : public SwampScript { // NAME: proto-pdb:default.pdb
};
DECOMP_SIZE_ASSERT(VoodooShopCameraMain, 0x4C);

class Camera_NewGameMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_NewGameMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_NewGameMain, 0x4C);

class Camera_NewGameAMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_NewGameAMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_NewGameAMain, 0x4C);

class Camera_NewGameBMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_NewGameBMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_NewGameBMain, 0x4C);

class Camera_NewGameCMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_NewGameCMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_NewGameCMain, 0x4C);

class Camera_NewGameDMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_NewGameDMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_NewGameDMain, 0x4C);

class Camera_SavedGameMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_SavedGameMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_SavedGameMain, 0x4C);

class Camera_SavedGameAMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_SavedGameAMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_SavedGameAMain, 0x4C);

class Camera_SavedGameBMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_SavedGameBMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_SavedGameBMain, 0x4C);

class Camera_SavedGameCMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_SavedGameCMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_SavedGameCMain, 0x4C);

class Camera_SavedGameDMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_SavedGameDMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_SavedGameDMain, 0x4C);

class Camera_ChaptersMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_ChaptersMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_ChaptersMain, 0x4C);

class Camera_OptionsMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_OptionsMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_OptionsMain, 0x4C);

class Camera_GameABMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_GameABMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_GameABMain, 0x4C);

class Camera_GameBCMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_GameBCMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_GameBCMain, 0x4C);

class Camera_GameCDMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_GameCDMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_GameCDMain, 0x4C);

class Camera_chaptersCloseUpMain : public VoodooShopCameraMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Camera_chaptersCloseUpMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Camera_chaptersCloseUpMain, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class PictureFrameMain : public CritterMain { // NAME: proto-pdb:default.pdb
};
DECOMP_SIZE_ASSERT(PictureFrameMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class PictureFrameAMain : public PictureFrameMain { // NAME: proto-pdb:default.pdb
public:
    PictureFrameAMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(PictureFrameAMain, 0xBC);

class PictureFrameBMain : public PictureFrameMain { // NAME: proto-pdb:default.pdb
public:
    PictureFrameBMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(PictureFrameBMain, 0xBC);

class PictureFrameCMain : public PictureFrameMain { // NAME: proto-pdb:default.pdb
public:
    PictureFrameCMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(PictureFrameCMain, 0xBC);

class PictureFrameDMain : public PictureFrameMain { // NAME: proto-pdb:default.pdb
public:
    PictureFrameDMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(PictureFrameDMain, 0xBC);


class VinceCredits : public SwampScript {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
// --- file scope, before the bodies
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceCredits(SwampSceneNode* node);
private:
    // !FAKE: opaque tail; size from the retail creationFunc push (0x70); the PDB says 0x74, not reached
private:
    char field_4C[0x54 - 0x4C];        // 0x4C (not reached)
public:
    CXBFont* _font;                    // 0x54
private:
    char field_58[0x70 - 0x58];        // 0x58 (not reached)
};
DECOMP_SIZE_ASSERT(VinceCredits, 0x70);

class CreditsScroll : public UINode { // NAME: proto-pdb:default.pdb
public:
    CreditsScroll(VinceCredits* credits);
    virtual void Update();
    virtual void Render(const Matrix&) const;

    VinceCredits* _credits;            // 0xD4
    float _starty;                     // 0xD8
    int _startl;                       // 0xDC
};
DECOMP_SIZE_ASSERT(CreditsScroll, 0xE0);

// FUNCTION: USA 0x0013C326
// NAME: proto-pdb:default.pdb
CreditsScroll::CreditsScroll(VinceCredits* credits) : _credits(credits)
{
    _starty = g_swamp->GetRenderer().GetScreenHeight() + 1;
    _startl = 0;
    _font = credits->_font;
}

// FUNCTION: USA 0x00138876
// NAME: proto-pdb:default.pdb
SwampScript* Camera_NewGameMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 123) Camera_NewGameMain(node);
}

// FUNCTION: USA 0x0013889A
// NAME: proto-pdb:default.pdb
SwampScript* Camera_NewGameAMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 130) Camera_NewGameAMain(node);
}

// FUNCTION: USA 0x001388C1
// NAME: proto-pdb:default.pdb
SwampScript* Camera_NewGameBMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 137) Camera_NewGameBMain(node);
}

// FUNCTION: USA 0x001388E8
// NAME: proto-pdb:default.pdb
SwampScript* Camera_NewGameCMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 144) Camera_NewGameCMain(node);
}

// FUNCTION: USA 0x0013890F
// NAME: proto-pdb:default.pdb
SwampScript* Camera_NewGameDMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 151) Camera_NewGameDMain(node);
}

// FUNCTION: USA 0x00138936
// NAME: proto-pdb:default.pdb
SwampScript* Camera_SavedGameMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 158) Camera_SavedGameMain(node);
}

// FUNCTION: USA 0x0013895D
// NAME: proto-pdb:default.pdb
SwampScript* Camera_SavedGameAMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 165) Camera_SavedGameAMain(node);
}

// FUNCTION: USA 0x00138984
// NAME: proto-pdb:default.pdb
SwampScript* Camera_SavedGameBMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 172) Camera_SavedGameBMain(node);
}

// FUNCTION: USA 0x001389AB
// NAME: proto-pdb:default.pdb
SwampScript* Camera_SavedGameCMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 179) Camera_SavedGameCMain(node);
}

// FUNCTION: USA 0x001389D2
// NAME: proto-pdb:default.pdb
SwampScript* Camera_SavedGameDMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 186) Camera_SavedGameDMain(node);
}

// FUNCTION: USA 0x001389F9
// NAME: proto-pdb:default.pdb
SwampScript* Camera_ChaptersMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 193) Camera_ChaptersMain(node);
}

// FUNCTION: USA 0x00138A20
// NAME: proto-pdb:default.pdb
SwampScript* Camera_OptionsMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 200) Camera_OptionsMain(node);
}

// FUNCTION: USA 0x00138A47
// NAME: proto-pdb:default.pdb
SwampScript* Camera_GameABMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 207) Camera_GameABMain(node);
}

// FUNCTION: USA 0x00138A6E
// NAME: proto-pdb:default.pdb
SwampScript* Camera_GameBCMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 214) Camera_GameBCMain(node);
}

// FUNCTION: USA 0x00138A95
// NAME: proto-pdb:default.pdb
SwampScript* Camera_GameCDMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 221) Camera_GameCDMain(node);
}

// FUNCTION: USA 0x00138ABC
// NAME: proto-pdb:default.pdb
SwampScript* Camera_chaptersCloseUpMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\VoodooShop.h", 228) Camera_chaptersCloseUpMain(node);
}

// FUNCTION: USA 0x0013D3E8
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x0013CF48 ??0VinceCredits is site-corr (9.2.2 T7.c3 precheck; C0571)
SwampScript* VinceCredits::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\voodooshop\\Credits.h", 18) VinceCredits(node);
}
#endif


class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x0013A5A2
// NAME: proto-pdb:default.pdb
Camera_NewGameMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_NewGameMain", creationFunc);
}

// FUNCTION: USA 0x0013A5DE
// NAME: proto-pdb:default.pdb
Camera_NewGameAMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_NewGameAMain", creationFunc);
}

// FUNCTION: USA 0x0013A61A
// NAME: proto-pdb:default.pdb
Camera_NewGameBMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_NewGameBMain", creationFunc);
}

// FUNCTION: USA 0x0013A656
// NAME: proto-pdb:default.pdb
Camera_NewGameCMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_NewGameCMain", creationFunc);
}

// FUNCTION: USA 0x0013A692
// NAME: proto-pdb:default.pdb
Camera_NewGameDMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_NewGameDMain", creationFunc);
}

// FUNCTION: USA 0x0013A6CE
// NAME: proto-pdb:default.pdb
Camera_SavedGameMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_SavedGameMain", creationFunc);
}

// FUNCTION: USA 0x0013A70A
// NAME: proto-pdb:default.pdb
Camera_SavedGameAMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_SavedGameAMain", creationFunc);
}

// FUNCTION: USA 0x0013A746
// NAME: proto-pdb:default.pdb
Camera_SavedGameBMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_SavedGameBMain", creationFunc);
}

// FUNCTION: USA 0x0013A782
// NAME: proto-pdb:default.pdb
Camera_SavedGameCMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_SavedGameCMain", creationFunc);
}

// FUNCTION: USA 0x0013A7BE
// NAME: proto-pdb:default.pdb
Camera_SavedGameDMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_SavedGameDMain", creationFunc);
}

// FUNCTION: USA 0x0013A7FA
// NAME: proto-pdb:default.pdb
Camera_ChaptersMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_ChaptersMain", creationFunc);
}

// FUNCTION: USA 0x0013A836
// NAME: proto-pdb:default.pdb
Camera_OptionsMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_OptionsMain", creationFunc);
}

// FUNCTION: USA 0x0013A872
// NAME: proto-pdb:default.pdb
Camera_GameABMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_GameABMain", creationFunc);
}

// FUNCTION: USA 0x0013A8AE
// NAME: proto-pdb:default.pdb
Camera_GameBCMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_GameBCMain", creationFunc);
}

// FUNCTION: USA 0x0013A8EA
// NAME: proto-pdb:default.pdb
Camera_GameCDMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_GameCDMain", creationFunc);
}

// FUNCTION: USA 0x0013A926
// NAME: proto-pdb:default.pdb
Camera_chaptersCloseUpMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Camera_chaptersCloseUpMain", creationFunc);
}

// FUNCTION: USA 0x0013A9BD
// NAME: proto-pdb:default.pdb
PictureFrameAMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PictureFrameAMain", creationFunc);
}

// FUNCTION: USA 0x0013A9F9
// NAME: proto-pdb:default.pdb
PictureFrameBMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PictureFrameBMain", creationFunc);
}

// FUNCTION: USA 0x0013AA35
// NAME: proto-pdb:default.pdb
PictureFrameCMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PictureFrameCMain", creationFunc);
}

// FUNCTION: USA 0x0013AA71
// NAME: proto-pdb:default.pdb
PictureFrameDMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PictureFrameDMain", creationFunc);
}

// FUNCTION: USA 0x0013D40C
// NAME: proto-pdb:default.pdb
VinceCredits::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceCredits", creationFunc);
}

// FUNCTION: USA 0x00138EBC
// NAME: proto-pdb:default.pdb
SwampScript* PictureFrameAMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("VoodooShop.cpp", 919) PictureFrameAMain(node);
}

// FUNCTION: USA 0x00138EE6
// NAME: proto-pdb:default.pdb
SwampScript* PictureFrameBMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("VoodooShop.cpp", 927) PictureFrameBMain(node);
}

// FUNCTION: USA 0x00138F10
// NAME: proto-pdb:default.pdb
SwampScript* PictureFrameCMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("VoodooShop.cpp", 935) PictureFrameCMain(node);
}

// FUNCTION: USA 0x00138F3A
// NAME: proto-pdb:default.pdb
SwampScript* PictureFrameDMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("VoodooShop.cpp", 943) PictureFrameDMain(node);
}

class BasicDoorMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum State { // NAME: proto-pdb:default.pdb
        STATE_CLOSED = 0,
        STATE_OPEN = 1,
        STATE_OPENING = 2,
        STATE_CLOSING = 3,
        STATE_LOCKEDOPEN = 4,
        STATE_BASICDOOR_USER = 5
    };
    virtual int GetDefaultState() const;                           // vtable+0x70

    char field_BC[0x110 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

// FUNCTION: USA 0x00138E4E
// NAME: proto-pdb:default.pdb
int BasicDoorMain::GetDefaultState() const
{
    return STATE_CLOSED;
}
