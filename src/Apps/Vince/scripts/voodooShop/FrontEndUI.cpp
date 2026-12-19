#include "../../../../include/decomp.h"

struct AABox;                          // NAME: proto-pdb:default.pdb
struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
struct Quaternion;                     // NAME: proto-pdb:default.pdb
struct Matrix;                         // NAME: proto-pdb:default.pdb

namespace std { // NAME: proto-pdb:default.pdb
template <class T> inline void _Destroy(T* _Ptr) // NAME: proto-pdb:default.pdb
{
    (_Ptr)->~T();
}
template <class T1, class T2> inline void _Construct(T1* _Ptr, const T2& _Val)
{
    new ((void*)_Ptr) T1(_Val);
}
template <class T> class allocator {
public:
	void deallocate(T *_Ptr, unsigned int)
		{	// deallocate object at _Ptr, ignore size
		operator delete(_Ptr);
		}
    void construct(T* _Ptr, const T& _Val) { _Construct(_Ptr, _Val); }
    void destroy(T* _Ptr) { _Destroy(_Ptr); }
};
struct _Nonscalar_ptr_iterator_tag {
};
template <class T, class A> inline void _Destroy_range(T* _First, T* _Last, A& _Al, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_First)
        _Al.destroy(_First);
}
template<class _Ty,
	class _Alloc> inline
	void _Destroy_range(_Ty *_First, _Ty *_Last, _Alloc& _Al)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (C0024)
    // Stands in for: _Destroy_range(_First, _Last, _Al, _Ptr_cat(_First, _Last)); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    _Destroy_range(_First, _Last, _Al, tmp);
}
template<class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc& _Al, _Nonscalar_ptr_iterator_tag); // body not modelled (retail 0x0013E4C1)
template<class _InIt,
	class _FwdIt,
	class _Alloc> inline
	_FwdIt _Uninitialized_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
		_Alloc& _Al) // retail calls it out of line (0x00030B9B)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (push [ebp-4])
    // Stands in for: return (_Uninit_copy(_First, _Last, _Dest, _Al, _Ptr_cat(_First, _Dest))); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    return (_Uninit_copy(_First, _Last, _Dest, _Al, tmp));
}
template<class _InIt,
	class _OutIt>
	_OutIt copy(_InIt _First, _InIt _Last, _OutIt _Dest); // retail calls it out of line (0x00035B4A)
template<class _FwdIt, class _Ty> inline
void fill(_FwdIt _First, _FwdIt _Last, const _Ty& _Val)
{
    for (; _First != _Last; ++_First)
        *_First = _Val;
}
template<class _BidIt1, class _BidIt2> inline
_BidIt2 _Copy_backward_opt(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest, _Nonscalar_ptr_iterator_tag)
{
    while (_First != _Last)
        *--_Dest = *--_Last;
    return (_Dest);
}
template<class _BidIt1, class _BidIt2> inline
_BidIt2 copy_backward(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (push [ebp-4])
    // Stands in for: return (_Copy_backward_opt(_First, _Last, _Dest, _Ptr_cat(_First, _Dest))); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    return (_Copy_backward_opt(_First, _Last, _Dest, tmp));
}
template<class _FwdIt, class _Diff, class _Tval, class _Alloc>
void _Uninit_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al, _Nonscalar_ptr_iterator_tag); // body not modelled (retail 0x0013E52F)
template<class _FwdIt,
	class _Diff,
	class _Tval,
	class _Alloc> inline
	void _Uninitialized_fill_n(_FwdIt _First, _Diff _Count,
		const _Tval& _Val, _Alloc& _Al) // retail calls it out of line (0x0013E846)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (push [ebp-4])
    // Stands in for: _Uninit_fill_n(_First, _Count, _Val, _Al, _Ptr_cat(_First, _First)); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    _Uninit_fill_n(_First, _Count, _Val, _Al, tmp);
}
template <class E> struct char_traits;
template <class E, class T = char_traits<E>, class A = allocator<E> > class basic_string {
public:
    basic_string() { _Myres = 15; _Eos(0); }
    basic_string(const basic_string& _Right);
    basic_string(const E* _Ptr);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, (unsigned int)-1); }
    basic_string& operator=(const E* _Ptr) { return assign(_Ptr); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    basic_string& assign(const E* _Ptr);
    int compare(const basic_string& _Right) const;
    unsigned int size() const { return _Mysize; }
    const E* c_str() const { return _Myptr(); }

protected:
    const E* _Myptr() const { return 16 / sizeof(E) <= _Myres ? _Bx._Ptr : _Bx._Buf; }
    void _Eos(unsigned int _Newsize);
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    unsigned int _pad00;               // 0x00
    union {
        E _Buf[16 / sizeof(E)];
        E* _Ptr;
    } _Bx;                             // 0x04
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
template <class E, class T, class A>
basic_string<E, T, A> operator+(const E* _Left, const basic_string<E, T, A>& _Right);
template <class E, class T, class A>
basic_string<E, T, A> operator+(const basic_string<E, T, A>& _Left, const basic_string<E, T, A>& _Right);
template <class E, class T, class A>
inline bool operator!=(const basic_string<E, T, A>& _Left, const basic_string<E, T, A>& _Right)
{
    return _Left.compare(_Right) != 0;
}
template <class T1, class T2> struct pair {
    T1 first;                          // 0x00
    T2 second;
};
template <class T, class A = allocator<T> > class vector {
public:
    class iterator {
    public:
        iterator(T* _Ptr) : _Myptr(_Ptr) {}
        T& operator*() const { return *_Myptr; }
        T* operator->() const { return _Myptr; }
        iterator& operator++() { ++_Myptr; return *this; }
        iterator operator+(int _Off) const { iterator _Tmp = *this; return (_Tmp += _Off); }
        iterator& operator+=(int _Off) { _Myptr += _Off; return (*this); }
        bool operator!=(const iterator& _Right) const { return _Myptr != _Right._Myptr; }
        int operator-(const iterator& _Right) const { return (_Myptr - _Right._Myptr); }
        T* _Myptr;
    };
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    vector(const vector& _Right);
    ~vector() { _Tidy(); }
    iterator begin() { return iterator(_Myfirst); }
    iterator end() { return iterator(_Mylast); }
    unsigned int size() const;
    unsigned int capacity() const;
    T& operator[](unsigned int _Pos) { return (*(begin() + _Pos)); }
    void push_back(const T& _Val);
    iterator insert(iterator _Where, const T& _Val)
    {
        unsigned int _Off = size() == 0 ? 0 : _Where - begin();
        _Insert_n(_Where, (unsigned int)1, _Val);
        return (begin() + _Off);
    }
    void _Insert_n(iterator _Where, unsigned int _Count, const T& _Val); // retail 0x0013E8B7, no retail name
    void clear() { _Tidy(); }
	vector& operator=(const vector& _Right)
		{	// assign _Right
		if (this != &_Right)
			{	// worth doing


			if (_Right.size() == 0)
				clear();	// new sequence empty, free storage
			else if (_Right.size() <= size())
				{	// enough elements, copy new and destroy old
				T *_Ptr = copy(_Right._Myfirst, _Right._Mylast,
					_Myfirst);	// copy new
				_Destroy(_Ptr, _Mylast);	// destroy old
				_Mylast = _Myfirst + _Right.size();
				}
			else if (_Right.size() <= capacity())
				{	// enough room, copy and construct new
				T *_Ptr = _Right._Myfirst + size();
				copy(_Right._Myfirst, _Ptr, _Myfirst);
				_Mylast = _Ucopy(_Ptr, _Right._Mylast, _Mylast);
				}
			else
				{	// not enough room, allocate new array and construct new
				if (_Myfirst != 0)
					{	// discard old array
					_Destroy(_Myfirst, _Mylast);
					this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
					}
				if (_Buy(_Right.size()))
					_Mylast = _Ucopy(_Right._Myfirst, _Right._Mylast,
						_Myfirst);
				}
			}
		return (*this);
		}

protected:
    bool _Buy(unsigned int _Capacity);
	void _Destroy(T *_First, T *_Last)
		{	// destroy [_First, _Last) using allocator
		_Destroy_range(_First, _Last, this->_Alval);
		}
    void _Tidy()
    {
        if (_Myfirst != 0) {
            _Destroy(_Myfirst, _Mylast);
            this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
        }
        _Myfirst = 0, _Mylast = 0, _Myend = 0;
    }
	template<class _Iter>
		T *_Ucopy(_Iter _First, _Iter _Last, T *_Ptr)
		{	// copy initializing [_First, _Last), using allocator
		return (_Uninitialized_copy(_First, _Last,
			_Ptr, this->_Alval));
		}
	T *_Ufill(T *_Ptr, unsigned int _Count, const T &_Val)
		{	// copy initializing _Count * _Val, using allocator
		_Uninitialized_fill_n(_Ptr, _Count, _Val, this->_Alval);
		return (_Ptr + _Count);
		}

private:
    A _Alval;                          // 0x00
    T* _Myfirst;                       // 0x04
    T* _Mylast;                        // 0x08
    T* _Myend;                         // 0x0C
};
// !FAKE: c1xx front end; declaration-only explicit specializations (C0132); other units own the SwampString instances
// (retail calls them out of line: _Destroy_range 0x0001A5FD); keeps them unemitted now that the templates have bodies
template <> void _Destroy_range<basic_string<char>, allocator<basic_string<char> > >(basic_string<char>* _First, basic_string<char>* _Last, allocator<basic_string<char> >& _Al);
template <> void vector<basic_string<char>, allocator<basic_string<char> > >::_Tidy();
// !FAKE: c1xx front end; declaration-only explicit specialization (C0132); another unit owns the SwampWString default
// ctor (retail ??0FrontEndMenu calls it out of line at 0x000234BC); keeps it unemitted here
template <> basic_string<unsigned short>::basic_string();
}

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        DontDraw = 0x2
    };

    SwampSceneNode(int);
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

    const Vector3& GetLocation() const { return _Location; }
    const Vector3& SetLocation(const Vector3& loc);
    void SetOption(unsigned int option, bool value, bool recursive);

    char field_4[0x34 - 0x4];          // 0x04
    Vector3 _Location;                 // 0x34
    char field_40[0xA4 - 0x40];        // 0x40
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class Critter : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const std::basic_string<char>& s);
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class CXBFont { // NAME: proto-pdb:default.pdb
public:
    long DrawText(float, float, unsigned long, const unsigned short*, unsigned long, float);
};

class FontManager { // NAME: proto-pdb:default.pdb
public:
    CXBFont* Load(const char*);
};
FontManager& GetFontManager(); // NAME: proto-pdb:default.pdb

class FrontEndMenu : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    struct CaptionLine { // NAME: proto-pdb:default.pdb
        std::basic_string<unsigned short> _wstr; // 0x00
        unsigned int _flags;           // 0x1C
    };

    FrontEndMenu();
    virtual ~FrontEndMenu();
    virtual void Update();
    virtual void Render(const Matrix&) const;
    virtual void Invalidate();
    CXBFont& GetBigFont() const { return *_fontBig; }
    CXBFont& GetSmallFont() const { return *_fontSmall; }

    bool _valid;                       // 0xA4
    bool _captionHidden;               // 0xA5
    bool _ctrlMissing;                 // 0xA6
    char field_A7[0xA8 - 0xA7];        // 0xA7
    CXBFont* _fontBig;                 // 0xA8
    CXBFont* _fontSmall;               // 0xAC
    std::basic_string<unsigned short> _wLevelName; // 0xB0
    std::basic_string<unsigned short> _wAreaName; // 0xCC
    int _starty;                       // 0xE8
    std::vector<CaptionLine> _captions; // 0xEC
};
DECOMP_SIZE_ASSERT(FrontEndMenu, 0xFC);

class FrontEndUI : public FrontEndMenu { // NAME: proto-pdb:default.pdb
public:
    FrontEndUI();
    // inline: retail ??_GFrontEndUI 0x0013E262 stores the vptr, calls EndMenu, then ??1FrontEndMenu; no ??1FrontEndUI public
    virtual ~FrontEndUI() { EndMenu(); }
    void EndMenu();
    virtual void Update();
    virtual void Render(const Matrix&) const;

    FrontEndMenu* _menu;               // 0xFC
};
DECOMP_SIZE_ASSERT(FrontEndUI, 0x100);

class SwampGamePad { // NAME: proto-pdb:default.pdb
public:
    bool WasButtonPressed(int) const;
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    void SetJpadPipedToDpad(bool v1) { _pipeJpadToDpad = v1; }
    bool IsPadPresent(int) const;
    const SwampGamePad* GetPad(int) const;
    float GetElapsedTime() const { return _elapsed; }

    float _elapsed;                    // 0x00
    char field_4[0x3A - 0x4];          // 0x04
    bool _pipeJpadToDpad;              // 0x3A
    char field_3B[0x44 - 0x3B];        // 0x3B
    int _activePad[4];                 // 0x44
    char field_54[0x120 - 0x54];       // 0x54
};
DECOMP_SIZE_ASSERT(SwampInput, 0x120);

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const std::basic_string<char>&, unsigned int, SwampSceneNode*, bool, float, float);
    void StopAllSounds();
    void StopAllStreams();
    void SetSoundVolume(float v);
    void SetMusicVolume(float v);
    void SetCinematicVolume(float v);
};

class SwampRenderer { // NAME: proto-pdb:default.pdb
public:
    int GetScreenWidth() const { return _screenWidth; }
    int GetScreenHeight() const { return _screenHeight; }

    char field_0[0x2C];                // 0x00
    int _screenWidth;                  // 0x2C
    int _screenHeight;                 // 0x30
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampRenderer& GetRenderer() const { return *_renderer; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    SwampRenderer* _renderer;          // 0x08
    char field_C[0x34 - 0xC];          // 0x0C
    SoundManager* _soundManager;       // 0x34
    char field_38[0x68 - 0x38];        // 0x38
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class HUDUI { // NAME: proto-pdb:default.pdb
public:
    static HUDUI& Instance() { return *_self; }
    void DisplayMissingControllerMessageThisFrame();

private:
    static HUDUI* _self;
};

typedef struct _LAUNCH_DATA { // NAME: proto-pdb:default.pdb
    unsigned char Data[0xC00]; // 0x000
} LAUNCH_DATA;
DECOMP_SIZE_ASSERT(LAUNCH_DATA, 0xC00);

extern "C" unsigned long __stdcall XLaunchNewImageA(const char*, LAUNCH_DATA*); // NAME: proto-pdb:default.pdb
extern "C" void* __cdecl memset(void*, int, unsigned int); // NAME: proto-pdb:default.pdb
#pragma intrinsic(memset)
// !FAKE: c2 intrinsics; file-scope pragma; retail inlines fsin in ChaptersMenu::Update under /O1 /Oy (C0181)
extern "C" double __cdecl sin(double);
#pragma intrinsic(sin)

// FUNCTION: USA 0x0013D44D
// PROTOTYPE: PREVIEW 0x00525DBD identical
// NAME: proto-pdb:default.pdb
void FrontEndMenu::Update()
{
    if (!g_swamp->_input->IsPadPresent(0)) {
        if (g_swamp->_input->_activePad[0] > 0)
            _ctrlMissing = true;
    } else if (_ctrlMissing) {
        _ctrlMissing = false;
    }
    if (_ctrlMissing)
        HUDUI::Instance().DisplayMissingControllerMessageThisFrame();
}

typedef std::basic_string<char> SwampString;
typedef std::basic_string<unsigned short> SwampWString;

namespace BeepLib { // NAME: proto-pdb:default.pdb
SwampString StripPath(const SwampString& s);
SwampWString MakeWide(const SwampString& s);
}

class LocalizedStrings { // NAME: proto-pdb:default.pdb
public:
    static LocalizedStrings& Instance();
    const unsigned short* GetGameString(const SwampString&);
};

struct Vector2 { // NAME: proto-pdb:default.pdb
    Vector2(float u_, float v_) : u(u_), v(v_) {}

    float u;                           // 0x00
    float v;                           // 0x04
};
DECOMP_SIZE_ASSERT(Vector2, 0x8);

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }
    ResourceHandle& operator=(const ResourceHandle& h);
    bool IsValid() const { return _Resource != 0; }

    T* _Resource;                      // 0x00
};

class Sprite { // NAME: proto-pdb:default.pdb
public:
    Sprite();
    void SetTexture(const SwampString&);
    void SetScale(const Vector2& scale) { _scale = scale; }
    void SetScale(float scale) { _scale.u = _scale.v = scale; }
    void SetAlpha(float alpha) { _alpha = alpha; }
    void SetCentered(bool centered) { _centered = centered; }
    void SetUV(float, float, float, float);
    bool IsValid() const { return _texture.IsValid(); }

    void Render() const;
    void SetLocation(const Vector2& loc) { _loc = loc; }
    void SetLocation(int x, int y) { _loc.u = (float)x; _loc.v = (float)y; }

    Vector2 _loc;                      // 0x00
    char field_8[0x10 - 0x8];          // 0x08
    Vector2 _scale;                    // 0x10
    ResourceHandle<TextureResource> _texture; // 0x18
    bool _centered;                    // 0x1C
    char field_1D[0x20 - 0x1D];        // 0x1D
    float _alpha;                      // 0x20
    char field_24[0x4C - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(Sprite, 0x4C);

// Retail layout: LevelLoader::Slot is 0xA4 in retail (imul 0xA4; proto PDB 0x8C); _chaptersFinished
// stays at 0x44, the grown span is opaque.
class LevelLoader { // NAME: proto-pdb:default.pdb
public:
    class Slot { // NAME: proto-pdb:default.pdb
    public:
        char field_0[0x44];            // 0x00
        std::vector<std::pair<SwampString, SwampString> > _chaptersFinished; // 0x44
        char field_54[0xA4 - 0x54];    // 0x54
    };

    static LevelLoader& Instance();
    Slot& GetSlot(int slot) { return _slots[slot]; }
    void RequestChapter(const SwampString&, const SwampString&);
    void SetSavegameSlot(int slot) { _currentSavegameSlot = slot; }

    char field_0[0x48];                // 0x00
    int _currentSavegameSlot;          // 0x48
    std::vector<Slot> _slots;          // 0x4C
};

class ChaptersMenu : public FrontEndMenu { // NAME: proto-pdb:default.pdb
public:
    // FUNCTION: USA 0x0013DEFD
    // NAME: proto-pdb:default.pdb
    // FUNCTION: USA 0x0013E28B
    // NAME: proto-pdb:default.pdb
    class LevelEntry { // NAME: proto-pdb:default.pdb
    public:
        LevelEntry();
        ~LevelEntry();

        SwampString _name;             // 0x00
        std::vector<SwampString> _areas; // 0x1C
    };

    ChaptersMenu(int slot);
    virtual ~ChaptersMenu();
    virtual void Update();
    virtual void Render(const Matrix&) const;

private:
    void NextChapter();
    void PrevChapter();
    void BuildChapterList();
    void UpdatePic();

    int _slotNum;                      // 0xFC
    Sprite _oldPic;                    // 0x100
    Sprite _newPic;                    // 0x14C
    Sprite _arrowLeftTex;              // 0x198
    Sprite _arrowRightTex;             // 0x1E4
    float _leftThrobSin;               // 0x230
    float _rightThrobSin;              // 0x234
    int _curLevel;                     // 0x238
    int _curArea;                      // 0x23C
    std::vector<LevelEntry> _chapterList; // 0x240
    int _totalChapters;                // 0x250
};
DECOMP_SIZE_ASSERT(ChaptersMenu, 0x254);

// !FAKE: linker COMDAT folding; VC 7.1 vector::size body verbatim for this alias only (C0233 Fix 1); the COMDAT lands at the fold VA
// 0x000D39FF and relink merges it into the SwampDebugGeometry vector<LevelStats>::size row
namespace std {
template <> inline unsigned int vector<ChaptersMenu::LevelEntry>::size() const
{
    return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst);
}
}

// !FAKE: linker COMDAT folding; VC 7.1 vector::size body verbatim for this alias only (C0233 Fix 1); the COMDAT lands at the fold VA
// 0x001114D9 and relink merges it into the Settings vector<Param>::size row
namespace std {
template <> inline unsigned int vector<SwampString>::size() const
{
    return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst);
}
}

// FUNCTION: USA 0x0013D49D
// NAME: proto-pdb:default.pdb
void ChaptersMenu::NextChapter()
{
    int level = ++_curLevel;
    if (level == _chapterList.size())
        _curLevel = 0;
    _curArea = 0;
}

// FUNCTION: USA 0x0013D4C9
// NAME: proto-pdb:default.pdb
void ChaptersMenu::PrevChapter()
{
    if (_curLevel == 0)
        _curLevel = _chapterList.size();
    _curArea = 0;
    --_curLevel;
}

// FUNCTION: USA 0x0013D4F1
// PROTOTYPE: PREVIEW 0x00525E61 identical
// NAME: proto-pdb:default.pdb
void FrontEndUI::Update()
{
    if (!_menu) {
        FrontEndMenu::Update();
    }
}

class SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampScript();                                        // vtable+0x00
    virtual bool TestActivate() const;                             // vtable+0x04
    virtual void Activate();                                       // vtable+0x08
    virtual void Deactivate();                                     // vtable+0x0C
    virtual void FrameTick();                                      // vtable+0x10
    virtual void TimerEvent(unsigned int);                         // vtable+0x14
    void UnRegisterFrameTick();

    char field_4[0x4C - 0x4];          // 0x04
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class DemoLauncher : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_FADE = 0x0,
        TIMER_STOPSTREAMS = 0x1
    };
    virtual void TimerEvent(unsigned int timerId);
    virtual void FrameTick();

    char field_4C[0x50 - 0x4C];        // 0x4C
    float _sound;                      // 0x50
    float _music;                      // 0x54
    float _cutscene;                   // 0x58
    float _deltaSound;                 // 0x5C
    float _deltaMusic;                 // 0x60
    float _deltaCutscene;              // 0x64
};
DECOMP_SIZE_ASSERT(DemoLauncher, 0x68);

// FUNCTION: USA 0x0013D5ED
// PROTOTYPE: PREVIEW 0x00525F51 identical
// NAME: proto-pdb:default.pdb
void DemoLauncher::FrameTick()
{
    _sound -= g_swamp->_input->GetElapsedTime() * _deltaSound;
    _music -= g_swamp->_input->GetElapsedTime() * _deltaMusic;
    _cutscene -= g_swamp->_input->GetElapsedTime() * _deltaCutscene;
    g_swamp->_soundManager->SetSoundVolume(0.0f > _sound ? 0.0f : _sound);
    g_swamp->_soundManager->SetMusicVolume(0.0f > _music ? 0.0f : _music);
    g_swamp->_soundManager->SetCinematicVolume(0.0f > _cutscene ? 0.0f : _cutscene);
}

// FUNCTION: USA 0x0013D697
// PROTOTYPE: PREVIEW 0x00525FFB identical
// NAME: proto-pdb:default.pdb
void DemoLauncher::TimerEvent(unsigned int timerId)
{
    if (timerId == TIMER_FADE) {
        g_swamp->_soundManager->StopAllSounds();
        g_swamp->_soundManager->StopAllStreams();
        UnRegisterFrameTick();
        LAUNCH_DATA data;
        memset(&data, 0, sizeof(data));
        XLaunchNewImageA("d:\\cdx\\cdx.xbe", &data);
    }
}

// FUNCTION: USA 0x0013D92A
// PROTOTYPE: PREVIEW 0x00526282 identical
// NAME: proto-pdb:default.pdb
void FrontEndUI::Render(const Matrix& m) const
{
    if (_menu)
        _menu->Render(m);
    else
        FrontEndMenu::Render(m);
}

class ExtrasMenu : public FrontEndMenu { // NAME: proto-pdb:default.pdb
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_CREDITS = 0x0,
        STATE_DEMOS = 0x1,
        STATE_MAX = 0x2
    };
    ExtrasMenu();
    virtual ~ExtrasMenu();
    virtual void Update();
    virtual void Render(const Matrix&) const;

    CXBFont* _font;                    // 0xFC
    int _state;                        // 0x100
    bool _playingCredits;              // 0x104
    char field_105[0x108 - 0x105];     // 0x105
    // !FAKE: c1xx front end; mutable; the PDB's const Render moves _pauseBG and _selectBar (CV records no mutable)
    mutable Sprite _pauseBG;           // 0x108
    mutable Sprite _selectBar;         // 0x154
};
DECOMP_SIZE_ASSERT(ExtrasMenu, 0x1A0);

// FUNCTION: USA 0x0013D943
// PROTOTYPE: PREVIEW 0x0052629B identical
// NAME: proto-pdb:default.pdb
void ExtrasMenu::Render(const Matrix& m) const
{
    if (_playingCredits)
        return;
    Vector3 loc = GetLocation();
    _pauseBG.SetLocation(loc.x, loc.y);
    float y = loc.y + 90.0f;
    const int w = g_swamp->GetRenderer().GetScreenWidth() / 2;
    Vector2 newloc(loc.x + 35.0f, _state * 40 + loc.y + 88.0f);
    _selectBar.SetLocation(newloc);
    _pauseBG.Render();
    const unsigned short* str = LocalizedStrings::Instance().GetGameString("credits");
    _font->DrawText(w, y, -1, str, 2, 0.0f);
    str = LocalizedStrings::Instance().GetGameString("demos");
    _font->DrawText(w, y + 40.0f, -1, str, 2, 0.0f);
    str = LocalizedStrings::Instance().GetGameString("selectextras");
    _font->DrawText(w, 400.0f, -1, str, 2, 0.0f);
    _selectBar.Render();
    FrontEndMenu::Render(m);
}

class VoodooShopLevelMain { // NAME: proto-pdb:default.pdb
public:
    static bool GetControlOff() { return _controlOff; }

private:
    static bool _controlOff;
};

// FUNCTION: USA 0x0013DB0B
// PROTOTYPE: PREVIEW 0x00526463 identical
// NAME: proto-pdb:default.pdb
void ChaptersMenu::Render(const Matrix& m) const
{
    if (VoodooShopLevelMain::GetControlOff())
        return;
    if (_chapterList.size()) {
        _oldPic.Render();
        _newPic.Render();
        if (_totalChapters > 1) {
            _arrowLeftTex.Render();
            _arrowRightTex.Render();
        }
        GetSmallFont().DrawText(g_swamp->GetRenderer().GetScreenWidth() / 2, 330.0f, -1, _wLevelName.c_str(), 2, 0.0f);
        GetBigFont().DrawText(g_swamp->GetRenderer().GetScreenWidth() / 2, 360.0f, -1, _wAreaName.c_str(), 2, 0.0f);
        GetSmallFont().DrawText(g_swamp->GetRenderer().GetScreenWidth() / 2, 400.0f, -1, LocalizedStrings::Instance().GetGameString("selectgame"), 2, 0.0f);
    } else {
        GetSmallFont().DrawText(g_swamp->GetRenderer().GetScreenWidth() / 2, 350.0f, -1, LocalizedStrings::Instance().GetGameString("nochapters"), 2, 0.0f);
        GetSmallFont().DrawText(g_swamp->GetRenderer().GetScreenWidth() / 2, 400.0f, -1, LocalizedStrings::Instance().GetGameString("bgoback"), 2, 0.0f);
    }
    FrontEndMenu::Render(m);
}

// FUNCTION: USA 0x0013DD41
// PROTOTYPE: PREVIEW 0x00526699 identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 98.59, bytes mismatch (entry ptr in edi, curArea in ebx; retail swaps them)
// 6.5 T15 M17 trial: F5 entry via vector iterator local begin() + _curLevel, area local first, both: 5 probes, first diff +0x51 -> +0x51, 0 runs, best 98.59
void ChaptersMenu::UpdatePic()
{
    _oldPic = _newPic;
    _oldPic.SetAlpha(1.0f);
    SwampString levelname = BeepLib::StripPath(_chapterList[_curLevel]._name);
    SwampString areaname;
    // !FAKE: c2 register allocation; stand-in local; retail keeps the entry in ebx across size() (match_one 94.33 -> 98.59)
    LevelEntry* p = &_chapterList[_curLevel];
    if (_curArea < p->_areas.size())
        areaname = p->_areas[_curArea];
    _newPic.SetTexture("savescreen_" + areaname);
    if (!_newPic.IsValid())
        _newPic.SetTexture("missing");
    _newPic.SetScale(Vector2(2.0f, 1.5f));
    _newPic.SetAlpha(0.0f);
    _wLevelName = LocalizedStrings::Instance().GetGameString(levelname);
    if (_wLevelName.size() == 0)
        _wLevelName = BeepLib::MakeWide(levelname);
    _wAreaName = LocalizedStrings::Instance().GetGameString(areaname);
    if (_wAreaName.size() == 0)
        _wAreaName = BeepLib::MakeWide(areaname);
}
#endif

inline void *__cdecl operator new(unsigned int, void *_Where)
{
    return (_Where);
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??0LevelEntry@ChaptersMenu@@QAE@ABV01@@Z through
// a caller in this unit (not matched yet); this placement new odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_LevelEntry_copy(void* p, const ChaptersMenu::LevelEntry& src)
{
    new (p) ChaptersMenu::LevelEntry(src);
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??4LevelEntry@ChaptersMenu@@QAEAAV01@ABV01@@Z through
// a caller in this unit (not matched yet); this assignment odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_LevelEntry_assign(ChaptersMenu::LevelEntry* p, const ChaptersMenu::LevelEntry& v)
{
    *p = v;
}

// FUNCTION: USA 0x0013DF1E
// PROTOTYPE: PREVIEW 0x00526876 identical
// NAME: proto-pdb:default.pdb
template std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > & std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::operator=(std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > const &);

// FUNCTION: USA 0x0013E055
// PROTOTYPE: PREVIEW 0x005269AD identical
// NAME: proto-pdb:default.pdb
void FrontEndMenu::Invalidate()
{
    _valid = false;
}

// FUNCTION: USA 0x0013E05D
// NAME: proto-pdb:default.pdb
// ??_GFrontEndMenu: compiler-generated with the vtable FrontEndMenu's ctor emits (C0024)
// FUNCTION: USA 0x0013E079
// NAME: proto-pdb:default.pdb
FrontEndMenu::FrontEndMenu()
    : SwampSceneNode(9), _valid(true), _captionHidden(true), _ctrlMissing(false), _fontBig(0), _fontSmall(0), _starty(360)
{
    _fontBig = GetFontManager().Load("menus");
    _fontSmall = GetFontManager().Load("pauseCounters");
}

// FUNCTION: USA 0x0013E01B
// PROTOTYPE: PREVIEW 0x00526973 identical
// NAME: proto-pdb:default.pdb
FrontEndMenu::~FrontEndMenu()
{
}

// ??_GExtrasMenu 0x0013E46E, ??_GChaptersMenu 0x0013EC13 unmatched, no draft (5.3 T6.c11):
// companion wall: a virtual ??_G is emitted only with its class vtable; ??0/??1 of
// ExtrasMenu (0x0013E119/0x0013E1F9), ChaptersMenu (0x0013F0F1/0x0013EB82) are not passing rows. Lift: match a ctor or dtor.
// 7.3 T20.c10 screen: ??_7ExtrasMenu +0x1C 0x0013E60B and ??_7ChaptersMenu +0x1C 0x0013ECF2 (Update) are unnamed; the
// ctors and dtors (both store the vptr) wait on those slot pins (C0300).

class MoviePlayer;                      // NAME: proto-pdb:default.pdb

class AttractMode : public FrontEndMenu { // NAME: proto-pdb:default.pdb
public:
    virtual ~AttractMode();
    virtual void Update();
    virtual void Render(const Matrix&) const;

    bool _stopping;                    // 0xFC
    bool _stopped;                     // 0xFD
    char field_FE[0x100 - 0xFE];       // 0xFE
    MoviePlayer* _player;              // 0x100
};
DECOMP_SIZE_ASSERT(AttractMode, 0x104);

// FUNCTION: USA 0x0013E119
// NAME: proto-pdb:default.pdb
ExtrasMenu::ExtrasMenu() : _state(STATE_CREDITS), _playingCredits(false)
{
    // !FAKE: c2 register allocation; neutral stand-in local (no PDB local) for the renderer; with two GetRenderer() calls the
    // screen height is read before x is computed (match_one 89.68 -> 100.0)
    // Stands in for: SetLocation(Vector3(g_swamp->GetRenderer().GetScreenWidth() * 0.5f - 190.0f, g_swamp->GetRenderer().GetScreenHeight() * 0.5f - 95.0f, 0.0f));
    SwampRenderer& v0 = g_swamp->GetRenderer();
    SetLocation(Vector3(v0.GetScreenWidth() * 0.5f - 190.0f, v0.GetScreenHeight() * 0.5f - 95.0f, 0.0f));
    _font = GetFontManager().Load("pauseCounters");
    _pauseBG.SetTexture("pauseScreenBackground");
    _selectBar.SetTexture("optionsSelectedBar");
}

// FUNCTION: USA 0x0013E46E
// NAME: proto-pdb:default.pdb
// ??_GExtrasMenu: compiler-generated with the vtable ExtrasMenu's dtor emits (C0061)
// FUNCTION: USA 0x0013E1F9
// NAME: proto-pdb:default.pdb
ExtrasMenu::~ExtrasMenu()
{
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    static SwampScriptManager& Instance();
    SwampScript* Create(const SwampString& name, SwampSceneNode* node) const;
    bool CanCreate(const SwampString& name) const;
};

// FUNCTION: USA 0x0013E60B
// NAME: proto-pdb:default.pdb
void ExtrasMenu::Update()
{
    if (_playingCredits)
        return;
    const SwampGamePad* pad = g_swamp->_input->GetPad(0);
    if (pad->WasButtonPressed(0)) {
        SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
        if (_state > 0)
            _state--;
        else
            _state = STATE_MAX - 1;
    } else if (pad->WasButtonPressed(1)) {
        SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
        if (++_state >= STATE_MAX)
            _state = STATE_CREDITS;
    } else if (pad->WasButtonPressed(8) || pad->WasButtonPressed(4)) {
        switch (_state) {
        case STATE_CREDITS:
            SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
            if (SwampScriptManager::Instance().CanCreate("VinceCredits")) {
                SwampScriptManager::Instance().Create("VinceCredits", 0);
                _playingCredits = true;
            }
            break;
        case STATE_DEMOS:
            SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
            SwampScriptManager::Instance().Create("DemoLauncher", 0);
            break;
        }
    } else if (pad->WasButtonPressed(9) || pad->WasButtonPressed(5)) {
        Invalidate();
    }
    FrontEndMenu::Update();
}

// FUNCTION: USA 0x0013E10E
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, vptr ??_7AttractMode 0x001FB1D8 is site-corr (9.2.2 T7.c3 precheck; C0571)
AttractMode::~AttractMode()
{
}
#endif

// FUNCTION: USA 0x0013E21E
// NAME: proto-pdb:default.pdb
ChaptersMenu::LevelEntry::~LevelEntry()
{
}

// FUNCTION: USA 0x0013E599
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<ChaptersMenu::LevelEntry,std::allocator<ChaptersMenu::LevelEntry> >(ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *,std::allocator<ChaptersMenu::LevelEntry> &,std::_Nonscalar_ptr_iterator_tag);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x0013E863
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<ChaptersMenu::LevelEntry,std::allocator<ChaptersMenu::LevelEntry> >(ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *,std::allocator<ChaptersMenu::LevelEntry> &);

// FUNCTION: USA 0x0013E895
// NAME: proto-pdb:default.pdb
template ChaptersMenu::LevelEntry * std::vector<ChaptersMenu::LevelEntry,std::allocator<ChaptersMenu::LevelEntry> >::_Ufill(ChaptersMenu::LevelEntry *,unsigned int,ChaptersMenu::LevelEntry const &);

// FUNCTION: USA 0x0013EB15
// NAME: proto-pdb:default.pdb
template void std::vector<ChaptersMenu::LevelEntry,std::allocator<ChaptersMenu::LevelEntry> >::_Tidy();

// FUNCTION: USA 0x0013E2D7
// NAME: proto-pdb:default.pdb
template void std::allocator<ChaptersMenu::LevelEntry>::construct(ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry const &);

// FUNCTION: USA 0x0013E48A
// NAME: proto-pdb:default.pdb
template void std::fill<ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry>(ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry const &);

// FUNCTION: USA 0x0013E2B0
// NAME: proto-pdb:default.pdb
template ChaptersMenu::LevelEntry * std::_Copy_backward_opt<ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *>(ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *,std::_Nonscalar_ptr_iterator_tag);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x0013E4A7
// NAME: proto-pdb:default.pdb
template ChaptersMenu::LevelEntry * std::copy_backward<ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *>(ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x0013E5B2
// NAME: proto-pdb:default.pdb
template ChaptersMenu::LevelEntry * std::_Uninitialized_copy<ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *,std::allocator<ChaptersMenu::LevelEntry> >(ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *,std::allocator<ChaptersMenu::LevelEntry> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (C0024)
// FUNCTION: USA 0x0013E846
// NAME: proto-pdb:default.pdb
template void std::_Uninitialized_fill_n<ChaptersMenu::LevelEntry *,unsigned int,ChaptersMenu::LevelEntry,std::allocator<ChaptersMenu::LevelEntry> >(ChaptersMenu::LevelEntry *,unsigned int,ChaptersMenu::LevelEntry const &,std::allocator<ChaptersMenu::LevelEntry> &);

// FUNCTION: USA 0x0013E87D
// NAME: proto-pdb:default.pdb
template ChaptersMenu::LevelEntry * std::vector<ChaptersMenu::LevelEntry,std::allocator<ChaptersMenu::LevelEntry> >::_Ucopy<ChaptersMenu::LevelEntry *>(ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *,ChaptersMenu::LevelEntry *);

// FUNCTION: USA 0x0013EAD3
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1): callee _Insert_n at retail 0x0013E8B7 has no retail name;
// needs that pin (T16); the row's own pin line is status site-corr
template std::vector<ChaptersMenu::LevelEntry,std::allocator<ChaptersMenu::LevelEntry> >::iterator std::vector<ChaptersMenu::LevelEntry,std::allocator<ChaptersMenu::LevelEntry> >::insert(std::vector<ChaptersMenu::LevelEntry,std::allocator<ChaptersMenu::LevelEntry> >::iterator,ChaptersMenu::LevelEntry const &);
#endif

// FUNCTION: USA 0x0013E262
// NAME: proto-pdb:default.pdb
// ??_GFrontEndUI: compiler-generated with the vtable FrontEndUI's ctor emits (C0024)
// FUNCTION: USA 0x0013E236
// PROTOTYPE: PREVIEW 0x00526B8E identical
// NAME: proto-pdb:default.pdb
FrontEndUI::FrontEndUI()
    : _menu(0)
{
    _captionHidden = false;
    g_swamp->_input->SetJpadPipedToDpad(true);
}

// callees/literals pinned 5.4 T25.c1
// FUNCTION: USA 0x0013EC2F
// PROTOTYPE: PREVIEW 0x0052754D near-identical
// NAME: proto-pdb:default.pdb
void ChaptersMenu::BuildChapterList()
{
    _totalChapters = 0;
    std::vector<std::pair<SwampString, SwampString> >& chapters = LevelLoader::Instance().GetSlot(_slotNum)._chaptersFinished;
    if (chapters.size() == 0)
        return;

    LevelEntry le;
    le._name = chapters.begin()->first;
    _chapterList.clear();
    for (std::vector<std::pair<SwampString, SwampString> >::iterator it = chapters.begin(); it != chapters.end(); ++it) {
        if (le._name != it->first) {
            _chapterList.push_back(le);
            le._name = it->first;
            le._areas.clear();
        }
        le._areas.push_back(it->second);
        ++_totalChapters;
    }
    _chapterList.push_back(le);
}

// FUNCTION: USA 0x0013EC13
// NAME: proto-pdb:default.pdb
// ??_GChaptersMenu: compiler-generated with the vtable ChaptersMenu's dtor emits (C0061)
// FUNCTION: USA 0x0013EB82
// NAME: proto-pdb:default.pdb
ChaptersMenu::~ChaptersMenu()
{
    // !FAKE: c1xx front end; neutral stand-in local (no PDB local); retail destroys the name temp before SetOption (match_one 83.81 -> 100.0)
    // Stands in for: pManager->Find("chapterBook")->SetOption(SwampSceneNode::DontDraw, true, false);
    Critter* v0 = pManager->Find("chapterBook");
    v0->SetOption(SwampSceneNode::DontDraw, true, false);
}

// FUNCTION: USA 0x0013ECF2
// PROTOTYPE: PREVIEW 0x00527610 near-identical
// NAME: proto-pdb:default.pdb
void ChaptersMenu::Update()
{
    const SwampGamePad* pad = g_swamp->_input->GetPad(0);
    float elapsed = g_swamp->_input->GetElapsedTime();
    if (VoodooShopLevelMain::GetControlOff())
        return;
    _newPic.SetAlpha(_newPic._alpha + elapsed * 3.0f > 1.0f ? 1.0f : _newPic._alpha + elapsed * 3.0f);
    if (pad->WasButtonPressed(9) || pad->WasButtonPressed(5)) {
        SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
        SwampSceneNode::Invalidate();
        return;
    }
    if (pad->WasButtonPressed(8) || pad->WasButtonPressed(4)) {
        SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
        if (_chapterList.size()) {
            SwampString levelname = _chapterList[_curLevel]._name;
            SwampString areaname;
            if (_curArea < _chapterList[_curLevel]._areas.size())
                areaname = _chapterList[_curLevel]._areas[_curArea];
            LevelLoader::Instance().SetSavegameSlot(_slotNum);
            LevelLoader::Instance().RequestChapter(SwampString("d:\\levels\\") + levelname, areaname);
        } else {
            Invalidate();
        }
    }
    if (_chapterList.size()) {
        if (pad->WasButtonPressed(3)) {
            SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
            if (++_curArea >= (int)_chapterList[_curLevel]._areas.size())
                NextChapter();
            _rightThrobSin = 0.0f;
            UpdatePic();
        } else if (pad->WasButtonPressed(2)) {
            SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
            if (_curArea == 0) {
                PrevChapter();
                _curArea = _chapterList[_curLevel]._areas.size() - 1;
                if (_curArea < 0)
                    _curArea = 0;
            } else {
                --_curArea;
            }
            _leftThrobSin = 0.0f;
            UpdatePic();
        }
    }
    float tmp = 1.0f;
    if (_leftThrobSin >= 0.0f) {
        _leftThrobSin += elapsed * 6.0f * 3.141592653589793;
        if (_leftThrobSin > 3.1415927f)
            _leftThrobSin = -1.0f;
        else
            tmp = 1.0f - (float)sin(_leftThrobSin) * 0.25f;
    }
    _arrowLeftTex.SetScale(tmp);
    tmp = 1.0f;
    if (_rightThrobSin >= 0.0f) {
        _rightThrobSin += elapsed * 6.0f * 3.141592653589793;
        if (_rightThrobSin > 3.1415927f)
            _rightThrobSin = -1.0f;
        else
            tmp = 1.0f - (float)sin(_rightThrobSin) * 0.25f;
    }
    _arrowRightTex.SetScale(tmp);
    FrontEndMenu::Update();
}

// FUNCTION: USA 0x0013F0F1
// PROTOTYPE: PREVIEW 0x005279CD identical
// NAME: proto-pdb:default.pdb
ChaptersMenu::ChaptersMenu(int slot)
    : _slotNum(slot), _leftThrobSin(-1.0f), _rightThrobSin(-1.0f), _totalChapters(0)
{
    SwampRenderer& renderer = g_swamp->GetRenderer();
    _curLevel = _curArea = 0;
    BuildChapterList();
    _captionHidden = false;
    float x = renderer.GetScreenWidth() * 0.5f;
    float y = renderer.GetScreenHeight() * 0.5f;
    _newPic.SetTexture("blank");
    _newPic.SetLocation((int)x, (int)y);
    _newPic.SetCentered(true);
    _newPic.SetScale(Vector2(0.5f, 0.375f));
    _newPic.SetUV(0.0f, 0.125f, 1.0f, 0.8671875f);
    if (_chapterList.size()) {
        UpdatePic();
        _arrowLeftTex.SetTexture("arrowLeft");
        _arrowLeftTex.SetLocation((int)(x - 200.0f), (int)y);
        _arrowLeftTex.SetCentered(true);
        _arrowRightTex.SetTexture("arrowRight");
        _arrowRightTex.SetLocation((int)(x + 200.0f), (int)y);
        _arrowRightTex.SetCentered(true);
    }
    // !FAKE: c1xx front end; neutral stand-in local (no PDB local); retail destroys the name temp before SetOption (as ~ChaptersMenu)
    // Stands in for: pManager->Find("chapterBook")->SetOption(SwampSceneNode::DontDraw, false, false);
    Critter* v0 = pManager->Find("chapterBook");
    v0->SetOption(SwampSceneNode::DontDraw, false, false);
}
