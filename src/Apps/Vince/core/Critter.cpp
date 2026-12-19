// !FAKE: c2 intrinsics; file-scope pragma; retail inlines fpatan/fcos/fsin/fsqrt in Critter::GetVelocityToTarget
// and calls __CIacos in Critter::GetAngleDiff under /O1 /Oy (C0181); the CRT functions declared first so the pragma
// precedes <math.h>'s float inlines
extern "C" double __cdecl acos(double);
extern "C" double __cdecl atan(double);
extern "C" double __cdecl cos(double);
extern "C" double __cdecl sin(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(acos, atan, cos, sin, sqrt)
#include <math.h>
#include "../../../include/decomp.h"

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
    unsigned int find(const basic_string& _Right, unsigned int _Off = 0) const;
    int compare(const basic_string& _Right) const;
    const E* c_str() const { return _Myptr(); }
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
        T* _Myptr;
    };
    class iterator : public const_iterator {
    public:
        iterator(T* _Ptr) : const_iterator(_Ptr) {}
        T& operator*() const { return *this->_Myptr; }
        T* operator->() const { return (&**this); }
        iterator& operator++() { ++this->_Myptr; return *this; }
    };
    vector() { _Myfirst = 0; _Mylast = 0; _Myend = 0; }
    iterator begin() { return iterator(_Myfirst); }
    const_iterator begin() const { return const_iterator(_Myfirst); }
    iterator end() { return iterator(_Mylast); }
    const_iterator end() const { return const_iterator(_Mylast); }
    unsigned int size() const { return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst); }
    ~vector() { _Tidy(); }
    void push_back(const T& _Val);
    iterator erase(iterator _First, iterator _Last);
    void clear() { erase(begin(), end()); }

protected:
    void _Tidy();

private:
    char _Alval;                       // 0x00
    T* _Myfirst;                       // 0x04
    T* _Mylast;                        // 0x08
    T* _Myend;                         // 0x0C
};
template <class T1, class T2> struct pair {
    pair(const T1& _Val1, const T2& _Val2) : first(_Val1), second(_Val2) {}
    T1 first;                          // 0x00
    T2 second;
};
template <class E, class T, class A>
bool operator<(const basic_string<E, T, A>& _Left, const basic_string<E, T, A>& _Right);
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
template <class T> class allocator { // VC 7.1 xmemory, the members the _Tree rows use
public:
    typedef T* pointer;
    typedef unsigned int size_type;
    template <class U> struct rebind {
        typedef allocator<U> other;
    };
    void deallocate(pointer _Ptr, size_type) { operator delete(_Ptr); }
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
        value_type& operator*() const { return (_Myval(this->_Ptr)); }
        value_type* operator->() const { return (&**this); }
        iterator& operator++()
        {
            ++(*(const_iterator*)this);
            return (*this);
        }
        iterator& operator--()
        {
            --(*(const_iterator*)this);
            return (*this);
        }
    };

    typedef pair<iterator, bool> _Pairib;

    _Tree() { _Init(); }
    _Tree(const _Tree& _Right);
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
    // VC 7.1 body visible, still called out of line (fold alias 0x000EEA2C); with only the declaration cl kept
    // GetDamageInfo's attackType temp in [ebp+0x10] instead of reusing [ebp+0xc] (C0222, C0244; T12.c27)
    iterator find(const key_type& _Keyval)
    {
        iterator _Where = lower_bound(_Keyval);
        return (_Where == end() || this->comp(_Keyval, _Key(_Where._Mynode())) ? end() : _Where);
    }
    iterator lower_bound(const key_type& _Keyval) { return (iterator(_Lbound(_Keyval))); }
    iterator insert(iterator _Where, const value_type& _Val)
    {
        iterator _Next;

        if (size() == 0)
            return (_Insert(true, _Myhead, _Val));
        else if (this->_Multi) {
            if (_Where == begin()) {
                if (!this->comp(_Key(_Where._Mynode()), this->_Kfn(_Val)))
                    return (_Insert(true, _Where._Mynode(), _Val));
            } else if (_Where == end()) {
                if (!this->comp(this->_Kfn(_Val), _Key(_Rmost())))
                    return (_Insert(false, _Rmost(), _Val));
            } else if (!this->comp(_Key(_Where._Mynode()), this->_Kfn(_Val))
                       && !this->comp(this->_Kfn(_Val), _Key((--(_Next = _Where))._Mynode()))) {
                if (_Isnil(_Right(_Next._Mynode())))
                    return (_Insert(false, _Next._Mynode(), _Val));
                else
                    return (_Insert(true, _Where._Mynode(), _Val));
            } else if (!this->comp(this->_Kfn(_Val), _Key(_Where._Mynode()))
                       && (++(_Next = _Where) == end() || !this->comp(_Key(_Next._Mynode()), this->_Kfn(_Val)))) {
                if (_Isnil(_Right(_Where._Mynode())))
                    return (_Insert(false, _Where._Mynode(), _Val));
                else
                    return (_Insert(true, _Next._Mynode(), _Val));
            }
        } else {
            if (_Where == begin()) {
                if (this->comp(this->_Kfn(_Val), _Key(_Where._Mynode())))
                    return (_Insert(true, _Where._Mynode(), _Val));
            } else if (_Where == end()) {
                if (this->comp(_Key(_Rmost()), this->_Kfn(_Val)))
                    return (_Insert(false, _Rmost(), _Val));
            } else if (this->comp(this->_Kfn(_Val), _Key(_Where._Mynode()))
                       && this->comp(_Key((--(_Next = _Where))._Mynode()), this->_Kfn(_Val))) {
                if (_Isnil(_Right(_Next._Mynode())))
                    return (_Insert(false, _Next._Mynode(), _Val));
                else
                    return (_Insert(true, _Where._Mynode(), _Val));
            } else if (this->comp(_Key(_Where._Mynode()), this->_Kfn(_Val))
                       && (++(_Next = _Where) == end() || this->comp(this->_Kfn(_Val), _Key(_Next._Mynode())))) {
                if (_Isnil(_Right(_Where._Mynode())))
                    return (_Insert(false, _Where._Mynode(), _Val));
                else
                    return (_Insert(true, _Next._Mynode(), _Val));
            }
        }

        return (insert(_Val).first);
    }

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

    iterator erase(iterator _Where);

protected:
    void _Copy(const _Tree& _Right)
    {
        _Root() = _Copy(_Right._Root(), _Myhead);
        _Mysize = _Right.size();
        if (!_Isnil(_Root())) {
            _Lmost() = _Min(_Root());
            _Rmost() = _Max(_Root());
        } else
            _Lmost() = _Myhead, _Rmost() = _Myhead;
    }

    _Nodeptr _Copy(_Nodeptr _Rootnode, _Nodeptr _Wherenode);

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

    _Nodeptr _Buynode();
    _Nodeptr _Buynode(_Nodeptr _Larg, _Nodeptr _Parg, _Nodeptr _Rarg, const value_type& _Val, char _Carg);
    void _Tidy();

    _Nodeptr _Myhead;                  // 0x04
    size_type _Mysize;                 // 0x08
};
template <class K, class T, class Pr = less<K>, class A = allocator<pair<const K, T> > >
class map : public _Tree<_Tmap_traits<K, T, Pr, A, false> > {
public:
    typedef _Tree<_Tmap_traits<K, T, Pr, A, false> > _Mybase;
    typedef K key_type;
    typedef T mapped_type;
    typedef typename _Mybase::value_type value_type;
    typedef typename _Mybase::iterator iterator;

    mapped_type& operator[](const key_type& _Keyval)
    {
        iterator _Where = this->lower_bound(_Keyval);
        if (_Where == this->end() || this->comp(_Keyval, this->_Key(_Where._Mynode())))
            _Where = this->insert(_Where, value_type(_Keyval, mapped_type()));
        return ((*_Where).second);
    }
};
template <class T, class A> class list { // NAME: proto-pdb:default.pdb
    struct _Node {
        _Node* _Next;                  // 0x00
        _Node* _Prev;                  // 0x04
        T _Myval;                      // 0x08
    };
public:
    class iterator { // NAME: proto-pdb:default.pdb
    public:
        iterator(_Node* _Pnode) : _Ptr(_Pnode) {}
        T& operator*() const { return _Ptr->_Myval; }
        iterator& operator++() { _Ptr = _Ptr->_Next; return *this; }
        bool operator!=(const iterator& _Right) const { return _Ptr != _Right._Ptr; }
        _Node* _Ptr;
    };
    iterator begin() { return iterator(_Myhead->_Next); }
    iterator end() { return iterator(_Myhead); }

    char field_0[0x4];                 // 0x00
    _Node* _Myhead;                    // 0x04
    unsigned int _Mysize;              // 0x08
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08

    void Normalize();
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

#ifdef NON_MATCHING // D78: no PDB record for these operators; only the guarded CollidedWith draft uses them
// !FAKE: inliner; hand forms of the inlined Vector3 free operators; retail CollidedWith shows them (no PDB record), no before/after recorded
inline Vector3 operator-(const Vector3& v) { return Vector3(-v.x, -v.y, -v.z); }
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Vector3 operator*(const Vector3& v, float f) { return Vector3(v.x * f, v.y * f, v.z * f); }
#endif

struct Vector4 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Vector4, 0x10);

struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion(float x, float y, float z, float _w) : v(x, y, z), w(_w) {}

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

class DumbBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { _RefCount++; }
    void SubRef() { _RefCount--; }

    unsigned int _RefCount;            // 0x00
};
DECOMP_SIZE_ASSERT(DumbBase, 0x4);

template <class T> class Ptr { // NAME: proto-pdb:default.pdb
public:
    Ptr() : _Object(0) {}
    Ptr(const Ptr<T>& p) : _Object(p._Object)
    {
        if (_Object)
            _Object->AddRef();
    }
    ~Ptr()
    {
        if (_Object)
            _Object->SubRef();
    }
    Ptr<T>& operator=(const Ptr<T>& p);
    T* operator->() const { return _Object; }

    T* _Object;                        // 0x00
};

class BSPQueryResultObject : public DumbBase { // NAME: proto-pdb:default.pdb
public:
    const Vector4& ImpactPlane() const { return _plane; }

    char field_4[0x10 - 0x4];          // 0x04
    Vector4 _plane;                    // 0x10
};

class CollisionResultObject : public BSPQueryResultObject { // NAME: proto-pdb:default.pdb
};

// FUNCTION: USA 0x000ED080
// PROTOTYPE: PREVIEW 0x004D8383 identical
// NAME: proto-pdb:default.pdb
class SwampCollide { // NAME: proto-pdb:default.pdb
public:
    static Ptr<CollisionResultObject> GetNewResult();
};

class CritterCollision { // NAME: proto-pdb:default.pdb
private:
    CritterCollision();

public:
    Ptr<CollisionResultObject> _wall;  // 0x00
    Ptr<CollisionResultObject> _floor; // 0x04
};
DECOMP_SIZE_ASSERT(CritterCollision, 0x8);

// FUNCTION: USA 0x000ED1B3
// PROTOTYPE: PREVIEW 0x004D8474 identical
// NAME: proto-pdb:default.pdb
CritterCollision::CritterCollision()
{
    _wall = SwampCollide::GetNewResult();
    _floor = SwampCollide::GetNewResult();
}

struct AABox;                          // NAME: proto-pdb:default.pdb
struct Quaternion;                     // NAME: proto-pdb:default.pdb

class SwampScript; // NAME: proto-pdb:default.pdb
struct Matrix;     // NAME: proto-pdb:default.pdb
class BeepTDF;     // NAME: proto-pdb:default.pdb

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
    const SwampString& GetName() const { return _Name; }
    Vector3 GetFacing() const;
    Vector3 GetWorldFacing() const;
    const Quaternion& SetRotation(const Quaternion&);
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        Invalid = 0x1,
        DontDraw = 0x2
    };
    unsigned int GetZone() const;
    SwampScript* GetScript() const;
    void InvalidateAllSubScripts();
    void SetOption(unsigned int option, bool value, bool recursive);
    bool GetRenderingOption(unsigned int option) const { return (_RenderingOptions & option) != 0; }
    bool IsValid() const { return !GetRenderingOption(Invalid); }
    bool IsVisible() const { return !GetRenderingOption(DontDraw); }

    enum SwampSceneNodeTypes { // NAME: proto-pdb:default.pdb
        Sound = 0x8
    };
    int GetType() const { return _Type; }

    int _Type;                         // 0x04
    SwampString _Name;                 // 0x08
    SwampSceneNode* _Parent;           // 0x24
    std::list<SwampSceneNode*, std::allocator<SwampSceneNode*> > _Children; // 0x28
    char field_34[0x88 - 0x34];        // 0x34
    unsigned int _RenderingOptions;    // 0x88
    char field_8C[0xA4 - 0x8C];        // 0x8C
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
    void SetPaused(bool p) { _paused = p; }

    char field_24[0x30 - 0x24];        // 0x24
    bool _paused;                      // 0x30
    char field_31[0x68 - 0x31];        // 0x31
};
DECOMP_SIZE_ASSERT(AnimationControl, 0x68);

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle& h);
    bool IsValid() const { return _Resource != 0; }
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

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C

    char field_A4[0xAC - 0xA4];        // 0xA4
};
DECOMP_SIZE_ASSERT(CollidableNode, 0xAC);

class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const;
    float GetHeight() const { return _height; }
    float GetRadius() const { return _radius; }

    float _height;                     // 0xAC
    float _radius;                     // 0xB0
};
DECOMP_SIZE_ASSERT(CollidableCylinder, 0xB4);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};
class ModelResource;                   // NAME: proto-pdb:default.pdb

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    virtual void Update();
    virtual Vector3 GetWorldPosition() const;
    virtual void SetWorldPosition(const Vector3&);
    virtual void Invalidate();
    virtual void UpdateAnimation(unsigned int);
    virtual void Render(const Matrix&) const;
    virtual ~GatorNode();
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    ResourceHandle<AnimationControl>& StartSecondaryAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    bool IsMovingPlatform() const { return _movingPlatform; }
    ResourceHandle<AnimationControl> GetCurrentAnimation() const { return _currentAnim; }
    ResourceHandle<AnimationControl> GetSecondaryAnimation() const { return _secondaryAnim; }

    bool HasCollisionBSP() const { return _hasCollisionBSP; }

    char field_B4[0xBE - 0xB4];        // 0xB4
    bool _hasCollisionBSP;             // 0xBE
    char field_BF[0xC0 - 0xBF];        // 0xBF
    bool _movingPlatform;              // 0xC0
    char field_C1[0x140 - 0xC1];       // 0xC1
    ResourceHandle<AnimationControl> _currentAnim; // 0x140
    ResourceHandle<AnimationControl> _secondaryAnim; // 0x144
    char field_148[0x1A0 - 0x148];     // 0x148
    Vector3 _platformPosLast;          // 0x1A0
    char field_1AC[0x200 - 0x1AC];     // 0x1AC
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

class RegionManager { // NAME: proto-pdb:default.pdb
public:
    void CheckForRegionCrossings(SwampSceneNode* node, const Vector3& start, const Vector3& end, bool testEndOnly) const;
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetElapsedTime() const { return _elapsed; }
    float GetGameTime() const { return _gameTimePublic; }

    float _elapsed;                    // 0x00
    char field_4[0x8 - 0x4];           // 0x04
    float _gameTimePublic;             // 0x08
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }
    RegionManager& GetRegionManager() const { return *_regionManager; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0x30 - 0x8];          // 0x08
    RegionManager* _regionManager;     // 0x30
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

enum CritterType { // NAME: proto-pdb:default.pdb
    CRITTER_TYPE_NONE = 0x0,
    CRITTER_TYPE_ITEM = 0x1,
    CRITTER_TYPE_ENEMY = 0x2,
    CRITTER_TYPE_STATIC = 0x4,
    CRITTER_TYPE_CARRIEDOBJECT = 0x8,
    CRITTER_TYPE_DUST = 0x10,
    CRITTER_TYPE_FRIEND = 0x20,
    CRITTER_TYPE_HEAVY_OBJECT = 0x40
};

// Retail layout (C0147): _deathTemporary 0x252 -> 0x260, _dead 0x253 -> 0x261, _CritterType 0x258 -> 0x268.
class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~Critter();
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode* jorgeNode, const Vector3&) const;
    virtual bool DoesJorgeRepelMe(const SwampSceneNode* jorgeNode, bool bHorizontal) const;
    virtual void Load(const BeepTDF&);                             // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40
    virtual void ReturnToHome();                                   // vtable+0x44
    CritterCollision MoveMyFatAss(float, unsigned int);
    void CheckRegions();
    virtual void Update();
    void StopSounds();
    Vector3 GetVelocityToTarget(const Vector3& start, const Vector3& target, float gravity, float lobfactor);
    float GetAngleDiff(const Vector3& dest);
    void MakeDead(bool);
    bool IsDead() const { return _dead; }
    void SetHomePosition(const Vector3& p) { _homePosition = p; }
    void SetHomeRotation(const Quaternion& p) { _homeRotation = p; }
    bool GetPauseDuringWhammy() const { return _pauseDuringWhammy; }

    float _MaxSpeed;                   // 0x200
    float _CurSpeed;                   // 0x204
    float _stunTimer;                  // 0x208
    Vector3 _Velocity;                 // 0x20C
    SwampString _species;              // 0x218
    Vector3 _homePosition;             // 0x234
    Quaternion _homeRotation;          // 0x240
    char field_250[0x260 - 0x250];     // 0x250
    bool _deathTemporary;              // 0x260 proto 0x252
    bool _dead;                        // 0x261 proto 0x253
    char field_262[0x264 - 0x262];     // 0x262
    float _wallThreshold;              // 0x264 proto 0x254
    CritterType _CritterType;          // 0x268 proto 0x258
    char field_26C[0x288 - 0x26C];     // 0x26C
    ResourceHandle<AnimationResource> _defaultIdleAnim; // 0x288 proto 0x278
    SwampString _baseName;             // 0x28C proto 0x27C
    SwampString _instanceName;         // 0x2A8 proto 0x298
    char field_2C4[0x2C5 - 0x2C4];     // 0x2C4
    bool _pauseDuringWhammy;           // 0x2C5 proto 0x2B5
    bool _nonRandomIdle;               // 0x2C6 proto 0x2B6
};

// FUNCTION: USA 0x000ECE3A
// PROTOTYPE: PREVIEW 0x004D8134 identical
// NAME: proto-pdb:default.pdb
void Critter::Stun(float time)
{
    _stunTimer = time;
}

float FastReciprocalSquareRoot(float); // NAME: proto-pdb:default.pdb
Vector3 Normalize(const Vector3&);     // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x000ECF71
// PROTOTYPE: PREVIEW 0x004D8274 identical
// NAME: proto-pdb:default.pdb
Vector3 Critter::GetVelocityToTarget(const Vector3& start, const Vector3& target, float gravity, float lobfactor)
{
    Vector3 flat_delta;
    float velocity;
    float cos_angle;
    float sin_angle;
    // !FAKE: c2 block layout; inner block; delta's scope ends before Normalize so its return temp packs into delta's slot
    // (frame 0x24 -> 0x18, match_one 92.15 -> 92.17)
    {
        Vector3 delta;
        delta.x = target.x - start.x;
        delta.y = target.y - start.y;
        delta.z = target.z - start.z;
        flat_delta.x = delta.x;
        flat_delta.y = 0.0f;
        flat_delta.z = delta.z;
        // !FAKE: c2 register allocation; stand-in x87 local; retail squares x before z (92.17 -> 92.36)
        float v3 = flat_delta.x * flat_delta.x;
        float v4 = v3 + flat_delta.z * flat_delta.z; // !FAKE: c2 register allocation; neutral stand-in name (squared length)
        float distance = v4 * FastReciprocalSquareRoot(v4);
        float angle = distance != 0.0f ? (float)atan(delta.y / distance) : 1.5707964f;
        angle += (1.5707963267948966 - angle) * lobfactor;
        cos_angle = (float)cos(angle);
        sin_angle = (float)sin(angle);
        velocity = distance * distance * gravity * -0.5f / ((cos_angle * delta.y - sin_angle * distance) * cos_angle);
        if (velocity < 0.0f)
            return delta;
    }
    velocity = (float)sqrt(velocity);
    {
        // !FAKE: c2 register allocation; pointer stand-in to the return temp; retail reads it through eax (92.36 -> 95.51)
        const Vector3* v0 = &Normalize(flat_delta);
        // !FAKE: inliner; ref-bound temporary; keeps cos*x on x87 to the shared tail pop (95.51 -> 100.0)
        const Vector3& v2 = Vector3(cos_angle * v0->x, sin_angle, cos_angle * v0->z);
        return Vector3(v2.x * velocity, velocity * v2.y, v2.z * velocity);
    }
}

// FUNCTION: USA 0x000ED09F
// PROTOTYPE: PREVIEW 0x004D83A2 identical
// NAME: proto-pdb:default.pdb
void Critter::CheckRegions()
{
    Vector3 pos = GetWorldPosition();
    g_swamp->GetRegionManager().CheckForRegionCrossings(this, pos, pos, true);
}

// FUNCTION: USA 0x000ED0CB
// PROTOTYPE: PREVIEW 0x004D83CE identical
// NAME: proto-pdb:default.pdb
void Critter::Update()
{
    GatorNode::Update();
    if (_stunTimer != 0.0f) {
        _stunTimer -= g_swamp->GetInput().GetElapsedTime();
        if (_stunTimer < 0.0f)
            _stunTimer = 0.0f;
    }
}

// FUNCTION: USA 0x000ED200
// PROTOTYPE: PREVIEW 0x004D84C1 identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 96.36, bytes mismatch +0x54 (dot terms: retail z,x,y with fld diff.x; cl gives z,y,x for all 48 term/operand orders and groupings, T7.c1 probes) and tail (retail fild; fmul st(1); fstp st(1), ours fimul)
float Critter::GetAngleDiff(const Vector3& dest)
{
    Vector3 mypos = GetWorldPosition();
    Vector3 diff;
    diff.x = dest.x - mypos.x;
    diff.z = dest.z - mypos.z;
    diff.y = 0.0f;
    diff.Normalize();
    Vector3 facing = GetWorldFacing();
    facing.y = 0.0f;
    facing.Normalize();
    float dot = diff.x * facing.x + diff.y * facing.y + diff.z * facing.z;
    if (dot < -1.0f)
        dot = -1.0f;
    else if (dot > 1.0f)
        dot = 1.0f;
    Vector3 cross(facing.y * diff.z - facing.z * diff.y, facing.z * diff.x - facing.x * diff.z, facing.x * diff.y - facing.y * diff.x);
    dot = acos(dot);
    return (cross.y > 0.0f ? -1 : 1) * dot;
}
#endif

// FUNCTION: USA 0x000ED891
// PROTOTYPE: PREVIEW 0x004D8B52 identical
// NAME: proto-pdb:default.pdb
void Critter::StopSounds()
{
    for (std::list<SwampSceneNode*, std::allocator<SwampSceneNode*> >::iterator it = _Children.begin(); it != _Children.end(); ++it) {
        if ((*it)->GetType() == Sound)
            (*it)->Invalidate();
    }
}

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    struct Record { // NAME: proto-pdb:default.pdb
        SwampString name;              // 0x00
        SwampString stringdata;        // 0x1C
        int intdata;                   // 0x38
        double floatdata;              // 0x40
        bool booldata;                 // 0x48
    };
    const Record* FindRecord(const SwampString&, bool) const;
    double GetFloatRecord(const SwampString& id, double def) const;
    bool GetBoolRecord(const SwampString&, bool) const;
};
DECOMP_SIZE_ASSERT(BeepTDF::Record, 0x50);

extern "C" int __cdecl sscanf(const char*, const char*, ...); // NAME: proto-pdb:default.pdb

const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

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
    void UnRegisterFrameTick();
    void RemoveTimerEvents();
    void ClearQueuedMessages();
    void SetSleeping(bool sleep) { _sleeping = sleep; }

protected:
    SwampScript(SwampSceneNode* node);

public:
    char field_4[0x20 - 0x4];          // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x2D - 0x24];        // 0x24
    bool _sleeping;                    // 0x2D
    char field_2E[0x4C - 0x2E];        // 0x2E
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

// FUNCTION: USA 0x000EDC3B
// PROTOTYPE: PREVIEW 0x004D8EE8 identical
// NAME: proto-pdb:default.pdb
class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    enum WanderModes { // NAME: proto-pdb:default.pdb
        WANDER_NONE = 0x0,
        WANDER_PATROL = 0x1,
        WANDER_CHASE = 0x2,
        WANDER_GOTO = 0x3
    };
    CritterMain(SwampSceneNode* node);
    Critter* GetCritter() { return (Critter*)_node; }
    CritterCollision MoveMe(float gravity);
    virtual void Message(SwampScript*, int, void*);
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();

protected:
    virtual void SetState(int);                                    // vtable+0x6C

public:
    int _state;                        // 0x4C
    Vector3 _wanderPatrolCenter;       // 0x50
    float _wanderPatrolRadius;         // 0x5C
    float _wanderLeashRadius;          // 0x60
    float _wanderLeashMargin;          // 0x64
    int _wanderMode;                   // 0x68
    Vector3 _wanderDir;                // 0x6C
    Vector3 _wanderDest;               // 0x78
    SwampString _wanderChaseTarget;    // 0x84
    float _wanderSpeed;                // 0xA0
    float _wanderTurnRate;             // 0xA4
    bool _wanderAvoidLedges;           // 0xA8
    bool _wanderTurnAdjusting;         // 0xA9
    float _wanderLeashRadiusOverride;  // 0xAC
    float _wanderPatrolRadiusOverride; // 0xB0
    float _wanderLostTimeStart;        // 0xB4
    float _chaseRangeOverride;         // 0xB8
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

// FUNCTION: USA 0x000EDBA5
// PROTOTYPE: PREVIEW 0x004D8E52 identical
// NAME: proto-pdb:default.pdb
CritterMain::CritterMain(SwampSceneNode* node)
    : SwampScript(node), _state(-1), _wanderPatrolCenter(0.0f, 0.0f, 0.0f), _wanderPatrolRadius(0.0f),
      _wanderLeashRadius(0.0f), _wanderLeashMargin(1.0f), _wanderMode(0), _wanderDir(0.0f, 0.0f, 0.0f),
      _wanderSpeed(1.0f), _wanderTurnRate(1.0f), _wanderAvoidLedges(true), _wanderTurnAdjusting(false),
      _wanderLeashRadiusOverride(0.0f), _wanderPatrolRadiusOverride(0.0f), _wanderLostTimeStart(0.0f),
      _chaseRangeOverride(0.0f)
{
}

// FUNCTION: USA 0x000EE88E
// PROTOTYPE: PREVIEW 0x004D9AF7 identical
// NAME: proto-pdb:default.pdb
CritterCollision CritterMain::MoveMe(float gravity)
{
    return GetCritter()->MoveMyFatAss(gravity, 0);
}

// FUNCTION: USA 0x000EEACE
// PROTOTYPE: PREVIEW 0x004D9D37 near-identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 99.69, bytes mismatch +0x145: the two home copies set lea edi (member) before lea esi (loc/rot); retail sets esi first (the moving-platform copy matches edi first)
// T11.c7: 5 forms (SetHomePosition/SetHomeRotation PDB setters, direct assign, Vector3 temp) leave this order
// T11.c1 (7.1): 10 free probes (braces, p != 0, assignment in the if, block-scoped record pointer, c_str local, const-ref and
// pointer stand-ins, this->setter) leave edi first in both home copies
void Critter::Load(const BeepTDF& tdf)
{
    Vector3 loc(0.0f, 0.0f, 0.0f);
    Quaternion rot(0.0f, 0.0f, 0.0f, 1.0f);
    // !FAKE: provenance; neutral stand-in local p; the PDB records only this, tdf, loc and rot (record pointer in esi)
    const BeepTDF::Record* p = tdf.FindRecord("Location", true);
    if (p) {
        sscanf(p->stringdata.c_str(), "%f %f %f", &loc.x, &loc.y, &loc.z);
        SetWorldPosition(loc);
    }
    p = tdf.FindRecord("Rotation", true);
    if (p) {
        sscanf(p->stringdata.c_str(), "%f %f %f %f", &rot.v.x, &rot.v.y, &rot.v.z, &rot.w);
        SetRotation(rot);
    }
    p = tdf.FindRecord("homePosition", true);
    if (p)
        sscanf(p->stringdata.c_str(), "%f %f %f", &loc.x, &loc.y, &loc.z);
    SetHomePosition(loc);
    p = tdf.FindRecord("homeRotation", true);
    if (p)
        sscanf(p->stringdata.c_str(), "%f %f %f %f", &rot.v.x, &rot.v.y, &rot.v.z, &rot.w);
    SetHomeRotation(rot);
    _movingPlatform = tdf.GetBoolRecord("MovingPlatform", false);
    if (_movingPlatform)
        _platformPosLast = loc;
    _nonRandomIdle = tdf.GetBoolRecord("NonRandomIdle", false);
}
#endif

// FUNCTION: USA 0x000EEF82
// PROTOTYPE: PREVIEW 0x004DA1EB identical
// NAME: proto-pdb:default.pdb
void CritterMain::Load(const BeepTDF& tdf)
{
    _wanderLeashRadiusOverride = tdf.GetFloatRecord("Leash", 0.0);
    if (_wanderLeashRadiusOverride != 0.0f)
        _wanderLeashRadius = _wanderLeashRadiusOverride;
    _wanderPatrolRadiusOverride = tdf.GetFloatRecord("PatrolRadius", 0.0);
    if (_wanderPatrolRadiusOverride != 0.0f)
        _wanderPatrolRadius = _wanderPatrolRadiusOverride;
    SwampScript::Load(tdf);
}

// FUNCTION: USA 0x000EF03A
// PROTOTYPE: PREVIEW 0x004DA2A3 identical
// NAME: proto-pdb:default.pdb
SwampString CritterMain::Save()
{
    SwampString s;
    if (_wanderPatrolRadiusOverride > 0.0f)
        s += format("\t\tPatrolRadius = %g;\n", _wanderPatrolRadiusOverride);
    if (_wanderLeashRadiusOverride > 0.0f)
        s += format("\t\tLeash = %g;\n", _wanderLeashRadiusOverride);
    s += SwampScript::Save();
    return s;
}

inline void* operator new(unsigned int, void* p) { return p; }

// !FAKE: c1xx front end; scaffold call; retail emits the implicit CritterCollision copy ctor in this unit (no matched
// function odr-uses it); this placement new odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_CritterCollision_copy(void* p, const CritterCollision& v)
{
    new (p) CritterCollision(v);
}

namespace BeepLib { // NAME: proto-pdb:default.pdb
SwampString MakeLower(const SwampString&);
}

struct DamageInfo { // NAME: proto-pdb:default.pdb
    int damage;                        // 0x00
    float knockBackMin;                // 0x04
    float knockBackMax;                // 0x08
    int beadsSmall;                    // 0x0C
    int beadsMed;                      // 0x10
    int beadsLarge;                    // 0x14
    int motes;                         // 0x18
};
DECOMP_SIZE_ASSERT(DamageInfo, 0x1C);

class Vince; // NAME: proto-pdb:default.pdb

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    typedef std::map<SwampString, Critter*> NameMap; // NAME: proto-pdb:default.pdb

    CritterManager();
    ~CritterManager();
    void Remove(const SwampString& s);
    void RemoveMatching(const SwampString& s);
    void DestroyAll();
    int GetStartHealth(const SwampString& critterType);
    void Apply(void (*f)(Critter*, void*), void* data);
    void NotifyAllCritters(SwampScript* from, unsigned int message, void* data);
    void NotifyMatchingCritters(const char* match, SwampScript* from, unsigned int message, void* data);
    void InvalidateMatching(const char* s, unsigned int zone);
    DamageInfo GetDamageInfo(const SwampString& critterType, const SwampString& attackType);
    Critter* Find(const SwampString& s);
    Critter* Add(const SwampString& s, Critter* p);
    void SetSleepMatching(const SwampString& s, bool sleep, unsigned int zone);
    void ActivateMatching(const SwampString& s, unsigned int zone);
    void FindAllMatching(std::vector<Critter*>& v, const SwampString& s, unsigned int zone);
    void FindNearestCritters(const Vector3& point, float radius, std::vector<Critter*>& returnlist);

    NameMap _Critters;                // 0x00
    bool _disableScripts;              // 0x0C
    std::map<SwampString, int> _startHealth; // 0x10
    std::map<SwampString, std::map<SwampString, DamageInfo> > _damageTable; // 0x1C
    Vince* _vinceCache;                // 0x28
};
DECOMP_SIZE_ASSERT(CritterManager, 0x2C);

// !FAKE: c1xx front end; fold-VA alias body (C0233 Fix 1, C0270): retail calls erase out of line at the fold
// 0x00011B38 (row: Init.cpp _Tree<string,void*>::erase); this unit's Critter* alias is emitted pick-any (inline)
// with the VC 7.1 <xtree> body verbatim (_THROW expanded) so relink merges it into the row (5.2 T13.c1)
template <> inline std::_Tree<std::_Tmap_traits<SwampString, Critter*, std::less<SwampString>, std::allocator<std::pair<const SwampString, Critter*> >, false> >::iterator std::_Tree<std::_Tmap_traits<SwampString, Critter*, std::less<SwampString>, std::allocator<std::pair<const SwampString, Critter*> >, false> >::erase(iterator _Where)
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

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

// Retail layout (C0147): Vince _vehicleName 0x518 -> 0x548.
class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_2C8[0x548 - 0x2C8];     // 0x2C8
    SwampString _vehicleName;          // 0x548 proto 0x518
};

// FUNCTION: USA 0x000ECF47
// PROTOTYPE: PREVIEW 0x004D824A near-identical
// NAME: proto-pdb:default.pdb
bool Critter::DoesJorgeRepelMe(const SwampSceneNode* jorgeNode, bool bHorizontal) const
{
    if (((const Critter*)jorgeNode)->_CritterType & CRITTER_TYPE_DUST)
        return false;
    if (jorgeNode == pManager->_vinceCache && (_CritterType & (CRITTER_TYPE_ENEMY | CRITTER_TYPE_FRIEND)))
        return false;
    return true;
}

// FUNCTION: USA 0x000ED7EA
// PROTOTYPE: PREVIEW 0x004D8AAB near-identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 99.92, bytes mismatch +0x55: v1-true exit of the first if jumps to the second if's body (cl/dl both threaded), retail re-tests at its start
// T15.c6: 31 probe forms (nested ifs, !(v2||v1), else-if chain, bool v5 = v2||v1, decl order, v1 via if, positive test) leave this jump or worse
bool Critter::CanJorgeCollideWithMe(const SwampSceneNode* jorgeNode, const Vector3& delta) const
{
    // !FAKE: provenance; neutral stand-in locals; the PDB records only this, jorgeNode and delta (edi, dl, cl)
    Vince* v0 = pManager->_vinceCache;
    bool v1 = _CritterType == CRITTER_TYPE_DUST && v0->_vehicleName.compare(jorgeNode->GetName()) == 0;
    bool v2 = jorgeNode == v0;
    if (delta.y != 0.0f && !v2 && !v1)
        return false;
    if ((v2 || v1) && _CritterType == CRITTER_TYPE_DUST)
        return true;
    bool v3 = (_CritterType & (CRITTER_TYPE_ENEMY | CRITTER_TYPE_STATIC | CRITTER_TYPE_FRIEND)) != 0;
    bool v4 = v2 && _CritterType == CRITTER_TYPE_CARRIEDOBJECT;
    return v3 && !v4 && !(((const Critter*)jorgeNode)->_CritterType & (CRITTER_TYPE_CARRIEDOBJECT | CRITTER_TYPE_HEAVY_OBJECT));
}
#endif

// FUNCTION: USA 0x000ED493
// PROTOTYPE: PREVIEW 0x004D8754 near-identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 99.97, bytes mismatch +0x129: reflected dir lands in vel's dead slot [ebp-0x18], retail reuses normal's [ebp-0xc] (stack packing)
// T11.c7: 14 probe forms (dir/vel declaration forms, normal reused (+0x28 B), dot term/symbol mixes) leave this slot
// T11.c1 (7.1): PDB locals vel -0x18, normal -0xc, dir -0xc (shares normal's slot); 27 free probes (vel/normal at outer scope, dir block/paren/
// assign, pointer locals to normal/vel/dir, member-store and named-return operator bodies) leave dir in vel's slot or worsen
void CritterMain::CollidedWith(CollisionType type, SwampSceneNode* critterHit, const Ptr<CollisionResultObject>& cr)
{
    if ((_wanderMode == WANDER_PATROL || _wanderMode == WANDER_CHASE) && pManager->_vinceCache != critterHit) {
        if (type == HorizontalCollision || cr->ImpactPlane().y < cos(GetCritter()->_wallThreshold)) {
            // !FAKE: cast-temporary; the plane's xyz read as a Vector3; retail copies 3 dwords (movsd x3) from _plane
            Vector3 normal = (const Vector3&)cr->ImpactPlane();
            if (normal.x == 0.0f && normal.z == 0.0f)
                normal = -GetCritter()->GetFacing();
            normal.y = 0.0f;
            normal.Normalize();
            Vector3 vel = GetCritter()->_Velocity;
            if (vel.y * normal.y + vel.z * normal.z + vel.x * normal.x < 0.0f) {
                // !FAKE: stand-in-local reference; v0 aliases _wanderDir, retail reads it through edi (direct member: [ebx+0x70]); partial sum sets retail's y, z, x term order (C0341; one expression: y, x, z)
                const Vector3& v0 = _wanderDir;
                float dot = normal.y * v0.y + normal.z * v0.z;
                dot += normal.x * v0.x;
                if (dot < 0.0f) {
                    Vector3 dir = v0 - normal * 2.0f * dot;
                    dir.y = 0.0f;
                    dir.Normalize();
                    _wanderDir = dir;
                    _wanderTurnAdjusting = true;
                    if (_wanderLostTimeStart == 0.0f && (!critterHit || ((GatorNode*)critterHit)->HasCollisionBSP()) &&
                        _wanderMode == WANDER_CHASE && dot < -0.7f)
                        _wanderLostTimeStart = g_swamp->GetInput().GetGameTime();
                }
            }
        }
    }
}
#endif

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_WHAMMY_START = 0x9,
    MESSAGE_WHAMMY_FINISH = 0xA,
    MESSAGE_ENEMY_KILLED = 0xB
};

// FUNCTION: USA 0x000ED8FF
// PROTOTYPE: PREVIEW 0x004D8BC0 near-identical
// NAME: proto-pdb:default.pdb
void CritterMain::Message(SwampScript* source, int message, void* data)
{
    if (GetCritter()->IsMovingPlatform() || GetCritter()->GetPauseDuringWhammy()) {
        switch (message) {
        case MESSAGE_WHAMMY_START: {
            _sleeping = true;
            ResourceHandle<AnimationControl> ach = GetCritter()->GetCurrentAnimation();
            if (ach.IsValid())
                ach().SetPaused(true);
            ach = GetCritter()->GetSecondaryAnimation();
            if (ach.IsValid())
                ach().SetPaused(true);
            break;
        }
        case MESSAGE_WHAMMY_FINISH: {
            _sleeping = false;
            ResourceHandle<AnimationControl> ach = GetCritter()->GetCurrentAnimation();
            if (ach.IsValid())
                ach().SetPaused(false);
            ach = GetCritter()->GetSecondaryAnimation();
            if (ach.IsValid())
                ach().SetPaused(false);
            break;
        }
        }
    }
}

// FUNCTION: USA 0x000ED9D1
// PROTOTYPE: PREVIEW 0x004D8C92 near-identical
// NAME: proto-pdb:default.pdb
void CritterManager::Apply(void (*f)(Critter*, void*), void* data)
{
    for (NameMap::iterator it = _Critters.begin(); it != _Critters.end(); ++it) {
        if ((*it).second->IsValid() && !(*it).second->IsDead())
            f((*it).second, data);
    }
}

// FUNCTION: USA 0x000EE7CB
// PROTOTYPE: PREVIEW 0x004D9A34 near-identical
// NAME: proto-pdb:default.pdb
void Critter::MakeDead(bool killedbyvince)
{
    if (_CritterType == CRITTER_TYPE_ENEMY && killedbyvince)
        pManager->_vinceCache->GetScript()->Message(0, MESSAGE_ENEMY_KILLED, 0);
    _dead = true;
    if (_deathTemporary) {
        InvalidateAllSubScripts();
        GetScript()->UnRegisterFrameTick();
        GetScript()->RemoveTimerEvents();
        GetScript()->ClearQueuedMessages();
        StartAnimation(ResourceHandle<AnimationResource>(), false, false);
        StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
        ReturnToHome();
        SetOption(DontDraw, true, false);
    } else
        Invalidate();
}

// FUNCTION: USA 0x000EE8AB
// PROTOTYPE: PREVIEW 0x004D9B14 near-identical
// NAME: proto-pdb:default.pdb
void CritterManager::SetSleepMatching(const SwampString& s, bool sleep, unsigned int zone)
{
    SwampString lookup = BeepLib::MakeLower(s);
    NameMap::iterator next;
    // !FAKE: c2 register allocation; neutral stand-in local; the PDB records only next, retail walks the current node in esi
    for (NameMap::iterator v0 = _Critters.begin(); v0 != _Critters.end(); v0 = next) {
        next = v0;
        ++next;
        // !FAKE: c2 register allocation; neutral stand-in local; the PDB records no local for the critter (esi)
        Critter* v1 = (*v0).second;
        if (v1->IsValid() && v1->GetName().find(lookup) == 0 && !v1->IsDead()) {
            if (zone == 0 || v1->GetZone() == zone)
                v1->GetScript()->SetSleeping(sleep);
        }
    }
}

// FUNCTION: USA 0x000EE938
// PROTOTYPE: PREVIEW 0x004D9BA1 near-identical
// NAME: proto-pdb:default.pdb
void CritterManager::ActivateMatching(const SwampString& s, unsigned int zone)
{
    SwampString lookup = BeepLib::MakeLower(s);
    NameMap::iterator next;
    // !FAKE: c2 register allocation; neutral stand-in local; the PDB records only next, retail walks the current node in esi
    for (NameMap::iterator v0 = _Critters.begin(); v0 != _Critters.end(); v0 = next) {
        next = v0;
        ++next;
        // !FAKE: c2 register allocation; neutral stand-in local; the PDB records no local for the critter (esi)
        Critter* v1 = (*v0).second;
        if (v1->IsValid() && v1->GetName().find(lookup) == 0 && !v1->IsDead()) {
            if (zone == 0 || v1->GetZone() == zone) {
                // !FAKE: provenance; neutral stand-in local; the PDB records only lookup and next, retail calls GetScript once
                SwampScript* p = v1->GetScript();
                if (p) {
                    p->SetSleeping(false);
                    p->Activate();
                }
            }
        }
    }
}

// FUNCTION: USA 0x000F0E50
// NAME: proto-pdb:default.pdb
Critter* CritterManager::Add(const SwampString& s, Critter* p)
{
    SwampString lookup = BeepLib::MakeLower(s);
    _Critters.insert(NameMap::value_type(lookup, p));
    return p;
}

// FUNCTION: USA 0x000F0EA9
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: probe differs only in frame slots: retail keeps next in the dead s slot [ebp+0xC] and pcritter at [ebp-4]
// (PDB bprel 0xC / -0x4); every form tried swaps them (12 probes: declaration order and scope, while/for, pcritter
// before ++next, a const-ref binding); C0345 free probes only, ledger 0
// T11.c1 lever P2: match_one 100 with the VC 7.1 push_back/insert/_Insert_n/_Ufill bodies visible; wall: those COMDATs then emit (EH: relink refusal; no EH: .text digest fail)
void CritterManager::FindAllMatching(std::vector<Critter*>& v, const SwampString& s, unsigned int zone)
{
    SwampString lookup = BeepLib::MakeLower(s);
    NameMap::iterator next;
    // !FAKE: c2 register allocation; neutral stand-in local; the PDB records only next, retail walks the current node in esi
    for (NameMap::iterator v0 = _Critters.begin(); v0 != _Critters.end(); v0 = next) {
        next = v0;
        ++next;
        Critter* pcritter = (*v0).second;
        if (pcritter->IsValid() && pcritter->GetName().find(lookup) == 0 && !pcritter->IsDead()) {
            if (zone == 0 || pcritter->GetZone() == zone)
                v.push_back(pcritter);
        }
    }
}
#endif

// FUNCTION: USA 0x000F0F38
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one 90.69, first diff +0x5; x87 sequence equal, differs only in register choice: retail keeps point in
// ebx, returnlist in edi, this then pcritter in esi (this spilled to [ebp-8], pcritter homed in point's slot +8, PDB
// bprel 0x8); ours keeps this in ebx and pcritter in memory only; 17 probes (declaration order and scope, if/continue
// nesting, member vs getter, compare forms) leave it; same wall as FindAllMatching above
// T11.c1 lever P2 (7.1): match_one 100.0, bytes match with the visible push_back chain; held by the chain-COMDAT wall noted above
void CritterManager::FindNearestCritters(const Vector3& point, float radius, std::vector<Critter*>& returnlist)
{
    returnlist.erase(returnlist.begin(), returnlist.end());
    for (NameMap::iterator it = _Critters.begin(); it != _Critters.end(); ++it) {
        Critter* pcritter = (*it).second;
        if (pcritter->IsValid() && pcritter->IsVisible() && !pcritter->IsDead()) {
            // !FAKE: c2 register allocation; pointer stand-in to the return temp; retail reads it through eax
            const Vector3* v0 = &pcritter->GetWorldPosition();
            Vector3 diff(point.x - v0->x, point.y - v0->y, point.z - v0->z);
            if (diff.y > -radius && diff.y < (radius > pcritter->GetHeight() ? radius : pcritter->GetHeight())) {
                // !FAKE: c2 register allocation; neutral stand-in local; the PDB records no local for the squared xz length
                float v1 = diff.x * diff.x + diff.z * diff.z;
                // !FAKE: c2 register allocation; neutral stand-in local; the PDB records no local for the xz distance
                float v2 = v1 * FastReciprocalSquareRoot(v1);
                if (v2 <= radius + pcritter->GetRadius())
                    returnlist.push_back(pcritter);
            }
        }
    }
}
#endif

// FUNCTION: USA 0x000EE9CF
// PROTOTYPE: PREVIEW 0x004D9C38 near-identical
// NAME: proto-pdb:default.pdb
void CritterManager::NotifyAllCritters(SwampScript* from, unsigned int message, void* data)
{
    for (NameMap::iterator it = _Critters.begin(); it != _Critters.end(); ++it) {
        if ((*it).second && (*it).second->IsValid() && !(*it).second->IsDead()) {
            // !FAKE: provenance; neutral stand-in local; the PDB records only it, retail calls GetScript once
            SwampScript* p = (*it).second->GetScript();
            if (p)
                p->Message(from, message, data);
        }
    }
}

// FUNCTION: USA 0x000EF120
// PROTOTYPE: PREVIEW 0x004DA389 identical
// NAME: proto-pdb:default.pdb
void CritterManager::InvalidateMatching(const char* s, unsigned int zone)
{
    SwampString lookup = BeepLib::MakeLower(s);
    NameMap::iterator next;
    // !FAKE: c2 register allocation; neutral stand-in local; the PDB records only next, retail walks the current node in esi
    for (NameMap::iterator v0 = _Critters.begin(); v0 != _Critters.end(); v0 = next) {
        next = v0;
        ++next;
        // !FAKE: c2 register allocation; neutral stand-in local; the PDB records no local for the critter (esi)
        Critter* v1 = (*v0).second;
        if (v1->IsValid() && v1->GetName().find(lookup) == 0) {
            if (zone == 0 || v1->GetZone() == zone)
                v1->Invalidate();
        }
    }
}

// FUNCTION: USA 0x000EF1B7
// PROTOTYPE: PREVIEW 0x004DA420 near-identical
// NAME: proto-pdb:default.pdb
Critter* CritterManager::Find(const SwampString& s)
{
    SwampString lookup = BeepLib::MakeLower(s);
    NameMap::iterator it = _Critters.find(lookup);
    if (it != _Critters.end() && (*it).second && !(*it).second->IsDead())
        return (*it).second;
    return 0;
}

// FUNCTION: USA 0x000EF31C
// PROTOTYPE: PREVIEW 0x004DA585 near-identical
// NAME: proto-pdb:default.pdb
void CritterManager::NotifyMatchingCritters(const char* match, SwampScript* from, unsigned int message, void* data)
{
    SwampString lookup = BeepLib::MakeLower(match);
    for (NameMap::iterator it = _Critters.begin(); it != _Critters.end(); ++it) {
        // !FAKE: c2 register allocation; neutral stand-in local; the PDB records no local for the critter (esi)
        Critter* v0 = (*it).second;
        if (v0 && v0->IsValid() && v0->GetName().find(lookup) == 0 && !v0->IsDead()) {
            // !FAKE: provenance; neutral stand-in local; the PDB records only lookup and it, retail calls GetScript once
            SwampScript* p = v0->GetScript();
            if (p)
                p->Message(from, message, data);
        }
    }
}

// FUNCTION: USA 0x000EF3C2
// PROTOTYPE: PREVIEW 0x004DA62B identical
// NAME: proto-pdb:default.pdb
int CritterManager::GetStartHealth(const SwampString& critterType)
{
    std::map<SwampString, int>::iterator c = _startHealth.find(BeepLib::MakeLower(critterType));
    if (_startHealth.end() != c)
        return (*c).second;
    return 1;
}

// FUNCTION: USA 0x000EF407
// PROTOTYPE: PREVIEW 0x004DA670 identical
// NAME: proto-pdb:default.pdb
DamageInfo CritterManager::GetDamageInfo(const SwampString& critterType, const SwampString& attackType)
{
    // !FAKE: c2 register allocation; neutral stand-in local; the PDB records only c and a, retail keeps the node in esi
    std::map<SwampString, std::map<SwampString, DamageInfo> >::iterator v0;
    {
        std::map<SwampString, std::map<SwampString, DamageInfo> >::iterator c = _damageTable.find(BeepLib::MakeLower(critterType));
        v0 = c;
    }
    {
        std::map<SwampString, DamageInfo>::iterator a = (*v0).second.find(BeepLib::MakeLower(attackType));
        if (a == (*v0).second.end()) {
            DamageInfo di;
            di.damage = -1;
            di.knockBackMax = 0.0f;
            di.knockBackMin = 0.0f;
            return di;
        }
        return (*a).second;
    }
}

// FUNCTION: USA 0x000F05E4
// PROTOTYPE: PREVIEW 0x004DB84D identical
// NAME: proto-pdb:default.pdb
void CritterManager::RemoveMatching(const SwampString& s)
{
    SwampString lookup = BeepLib::MakeLower(s);
    NameMap::iterator next;
    // !FAKE: c2 register allocation; neutral stand-in local; the PDB records only next, retail walks the current node in esi
    for (NameMap::iterator v0 = _Critters.begin(); v0 != _Critters.end(); v0 = next) {
        next = v0;
        ++next;
        // !FAKE: c2 register allocation; neutral stand-in local; the PDB records no local for the erased critter (edi)
        Critter* v1 = (*v0).second;
        if (v1->GetName().find(lookup) == 0) {
            _Critters.erase(v0);
            v1->Invalidate();
        }
    }
}

// FUNCTION: USA 0x000F0B14
// NAME: proto-pdb:default.pdb
Critter::~Critter()
{
    pManager->Remove(GetName());
}

// FUNCTION: USA 0x000F0654
// PROTOTYPE: PREVIEW 0x004DB8BD identical
// NAME: proto-pdb:default.pdb
void CritterManager::Remove(const SwampString& s)
{
    SwampString lookup = BeepLib::MakeLower(s);
    // !FAKE: c2 register allocation; declared-then-assigned iterator local; it lives in eax, the find and erase temps share [ebp+8]
    NameMap::iterator it;
    {
        // !FAKE: c2 register allocation; block-scoped reference stand-in (CameraManager::Remove form; match_one 99.74 -> 100.0)
        const NameMap::iterator& v0 = _Critters.find(lookup);
        it = v0;
    }
    if (it != _Critters.end()) {
        // !FAKE: c2 register allocation; neutral stand-in local; the PDB records no local for the erased critter (esi)
        Critter* p = it->second;
        _Critters.erase(it);
        p->Invalidate();
    }
}

// FUNCTION: USA 0x000F2546
// PROTOTYPE: PREVIEW 0x004DD7AF identical
// NAME: proto-pdb:default.pdb
void CritterManager::DestroyAll()
{
    // !FAKE: c2 register allocation; neutral stand-in local; the PDB records no local, retail keeps begin() in eax for the test and the use
    for (NameMap::iterator v0 = _Critters.begin(); _Critters.end() != v0; v0 = _Critters.begin()) {
        // !FAKE: c2 register allocation; neutral stand-in local; the PDB records no local for the erased critter (edi)
        Critter* v1 = (*v0).second;
        _Critters.erase(v0);
        if (v1)
            v1->Invalidate();
    }
    _startHealth.clear();
    _damageTable.clear();
    _vinceCache = 0;
    _disableScripts = false;
}

// FUNCTION: USA 0x000F2943
// PROTOTYPE: PREVIEW 0x004DDB9E identical
// NAME: proto-pdb:default.pdb
CritterManager::~CritterManager()
{
    pManager = 0;
}

// FUNCTION: USA 0x000F2965
// PROTOTYPE: PREVIEW 0x004DDBC0 identical
// NAME: proto-pdb:default.pdb
CritterManager::CritterManager()
{
    _vinceCache = 0;
    pManager = this;
    _disableScripts = false;
}

class FontManager { // NAME: proto-pdb:default.pdb
public:
    struct LangInfo; // NAME: proto-pdb:default.pdb
};

// FUNCTION: USA 0x000ECEA5
// PROTOTYPE: PREVIEW 0x004D819F identical
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,void *,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,void *> >,0> >::const_iterator::_Inc();

// FUNCTION: USA 0x000ECEDB
// PROTOTYPE: PREVIEW 0x004D81D5 identical
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,FontManager::LangInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,FontManager::LangInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,FontManager::LangInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,FontManager::LangInfo> > > > >,0> >::const_iterator::_Inc();

// FUNCTION: USA 0x000ECF11
// PROTOTYPE: PREVIEW 0x004074A3 identical
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::const_iterator::_Inc();

// FUNCTION: USA 0x000EEA6F
// PROTOTYPE: PREVIEW 0x004D9CD8 identical
// NAME: proto-pdb:default.pdb
template std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &,int const &);

// FUNCTION: USA 0x000EEA8A
// PROTOTYPE: PREVIEW 0x004D9CF3 identical
// NAME: proto-pdb:default.pdb
template std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo>::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &,DamageInfo const &);

// FUNCTION: USA 0x000EEAAC
// PROTOTYPE: PREVIEW 0x004D9D15 identical
// NAME: proto-pdb:default.pdb
// !FAKE: c1xx front end; scaffold call; retail emits the implicit pair<const SwampString, DamageInfo> copy ctor in
// this unit (no matched function odr-uses it); this placement new odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_pair_DamageInfo_copy(void* p, const std::pair<const SwampString, DamageInfo>& v)
{
    new (p) std::pair<const SwampString, DamageInfo>(v);
}

// FUNCTION: USA 0x000F0DD6
// PROTOTYPE: PREVIEW 0x004DC03F identical
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::_Copy(std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> > const &);

// FUNCTION: USA 0x000F118E
// PROTOTYPE: PREVIEW 0x004DC3F7 identical
// NAME: proto-pdb:default.pdb
template std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::iterator std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::insert(std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::iterator,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> const &);

// FUNCTION: USA 0x000F134B
// PROTOTYPE: PREVIEW 0x004DC5B4 identical
// NAME: proto-pdb:default.pdb
template DamageInfo & std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >::operator[](std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &);

// FUNCTION: USA 0x000F23C2
// PROTOTYPE: PREVIEW 0x004DD62B identical
// NAME: proto-pdb:default.pdb
template std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::iterator std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::insert(std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::iterator,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > const &);

// FUNCTION: USA 0x000F2595
// PROTOTYPE: PREVIEW 0x004DD7FE identical
// NAME: proto-pdb:default.pdb
template std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > & std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > > >::operator[](std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &);

// FUNCTION: USA 0x000ED12F
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,FontManager::LangInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,FontManager::LangInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,FontManager::LangInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,FontManager::LangInfo> > > > >,0> >::_Lrotate(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,FontManager::LangInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,FontManager::LangInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,FontManager::LangInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,FontManager::LangInfo> > > > >,0> >::_Node *);

// FUNCTION: USA 0x000ED171
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::_Lrotate(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::_Node *);

// FUNCTION: USA 0x000EDA1B
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,Critter *,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,Critter *> >,0> >::_Init();

// FUNCTION: USA 0x000EDA40
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::_Init();

// FUNCTION: USA 0x000EDA65
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::_Init();

// FUNCTION: USA 0x000EEA2C
// NAME: proto-pdb:default.pdb
template std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::iterator std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::find(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &);

// FUNCTION: USA 0x000EF490
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (masked 0) (6.5 T12.c8); wall: pin, the row's pin status is site-corr (precheck refuses the add; needs a disasm-verified pin at 0x000EF490)
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,Critter *,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,Critter *> >,0> >::_Erase(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,Critter *,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,Critter *> >,0> >::_Node *);
#endif

// FUNCTION: USA 0x000EF4CB
// NAME: proto-pdb:default.pdb
template std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::_Node::_Node(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::_Node *,std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::_Node *,std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::_Node *,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> const &,char);

// FUNCTION: USA 0x000F003E
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (masked 0) (6.5 T12.c8); wall: pin, the row's pin status is site-corr (precheck refuses the add; needs a disasm-verified pin at 0x000F003E)
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0> >::_Erase(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0> >::_Node *);
#endif

// FUNCTION: USA 0x000F0906
// NAME: proto-pdb:default.pdb
template std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::iterator std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::_Insert(bool,std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::_Node *,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> const &);

// FUNCTION: USA 0x000F0CE2
// NAME: proto-pdb:default.pdb
template std::pair<std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::iterator,bool> std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::insert(std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> const &);

// FUNCTION: USA 0x000F1408
// NAME: proto-pdb:default.pdb
template std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > >::~pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > >();

// FUNCTION: USA 0x000F1420
// NAME: proto-pdb:default.pdb
template std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > >::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > >(std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > const &);

// FUNCTION: USA 0x000F1441
// NAME: proto-pdb:default.pdb
template std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > >::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > >(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > const &);

// FUNCTION: USA 0x000F145F
// NAME: proto-pdb:default.pdb
template std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::_Node::_Node(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::_Node *,std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::_Node *,std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::_Node *,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > const &,char);

// FUNCTION: USA 0x000F05A9
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::_Erase(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> >,0> >::_Node *);

// FUNCTION: USA 0x000F1D6F
// NAME: proto-pdb:default.pdb
template std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::iterator std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::_Insert(bool,std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::_Node *,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > const &);

// FUNCTION: USA 0x000F22C0
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::_Erase(std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::_Node *);

// FUNCTION: USA 0x000F22FB
// NAME: proto-pdb:default.pdb
template std::pair<std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::iterator,bool> std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::insert(std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > const &);

// ??_G of map<string,map<string,DamageInfo>>'s _Node: compiler-generated, already emitted byte-equal here (C0024)
// FUNCTION: USA 0x000F1492
// NAME: proto-pdb:default.pdb
// FUNCTION: USA 0x000F239C
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,DamageInfo,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,DamageInfo> > > > >,0> >::clear();
