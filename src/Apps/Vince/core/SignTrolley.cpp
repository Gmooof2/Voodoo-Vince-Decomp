#include "../../../include/decomp.h"
#ifdef NON_MATCHING // TrolleyScreen Update draft
extern "C" double __cdecl fabs(double);
// !FAKE: c1xx front end; file-scope #pragma intrinsic before the first FUNCTION line (D138); the unit has no /Oi, retail inlines fabs (as VinceCam.cpp)
#pragma intrinsic(fabs)
// math.h fabs(float) overload (as VinceCam.cpp)
inline float fabs(float _X) { return ((float)fabs((double)_X)); }
#endif

#pragma warning(disable: 4530) // no /EH in the unit flags; as LevelLoader.cpp

class exception { // NAME: proto-pdb:default.pdb
public:
    exception(const exception& v1); // out of line in retail (logic_error copy ctor calls it)
    virtual ~exception();
    virtual const char* what() const;

private:
    const char* _m_what;               // 0x04
    int _m_doFree;                     // 0x08
};

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string() { _Myres = _BUF_SIZE - 1; _Eos(0); }
    basic_string(const E* _Ptr);
    basic_string(const basic_string& _Right);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, npos); }
    basic_string& operator=(const E* _Ptr) { return assign(_Ptr); }
    basic_string& operator+=(const basic_string& _Right) { return append(_Right); }
    basic_string& operator+=(const E* _Ptr) { return append(_Ptr); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    basic_string& assign(const E* _Ptr);
    basic_string& append(const basic_string& _Right) { return append(_Right, 0, npos); }
    basic_string& append(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    basic_string& append(const E* _Ptr);
    const E* c_str() const { return _Myptr(); }
    int compare(const basic_string& _Right) const;
    bool empty() const { return (_Mysize == 0); }
    const E* _Myptr() const { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }
    static const unsigned int npos = (unsigned int)(-1);

protected:
    void _Eos(unsigned int _Newsize);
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
template <class T, class A = allocator<T> > class vector {
public:
    class const_iterator {
    public:
        const_iterator(T* _Ptr) : _Myptr(_Ptr) {}
        const T& operator*() const { return *_Myptr; }
        const_iterator& operator++() { ++_Myptr; return *this; }
        bool operator!=(const const_iterator& _Right) const { return _Myptr != _Right._Myptr; }
        int operator-(const const_iterator& _Right) const { return (_Myptr - _Right._Myptr); }
        const_iterator operator+(int _Off) const { const_iterator _Tmp = *this; _Tmp._Myptr += _Off; return (_Tmp); }
        T* _Myptr;
    };
    class iterator : public const_iterator {
    public:
        iterator(T* _Ptr) : const_iterator(_Ptr) {}
        T& operator*() const { return *this->_Myptr; }
        T* operator->() const { return (&**this); }
        iterator& operator++() { ++this->_Myptr; return *this; }
        iterator operator+(int _Off) const { iterator _Tmp = *this; _Tmp._Myptr += _Off; return (_Tmp); }
    };
#ifdef NON_MATCHING // TrolleyScreen ctor draft: VC 7.1 vector() calls _Buy(0); retail keeps _Buy<MapInfo> out of line (0x0012DFEB) and inlines _Buy<Sprite>
    vector() { _Buy(0); }
#else
    vector() { _Myfirst = 0; _Mylast = 0; _Myend = 0; }
#endif
    unsigned int capacity() const { return (_Myfirst == 0 ? 0 : _Myend - _Myfirst); }
    iterator begin() { return iterator(_Myfirst); }
    const_iterator begin() const { return const_iterator(_Myfirst); }
    iterator end() { return iterator(_Mylast); }
    const_iterator end() const { return const_iterator(_Mylast); }
    unsigned int size() const { return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst); }
    bool empty() const { return (size() == 0); }
    const T& operator[](unsigned int _Pos) const { return (*(begin() + _Pos)); }
    ~vector() { _Tidy(); }
    void push_back(const T& _Val)
    {
        if (size() < capacity())
            _Mylast = _Ufill(_Mylast, 1, _Val);
        else
            insert(end(), _Val);
    }
    iterator insert(iterator _Where, const T& _Val)
    {
        unsigned int _Off = size() == 0 ? 0 : _Where - begin();
        _Insert_n(_Where, (unsigned int)1, _Val);
        return (begin() + _Off);
    }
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
#ifdef NON_MATCHING // try/catch: the rows' catch funclet __ehhandler$ has no retail name (needs a pin); C4530 off by the pragma above
    unsigned int max_size() const { return (_Alval.max_size()); }
    void _Xlen() const;
    bool _Buy(unsigned int _Capacity)
    {
        _Myfirst = 0, _Mylast = 0, _Myend = 0;
        if (_Capacity == 0)
            return (false);
        else if (max_size() < _Capacity)
            _Xlen(), __assume(0); // decl-only _Xlen hides noreturn (C0268)
        else {
            _Myfirst = this->_Alval.allocate(_Capacity);
            _Mylast = _Myfirst;
            _Myend = _Myfirst + _Capacity;
        }
        return (true);
    }
    void _Insert_n(iterator _Where, unsigned int _Count, const T& _Val)
    {
        T _Tmp = _Val;
        unsigned int _Capacity = capacity();

        if (_Count == 0)
            ;
        else if (max_size() - size() < _Count)
            _Xlen(), __assume(0); // decl-only _Xlen hides noreturn (C0268); was `_Xlen();` (9.3 T8.c2: extent 0x20E vs 0x209)
        else if (_Capacity < size() + _Count) {
            _Capacity = max_size() - _Capacity / 2 < _Capacity ? 0 : _Capacity + _Capacity / 2;
            if (_Capacity < size() + _Count)
                _Capacity = size() + _Count;
            T* _Newvec = this->_Alval.allocate(_Capacity);
            T* _Ptr = _Newvec;

            try {
                _Ptr = _Ucopy(_Myfirst, _Where._Myptr, _Newvec);
                _Ptr = _Ufill(_Ptr, _Count, _Tmp);
                _Ucopy(_Where._Myptr, _Mylast, _Ptr);
            } catch (...) {
                _Destroy(_Newvec, _Ptr);
                this->_Alval.deallocate(_Newvec, _Capacity);
                throw;
            }

            _Count += size();
            if (_Myfirst != 0) {
                _Destroy(_Myfirst, _Mylast);
                this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
            }
            _Myend = _Newvec + _Capacity;
            _Mylast = _Newvec + _Count;
            _Myfirst = _Newvec;
        } else if ((unsigned int)(_Mylast - _Where._Myptr) < _Count) {
            _Ucopy(_Where._Myptr, _Mylast, _Where._Myptr + _Count);

            try {
                _Ufill(_Mylast, _Count - (_Mylast - _Where._Myptr), _Tmp);
            } catch (...) {
                _Destroy(_Where._Myptr + _Count, _Mylast + _Count);
                throw;
            }

            _Mylast += _Count;
            fill(_Where._Myptr, _Mylast - _Count, _Tmp);
        } else {
            T* _Oldend = _Mylast;
            _Mylast = _Ucopy(_Oldend - _Count, _Oldend, _Mylast);
            copy_backward(_Where._Myptr, _Oldend - _Count, _Oldend);
            fill(_Where._Myptr, _Where._Myptr + _Count, _Tmp);
        }
    }
#else
    void _Insert_n(iterator _Where, unsigned int _Count, const T& _Val);
#endif
    void _Destroy(T* _First, T* _Last) { _Destroy_range(_First, _Last, this->_Alval); }
    void _Tidy()
    {
        if (_Myfirst != 0) {
            _Destroy(_Myfirst, _Mylast);
            this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
        }
        _Myfirst = 0, _Mylast = 0, _Myend = 0;
    }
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
// FUNCTION: USA 0x0012D142
// NAME: proto-pdb:default.pdb
// FUNCTION: USA 0x0012D317
// NAME: proto-pdb:default.pdb
template <class T1, class T2> struct pair {
    pair(const T1& _Val1, const T2& _Val2) : first(_Val1), second(_Val2) {}
    T1 first;                          // 0x00
    T2 second;
};
template <class E, class T, class A>
bool operator<(const basic_string<E, T, A>& _Left, const basic_string<E, T, A>& _Right);
template <class E, class T, class A>
basic_string<E, T, A> operator+(const E* _Left, const basic_string<E, T, A>& _Right);
template <class T> inline void swap(T& _Left, T& _Right)
{
    T _Tmp = _Left;
    _Left = _Right, _Right = _Tmp;
}
class logic_error : public exception { // NAME: proto-pdb:default.pdb
public:
    explicit logic_error(const basic_string<char, char_traits<char>, allocator<char> >& _Message);
    virtual ~logic_error();
    virtual const char* what() const;

private:
    basic_string<char, char_traits<char>, allocator<char> > _Str; // 0x0C
};
class length_error : public logic_error { // NAME: proto-pdb:default.pdb
public:
    explicit length_error(const basic_string<char, char_traits<char>, allocator<char> >& _Message) : logic_error(_Message) {}
    virtual ~length_error() {}
};
class out_of_range : public logic_error { // NAME: proto-pdb:default.pdb
public:
    explicit out_of_range(const basic_string<char, char_traits<char>, allocator<char> >& _Message) : logic_error(_Message) {}
    virtual ~out_of_range() {}
};
template <class T> inline void _Destroy(T* _Ptr) { (_Ptr)->~T(); }
template <class _T1, class _T2> inline void _Construct(_T1* _Ptr, const _T2& _Val) { new ((void*)_Ptr) _T1(_Val); }
template <class T> class allocator { // VC 7.1 xmemory, the members the _Tree rows use
public:
    typedef T* pointer;
    typedef unsigned int size_type;
    template <class U> struct rebind {
        typedef allocator<U> other;
    };
#ifdef NON_MATCHING // only the guarded _Buynode draft calls it
    pointer allocate(size_type _Count)
    {
        // !FAKE: inliner; hand form of _Allocate; std::_Allocate has no PDB, public or symbols name (provenance untagged); no before/after recorded
        // Stands in for: return (_Allocate(_Count, (pointer)0)); (VC 7.1 xmemory)
        return ((pointer)operator new(_Count * sizeof(T)));
    }
#endif
    void deallocate(pointer _Ptr, size_type) { operator delete(_Ptr); }
    void construct(pointer _Ptr, const T& _Val) { _Construct(_Ptr, _Val); }
    void destroy(pointer _Ptr) { _Destroy(_Ptr); }
    unsigned int max_size() const
    {
        unsigned int _Count = (unsigned int)(-1) / sizeof(T);
        return (0 < _Count ? _Count : 1);
    }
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
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (probe rc 0; a _Nonscalar_ptr_iterator_tag() temporary pushes edi, rc 1)
    // Stands in for: _Destroy_range(_First, _Last, _Al, _Ptr_cat(_First, _Last)); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    _Destroy_range(_First, _Last, _Al, tmp);
}
template <class _InIt, class _OutIt> inline _OutIt copy(_InIt _First, _InIt _Last, _OutIt _Dest)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (probe rc 0; a _Nonscalar_ptr_iterator_tag() temporary pushes edi, rc 1)
    // Stands in for: return (_Copy_opt(_First, _Last, _Dest, _Ptr_cat(_First, _Dest))); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    return (_Copy_opt(_First, _Last, _Dest, tmp));
}
template <class _BidIt1, class _BidIt2> inline _BidIt2 copy_backward(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (probe rc 0; a _Nonscalar_ptr_iterator_tag() temporary pushes edi, rc 1)
    // Stands in for: return (_Copy_backward_opt(_First, _Last, _Dest, _Ptr_cat(_First, _Dest))); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    return (_Copy_backward_opt(_First, _Last, _Dest, tmp));
}
#ifdef NON_MATCHING // try/catch: the rows' catch funclet __ehhandler$ has no retail name (needs a pin); C4530 off by the pragma above
template <class _InIt, class _FwdIt, class _Alloc> inline
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc& _Al, _Nonscalar_ptr_iterator_tag)
{
    _FwdIt _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First)
            _Al.construct(_Dest, *_First);
    } catch (...) {
        for (; _Next != _Dest; ++_Next)
            _Al.destroy(_Next);
        throw;
    }
    return (_Dest);
}
#else
template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc& _Al, _Nonscalar_ptr_iterator_tag); // body not modelled
#endif
template <class _InIt, class _FwdIt, class _Alloc> inline _FwdIt _Uninitialized_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc& _Al)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (probe rc 0; a _Nonscalar_ptr_iterator_tag() temporary pushes edi, rc 1)
    // Stands in for: return (_Uninit_copy(_First, _Last, _Dest, _Al, _Ptr_cat(_First, _Dest))); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    return (_Uninit_copy(_First, _Last, _Dest, _Al, tmp));
}
#ifdef NON_MATCHING // try/catch: the rows' catch funclet __ehhandler$ has no retail name (needs a pin); C4530 off by the pragma above
template <class _FwdIt, class _Diff, class _Tval, class _Alloc> inline
void _Uninit_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al, _Nonscalar_ptr_iterator_tag)
{
    _FwdIt _Next = _First;
    try {
        for (; 0 < _Count; --_Count, ++_First)
            _Al.construct(_First, _Val);
    } catch (...) {
        for (; _Next != _First; ++_Next)
            _Al.destroy(_Next);
        throw;
    }
}
#else
template <class _FwdIt, class _Diff, class _Tval, class _Alloc>
void _Uninit_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al, _Nonscalar_ptr_iterator_tag); // body not modelled
#endif
template <class _FwdIt, class _Diff, class _Tval, class _Alloc> inline void _Uninitialized_fill_n(_FwdIt _First, _Diff _Count, const _Tval& _Val, _Alloc& _Al)
{
    // !FAKE: inliner; stand-in local, hand form of _Ptr_cat; std::_Ptr_cat has no PDB, public or symbols name (provenance untagged), the local keeps retail's uninitialised tag slot (probe rc 0; a _Nonscalar_ptr_iterator_tag() temporary pushes edi, rc 1)
    // Stands in for: _Uninit_fill_n(_First, _Count, _Val, _Al, _Ptr_cat(_First, _First)); (VC 7.1 header; _Ptr_cat not in the PDB)
    _Nonscalar_ptr_iterator_tag tmp;
    _Uninit_fill_n(_First, _Count, _Val, _Al, tmp);
}
template <class T> struct less {
    bool operator()(const T& _Left, const T& _Right) const { return (_Left < _Right); }
};
template <class K, class T, class Pr, class A, bool Mfl> class _Tmap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
    typedef Pr key_compare;
    typedef typename A::template rebind<value_type>::other allocator_type;
    enum { _Multi = Mfl };
    static const K& _Kfn(const value_type& _Val) { return (_Val.first); }
    Pr comp;                           // 0x00
};
template <class Traits> class _Tree_nod : public Traits {
protected:
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::value_type value_type;

public:
    struct _Node;
    typedef _Node* _Genptr;
    // FUNCTION: USA 0x0012D222
    // NAME: proto-pdb:default.pdb
    struct _Node {
        _Node(_Genptr _Larg, _Genptr _Parg, _Genptr _Rarg, const value_type& _Val, char _Carg)
            : _Left(_Larg), _Parent(_Parg), _Right(_Rarg), _Myval(_Val), _Color(_Carg), _Isnil(false)
        {
        }
        _Genptr _Left;                 // 0x00
        _Genptr _Parent;               // 0x04
        _Genptr _Right;                // 0x08
        value_type _Myval;             // 0x0C
        char _Color;
        char _Isnil;
    };
    typename allocator_type::template rebind<_Node>::other _Alnod; // 0x01
};
template <class Traits> class _Tree_ptr : public _Tree_nod<Traits> {
protected:
    typedef typename _Tree_nod<Traits>::_Node _Node;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename allocator_type::template rebind<_Node>::other::pointer _Nodeptr;
    typename allocator_type::template rebind<_Nodeptr>::other _Alptr; // 0x02
};
template <class Traits> class _Tree_val : public _Tree_ptr<Traits> {
protected:
    typedef typename Traits::allocator_type allocator_type;
    allocator_type _Alval;             // 0x03
};
template <class Traits> class _Tree : public _Tree_val<Traits> {
public:
    typedef _Tree_val<Traits> _Mybase;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::allocator_type allocator_type;

protected:
    typedef typename _Tree_nod<Traits>::_Node _Node;
    enum _Redbl { _Red, _Black };
    typedef _Node* _Nodeptr;

    static char& _Color(_Nodeptr _Pnode) { return ((char&)(*_Pnode)._Color); }
    static char& _Isnil(_Nodeptr _Pnode) { return ((char&)(*_Pnode)._Isnil); }
    static const key_type& _Key(_Nodeptr _Pnode) { return (_Mybase::_Kfn(_Myval(_Pnode))); }
    static _Nodeptr& _Left(_Nodeptr _Pnode) { return ((_Nodeptr&)(*_Pnode)._Left); }
    static _Nodeptr& _Parent(_Nodeptr _Pnode) { return ((_Nodeptr&)(*_Pnode)._Parent); }
    static _Nodeptr& _Right(_Nodeptr _Pnode) { return ((_Nodeptr&)(*_Pnode)._Right); }
    static value_type& _Myval(_Nodeptr _Pnode) { return ((value_type&)(*_Pnode)._Myval); }

public:
    typedef unsigned int size_type;

    class const_iterator;
    friend class const_iterator;

    class const_iterator {
    public:
        const_iterator() : _Ptr(0) {}
        const_iterator(_Nodeptr _Pnode) : _Ptr(_Pnode) {}
        const_iterator& operator++()
        {
            _Inc();
            return (*this);
        }
        const_iterator& operator--()
        {
            _Dec();
            return (*this);
        }
        bool operator==(const const_iterator& _Right) const { return (_Ptr == _Right._Ptr); }
        bool operator!=(const const_iterator& _Right) const { return (!(*this == _Right)); }

        void _Dec()
        {
            if (_Isnil(_Ptr))
                _Ptr = _Right(_Ptr);
            else if (!_Isnil(_Left(_Ptr)))
                _Ptr = _Max(_Left(_Ptr));
            else {
                _Nodeptr _Pnode;
                while (!_Isnil(_Pnode = _Parent(_Ptr)) && _Ptr == _Left(_Pnode))
                    _Ptr = _Pnode;
                if (!_Isnil(_Pnode))
                    _Ptr = _Pnode;
            }
        }

        void _Inc()
        {
            if (_Isnil(_Ptr))
                ;
            else if (!_Isnil(_Right(_Ptr)))
                _Ptr = _Min(_Right(_Ptr));
            else {
                _Nodeptr _Pnode;
                while (!_Isnil(_Pnode = _Parent(_Ptr)) && _Ptr == _Right(_Pnode))
                    _Ptr = _Pnode;
                _Ptr = _Pnode;
            }
        }

        const value_type& operator*() const { return (_Myval(_Ptr)); }
        const value_type* operator->() const { return (&**this); }
        _Nodeptr _Mynode() const { return (_Ptr); }

    protected:
        _Nodeptr _Ptr;
    };

    class iterator;
    friend class iterator;

    class iterator : public const_iterator {
    public:
        iterator() {}
        iterator(_Nodeptr _Pnode) : const_iterator(_Pnode) {}
        iterator& operator++()
        {
            ++(*(const_iterator*)this);
            return (*this);
        }
        iterator operator++(int)
        {
            iterator _Tmp = *this;
            ++*this;
            return (_Tmp);
        }
        iterator& operator--()
        {
            --(*(const_iterator*)this);
            return (*this);
        }
    };

    typedef pair<iterator, bool> _Pairib;

    _Tree() { _Init(); }
    ~_Tree() { _Tidy(); }
    iterator begin() { return (iterator(_Lmost())); }
    iterator end() { return (iterator(_Myhead)); }
    size_type size() const { return (_Mysize); }
    size_type max_size() const { return (this->_Alval.max_size()); }
    void clear()
    {
        _Erase(_Root());
        _Root() = _Myhead, _Mysize = 0;
        _Lmost() = _Myhead, _Rmost() = _Myhead;
    }
    iterator find(const key_type& _Keyval)
    {
        iterator _Where = lower_bound(_Keyval);
        return (_Where == end() || this->comp(_Keyval, _Key(_Where._Mynode())) ? end() : _Where);
    }
    iterator lower_bound(const key_type& _Keyval) { return (iterator(_Lbound(_Keyval))); }

    _Pairib insert(const value_type& _Val)
    {
        _Nodeptr _Trynode = _Root();
        _Nodeptr _Wherenode = _Myhead;
        bool _Addleft = true;
        while (!_Isnil(_Trynode)) {
            _Wherenode = _Trynode;
            _Addleft = this->comp(this->_Kfn(_Val), _Key(_Trynode));
            _Trynode = _Addleft ? _Left(_Trynode) : _Right(_Trynode);
        }

        if (this->_Multi)
            return (_Pairib(_Insert(_Addleft, _Wherenode, _Val), true));
        else {
            iterator _Where = iterator(_Wherenode);
            if (!_Addleft)
                ;
            else if (_Where == begin())
                return (_Pairib(_Insert(true, _Wherenode, _Val), true));
            else
                --_Where;

            if (this->comp(_Key(_Where._Mynode()), this->_Kfn(_Val)))
                return (_Pairib(_Insert(_Addleft, _Wherenode, _Val), true));
            else
                return (_Pairib(_Where, false));
        }
    }

    iterator erase(iterator _Where)
    {
        if (_Isnil(_Where._Mynode()))
            throw out_of_range("invalid map/set<T> iterator");
        _Nodeptr _Erasednode = _Where._Mynode();
        ++_Where;

        _Nodeptr _Fixnode;
        _Nodeptr _Fixnodeparent;
        _Nodeptr _Pnode = _Erasednode;

        if (_Isnil(_Left(_Pnode)))
            _Fixnode = _Right(_Pnode);
        else if (_Isnil(_Right(_Pnode)))
            _Fixnode = _Left(_Pnode);
        else {
            _Pnode = _Where._Mynode();
            _Fixnode = _Right(_Pnode);
        }

        if (_Pnode == _Erasednode) {
            _Fixnodeparent = _Parent(_Erasednode);
            if (!_Isnil(_Fixnode))
                _Parent(_Fixnode) = _Fixnodeparent;

            if (_Root() == _Erasednode)
                _Root() = _Fixnode;
            else if (_Left(_Fixnodeparent) == _Erasednode)
                _Left(_Fixnodeparent) = _Fixnode;
            else
                _Right(_Fixnodeparent) = _Fixnode;

            if (_Lmost() == _Erasednode)
                _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent : _Min(_Fixnode);

            if (_Rmost() == _Erasednode)
                _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent : _Max(_Fixnode);
        } else {
            _Parent(_Left(_Erasednode)) = _Pnode;
            _Left(_Pnode) = _Left(_Erasednode);

            if (_Pnode == _Right(_Erasednode))
                _Fixnodeparent = _Pnode;
            else {
                _Fixnodeparent = _Parent(_Pnode);
                if (!_Isnil(_Fixnode))
                    _Parent(_Fixnode) = _Fixnodeparent;
                _Left(_Fixnodeparent) = _Fixnode;
                _Right(_Pnode) = _Right(_Erasednode);
                _Parent(_Right(_Erasednode)) = _Pnode;
            }

            if (_Root() == _Erasednode)
                _Root() = _Pnode;
            else if (_Left(_Parent(_Erasednode)) == _Erasednode)
                _Left(_Parent(_Erasednode)) = _Pnode;
            else
                _Right(_Parent(_Erasednode)) = _Pnode;

            _Parent(_Pnode) = _Parent(_Erasednode);
            std::swap(_Color(_Pnode), _Color(_Erasednode));
        }

        if (_Color(_Erasednode) == _Black) {
            for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode))
                if (_Fixnode == _Left(_Fixnodeparent)) {
                    _Pnode = _Right(_Fixnodeparent);
                    if (_Color(_Pnode) == _Red) {
                        _Color(_Pnode) = _Black;
                        _Color(_Fixnodeparent) = _Red;
                        _Lrotate(_Fixnodeparent);
                        _Pnode = _Right(_Fixnodeparent);
                    }

                    if (_Isnil(_Pnode))
                        _Fixnode = _Fixnodeparent;
                    else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black) {
                        _Color(_Pnode) = _Red;
                        _Fixnode = _Fixnodeparent;
                    } else {
                        if (_Color(_Right(_Pnode)) == _Black) {
                            _Color(_Left(_Pnode)) = _Black;
                            _Color(_Pnode) = _Red;
                            _Rrotate(_Pnode);
                            _Pnode = _Right(_Fixnodeparent);
                        }

                        _Color(_Pnode) = _Color(_Fixnodeparent);
                        _Color(_Fixnodeparent) = _Black;
                        _Color(_Right(_Pnode)) = _Black;
                        _Lrotate(_Fixnodeparent);
                        break;
                    }
                } else {
                    _Pnode = _Left(_Fixnodeparent);
                    if (_Color(_Pnode) == _Red) {
                        _Color(_Pnode) = _Black;
                        _Color(_Fixnodeparent) = _Red;
                        _Rrotate(_Fixnodeparent);
                        _Pnode = _Left(_Fixnodeparent);
                    }
                    if (_Isnil(_Pnode))
                        _Fixnode = _Fixnodeparent;
                    else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black) {
                        _Color(_Pnode) = _Red;
                        _Fixnode = _Fixnodeparent;
                    } else {
                        if (_Color(_Left(_Pnode)) == _Black) {
                            _Color(_Right(_Pnode)) = _Black;
                            _Color(_Pnode) = _Red;
                            _Lrotate(_Pnode);
                            _Pnode = _Left(_Fixnodeparent);
                        }

                        _Color(_Pnode) = _Color(_Fixnodeparent);
                        _Color(_Fixnodeparent) = _Black;
                        _Color(_Left(_Pnode)) = _Black;
                        _Rrotate(_Fixnodeparent);
                        break;
                    }
                }

            _Color(_Fixnode) = _Black;
        }

        this->_Alnod.destroy(_Erasednode);
        this->_Alnod.deallocate(_Erasednode, 1);

        if (0 < _Mysize)
            --_Mysize;

        return (_Where);
    }

    iterator erase(iterator _First, iterator _Last)
    {
        if (_First == begin() && _Last == end()) {
            clear();
            return (begin());
        } else {
            while (_First != _Last)
                erase(_First++);
            return (_First);
        }
    }

protected:
    void _Erase(_Nodeptr _Rootnode)
    {
        for (_Nodeptr _Pnode = _Rootnode; !_Isnil(_Pnode); _Rootnode = _Pnode) {
            _Erase(_Right(_Pnode));
            _Pnode = _Left(_Pnode);
            this->_Alnod.destroy(_Rootnode);
            this->_Alnod.deallocate(_Rootnode, 1);
        }
    }

    void _Init()
    {
        _Myhead = _Buynode();
        _Isnil(_Myhead) = true;
        _Root() = _Myhead;
        _Lmost() = _Myhead, _Rmost() = _Myhead;
        _Mysize = 0;
    }

    iterator _Insert(bool _Addleft, _Nodeptr _Wherenode, const value_type& _Val)
    {
        if (max_size() - 1 <= _Mysize)
            throw length_error("map/set<T> too long");
        _Nodeptr _Newnode = _Buynode(_Myhead, _Wherenode, _Myhead, _Val, _Red);

        ++_Mysize;
        if (_Wherenode == _Myhead) {
            _Root() = _Newnode;
            _Lmost() = _Newnode, _Rmost() = _Newnode;
        } else if (_Addleft) {
            _Left(_Wherenode) = _Newnode;
            if (_Wherenode == _Lmost())
                _Lmost() = _Newnode;
        } else {
            _Right(_Wherenode) = _Newnode;
            if (_Wherenode == _Rmost())
                _Rmost() = _Newnode;
        }

        for (_Nodeptr _Pnode = _Newnode; _Color(_Parent(_Pnode)) == _Red;)
            if (_Parent(_Pnode) == _Left(_Parent(_Parent(_Pnode)))) {
                _Wherenode = _Right(_Parent(_Parent(_Pnode)));
                if (_Color(_Wherenode) == _Red) {
                    _Color(_Parent(_Pnode)) = _Black;
                    _Color(_Wherenode) = _Black;
                    _Color(_Parent(_Parent(_Pnode))) = _Red;
                    _Pnode = _Parent(_Parent(_Pnode));
                } else {
                    if (_Pnode == _Right(_Parent(_Pnode))) {
                        _Pnode = _Parent(_Pnode);
                        _Lrotate(_Pnode);
                    }
                    _Color(_Parent(_Pnode)) = _Black;
                    _Color(_Parent(_Parent(_Pnode))) = _Red;
                    _Rrotate(_Parent(_Parent(_Pnode)));
                }
            } else {
                _Wherenode = _Left(_Parent(_Parent(_Pnode)));
                if (_Color(_Wherenode) == _Red) {
                    _Color(_Parent(_Pnode)) = _Black;
                    _Color(_Wherenode) = _Black;
                    _Color(_Parent(_Parent(_Pnode))) = _Red;
                    _Pnode = _Parent(_Parent(_Pnode));
                } else {
                    if (_Pnode == _Left(_Parent(_Pnode))) {
                        _Pnode = _Parent(_Pnode);
                        _Rrotate(_Pnode);
                    }
                    _Color(_Parent(_Pnode)) = _Black;
                    _Color(_Parent(_Parent(_Pnode))) = _Red;
                    _Lrotate(_Parent(_Parent(_Pnode)));
                }
            }

        _Color(_Root()) = _Black;
        return (iterator(_Newnode));
    }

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

    _Nodeptr& _Lmost() { return (_Left(_Myhead)); }
    _Nodeptr& _Lmost() const { return (_Left(_Myhead)); }

    void _Lrotate(_Nodeptr _Wherenode)
    {
        _Nodeptr _Pnode = _Right(_Wherenode);
        _Right(_Wherenode) = _Left(_Pnode);

        if (!_Isnil(_Left(_Pnode)))
            _Parent(_Left(_Pnode)) = _Wherenode;
        _Parent(_Pnode) = _Parent(_Wherenode);

        if (_Wherenode == _Root())
            _Root() = _Pnode;
        else if (_Wherenode == _Left(_Parent(_Wherenode)))
            _Left(_Parent(_Wherenode)) = _Pnode;
        else
            _Right(_Parent(_Wherenode)) = _Pnode;

        _Left(_Pnode) = _Wherenode;
        _Parent(_Wherenode) = _Pnode;
    }

    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return (_Pnode);
    }

    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return (_Pnode);
    }

    _Nodeptr& _Rmost() { return (_Right(_Myhead)); }
    _Nodeptr& _Rmost() const { return (_Right(_Myhead)); }
    _Nodeptr& _Root() { return (_Parent(_Myhead)); }
    _Nodeptr& _Root() const { return (_Parent(_Myhead)); }

    void _Rrotate(_Nodeptr _Wherenode)
    {
        _Nodeptr _Pnode = _Left(_Wherenode);
        _Left(_Wherenode) = _Right(_Pnode);

        if (!_Isnil(_Right(_Pnode)))
            _Parent(_Right(_Pnode)) = _Wherenode;
        _Parent(_Pnode) = _Parent(_Wherenode);

        if (_Wherenode == _Root())
            _Root() = _Pnode;
        else if (_Wherenode == _Right(_Parent(_Wherenode)))
            _Right(_Parent(_Wherenode)) = _Pnode;
        else
            _Left(_Parent(_Wherenode)) = _Pnode;

        _Right(_Pnode) = _Wherenode;
        _Parent(_Wherenode) = _Pnode;
    }

#ifdef NON_MATCHING // try/catch: the rows' catch funclet __ehhandler$ has no retail name (needs a pin); C4530 off by the pragma above
    _Nodeptr _Buynode()
    {
        _Nodeptr _Wherenode = this->_Alnod.allocate(1);
        int _Linkcnt = 0;
        try {
            this->_Alptr.construct(&_Left(_Wherenode), 0);
            ++_Linkcnt;
            this->_Alptr.construct(&_Parent(_Wherenode), 0);
            ++_Linkcnt;
            this->_Alptr.construct(&_Right(_Wherenode), 0);
        } catch (...) {
            if (0 < _Linkcnt)
                this->_Alptr.destroy(&_Left(_Wherenode));
            if (1 < _Linkcnt)
                this->_Alptr.destroy(&_Parent(_Wherenode));
            this->_Alnod.deallocate(_Wherenode, 1);
            throw;
        }
        _Color(_Wherenode) = _Black;
        _Isnil(_Wherenode) = false;
        return (_Wherenode);
    }
#else
    _Nodeptr _Buynode();
#endif
#ifdef NON_MATCHING // try/catch: the rows' catch funclet __ehhandler$ has no retail name (needs a pin); C4530 off by the pragma above
    _Nodeptr _Buynode(_Nodeptr _Larg, _Nodeptr _Parg, _Nodeptr _Rarg, const value_type& _Val, char _Carg)
    {
        _Nodeptr _Wherenode = this->_Alnod.allocate(1);
        try {
            new (_Wherenode) _Node(_Larg, _Parg, _Rarg, _Val, _Carg);
        } catch (...) {
            this->_Alnod.deallocate(_Wherenode, 1);
            throw;
        }
        return (_Wherenode);
    }
#else
    _Nodeptr _Buynode(_Nodeptr _Larg, _Nodeptr _Parg, _Nodeptr _Rarg, const value_type& _Val, char _Carg);
#endif
    void _Tidy()
    {
        erase(begin(), end());
        this->_Alptr.destroy(&_Left(_Myhead));
        this->_Alptr.destroy(&_Parent(_Myhead));
        this->_Alptr.destroy(&_Right(_Myhead));
        this->_Alnod.deallocate(_Myhead, 1);
        _Myhead = 0, _Mysize = 0;
    }

    _Nodeptr _Myhead;                  // 0x04
    size_type _Mysize;                 // 0x08
};
template <class K, class T, class Pr = less<K>, class A = allocator<pair<const K, T> > >
class map : public _Tree<_Tmap_traits<K, T, Pr, A, false> > {
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;
typedef std::basic_string<unsigned short, std::char_traits<unsigned short>, std::allocator<unsigned short> > SwampWString;

struct Vector2 { // NAME: proto-pdb:default.pdb
    Vector2() {}
    Vector2(float u_, float v_) { u = u_; v = v_; }

    float u;                           // 0x00
    float v;                           // 0x04
};
DECOMP_SIZE_ASSERT(Vector2, 0x8);

float FastReciprocalSquareRoot(float); // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0012CDF8
// PROTOTYPE: PREVIEW 0x00515827 identical
// NAME: proto-pdb:default.pdb
Vector2 Normalize(const Vector2& vec)
{
    float r = FastReciprocalSquareRoot(vec.u * vec.u + vec.v * vec.v);
    return Vector2(vec.u * r, vec.v * r);
}

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);
#ifdef NON_MATCHING // D78, D117: default.pdb records no free Vector3 operator (5.2 T20)
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
// TrolleyScreen Update draft: same status as operator- above (no PDB record)
inline Vector3 operator+(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vector3 operator*(const Vector3& a, float b) { return Vector3(a.x * b, a.y * b, a.z * b); }
#endif

struct AABox; // NAME: proto-pdb:default.pdb
struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion(const Vector3& axis, float angle) { Set(axis, angle); }
    void Set(const Vector3& axis, float angle);
    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
struct Matrix; // NAME: proto-pdb:default.pdb
class SwampScript;

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
#ifdef NON_MATCHING // TrolleyScreen ctor draft
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20
#endif
    SwampScript* GetScript() const;
    const Vector3& SetLocation(const Vector3& v1);
    const Quaternion& SetRotation(const Quaternion& v1);
    const Quaternion& SetFacing(const Vector3& v1);
    void AddChild(SwampSceneNode* v1);
    void SetScale(float v1)
    {
        _Scale.x = _Scale.y = _Scale.z = v1;
        InvalidateCachedWorldPos();
    }
protected:
    void InvalidateCachedWorldPos();
public:
    void SetOption(unsigned int option, bool v1, bool v2);
    void RemoveTreeFromScene();
    void Destroy();

#ifdef NON_MATCHING // TrolleyScreen Update draft
    const Vector3& GetLocation() const { return _Location; }
#endif
    char field_4[0x34 - 0x4];          // 0x04
    Vector3 _Location;                 // 0x34
    char field_40[0x50 - 0x40];        // 0x40
    Vector3 _Scale;                    // 0x50
    char field_5C[0xA4 - 0x5C];        // 0x5C
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    BeepTDF(const SwampString& filename);
    ~BeepTDF();
    bool IsValid() const { return _valid; }
    const SwampString GetBlockName() const { return _blockname; }
    const std::vector<BeepTDF*>& GetBlocks() const { return _blocklist; }
    const BeepTDF* FindBlock(const SwampString& blockname, bool canfail) const;
    const SwampString GetStringRecord(const SwampString& id, const SwampString& def) const;
    bool GetBoolRecord(const SwampString& id, bool def) const;

    SwampString _blockname;            // 0x00
    bool _valid;                       // 0x1C
    char field_1D[0x3C - 0x1D];        // 0x1D
    std::vector<BeepTDF*> _blocklist;  // 0x3C
    char field_4C[0x58 - 0x4C];        // 0x4C
};
DECOMP_SIZE_ASSERT(BeepTDF, 0x58);

namespace BeepLib { // NAME: proto-pdb:default.pdb
SwampString MakeLower(const SwampString& s);
SwampString StripPath(const SwampString& s);
}
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb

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

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    char field_24[0x30 - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(TextureResource, 0x30);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    char field_24[0x2C - 0x24];        // 0x24
    float _length;                     // 0x2C
    char field_30[0x34 - 0x30];        // 0x30
};
DECOMP_SIZE_ASSERT(AnimationResource, 0x34);

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle& h);
    T& operator()() { return *_Resource; }

    T* _Resource;                      // 0x00
};
DECOMP_SIZE_ASSERT(ResourceHandle<TextureResource>, 0x4);

// visible body: cl 13.10 /O1 keeps a handle local unescaped across operator= only with it (C0136; as LevelLoader.cpp)
template <class T> ResourceHandle<T>& ResourceHandle<T>::operator=(const ResourceHandle& h)
{
    if (_Resource)
        _Resource->SubRef();
    _Resource = h._Resource;
    if (_Resource)
        _Resource->AddRef();
    return *this;
}

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};
class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};
class ModelManager : public ResourceManager<ModelResource> { // NAME: proto-pdb:default.pdb
};

class SwampGamePad { // NAME: proto-pdb:default.pdb
public:
    Vector2 GetLeftStick() const;
    bool WasButtonPressed(int v1) const;
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    void PauseGame() { _pauseGame = true; }
    void ResumeGame();
    float GetGameTime() const { return _gameTimePublic; }
#ifdef NON_MATCHING // TrolleyScreen Update draft
    bool IsPadPresent(int v1) const;
    const SwampGamePad* GetPad(int v1) const;
    float GetElapsedRealTime() const { return _actualElapsed; }
#endif
    float _elapsed;                    // 0x00
    float _actualElapsed;              // 0x04
    float _gameTimePublic;             // 0x08
    char field_C[0x34 - 0xC];          // 0x0C
    bool _pauseGame;                   // 0x34
};

class SwampRenderer { // NAME: proto-pdb:default.pdb
public:
    void ClearScreen(unsigned int color, bool v1, bool v2, bool v3) const;
    char field_0[0x2C];                // 0x00
    int _screenWidth;                  // 0x2C
    int _screenHeight;                 // 0x30
    int _screenSafeWidth;              // 0x34
    int _screenSafeHeight;             // 0x38
    int _screenSafeWidthMargin;        // 0x3C
};
class RootNode;
class SwampCamera;
class SwampScene { // NAME: proto-pdb:default.pdb
public:
    RootNode* SetCurrentTree(RootNode* root);
    float RenderScene();
#ifdef NON_MATCHING // TrolleyScreen Update draft
    float UpdateScene();
#endif
    RootNode* CreateNewTree() const;
};
class CXBFont { // NAME: proto-pdb:default.pdb
public:
    long GetTextExtent(const unsigned short* str, float* v1, float* v2, int v3) const;
    long DrawText(float v1, float v2, unsigned long v3, const unsigned short* str, unsigned long v4, float v5);
};
struct Vector4 { // NAME: proto-pdb:default.pdb
    Vector4() {}
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};
struct Matrix { // NAME: proto-pdb:default.pdb
    Matrix() {}
    void FullInvert();
    Matrix FullInverse() const
    {
        Matrix m = *this;
        m.FullInvert();
        return m;
    }
    Vector4 row[4];                    // 0x00
};
class ModelResource; // NAME: proto-pdb:default.pdb
class FontManager { // NAME: proto-pdb:default.pdb
public:
    CXBFont* Load(const char* name);
};
FontManager& GetFontManager(); // NAME: proto-pdb:default.pdb

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }
    SwampRenderer& GetRenderer() const { return *_renderer; }
    SwampScene& GetScene() const { return *_scene; }
    SwampCamera* SetCamera(SwampCamera* cam)
    {
        SwampCamera* old = _currentCamera;
        _currentCamera = cam;
        return old;
    }
    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    SwampRenderer* _renderer;          // 0x08
    SwampScene* _scene;                // 0x0C
    char field_10[0x18 - 0x10];        // 0x10
    AnimationManager* GetAnimationManager() { return _animationManager; }
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x28 - 0x1C];        // 0x1C
    ModelManager* _modelManager;       // 0x28
    char field_2C[0x40 - 0x2C];        // 0x2C
    SwampCamera* _currentCamera;       // 0x40
    ModelManager& GetModelManager() const { return *_modelManager; }
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0012D02D
// PROTOTYPE: PREVIEW 0x00515A5C identical
// NAME: proto-pdb:default.pdb
// FUNCTION: USA 0x0012CFBA
// PROTOTYPE: PREVIEW 0x005159E9 identical
// NAME: proto-pdb:default.pdb
class Sprite { // NAME: proto-pdb:default.pdb
public:
    Sprite();
    void SetTexture(const SwampString& name);
    void Render() const;
#ifdef NON_MATCHING // TrolleyScreen Update draft
    void SetLocation(int x, int y) { _loc.u = (float)x; _loc.v = (float)y; }
#endif

    Vector2 _loc;                      // 0x00
    int _w;                            // 0x08
    int _h;                            // 0x0C
    Vector2 _scale;                    // 0x10
    ResourceHandle<TextureResource> _texture; // 0x18
    bool _centered;                    // 0x1C
    float _alpha;                      // 0x20
    Vector2 _uv[4];                    // 0x24
    unsigned int _color;               // 0x44
    float _rotation;                   // 0x48
};
DECOMP_SIZE_ASSERT(Sprite, 0x4C);

inline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: USA 0x0012D0FE
// PROTOTYPE: PREVIEW 0x00515B2D identical
// NAME: proto-pdb:default.pdb
// FUNCTION: USA 0x0012D11A
// PROTOTYPE: PREVIEW 0x00515B49 identical
// NAME: proto-pdb:default.pdb
struct LocInfo { // NAME: proto-pdb:default.pdb
    SwampString _levelName;            // 0x00
    SwampString _areaName;             // 0x1C
    SwampString _trolleyName;          // 0x38
};
DECOMP_SIZE_ASSERT(LocInfo, 0x54);

// FUNCTION: USA 0x0012DD61
// PROTOTYPE: PREVIEW 0x005166F3 identical
// NAME: proto-pdb:default.pdb
template std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node::_Node(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node *,std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node *,std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node *,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> const &,char);

// FUNCTION: USA 0x0012DAE8
// PROTOTYPE: PREVIEW 0x0051647A identical
// NAME: proto-pdb:default.pdb
template std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::iterator std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::erase(std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::iterator);

// FUNCTION: USA 0x0012E2D6
// PROTOTYPE: PREVIEW 0x00516D0F identical
// NAME: proto-pdb:default.pdb
template std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::iterator std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Insert(bool,std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node *,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> const &);

// FUNCTION: USA 0x0012CEBF
// PROTOTYPE: PREVIEW 0x005158EE identical
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::const_iterator::_Inc();

// FUNCTION: USA 0x0012CEF5
// PROTOTYPE: PREVIEW 0x00515924 identical
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Lrotate(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node *);

// FUNCTION: USA 0x0012CF37
// PROTOTYPE: PREVIEW 0x00515966 identical
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Rrotate(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node *);

// FUNCTION: USA 0x0012CF7B
// PROTOTYPE: PREVIEW 0x005159AA identical
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::const_iterator::_Dec();

// FUNCTION: USA 0x0012D0D9
// PROTOTYPE: PREVIEW 0x00515B08 identical
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Init();

// FUNCTION: USA 0x0012D1B8
// PROTOTYPE: PREVIEW 0x00515BE7 identical
// NAME: proto-pdb:default.pdb
template std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node * std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Lbound(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &)const;

// FUNCTION: USA 0x0012E034
// PROTOTYPE: PREVIEW 0x005169C6 identical
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Erase(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node *);

// FUNCTION: USA 0x0012E517
// PROTOTYPE: PREVIEW 0x00516F50 identical
// NAME: proto-pdb:default.pdb
template std::pair<std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::iterator,bool> std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::insert(std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> const &);

class TrolleyScreen; // NAME: proto-pdb:default.pdb

class TrolleyManager { // NAME: proto-pdb:default.pdb
public:
    class MapStop;                     // NAME: proto-pdb:default.pdb

    TrolleyManager();
    ~TrolleyManager();
    void Add(const SwampString& stopname, const SwampString& levelname, const SwampString& zonename, const SwampString& trolleyname);
    void Load(const BeepTDF& tdf);
    SwampString Save();
    int GetActiveStopCount() { return _activeStops.size(); }
    void StartTrolleyMap();
    void SetTrolleyStop(const SwampString& stopname);
    void Reset();

protected:
    void ReadTDF();

public:

    std::map<SwampString, LocInfo> _activeStops; // 0x00
    std::vector<MapStop> _mapStops;    // 0x0C
    TrolleyScreen* _screen;            // 0x1C
};
DECOMP_SIZE_ASSERT(TrolleyManager, 0x20);

extern TrolleyManager* g_TrolleyManager; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0012D15A
// PROTOTYPE: PREVIEW 0x00515B89 identical
// NAME: proto-pdb:default.pdb
// FUNCTION: USA 0x0012DDD5
// PROTOTYPE: PREVIEW 0x00516767 identical
// NAME: proto-pdb:default.pdb
class TrolleyManager::MapStop { // NAME: proto-pdb:default.pdb
public:
    SwampString _name;                 // 0x00
    Vector2 _screenLoc;                // 0x1C
    SwampString _spriteName;           // 0x24
};
DECOMP_SIZE_ASSERT(TrolleyManager::MapStop, 0x40);

class UINode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    UINode();
    char field_A4[0xD4 - 0xA4];        // 0xA4
};
DECOMP_SIZE_ASSERT(UINode, 0xD4);

class SwampCamera : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    SwampCamera();
    virtual ~SwampCamera();
#ifdef NON_MATCHING // TrolleyScreen ctor draft
    virtual Vector3 GetViewPosition() const;                       // vtable+0x24
    virtual Matrix GetViewMatrix() const;                          // vtable+0x28
#endif
    void SetFOV(float fov);
    char field_A4[0x10C - 0xA4];       // 0xA4
};
DECOMP_SIZE_ASSERT(SwampCamera, 0x10C);

class GatorNode; // NAME: proto-pdb:default.pdb

class RootNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    char field_A4[0xB0 - 0xA4];        // 0xA4
};
DECOMP_SIZE_ASSERT(RootNode, 0xB0);

class MusicManager { // NAME: proto-pdb:default.pdb
public:
    void PlayTrack(const SwampString&);
    void EndTrack();
    char field_0[0x20];                // 0x00
    SwampString _playSong;             // 0x20
};
extern MusicManager* g_MusicManager; // NAME: proto-pdb:default.pdb

class TrolleyScreen : public UINode { // NAME: proto-pdb:default.pdb
public:
    struct MapInfo;                    // NAME: proto-pdb:default.pdb

    TrolleyScreen();
    void AddLocation(const SwampString& name, const Vector2& loc, const SwampString& spritename, bool current);
    virtual void Invalidate();
#ifdef NON_MATCHING
    virtual void Render(const Matrix& m) const;
    virtual void Update();
#endif

    CXBFont* _font;                    // 0xD4
    float _textWidth;                  // 0xD8
    float _textHeight;                 // 0xDC
    std::vector<MapInfo> _locations;   // 0xE0
    Sprite _mapTexture;                // 0xF0
    std::vector<Sprite> _areaSelect;   // 0x13C
    int _startLoc;                     // 0x14C
    int _curLoc;                       // 0x150
    float _destX;                      // 0x154
    float _mapY;                       // 0x158
    Vector2 _mapSize;                  // 0x15C
    GatorNode* _trolley;               // 0x164
    RootNode* _rootNode;               // 0x168
    SwampCamera _cam;                  // 0x16C
    Matrix _inverseView;               // 0x278
    bool _trolleyMoving;               // 0x2B8
    bool _firstFrame;                  // 0x2B9
    SwampString _curTrack;             // 0x2BC
};
DECOMP_SIZE_ASSERT(TrolleyScreen, 0x2D8);

// FUNCTION: USA 0x0012D192
// PROTOTYPE: PREVIEW 0x00515BC1 identical
// NAME: proto-pdb:default.pdb
// FUNCTION: USA 0x0012DD94
// PROTOTYPE: PREVIEW 0x00516726 identical
// NAME: proto-pdb:default.pdb
struct TrolleyScreen::MapInfo { // NAME: proto-pdb:default.pdb
    SwampString _name;                 // 0x00
    SwampWString _screenName;          // 0x1C
    Vector2 _loc;                      // 0x38
    Sprite _sprite;                    // 0x40
};
DECOMP_SIZE_ASSERT(TrolleyScreen::MapInfo, 0x8C);

#ifndef NON_MATCHING
// !FAKE: c1xx front end; declaration-only explicit specialization (C0132, C0331); push_back calls insert out of line as retail (0x0012EBA9), its header body would emit here and reach _Insert_n 0x0012E691, which has no retail name (match_one 100.0, provisional masked 1)
template <> std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::iterator std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::insert(std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::iterator,TrolleyScreen::MapInfo const &);
#endif

enum CritterType { // NAME: proto-pdb:default.pdb
    CRITTER_TYPE_STATIC = 0x4
};

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
    void SetAnimationTime(float time) { _time = time; }
    float GetAnimationLength() const { return _anim._Resource->_length; }

    ResourceHandle<AnimationResource> _anim; // 0x24
    char field_28[0x38 - 0x28];        // 0x28
    float _time;                       // 0x38
    char field_3C[0x68 - 0x3C];        // 0x3C
};
DECOMP_SIZE_ASSERT(AnimationControl, 0x68);

// src proto-pdb:default.pdb CollidableCylinder base CollidableNode : SwampSceneNode, at 0x0; CollidableNode not modelled
class CollidableCylinder : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    char field_A4[0xAC - 0xA4];        // 0xA4
    float _height;                     // 0xAC
    float _radius;                     // 0xB0
};

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>& anim, bool a, bool b);
#ifdef NON_MATCHING // TrolleyScreen ctor draft
    GatorNode(const ResourceHandle<ModelResource>& model);
    void SetEdgeGlowParams(const ResourceHandle<ModelResource>& model, const Vector3& color, float v1, float v2, float v3);
    ResourceHandle<ModelResource> _model; // 0xB4
    char field_B8[0xC5 - 0xB8];        // 0xB8
    bool _edgeGlow;                    // 0xC5
    char field_C6[0x200 - 0xC6];       // 0xC6
#endif
};

// Retail layout: Critter _CritterType 0x258 -> 0x268 (+0x10).
class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
#ifdef NON_MATCHING // TrolleyScreen ctor draft
    char field_200[0x268 - 0x200];     // 0x200
#else
    char field_B4[0x268 - 0xB4];       // 0xB4
#endif
    CritterType _CritterType;          // 0x268
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    void SetTargetLocation(const SwampString& v1, bool v2);
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString& name);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
DECOMP_SIZE_ASSERT(CritterManager, 0x2C);

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class Level { // NAME: proto-pdb:default.pdb
public:
    char field_0[0xAC];                // 0x00
    SwampString _levelName;            // 0xAC
    SwampString _areaName;             // 0xC8
    char field_E4[0x140 - 0xE4];       // 0xE4
};
DECOMP_SIZE_ASSERT(Level, 0x140);

class LevelLoader { // NAME: proto-pdb:default.pdb
public:
    static LevelLoader& Instance();
    void RequestArea(const SwampString&, const SwampString&, bool, float, bool);
    Level* GetCurLevel() { return _curLevel; }

    char field_0[0x4];                 // 0x00
    Level* _curLevel;                  // 0x04
};

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    Critter* GetCritter() { return (Critter*)_node; }
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:
    char field_4C[0xBC - 0x4C];        // 0x4C
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

// FUNCTION: USA 0x0012D3D2
// NAME: proto-pdb:default.pdb
// ??_GSignTrolleyMain: compiler-generated with the vtable SignTrolleyMain's ctor emits; calls ??1 out of line
class SignTrolleyMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_ACTIVATESTOP = 0x14,
        MESSAGE_GETPADNODE = 0x15
    };
    SignTrolleyMain(SwampSceneNode* node);
    virtual bool TestActivate() const;
    virtual void Activate();                                       // vtable+0x08
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);
    void ActivateStop();
    virtual void FrameTick();
    virtual SwampString Save();

    ResourceHandle<AnimationResource> _animActive; // 0xBC
    Critter* _trolley;                 // 0xC0
    bool _tagged;                      // 0xC4
    SwampString _stopName;             // 0xC8
    SwampString _trolleyName;          // 0xE4
    SwampScript* _padScript;           // 0x100

private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(SignTrolleyMain, 0x104);

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

const SwampString format(const char* fmt, ...); // NAME: proto-pdb:default.pdb
extern "C" int __cdecl _stricmp(const char*, const char*); // NAME: proto-pdb:default.pdb

class LocalizedStrings { // NAME: proto-pdb:default.pdb
public:
    static LocalizedStrings& Instance();
    const unsigned short* GetGameString(const SwampString& id);
};

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
};

class HUDUI : public UINode { // NAME: proto-pdb:default.pdb
public:
    static HUDUI& Instance() { return *_self; }
    void SetQuickMessage(const unsigned short* ptr, int fontsize);
    void SetOverrideUI(UINode* ui) { _overrideUI = ui; }
#ifdef NON_MATCHING // TrolleyScreen Update draft
    void DisplayMissingControllerMessageThisFrame();
#endif

    char field_D4[0xE4 - 0xD4];        // 0xD4
    bool _letterboxEnabled;            // 0xE4
    char field_E5[0x290 - 0xE5];       // 0xE5
    UINode* _overrideUI;               // 0x290 (proto PDB 0x288; retail StartTrolleyMap stores at 0x290)

private:
    static HUDUI* _self;
};

// FUNCTION: USA 0x0012CDB0
// PROTOTYPE: PREVIEW 0x005157B9 identical
// NAME: proto-pdb:default.pdb
bool SignTrolleyMain::TestActivate() const
{
    if (_trolley != 0 && _tagged)
        return true;
    return false;
}

// The compiler generates the Sprite copy constructor here; it has no body in source.
// FUNCTION: USA 0x0012CE60
// PROTOTYPE: PREVIEW 0x0051588F identical
// NAME: proto-pdb:default.pdb

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ~MapStop in this unit (no matched function
// odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_MapStop_dtor(TrolleyManager::MapStop* p)
{
    p->TrolleyManager::MapStop::~MapStop();
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit LocInfo default ctor in this unit (no matched
// function odr-uses it); this placement new odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_LocInfo_ctor(void* p)
{
    new (p) LocInfo;
}

// FUNCTION: USA 0x0012D176
// PROTOTYPE: PREVIEW 0x00515BA5 identical
// NAME: proto-pdb:default.pdb
// !FAKE: c1xx front end; scaffold call; retail emits the implicit MapInfo default ctor in this unit (no matched
// function odr-uses it); this placement new odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_MapInfo_ctor(void* p)
{
    new (p) TrolleyScreen::MapInfo;
}

// !FAKE: c1xx front end; scaffold call; retail emits the Sprite scalar deleting dtor in this unit (no matched
// function odr-uses it); this delete odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_Sprite_delete(Sprite* p)
{
    delete p;
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ~MapInfo in this unit (no matched function
// odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_MapInfo_dtor(TrolleyScreen::MapInfo* p)
{
    p->TrolleyScreen::MapInfo::~MapInfo();
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ~LocInfo in this unit (no matched function
// odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_LocInfo_dtor(LocInfo* p)
{
    p->LocInfo::~LocInfo();
}

// FUNCTION: USA 0x0012D241
// PROTOTYPE: PREVIEW 0x00515C70 identical
// NAME: proto-pdb:default.pdb
// !FAKE: c1xx front end; scaffold call; retail emits the implicit LocInfo copy ctor in this unit (no matched
// function odr-uses it); this placement new odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_LocInfo_copy(void* p, const LocInfo& v)
{
    new (p) LocInfo(v);
}

// FUNCTION: USA 0x0012D2EA
// PROTOTYPE: PREVIEW 0x00515D19 identical
// NAME: proto-pdb:default.pdb
// !FAKE: c1xx front end; scaffold call; retail emits the implicit MapStop copy ctor in this unit (no matched
// function odr-uses it); this placement new odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_MapStop_copy(void* p, const TrolleyManager::MapStop& v)
{
    new (p) TrolleyManager::MapStop(v);
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit MapStop::operator= in this unit (no matched
// function odr-uses it); this assignment odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_MapStop_assign(TrolleyManager::MapStop* p, const TrolleyManager::MapStop& v)
{
    *p = v;
}

// FUNCTION: USA 0x0012D338
// PROTOTYPE: PREVIEW 0x00515D67 near-identical
// NAME: proto-pdb:default.pdb
SignTrolleyMain::SignTrolleyMain(SwampSceneNode* node) : CritterMain(node), _tagged(false), _padScript(0)
{
    ((Critter*)_node)->_CritterType = CRITTER_TYPE_STATIC;
    _animActive = g_swamp->GetAnimationManager()->Load("signtrolley_activate");
}

// FUNCTION: USA 0x0012D3EE
// PROTOTYPE: PREVIEW 0x00515E1D identical
// NAME: proto-pdb:default.pdb
// !FAKE: c1xx front end; scaffold call; retail emits the implicit ~SignTrolleyMain in this unit (no matched
// function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_SignTrolleyMain_dtor(SignTrolleyMain* p)
{
    p->SignTrolleyMain::~SignTrolleyMain();
}

// FUNCTION: USA 0x0012D424
// PROTOTYPE: PREVIEW 0x00515E53 identical
// NAME: proto-pdb:default.pdb
SwampString SignTrolleyMain::Save()
{
    SwampString str = CritterMain::Save();
    str += format("\t\ttagged = %d;\n", _tagged);
    str += format("\t\tstopname = %s;\n", _stopName.c_str());
    str += format("\t\ttrolleyname = %s;\n", _trolleyName.c_str());
    return str;
}

// FUNCTION: USA 0x0012D5A6
// PROTOTYPE: PREVIEW 0x00515F32 identical
// NAME: proto-pdb:default.pdb
SwampString TrolleyManager::Save()
{
    SwampString s;
    s += format("[trolleys]\n{\n");
    for (std::map<SwampString, LocInfo>::const_iterator it = _activeStops.begin(); it != _activeStops.end(); ++it) {
        s += format("\t[%s]\n\t{\n", it->first.c_str());
        LocInfo info = it->second;
        s += format("\t\tlevel = %s;\n", info._levelName.c_str());
        s += format("\t\tarea = %s;\n", info._areaName.c_str());
        s += format("\t\ttrolley = %s;\n", info._trolleyName.c_str());
        s += format("\t}\n");
    }
    s += "}\n";
    return s;
}

// FUNCTION: USA 0x0012D26E
// PROTOTYPE: PREVIEW 0x00515C9D identical
// NAME: proto-pdb:default.pdb
// !FAKE: c1xx front end; scaffold call; retail emits the implicit MapInfo copy ctor in this unit (no matched
// function odr-uses it); this placement new odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_MapInfo_copy(void* p, const TrolleyScreen::MapInfo& v)
{
    new (p) TrolleyScreen::MapInfo(v);
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit MapInfo::operator= in this unit (no matched
// function odr-uses it); this assignment odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_MapInfo_assign(TrolleyScreen::MapInfo* p, const TrolleyScreen::MapInfo& v)
{
    *p = v;
}

// FUNCTION: USA 0x0012DFC4
// PROTOTYPE: PREVIEW 0x00516956 identical
// NAME: proto-pdb:default.pdb
SwampScript* SignTrolleyMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\common\\SignTrolley.h", 23) SignTrolleyMain(node);
}

// FUNCTION: USA 0x0012EADE
// PROTOTYPE: PREVIEW 0x00517517 identical
// NAME: proto-pdb:default.pdb
void TrolleyManager::Add(const SwampString& stopname, const SwampString& levelname, const SwampString& zonename, const SwampString& trolleyname)
{
    SwampString lowername = BeepLib::MakeLower(stopname);
    std::map<SwampString, LocInfo>::iterator it = _activeStops.find(lowername);
    LocInfo info;
    info._areaName = zonename;
    info._levelName = BeepLib::StripPath(levelname);
    info._trolleyName = trolleyname;
    _activeStops.insert(std::pair<const SwampString, LocInfo>(lowername, info));
}

// FUNCTION: USA 0x0012EC2D
// PROTOTYPE: PREVIEW 0x00517666 identical
// NAME: proto-pdb:default.pdb
TrolleyManager::~TrolleyManager()
{
    g_TrolleyManager = 0;
}

// FUNCTION: USA 0x0012E512
// NAME: proto-pdb:default.pdb
void TrolleyManager::Reset()
{
    _activeStops.clear();
}

// FUNCTION: USA 0x0012F05E
// PROTOTYPE: PREVIEW 0x00517A97 identical
// NAME: proto-pdb:default.pdb
TrolleyManager::TrolleyManager()
{
    g_TrolleyManager = this;
}

// FUNCTION: USA 0x0012D75C
// PROTOTYPE: PREVIEW 0x005160E8 identical
// NAME: proto-pdb:default.pdb
void TrolleyScreen::Invalidate()
{
    if (_curTrack.empty())
        g_MusicManager->EndTrack();
    else
        g_MusicManager->PlayTrack(_curTrack);
    _trolley->RemoveTreeFromScene();
    _trolley->Invalidate();
    _trolley = 0;
    _rootNode->Destroy();
    _rootNode = 0;
    _mapTexture.SetTexture("");
    // !FAKE: c1xx front end; neutral stand-in local; the iterator has no PDB local name
    for (std::vector<MapInfo>::iterator it = _locations.begin(); it != _locations.end(); ++it)
        it->_sprite.SetTexture("");
}

// FUNCTION: USA 0x0012F27D
// PROTOTYPE: PREVIEW 0x00517CB0 identical
// NAME: proto-pdb:default.pdb
// !FAKE: c1xx front end; scaffold call; retail emits the implicit ~TrolleyScreen in this unit (no matched
// function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_TrolleyScreen_dtor(TrolleyScreen* p)
{
    p->TrolleyScreen::~TrolleyScreen();
}

// FUNCTION: USA 0x0012F2C5
// PROTOTYPE: PREVIEW 0x00517CF8 identical
// NAME: proto-pdb:default.pdb
void TrolleyScreen::AddLocation(const SwampString& name, const Vector2& loc, const SwampString& spritename, bool current)
{
    if (current)
        _startLoc = _curLoc = _locations.size();
    MapInfo info;
    info._name = name;
    info._screenName = LocalizedStrings::Instance().GetGameString(name);
    info._loc = loc;
    info._sprite.SetTexture(spritename);
    info._sprite._loc = loc;
    info._sprite._alpha = 0.0f;
    info._sprite._centered = true;
    _locations.push_back(info);
}

// FUNCTION: USA 0x0012F36D
// PROTOTYPE: PREVIEW 0x00517DA0 identical
// NAME: proto-pdb:default.pdb
void TrolleyManager::Load(const BeepTDF& tdf)
{
    ReadTDF();
    _activeStops.clear();
    const BeepTDF* stops = tdf.FindBlock("Trolleys", false);
    // !FAKE: c1xx front end; neutral stand-in local; the iterator has no PDB local name
    for (std::vector<BeepTDF*>::const_iterator it = stops->GetBlocks().begin(); it != stops->GetBlocks().end(); ++it) {
        LocInfo info;
        SwampString stopName = (*it)->GetBlockName();
        SwampString levelName = (*it)->GetStringRecord("level", "");
        SwampString areaName = (*it)->GetStringRecord("area", "");
        SwampString trolleyName = (*it)->GetStringRecord("trolley", "");
        Add(stopName, levelName, areaName, trolleyName);
    }
}

// FUNCTION: USA 0x0012F595
// PROTOTYPE: PREVIEW 0x00517FC8 identical
// NAME: proto-pdb:default.pdb
void SignTrolleyMain::ActivateStop()
{
    _tagged = true;
    UnRegisterFrameTick();
    GetCritter()->StartAnimation(_animActive, true, false);
    // !FAKE: c1xx front end; stand-in local; the PDB records no local here, retail calls Instance() once for both names
    Level* p = LevelLoader::Instance().GetCurLevel();
    g_TrolleyManager->Add(_stopName, p->_levelName, p->_areaName, _trolleyName);
}

// FUNCTION: USA 0x0012F5E7
// PROTOTYPE: PREVIEW 0x0051801A identical
// NAME: proto-pdb:default.pdb
void SignTrolleyMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case 6:
        _trolley = pManager->Find(_trolleyName);
        _trolley->GetScript()->Message(this, 7, 0);
        break;
    case 7:
        _padScript = source;
        break;
    case MESSAGE_ACTIVATESTOP:
        if (!_tagged)
            ActivateStop();
        break;
    case MESSAGE_GETPADNODE:
        *(SwampSceneNode**)data = _padScript->_node;
        break;
    }
}

// FUNCTION: USA 0x0012F65C
// PROTOTYPE: PREVIEW 0x0051808F identical
// NAME: proto-pdb:default.pdb
void SignTrolleyMain::Load(const BeepTDF& tdf)
{
    CritterMain::Load(tdf);
    _tagged = tdf.GetBoolRecord("tagged", false);
    _stopName = BeepLib::MakeLower(LevelLoader::Instance().GetCurLevel()->_areaName);
    _trolleyName = tdf.GetStringRecord("trolleyname", "trolley");
    ResourceHandle<AnimationControl> ac;
    if (!_tagged) {
        RegisterFrameTick();
    } else {
        ac = GetCritter()->StartAnimation(_animActive, true, false);
        ac().SetAnimationTime(ac().GetAnimationLength());
    }
}

// FUNCTION: USA 0x00130354
// PROTOTYPE: PREVIEW 0x00518D87 identical
// NAME: proto-pdb:default.pdb
void SignTrolleyMain::FrameTick()
{
    // !FAKE: inliner; pointer locals, hand form of operator- (C0191); /O1 keeps operator- out of line, retail
    // reads Vince before the node call (match_one 68.88 with operator-)
    Vince* v1 = pManager->GetVince();
    const Vector3* v2 = &GetCritter()->GetWorldPosition();
    const Vector3* v3 = &v1->GetWorldPosition();
    Vector3 diff(v3->x - v2->x, v3->y - v2->y, v3->z - v2->z);
    if (diff.y > GetCritter()->_height * -0.5f && diff.y < GetCritter()->_height &&
        diff.x * diff.x + diff.z * diff.z < GetCritter()->_radius * 4.0f) {
        SoundManager::PlaySound("inttrolact", 0x20, _node, true, 0.0f, 0.0f);
        ActivateStop();
    }
}

// FUNCTION: USA 0x0012CDC8
// PROTOTYPE: PREVIEW 0x005157D1 identical
// NAME: proto-pdb:default.pdb
template unsigned int std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::size()const;

// FUNCTION: USA 0x0012DE0A
// PROTOTYPE: PREVIEW 0x0051679C identical
// NAME: proto-pdb:default.pdb
template TrolleyManager::MapStop * std::_Copy_opt<TrolleyManager::MapStop *,TrolleyManager::MapStop *>(TrolleyManager::MapStop *,TrolleyManager::MapStop *,TrolleyManager::MapStop *,std::_Nonscalar_ptr_iterator_tag);

// FUNCTION: USA 0x0012DE2E
// PROTOTYPE: PREVIEW 0x005167C0 identical
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >(TrolleyManager::MapStop *,TrolleyManager::MapStop *,std::allocator<TrolleyManager::MapStop> &,std::_Nonscalar_ptr_iterator_tag);

// FUNCTION: USA 0x0012DE8F
// PROTOTYPE: PREVIEW 0x00516821 identical
// NAME: proto-pdb:default.pdb
template TrolleyManager::MapStop * std::_Copy_backward_opt<TrolleyManager::MapStop *,TrolleyManager::MapStop *>(TrolleyManager::MapStop *,TrolleyManager::MapStop *,TrolleyManager::MapStop *,std::_Nonscalar_ptr_iterator_tag);

// FUNCTION: USA 0x0012E165
// PROTOTYPE: PREVIEW 0x00516AF7 identical
// NAME: proto-pdb:default.pdb
template void std::fill<TrolleyManager::MapStop *,TrolleyManager::MapStop>(TrolleyManager::MapStop *,TrolleyManager::MapStop *,TrolleyManager::MapStop const &);

// FUNCTION: USA 0x0012DEB6
// NAME: proto-pdb:default.pdb
template void std::allocator<TrolleyScreen::MapInfo>::construct(TrolleyScreen::MapInfo *,TrolleyScreen::MapInfo const &);

// FUNCTION: USA 0x0012DECA
// NAME: proto-pdb:default.pdb
template void std::allocator<TrolleyManager::MapStop>::construct(TrolleyManager::MapStop *,TrolleyManager::MapStop const &);

// FUNCTION: USA 0x0012E4FA
// NAME: proto-pdb:default.pdb
template TrolleyManager::MapStop * std::vector<TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >::_Ucopy<TrolleyManager::MapStop *>(TrolleyManager::MapStop *,TrolleyManager::MapStop *,TrolleyManager::MapStop *);

// FUNCTION: USA 0x0012DE47
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >(TrolleyScreen::MapInfo *,TrolleyScreen::MapInfo *,std::allocator<TrolleyScreen::MapInfo> &,std::_Nonscalar_ptr_iterator_tag);

// FUNCTION: USA 0x0012CDE0
// NAME: proto-pdb:default.pdb
template unsigned int std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::capacity()const;

// FUNCTION: USA 0x0012D1ED
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<Sprite,std::allocator<Sprite> >(Sprite *,Sprite *,std::allocator<Sprite> &,std::_Nonscalar_ptr_iterator_tag);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (probe rc 0)
// FUNCTION: USA 0x0012D208
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<Sprite,std::allocator<Sprite> >(Sprite *,Sprite *,std::allocator<Sprite> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (probe rc 0)
// FUNCTION: USA 0x0012E0DD
// NAME: proto-pdb:default.pdb
template TrolleyManager::MapStop * std::copy<TrolleyManager::MapStop *,TrolleyManager::MapStop *>(TrolleyManager::MapStop *,TrolleyManager::MapStop *,TrolleyManager::MapStop *);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (probe rc 0)
// FUNCTION: USA 0x0012E0F7
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >(TrolleyManager::MapStop *,TrolleyManager::MapStop *,std::allocator<TrolleyManager::MapStop> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (probe rc 0)
// FUNCTION: USA 0x0012E111
// NAME: proto-pdb:default.pdb
template void std::_Destroy_range<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >(TrolleyScreen::MapInfo *,TrolleyScreen::MapInfo *,std::allocator<TrolleyScreen::MapInfo> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (probe rc 0)
// FUNCTION: USA 0x0012E182
// NAME: proto-pdb:default.pdb
template TrolleyManager::MapStop * std::copy_backward<TrolleyManager::MapStop *,TrolleyManager::MapStop *>(TrolleyManager::MapStop *,TrolleyManager::MapStop *,TrolleyManager::MapStop *);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (probe rc 0)
// FUNCTION: USA 0x0012E293
// NAME: proto-pdb:default.pdb
template TrolleyManager::MapStop * std::_Uninitialized_copy<TrolleyManager::MapStop *,TrolleyManager::MapStop *,std::allocator<TrolleyManager::MapStop> >(TrolleyManager::MapStop *,TrolleyManager::MapStop *,TrolleyManager::MapStop *,std::allocator<TrolleyManager::MapStop> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (probe rc 0)
// FUNCTION: USA 0x0012E4A8
// NAME: proto-pdb:default.pdb
template void std::_Uninitialized_fill_n<TrolleyScreen::MapInfo *,unsigned int,TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >(TrolleyScreen::MapInfo *,unsigned int,TrolleyScreen::MapInfo const &,std::allocator<TrolleyScreen::MapInfo> &);

// !FAKE: inliner; stand-in local tmp in the instantiated body (hand form of _Ptr_cat, std template above); std::_Ptr_cat has no PDB, public or symbols name, the local keeps retail's uninitialised tag slot (probe rc 0)
// FUNCTION: USA 0x0012E4C5
// NAME: proto-pdb:default.pdb
template void std::_Uninitialized_fill_n<TrolleyManager::MapStop *,unsigned int,TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >(TrolleyManager::MapStop *,unsigned int,TrolleyManager::MapStop const &,std::allocator<TrolleyManager::MapStop> &);

// FUNCTION: USA 0x0012E61F
// NAME: proto-pdb:default.pdb
template TrolleyScreen::MapInfo * std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::_Ufill(TrolleyScreen::MapInfo *,unsigned int,TrolleyScreen::MapInfo const &);

// FUNCTION: USA 0x0012E66F
// NAME: proto-pdb:default.pdb
template TrolleyManager::MapStop * std::vector<TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >::_Ufill(TrolleyManager::MapStop *,unsigned int,TrolleyManager::MapStop const &);

// FUNCTION: USA 0x0012DABB
// NAME: proto-pdb:default.pdb
template void std::vector<Sprite,std::allocator<Sprite> >::_Tidy();

// FUNCTION: USA 0x0012E2B0
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::clear();

// FUNCTION: USA 0x0012E428
// NAME: proto-pdb:default.pdb
template void std::vector<TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >::_Tidy();

// FUNCTION: USA 0x0012E5F2
// NAME: proto-pdb:default.pdb
template void std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::_Tidy();

// FUNCTION: USA 0x0012E644
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Tidy();

// FUNCTION: USA 0x0012E5B8
// NAME: proto-pdb:default.pdb
template std::vector<TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >::iterator std::vector<TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >::erase(std::vector<TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >::iterator,std::vector<TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >::iterator);

#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1): the call to _Insert_n 0x0012E691 has no retail name (needs a pin)
// FUNCTION: USA 0x0012EBA9
// NAME: proto-pdb:default.pdb
template std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::iterator std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::insert(std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::iterator,TrolleyScreen::MapInfo const &);
#endif

#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (masked 0); gate pin_rows I10: its call relocates through insert 0x0012EBA9, a site-corr pin row (claim waits on insert, which waits on an _Insert_n 0x0012E691 pin)
// FUNCTION: USA 0x0012EFDE
// NAME: proto-pdb:default.pdb
template void std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::push_back(TrolleyScreen::MapInfo const &);
#endif

// FUNCTION: USA 0x0012D2A7
// NAME: proto-pdb:default.pdb
template std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::iterator std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::find(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &);

// FUNCTION: USA 0x0012E455
// NAME: proto-pdb:default.pdb
template std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::iterator std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::erase(std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::iterator,std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::iterator);

#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1): +0x1 mov eax,__ehhandler$ funclet 0x001533F2 has no retail name (needs a pin; C4530 off by the file pragma)
// FUNCTION: USA 0x0012D04E
// NAME: proto-pdb:default.pdb
template std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node * std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Buynode();
#endif

#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1): +0x1 mov eax,__ehhandler$ funclet 0x00153410 has no retail name (needs a pin; C4530 off by the file pragma)
// FUNCTION: USA 0x0012E06F
// NAME: proto-pdb:default.pdb
template std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node * std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Buynode(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node *,std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node *,std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,LocInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> >,0> >::_Node *,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,LocInfo> const &,char);
#endif

#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1): +0x1 mov eax,__ehhandler$ funclet 0x0015341A has no retail name (needs a pin; C4530 off by the file pragma)
// FUNCTION: USA 0x0012E19C
// NAME: proto-pdb:default.pdb
template void std::_Uninit_fill_n<TrolleyScreen::MapInfo *,unsigned int,TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >(TrolleyScreen::MapInfo *,unsigned int,TrolleyScreen::MapInfo const &,std::allocator<TrolleyScreen::MapInfo> &,std::_Nonscalar_ptr_iterator_tag);
#endif

#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1): +0x1 mov eax,__ehhandler$ funclet 0x00153424 has no retail name (needs a pin; C4530 off by the file pragma)
// FUNCTION: USA 0x0012E20C
// NAME: proto-pdb:default.pdb
template void std::_Uninit_fill_n<TrolleyManager::MapStop *,unsigned int,TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >(TrolleyManager::MapStop *,unsigned int,TrolleyManager::MapStop const &,std::allocator<TrolleyManager::MapStop> &,std::_Nonscalar_ptr_iterator_tag);
#endif

#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1): +0x1 mov eax,__ehhandler$ funclet 0x00153406 has no retail name (needs a pin; C4530 off by the file pragma)
// FUNCTION: USA 0x0012DF56
// NAME: proto-pdb:default.pdb
template TrolleyManager::MapStop * std::_Uninit_copy<TrolleyManager::MapStop *,TrolleyManager::MapStop *,std::allocator<TrolleyManager::MapStop> >(TrolleyManager::MapStop *,TrolleyManager::MapStop *,TrolleyManager::MapStop *,std::allocator<TrolleyManager::MapStop> &,std::_Nonscalar_ptr_iterator_tag);
#endif

#ifdef NON_MATCHING
// best: match_one objdiff 94.64286, bytes REFUSED extent 0x96 != listed 0xA3 (9.3 T8.c2, tracked): the call left as a
// comment (as below), 94.64 since its commit 3a6729c69 (rebuilt there); 100.0 was the placeholder-call draft
// was best (before 9.3 T8.c2): match_one objdiff 100.0, bytes provisional (masked 3) with the call written to a placeholder member (the provenance lint refuses a placeholder name at a VA with no function start, so the draft leaves the call as a comment): +0x1C call 0x000E82D5 (HUDUI member, one bool, no retail name), literals "notrolleys" 0x001F8408 and "intswitch" 0x001F83FC unnamed (needs pins)
// FUNCTION: USA 0x0012D503
// NAME: proto-pdb:default.pdb
void SignTrolleyMain::Activate()
{
    if (g_TrolleyManager->GetActiveStopCount() <= 1) {
        // retail calls a HUDUI member at 0x000E82D5 here (ecx HUDUI::_self, one bool false, ret 4): no retail name, not in the proto PDB (needs a pin)
        HUDUI::Instance().SetQuickMessage(LocalizedStrings::Instance().GetGameString("notrolleys"), 0);
    } else {
        _trolley->GetScript()->Message(this, MESSAGE_ACTIVATESTOP, 0);
        SoundManager::PlaySound("intswitch", 0x20, _node, true, 0.0f, 0.0f);
    }
}
#endif

#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (masked 0); gate pin_rows I10 would fail: +0x3A call ??0TrolleyScreen 0x0012EC47 is a site-corr pin (needs that pin raised)
// FUNCTION: USA 0x0012F771
// NAME: proto-pdb:default.pdb
void TrolleyManager::StartTrolleyMap()
{
    if (_mapStops.empty())
        ReadTDF();
    _screen = new("scripts\\common\\SignTrolley.cpp", 267) TrolleyScreen;
    _screen->SetOption(2, false, false);
    HUDUI::Instance().SetOverrideUI(_screen);
    g_swamp->GetInput().PauseGame();
    HUDUI::Instance()._letterboxEnabled = false;
    // !FAKE: c1xx front end; neutral stand-in local; the iterator has no PDB local name
    for (std::vector<MapStop>::iterator it = _mapStops.begin(); it != _mapStops.end(); ++it) {
        std::map<SwampString, LocInfo>::iterator ait = _activeStops.find(BeepLib::MakeLower(it->_name));
        if (ait != _activeStops.end()) {
            Level* level = LevelLoader::Instance().GetCurLevel();
            SwampString levelname = BeepLib::StripPath(level->_levelName);
            SwampString areaname = level->_areaName;
            bool b = _stricmp(levelname.c_str(), ait->second._levelName.c_str()) == 0 && _stricmp(areaname.c_str(), ait->second._areaName.c_str()) == 0;
            _screen->AddLocation(it->_name, it->_screenLoc, it->_spriteName, b);
        }
    }
}
#endif

class TrolleyMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_CALLTROLLEY = 0x14,
        MESSAGE_READYTOROLL = 0x15,
        MESSAGE_DROPOFFVINCE = 0x16,
        MESSAGE_DROPPEDOFF = 0x17
    };
};
extern "C" unsigned int __cdecl wcstombs(char*, const unsigned short*, unsigned int); // NAME: proto-pdb:default.pdb
// FUNCTION: USA 0x0012F8E8
// NAME: proto-pdb:default.pdb
void TrolleyManager::SetTrolleyStop(const SwampString& stopname)
{
    std::map<SwampString, LocInfo>::iterator ait = _activeStops.find(BeepLib::MakeLower(stopname));
    LocInfo info = ait->second;
    // !FAKE: c1xx front end; stand-in local; the PDB records no local here, retail reads pManager->_vinceCache once into edi for both branches (probe without it: first diff +0x16, a reload per branch; with it bytes equal)
    Vince* p = pManager->GetVince();
    SwampString fulllevel = "d:\\levels\\" + info._levelName;
    // !FAKE: inliner; hand form of operator==; std::operator==(const string&, const string&) has no PDB, public or symbols name (provenance untagged); no before/after recorded
    // Stands in for: if (fulllevel == LevelLoader::Instance().GetCurLevel()->_levelName && info._areaName == LevelLoader::Instance().GetCurLevel()->_areaName) { (VC 7.1 xstring)
    if (fulllevel.compare(LevelLoader::Instance().GetCurLevel()->_levelName) == 0 && info._areaName.compare(LevelLoader::Instance().GetCurLevel()->_areaName) == 0) {
        p->SetOption(2, true, false);
        pManager->Find(info._trolleyName)->GetScript()->Message(0, TrolleyMain::MESSAGE_DROPOFFVINCE, 0);
    } else {
        p->SetTargetLocation(info._trolleyName, true);
        LevelLoader::Instance().RequestArea(fulllevel, info._areaName, true, g_swamp->GetInput().GetGameTime(), false);
        char SX_levelName[256];
        char SX_areaName[256];
        wcstombs(SX_levelName, LocalizedStrings::Instance().GetGameString(info._levelName), 255);
        wcstombs(SX_areaName, LocalizedStrings::Instance().GetGameString(info._areaName), 255);
    }
    HUDUI::Instance().SetOverrideUI(0);
    _screen->Invalidate();
    _screen = 0;
    g_swamp->GetInput().ResumeGame();
}

#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 5): +0x1A3 call push_back<MapStop> 0x0012F01E unnamed; literals "d:\trolleymap.tdf" 0x001F84FC, "Stops" 0x001F84F4, "%f %f" 0x001EC2FC, "sprite" 0x001F84E0 unnamed (needs pins)
void ReadErrorHalt(); // NAME: proto-pdb:default.pdb
extern "C" int __cdecl sscanf(const char*, const char*, ...); // NAME: proto-pdb:default.pdb
// FUNCTION: USA 0x0012F07B
// NAME: proto-pdb:default.pdb
void TrolleyManager::ReadTDF()
{
    _mapStops.erase(_mapStops.begin(), _mapStops.end());
    BeepTDF stringfile("d:\\trolleymap.tdf");
    if (!stringfile.IsValid()) {
        ReadErrorHalt();
    } else {
        const BeepTDF* stops = stringfile.FindBlock("Stops", false);
        // !FAKE: c1xx front end; neutral stand-in local; the iterator has no PDB local name
        for (std::vector<BeepTDF*>::const_iterator it = stops->GetBlocks().begin(); it != stops->GetBlocks().end(); ++it) {
            SwampString stopName = (*it)->GetBlockName();
            SwampString locstr = (*it)->GetStringRecord("location", "");
            Vector2 loc;
            sscanf(locstr.c_str(), "%f %f", &loc.u, &loc.v);
            MapStop newstop;
            newstop._name = stopName;
            newstop._screenLoc = loc;
            newstop._spriteName = (*it)->GetStringRecord("sprite", "");
            _mapStops.push_back(newstop);
        }
    }
}
#endif

#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1): +0x1 mov eax,__ehhandler$ funclet 0x00153438 has no retail name (needs a pin; bytes equal to the catch label); measured with _Xlen declared __declspec(noreturn), removed (no before/after recorded); 9.3 T8.c2: without it 99.4709,
// extent 0x20E != 0x209; restored by `_Xlen(), __assume(0);` in _Insert_n (C0268): 100.0, provisional (masked 1), tracked run
// FUNCTION: USA 0x0012E8D5
// NAME: proto-pdb:default.pdb
template void std::vector<TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >::_Insert_n(std::vector<TrolleyManager::MapStop,std::allocator<TrolleyManager::MapStop> >::iterator,unsigned int,TrolleyManager::MapStop const &);
#endif

#ifdef NON_MATCHING
// best: probe (va_dis obj at 0x0012E691) bytes equal to the catch label, masked 3: own name unpinned (retail-only), funclet 0x0015342E and _Ucopy<MapInfo> 0x0012E4E2 unnamed (needs pins)
// T16: retail 0x0012E691 (unnamed, _Insert_n<MapInfo> by the probe); no FUNCTION line until a pin names it
template void std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::_Insert_n(std::vector<TrolleyScreen::MapInfo,std::allocator<TrolleyScreen::MapInfo> >::iterator,unsigned int,TrolleyScreen::MapInfo const &);
#endif

#ifdef NON_MATCHING
// best: probe (va_dis obj at 0x0012D814) bytes equal, masked 3: own name (boundary_0012D814 = TrolleyScreen::Render, proto 0x005161A0 +0x0), __real@42960000 0x001ED798, __real@41700000 0x001CBB8C, "aselect" 0x001F8460 unpinned; CXBFont::GetTextExtent 0x000FFD8C and DrawText 0x000FFE41 are site-corr pins
// FUNCTION: USA 0x0012D814
// NAME: proto-pdb:default.pdb
void TrolleyScreen::Render(const Matrix& m) const
{
    g_swamp->GetRenderer().ClearScreen(0, true, true, true);
    _mapTexture.Render();
    // !FAKE: c1xx front end; neutral stand-in local; the iterator has no PDB local name
    for (std::vector<MapInfo>::const_iterator it = _locations.begin(); it != _locations.end(); ++it)
        (*it)._sprite.Render();
    SwampCamera* oldcam = g_swamp->SetCamera((SwampCamera*)&_cam);
    RootNode* oldroot = g_swamp->GetScene().SetCurrentTree(_rootNode);
    g_swamp->GetScene().RenderScene();
    g_swamp->SetCamera(oldcam);
    g_swamp->GetScene().SetCurrentTree(oldroot);
    int textx;
    int texty;
    float fh;
    float fw;
    if (_curLoc > -1) {
        MapInfo info = _locations[_curLoc];
        SwampWString s = info._screenName;
        _font->GetTextExtent(s.c_str(), &fw, &fh, 0);
        textx = (int)((g_swamp->GetRenderer()._screenSafeWidth - fw) * 0.5f + g_swamp->GetRenderer()._screenSafeWidthMargin);
        _font->DrawText((float)textx, 75.0f, 0xFFFFFFFF, s.c_str(), 0, 0.0f);
    }
    texty = (int)(_mapSize.v + _mapY + 15.0f);
    SwampWString s = LocalizedStrings::Instance().GetGameString("aselect");
    _font->GetTextExtent(s.c_str(), &fw, &fh, 0);
    textx = (int)((g_swamp->GetRenderer()._screenWidth - fw) * 0.5f);
    _font->DrawText((float)textx, (float)texty, 0xFFFFFFFF, s.c_str(), 0, 0.0f);
    texty += fh;
    s = LocalizedStrings::Instance().GetGameString("bgoback");
    _font->DrawText((float)textx, (float)texty, 0xFFFFFFFF, s.c_str(), 0, 0.0f);
    g_swamp->SetCamera(oldcam);
}
#endif

#ifdef NON_MATCHING
// best: probe (va_dis obj at 0x0012EC47, T9.c4) ours 0x38D vs retail 0x397, instruction match 0.985 (268 of 270/274), first diff +0x5F: retail inlines Matrix() for _inverseView (push Vector4 ctor, 4, 0x10, this+0x278, call ??_H: 5 insns + call) where our cl keeps ??0Matrix out of line (inlining decision; __forceinline barred, D117); + one order-only store (_font after the "maplong" push). _Buy(0) and FullInverse now equal (VC 7.1 vector(), hand form). Callee pin site-corr (needs-pin). ??_GTrolleyScreen 0x0012F261 byte-equal with it compiled
// was: same size 0x385, instruction match 0.91, first diff +0x18 (T9.c3)
class RootNode;
// FUNCTION: USA 0x0012EC47
// NAME: proto-pdb:default.pdb
TrolleyScreen::TrolleyScreen() : _startLoc(-1), _curLoc(-1), _trolleyMoving(false), _firstFrame(true)
{
    _cam.SetWorldPosition(Vector3(0.0f, 0.0f, 0.0f));
    _cam.SetFacing(Vector3(0.0f, 0.0f, 1.0f));
    _cam.SetFOV(1.0f);
    Matrix vm = _cam.GetViewMatrix();
    // !FAKE: inliner; hand form of Matrix::FullInverse (retail inlines it: two rep movsd around FullInvert); neutral local v1
    // Stands in for: _inverseView = vm.FullInverse();
    Matrix v1 = vm;
    v1.FullInvert();
    _inverseView = v1;
    _rootNode = g_swamp->GetScene().CreateNewTree();
    _font = GetFontManager().Load("pausecounters");
    // !FAKE: c2 register choice; const-ref alias v2; keeps &_mapTexture in esi across SetTexture and the two fild (retail)
    // Stands in for: _mapTexture.SetTexture("maplong"); _mapSize = Vector2((float)_mapTexture._w, (float)_mapTexture._h);
    Sprite& v2 = _mapTexture;
    v2.SetTexture("maplong");
    _mapSize = Vector2((float)v2._w, (float)v2._h);
    _mapY = (g_swamp->GetRenderer()._screenHeight - _mapSize.v) * 0.5f;
    _trolley = new("scripts\\common\\SignTrolley.cpp", 405) GatorNode(g_swamp->GetModelManager().Load("trolley_base"));
    _trolley->SetLocation(Vector3(0.0f, 0.0f, 0.0f));
    _trolley->SetRotation(Quaternion(Vector3(0.0f, 1.0f, 0.0f), 1.5707964f));
    _trolley->StartAnimation(g_swamp->GetAnimationManager()->Load("trolley_boarding"), true, false);
    _trolley->SetOption(0x200, true, true);
    _trolley->SetOption(0x1000, true, true);
    _trolley->SetOption(2, false, false);
    _trolley->_edgeGlow = true;
    _trolley->SetEdgeGlowParams(_trolley->_model, Vector3(1.0f, 1.0f, 0.0f), 0.025f, 0.025f, 0.0f);
    _trolley->SetScale(0.2f);
    _rootNode->AddChild(_trolley);
    _curTrack = g_MusicManager->_playSong;
    g_MusicManager->PlayTrack("trolley");
}
#endif

#ifdef NON_MATCHING
// best: probe (va_dis obj at 0x0012FA69, T9.c4) ours 0x8E0 vs retail 0x8EB, instruction match 0.821 (684 vs 687), first diff +0x5: frame 0x110 vs 0x104 (one extra 12-byte slot shifts the locals below 0x3C, ~60 insns differ by ebp offset only); rest: x87 operand forms in the two nearest-stop loops (n.v * -1 folded to fsub), the trolley-move temp stores, the final loop's &_alpha induction pointer. Masked: data 0x00222F84/88/8C and function-static 0x00239BC0/C4 + guard 0x00239BC8 unnamed (needs pins)
// Unnamed retail data 0x00222F84/88/8C (0.005f, 0.005f, 3.0f; no PDB public, no symbols.txt name): referenced by a neutral
// stand-in name until a pin names it (D78)
extern const Vector3 data_00222F84;
// FUNCTION: USA 0x0012FA69
// NAME: proto-pdb:default.pdb
void TrolleyScreen::Update()
{
    if (!g_swamp->GetInput().IsPadPresent(0))
        HUDUI::Instance().DisplayMissingControllerMessageThisFrame();
    if (_curLoc == -1)
        return;
    SwampCamera* oldcam = g_swamp->SetCamera(&_cam);
    RootNode* oldroot = g_swamp->GetScene().SetCurrentTree(_rootNode);
    g_swamp->GetScene().UpdateScene();
    g_swamp->SetCamera(oldcam);
    g_swamp->GetScene().SetCurrentTree(oldroot);
    const SwampGamePad* pad = g_swamp->GetInput().GetPad(0);
    // function-static 0x00239BC0/C4, guard bit 0x00239BC8: no PDB name (neutral v1)
    static Vector2 v1(0.0f, 0.0f);
    Vector2 newstick = pad->GetLeftStick();
    float elapsed = g_swamp->GetInput().GetElapsedRealTime();
    MapInfo info = _locations[_curLoc];
    int screenw = g_swamp->GetRenderer()._screenSafeWidth;
    // !FAKE: c2 x87 temps; neutral locals v5, v6; the float clamps live on the x87 stack in retail (no PDB slot)
    float v5 = info._loc.u - screenw * 0.5f;
    if (0.0f > v5)
        v5 = 0.0f;
    _destX = g_swamp->GetRenderer()._screenSafeWidthMargin - v5;
    if (_destX + _mapSize.u < g_swamp->GetRenderer()._screenSafeWidthMargin + g_swamp->GetRenderer()._screenSafeWidth)
        _destX = screenw - _mapSize.u;
    float v6 = elapsed * 3.0f;
    if (1.0f < v6)
        v6 = 1.0f;
    v5 = _mapTexture._loc.u + (_destX - _mapTexture._loc.u) * v6;
    if (_firstFrame)
        v5 = _destX;
    // Sprite::SetLocation(int, int) is PDB-recorded; retail converts both ints (right to left) before the two fild
    _mapTexture.SetLocation((int)v5, (int)_mapY);
    Vector3 newloc((info._loc.u + _destX - 30.0f - screenw * 0.5f) * data_00222F84.y, -((info._loc.v - _mapSize.v * 0.5f) * data_00222F84.x), data_00222F84.z);
    if (_firstFrame) {
        _firstFrame = false;
        _trolley->SetLocation(newloc);
    }
    Vector3 diff = newloc - _trolley->GetLocation();
    float dot = diff.y * diff.y + diff.z * diff.z + diff.x * diff.x;
    if (FastReciprocalSquareRoot(dot) * dot < 0.05f)
        _trolleyMoving = false;
    else
        _trolleyMoving = true;
    v6 = elapsed * 5.0f;
    if (1.0f < v6)
        v6 = 1.0f;
    // free Vector3 operator* / operator+ have no PDB record (as operator- above): hand forms of the move step
    _trolley->SetLocation(diff * v6 + _trolley->GetLocation());
    if (pad->WasButtonPressed(8)) {
        SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
        SoundManager::PlaySound("inttroldep", 0, 0, false, 0.0f, 0.0f);
        SwampString stopname = _locations[_curLoc]._name;
        g_TrolleyManager->SetTrolleyStop(stopname);
    } else if (pad->WasButtonPressed(9)) {
        SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
        SoundManager::PlaySound("inttroldep", 0, 0, false, 0.0f, 0.0f);
        SwampString stopname = _locations[_startLoc]._name;
        g_TrolleyManager->SetTrolleyStop(stopname);
    } else if (!_trolleyMoving) {
        if (pad->WasButtonPressed(1) || (newstick.v < -0.5f && v1.v > -0.5f)) {
            SoundManager::PlaySound("inttrolcur", 0, 0, false, 0.0f, 0.0f);
            int v7 = _curLoc;
            Vector2 curloc = _locations[_curLoc]._loc;
            float bestdist = 3.4028235e38f;
            for (int i = 0; i < _locations.size(); i++) {
                if (i != _curLoc) {
                    Vector2 diff(_locations[i]._loc.u - curloc.u, _locations[i]._loc.v - curloc.v);
                    // !FAKE: c2 operand; pointer local v8 to the call (C0191); retail reads the returned Vector2 through eax
                    const Vector2* v8 = &Normalize(diff);
                    // !FAKE: hand-inline; stand-in local v3 for the direction (retail keeps fmul by its components; a literal -1.0f folds to fsub)
                    Vector2 v3(0.0f, 1.0f);
                    float dot = v8->u * v3.u + v8->v * v3.v - 1.0f;
                    // !FAKE: inliner; hand-inline of Vector2::Length, neutral local v2; retail inlines FastReciprocalSquareRoot(l) * l
                    float v2 = diff.u * diff.u + diff.v * diff.v;
                    v2 = FastReciprocalSquareRoot(v2) * v2;
                    if (fabs(dot) < 0.2f && v2 < bestdist) {
                        v7 = i;
                        bestdist = v2;
                    }
                }
            }
            _curLoc = v7;
        } else if (pad->WasButtonPressed(0) || (newstick.v > 0.5f && v1.v < 0.5f)) {
            SoundManager::PlaySound("inttrolcur", 0, 0, false, 0.0f, 0.0f);
            int v7 = _curLoc;
            Vector2 curloc = _locations[_curLoc]._loc;
            float bestdist = 3.4028235e38f;
            for (int i = 0; i < _locations.size(); i++) {
                if (i != _curLoc) {
                    Vector2 diff(_locations[i]._loc.u - curloc.u, _locations[i]._loc.v - curloc.v);
                    // !FAKE: c2 operand; pointer local v8 to the call (C0191); retail reads the returned Vector2 through eax
                    const Vector2* v8 = &Normalize(diff);
                    // !FAKE: hand-inline; stand-in local v3 for the direction (retail keeps fmul by its components; a literal -1.0f folds to fsub)
                    Vector2 v3(0.0f, -1.0f);
                    float dot = v8->u * v3.u + v8->v * v3.v - 1.0f;
                    // !FAKE: inliner; hand-inline of Vector2::Length, neutral local v2; retail inlines FastReciprocalSquareRoot(l) * l
                    float v2 = diff.u * diff.u + diff.v * diff.v;
                    v2 = FastReciprocalSquareRoot(v2) * v2;
                    if (fabs(dot) < 0.2f && v2 < bestdist) {
                        v7 = i;
                        bestdist = v2;
                    }
                }
            }
            _curLoc = v7;
        } else if (pad->WasButtonPressed(3) || (newstick.u > 0.5f && v1.u < 0.5f)) {
            SoundManager::PlaySound("inttrolcur", 0, 0, false, 0.0f, 0.0f);
            if (++_curLoc == _locations.size())
                _curLoc = 0;
        } else if (pad->WasButtonPressed(2) || (newstick.u < -0.5f && v1.u > -0.5f)) {
            SoundManager::PlaySound("inttrolcur", 0, 0, false, 0.0f, 0.0f);
            if (--_curLoc < 0)
                _curLoc = _locations.size() - 1;
        }
    }
    v1 = newstick;
    Vector2 mapxy = _mapTexture._loc;
    int i = 0;
    for (std::vector<MapInfo>::iterator it = _locations.begin(); it != _locations.end(); ++it, ++i) {
        it->_sprite._loc = Vector2(mapxy.u + it->_loc.u, mapxy.v + it->_loc.v);
        if (i == _curLoc) {
            // !FAKE: c2 x87 temp; neutral local v4; one store of the clamped alpha (retail)
            float v4 = elapsed + it->_sprite._alpha;
            if (v4 > 1.0f)
                v4 = 1.0f;
            it->_sprite._alpha = v4;
        } else {
            float v4 = it->_sprite._alpha - elapsed;
            if (v4 < 0.0f)
                v4 = 0.0f;
            it->_sprite._alpha = v4;
        }
    }
}
#endif

// FUNCTION: USA 0x0012F559
// NAME: proto-pdb:default.pdb
SignTrolleyMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SignTrolleyMain", creationFunc);
}
