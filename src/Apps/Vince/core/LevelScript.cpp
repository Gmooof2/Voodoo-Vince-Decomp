#include "../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator { // VC 7.1 xmemory; no member the rows use
};
struct _Nonscalar_ptr_iterator_tag {};
template <class _FwdIt, class _Diff, class _Tval, class _Alloc>
void _Uninit_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al, _Nonscalar_ptr_iterator_tag); // body not modelled (try/catch, retail 0x000EC901)
template <class _FwdIt, class _Diff, class _Tval, class _Alloc> inline void _Uninitialized_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (as SignTrolley.cpp)
    // Stands in for: _Uninit_fill_n(_First, _Count, _Val, _Al, _Ptr_cat(_First, _First)); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    _Uninit_fill_n(_First, _Count, _Val, _Al, tmp);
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
template <class _BidIt1, class _BidIt2> inline _BidIt2 copy_backward(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (push [ebp-4])
    // Stands in for: return (_Copy_backward_opt(_First, _Last, _Dest, _Ptr_cat(_First, _Dest))); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    return (_Copy_backward_opt(_First, _Last, _Dest, tmp));
}
template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninitialized_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc& _Al); // retail calls it out of line (0x000EC96B)
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* ptr);
    basic_string(const basic_string& _Right);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, npos); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    basic_string& operator+=(const basic_string& _Right) { return append(_Right); }
    basic_string& append(const basic_string& _Right) { return append(_Right, 0, npos); }
    basic_string& append(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    static const unsigned int npos = (unsigned int)(-1);

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _pad00[0x1C];
};
template <class T, class A = allocator<T> > class vector { // src proto-pdb:default.pdb vector
public:
    // !FAKE: inliner; hand form of the VC7.1 body; vector() { _Buy(0); } folds to these three stores (C0191)
    vector() { _Myfirst = 0; _Mylast = 0; _Myend = 0; }
    ~vector() { _Tidy(); }
    unsigned int size() const;
    class iterator { // NAME: proto-pdb:default.pdb
    public:
        iterator(T* _Ptr) : _Myptr(_Ptr) {}
        T& operator*() const { return (*_Myptr); }
        iterator& operator+=(int _Off)
        {
            _Myptr += _Off;
            return (*this);
        }
        iterator operator+(int _Off) const
        {
            iterator _Tmp = *this;
            return (_Tmp += _Off);
        }
        T* _Myptr;                     // const_iterator::_Myptr in the PDB (iterator's base)
    };
    iterator begin() { return (iterator(_Myfirst)); }
    T& operator[](unsigned int _Pos) { return (*(begin() + _Pos)); }

protected:
    void _Tidy();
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
    A _Alval;                          // 0x00 _Vector_val::_Alval (allocator, 1 byte) + pad
    T* _Myfirst;                       // 0x04
    T* _Mylast;                        // 0x08
    T* _Myend;                         // 0x0C
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;
const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    int GetIntRecord(const SwampString& id, int def) const;
};
class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3;              // NAME: proto-pdb:default.pdb
class SwampSceneNode;        // NAME: proto-pdb:default.pdb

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

    void RegisterTimerEvent(unsigned int, float, bool);
    void UnregisterTimerEvent(unsigned int);

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24

protected:
    SwampScript(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

// FUNCTION: USA 0x000ECE14
// NAME: proto-pdb:default.pdb
class LevelScript : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_LOADCOMPLETE = 0x14,
        MESSAGE_NEXT_HINT = 0x15,
        MESSAGE_LEVEL_USERDEFINED = 0x16
    };
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_PROGRESS_HINT = 0x0,
        TIMER_LEVEL_USER = 0x1
    };
    struct ProgressHint;               // NAME: proto-pdb:default.pdb

    LevelScript(SwampSceneNode* node, bool isZone);
    virtual void TimerEvent(unsigned int id);
    virtual void EnteringRegion(SwampSceneNode* node);
    virtual void LeavingRegion(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();
    virtual bool DoProgressHint(int level, const SwampString& hint); // vtable+0x64

    bool _isZone;                     // 0x4C
    bool _inRegion;                    // 0x4D
    int _progressHintLevel;            // 0x50
    std::vector<ProgressHint> _progressHints; // 0x54

private:
    void LoadHints();
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

// FUNCTION: USA 0x000EC802
// NAME: proto-pdb:default.pdb
// implicit copy ctor, claimed at the fold 0x000EC70C under the cut's alias name (C0043)
// FUNCTION: USA 0x000EC70C
// NAME: proto-pdb:default.pdb
struct LevelScript::ProgressHint { // NAME: proto-pdb:default.pdb
    SwampString _name;                 // 0x00
    unsigned int _time;                // 0x1C
};
DECOMP_SIZE_ASSERT(LevelScript::ProgressHint, 0x20);

class HUDUI { // NAME: proto-pdb:default.pdb
public:
    static HUDUI& Instance() { return *_self; }
    bool IsLetterboxed() const { return _letterboxEnabled; }
private:
    static HUDUI* _self;
public:
    char field_0[0xE4];                // 0x00
    bool _letterboxEnabled;            // 0xE4
};

class Vince { // NAME: proto-pdb:default.pdb
public:
    void PlayHint(const SwampString& name, const SwampString& onscreentext);
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

static const float TIME_FACTOR = 60.0f; // proto-pdb:default.pdb S_LDATA32 record TIME_FACTOR (D162: provenance_lint's name set lacks S_LDATA32, so no NAME: tag); pin _TIME_FACTOR

// FUNCTION: USA 0x000EC625
// NAME: proto-pdb:default.pdb
void LevelScript::TimerEvent(unsigned int timerId)
{
    if (timerId == TIMER_PROGRESS_HINT) {
        if (_progressHintLevel < _progressHints.size()) {
            if (HUDUI::Instance().IsLetterboxed())
                RegisterTimerEvent(TIMER_PROGRESS_HINT, 10.0f, false);
            else {
                if (DoProgressHint(_progressHintLevel, _progressHints[_progressHintLevel]._name))
                    _progressHintLevel++;
                if (_progressHintLevel < _progressHints.size())
                    RegisterTimerEvent(TIMER_PROGRESS_HINT, _progressHints[_progressHintLevel]._time * TIME_FACTOR, false);
            }
        }
    }
}

// FUNCTION: USA 0x000EC6B1
// NAME: proto-pdb:default.pdb
void LevelScript::EnteringRegion(SwampSceneNode* node)
{
    if (!_inRegion) {
        _inRegion = true;
        if (_isZone) {
            UnregisterTimerEvent(TIMER_PROGRESS_HINT);
            if (_progressHintLevel < _progressHints.size())
                RegisterTimerEvent(TIMER_PROGRESS_HINT, _progressHints[_progressHintLevel]._time * TIME_FACTOR, false);
        }
    }
}

// FUNCTION: USA 0x000EC5D0
// PROTOTYPE: PREVIEW 0x004D78EF identical
// NAME: proto-pdb:default.pdb
void LevelScript::LeavingRegion(SwampSceneNode* node)
{
    if (_inRegion) {
        _inRegion = false;
        if (_isZone)
            UnregisterTimerEvent(TIMER_PROGRESS_HINT);
    }
}

// FUNCTION: USA 0x000EC5E8
// PROTOTYPE: PREVIEW 0x004D7907 identical
// NAME: proto-pdb:default.pdb
void LevelScript::Message(SwampScript* source, int message, void* data)
{
    if (message == MESSAGE_NEXT_HINT && _isZone) {
        UnregisterTimerEvent(TIMER_PROGRESS_HINT);
        if (_progressHintLevel < _progressHints.size())
            RegisterTimerEvent(TIMER_PROGRESS_HINT, 0.1f, false);
    }
}

// FUNCTION: USA 0x000EC727
// PROTOTYPE: PREVIEW 0x004D7A2B identical
// NAME: proto-pdb:default.pdb
void LevelScript::Load(const BeepTDF& tdf)
{
    SwampScript::Load(tdf);
    _progressHintLevel = tdf.GetIntRecord("progresshintlevel", 0);
}

// FUNCTION: USA 0x000EC767
// PROTOTYPE: PREVIEW 0x004D7A6B identical
// NAME: proto-pdb:default.pdb
SwampString LevelScript::Save()
{
    SwampString str = SwampScript::Save();
    str += format("\t\tprogresshintlevel=%i;\n", _progressHintLevel);
    return str;
}

// FUNCTION: USA 0x000EC7C5
// NAME: proto-pdb:default.pdb
bool LevelScript::DoProgressHint(int level, const SwampString& name)
{
    // !FAKE: schedule; stand-in local (no PDB local); retail loads pManager->_vinceCache into esi before the string temp
    // Stands in for: pManager->GetVince()->PlayHint(name, "");
    Vince* v = pManager->GetVince();
    v->PlayHint(name, "");
    return true;
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ProgressHint copy ctor in this unit (no matched
// function odr-uses it); this copy-construction odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_ProgressHint_copy(const LevelScript::ProgressHint& v)
{
    new LevelScript::ProgressHint(v);
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ProgressHint::operator= in this unit (no matched
// function odr-uses it); this assignment odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_ProgressHint_assign(LevelScript::ProgressHint* p, const LevelScript::ProgressHint& v)
{
    *p = v;
}

// FUNCTION: USA 0x000ECDD8
// PROTOTYPE: PREVIEW 0x004D80D2 identical
// NAME: proto-pdb:default.pdb
LevelScript::LevelScript(SwampSceneNode* node, bool isZone)
    : SwampScript(node), _isZone(isZone), _inRegion(false), _progressHintLevel(0)
{
    if (_isZone)
        LoadHints();
}

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot
// FUNCTION: USA 0x000EC988
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, callee _Uninit_fill_n 0x000EC901 is site-corr (9.2.2 T7.c3 precheck; C0571)
template void std::_Uninitialized_fill_n<LevelScript::ProgressHint *,unsigned int,LevelScript::ProgressHint,std::allocator<LevelScript::ProgressHint> >(LevelScript::ProgressHint *,unsigned int,LevelScript::ProgressHint const &,std::allocator<LevelScript::ProgressHint> &);
#endif

// FUNCTION: USA 0x000EC8CA
// NAME: proto-pdb:default.pdb
template void std::fill<LevelScript::ProgressHint *,LevelScript::ProgressHint>(LevelScript::ProgressHint *,LevelScript::ProgressHint *,LevelScript::ProgressHint const &);

// FUNCTION: USA 0x000EC821
// NAME: proto-pdb:default.pdb
template LevelScript::ProgressHint * std::_Copy_backward_opt<LevelScript::ProgressHint *,LevelScript::ProgressHint *>(LevelScript::ProgressHint *,LevelScript::ProgressHint *,LevelScript::ProgressHint *,std::_Nonscalar_ptr_iterator_tag);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x000EC8E7
// NAME: proto-pdb:default.pdb
template LevelScript::ProgressHint * std::copy_backward<LevelScript::ProgressHint *,LevelScript::ProgressHint *>(LevelScript::ProgressHint *,LevelScript::ProgressHint *,LevelScript::ProgressHint *);

// FUNCTION: USA 0x000EC9A5
// NAME: proto-pdb:default.pdb
template LevelScript::ProgressHint * std::vector<LevelScript::ProgressHint,std::allocator<LevelScript::ProgressHint> >::_Ucopy<LevelScript::ProgressHint *>(LevelScript::ProgressHint *,LevelScript::ProgressHint *,LevelScript::ProgressHint *);

// FUNCTION: USA 0x000EC9BD
// NAME: proto-pdb:default.pdb
template LevelScript::ProgressHint * std::vector<LevelScript::ProgressHint,std::allocator<LevelScript::ProgressHint> >::_Ufill(LevelScript::ProgressHint *,unsigned int,LevelScript::ProgressHint const &);
