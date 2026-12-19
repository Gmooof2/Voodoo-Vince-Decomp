#include "../../../../include/decomp.h"

extern "C" int unzClose(void* file); // NAME: proto-pdb:default.pdb

struct tm_unz_s { // NAME: proto-pdb:default.pdb
    unsigned int tm_sec;               // 0x00
    unsigned int tm_min;               // 0x04
    unsigned int tm_hour;              // 0x08
    unsigned int tm_mday;              // 0x0C
    unsigned int tm_mon;               // 0x10
    unsigned int tm_year;              // 0x14
};
DECOMP_SIZE_ASSERT(tm_unz_s, 0x18);

struct unz_file_info_s { // NAME: proto-pdb:default.pdb
    unsigned long version;             // 0x00
    unsigned long version_needed;      // 0x04
    unsigned long flag;                // 0x08
    unsigned long compression_method;  // 0x0C
    unsigned long dosDate;             // 0x10
    unsigned long crc;                 // 0x14
    unsigned long compressed_size;     // 0x18
    unsigned long uncompressed_size;   // 0x1C
    unsigned long size_filename;       // 0x20
    unsigned long size_file_extra;     // 0x24
    unsigned long size_file_comment;   // 0x28
    unsigned long disk_num_start;      // 0x2C
    unsigned long internal_fa;         // 0x30
    unsigned long external_fa;         // 0x34
    tm_unz_s tmu_date;                 // 0x38
};
DECOMP_SIZE_ASSERT(unz_file_info_s, 0x50);

extern "C" int unzLocateFile(void* file, const char* szFileName, int iCaseSensitivity); // NAME: proto-pdb:default.pdb
extern "C" int unzGetCurrentFileInfo(void* file, unz_file_info_s* pfile_info, char* szFileName, unsigned long fileNameBufferSize, void* extraField, unsigned long extraFieldBufferSize, char* szComment, unsigned long commentBufferSize); // NAME: proto-pdb:default.pdb

struct _FILETIME { // NAME: proto-pdb:default.pdb
    unsigned long dwLowDateTime;       // 0x00
    unsigned long dwHighDateTime;      // 0x04
};
DECOMP_SIZE_ASSERT(_FILETIME, 0x8);

struct _WIN32_FIND_DATAA { // NAME: proto-pdb:default.pdb
    unsigned long dwFileAttributes;    // 0x00
    _FILETIME ftCreationTime;          // 0x04
    _FILETIME ftLastAccessTime;        // 0x0C
    _FILETIME ftLastWriteTime;         // 0x14
    unsigned long nFileSizeHigh;       // 0x1C
    unsigned long nFileSizeLow;        // 0x20
    unsigned long dwReserved0;         // 0x24
    unsigned long dwReserved1;         // 0x28
    char cFileName[260];               // 0x2C
    char cAlternateFileName[14];       // 0x130
};
DECOMP_SIZE_ASSERT(_WIN32_FIND_DATAA, 0x140);

extern "C" void* __stdcall FindFirstFileA(const char* lpFileName, _WIN32_FIND_DATAA* lpFindFileData); // NAME: proto-pdb:default.pdb
extern "C" int __stdcall CloseHandle(void* hObject); // NAME: proto-pdb:default.pdb

class exception { // NAME: proto-pdb:default.pdb
public:
    exception(const exception& v1);
    virtual ~exception();
    virtual const char* what() const;

private:
    const char* _m_what;               // 0x04
    int _m_doFree;                     // 0x08
};

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator {
public:
    unsigned int max_size() const
    {
        unsigned int _Count = (unsigned int)(-1) / sizeof(T);
        return (0 < _Count ? _Count : 1);
    }
};
template <class E, class T, class A> class basic_string {
public:
    class const_iterator {
    public:
        const_iterator(const E* _Ptr) : _Myptr(_Ptr) {}
        const E* _Myptr;
    };
    class iterator : public const_iterator {
    public:
        iterator(E* _Ptr) : const_iterator(_Ptr) {}
    };
    basic_string(const E* _Ptr);
    basic_string(const basic_string& _Right);
    ~basic_string() { _Tidy(true); }
    iterator begin() { return iterator(_Myptr()); }
    iterator end();
    const E* c_str() const { return _Myptr(); }
    unsigned int find(const E* _Ptr, unsigned int _Off = 0) const;
    unsigned int find(const basic_string& _Right, unsigned int _Off = 0) const { return (find(_Right._Myptr(), _Off, _Right.size())); }
    unsigned int find(const E* _Ptr, unsigned int _Off, unsigned int _Count) const;
    unsigned int size() const { return (_Mysize); }
    static const unsigned int npos = (unsigned int)(-1);

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);
    enum { _BUF_SIZE = 16 / sizeof(E) < 1 ? 1 : 16 / sizeof(E) };
    E* _Myptr() { return (_BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf); }
    const E* _Myptr() const { return (_BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf); }

private:
    char _Alval;                       // 0x00
    union {
        E _Buf[_BUF_SIZE];
        E* _Ptr;
    } _Bx;                             // 0x04
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
template <class E, class T, class A>
basic_string<E, T, A> operator+(const basic_string<E, T, A>& _Left, const basic_string<E, T, A>& _Right);
template <class _FwdIt, class _Ty>
void replace(_FwdIt _First, _FwdIt _Last, const _Ty& _Oldval, const _Ty& _Newval);
template <class E, class T, class A>
bool operator<(const basic_string<E, T, A>& _Left, const basic_string<E, T, A>& _Right);
class logic_error : public exception { // NAME: proto-pdb:default.pdb
public:
    explicit logic_error(const basic_string<char, char_traits<char>, allocator<char> >& _Message);
    logic_error(const logic_error& v1);
    virtual ~logic_error();
    virtual const char* what() const;

private:
    basic_string<char, char_traits<char>, allocator<char> > _Str; // 0x0C
};
class length_error : public logic_error { // NAME: proto-pdb:default.pdb
public:
    explicit length_error(const basic_string<char, char_traits<char>, allocator<char> >& v1) : logic_error(v1) {}
    virtual ~length_error() {}
};
template <class T> struct less {
    bool operator()(const T& _Left, const T& _Right) const { return (_Left < _Right); }
};
template <class T1, class T2> struct pair {
    pair(const T1& _Val1, const T2& _Val2) : first(_Val1), second(_Val2) {}
    T1 first;                          // 0x00
    T2 second;
};
template <class K, class T, class Pr, class A, bool Mfl> class _Tmap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
    typedef A allocator_type;
    enum { _Multi = Mfl };
    static const K& _Kfn(const value_type& _Val) { return (_Val.first); }
    Pr comp;                           // 0x00
};
template <class Tr> class _Tree_nod : public Tr { // VC 7.1 <xtree>
protected:
    struct _Node {
        _Node* _Left;                  // 0x00
        _Node* _Parent;                // 0x04
        _Node* _Right;                 // 0x08
        typename Tr::value_type _Myval; // 0x0C
        char _Color;                   // 0x2C
        char _Isnil;                   // 0x2D
    };
};
template <class Tr> class _Tree : public _Tree_nod<Tr> {
    typedef typename _Tree_nod<Tr>::_Node _Node;
public:
    class const_iterator {
    public:
        const_iterator(_Node* _Pnode) : _Ptr(_Pnode) {}
        bool operator!=(const const_iterator& _Right) const { return _Ptr != _Right._Ptr; }
        const typename Tr::value_type& operator*() const { return _Myval(_Ptr); }
        const typename Tr::value_type* operator->() const { return &**this; }
        const_iterator& operator++() { _Inc(); return *this; }
        const_iterator& operator--() { _Dec(); return *this; }
        bool operator==(const const_iterator& _Right) const { return _Ptr == _Right._Ptr; }
        _Node* _Mynode() const { return (_Ptr); }
        void _Dec()
        {
            if (_Ptr->_Isnil)
                _Ptr = _Ptr->_Right;
            else if (!_Ptr->_Left->_Isnil)
                _Ptr = _Max(_Ptr->_Left);
            else {
                _Node* _Pnode;
                while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Left)
                    _Ptr = _Pnode;
                if (!_Pnode->_Isnil)
                    _Ptr = _Pnode;
            }
        }
        void _Inc()
        {
            if (_Ptr->_Isnil)
                ;
            else if (!_Ptr->_Right->_Isnil)
                _Ptr = _Min(_Ptr->_Right);
            else {
                _Node* _Pnode;
                while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right)
                    _Ptr = _Pnode;
                _Ptr = _Pnode;
            }
        }
        _Node* _Ptr;
    };
    class iterator : public const_iterator {
    public:
        iterator(_Node* _Pnode) : const_iterator(_Pnode) {}
        typename Tr::value_type* operator->() const { return &this->_Ptr->_Myval; }
        iterator& operator++() { this->_Inc(); return *this; }
        iterator& operator--() { --(*(const_iterator*)this); return (*this); }
    };
    typedef pair<iterator, bool> _Pairib;
    enum _Redbl { _Red, _Black };
    static char& _Color(_Node* _Pnode) { return ((char&)(*_Pnode)._Color); }
    static char& _Isnil(_Node* _Pnode) { return ((char&)(*_Pnode)._Isnil); }
    static _Node*& _Left(_Node* _Pnode) { return ((_Node*&)(*_Pnode)._Left); }
    static _Node*& _Parent(_Node* _Pnode) { return ((_Node*&)(*_Pnode)._Parent); }
    static _Node*& _Right(_Node* _Pnode) { return ((_Node*&)(*_Pnode)._Right); }
    static const typename Tr::key_type& _Key(_Node* _Pnode) { return (Tr::_Kfn(_Myval(_Pnode))); }
    static typename Tr::value_type& _Myval(_Node* _Pnode) { return _Pnode->_Myval; }
    static _Node* _Max(_Node* _Pnode)
    {
        while (!_Pnode->_Right->_Isnil)
            _Pnode = _Pnode->_Right;
        return (_Pnode);
    }
    static _Node* _Min(_Node* _Pnode)
    {
        while (!_Pnode->_Left->_Isnil)
            _Pnode = _Pnode->_Left;
        return (_Pnode);
    }
    _Tree() { _Init(); }
    ~_Tree() { _Tidy(); }
    iterator begin() { return iterator(_Myhead->_Left); }
    iterator end() { return iterator(_Myhead); }
    const_iterator begin() const { return const_iterator(_Myhead->_Left); }
    const_iterator end() const { return const_iterator(_Myhead); }
    unsigned int max_size() const { return (this->_Alval.max_size()); }
    _Pairib insert(const typename Tr::value_type& _Val)
    {
        _Node* _Trynode = _Root();
        _Node* _Wherenode = _Myhead;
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

protected:
    void _Init()
    {
        _Myhead = _Buynode();
        _Isnil(_Myhead) = true;
        _Root() = _Myhead;
        _Lmost() = _Myhead, _Rmost() = _Myhead;
        _Mysize = 0;
    }
    void _Tidy();
    _Node* _Buynode(); // retail 0x00037B76 (map<string,string>), 0x00037BFE (map<string,void*>)
    _Node*& _Root() const { return (_Parent(_Myhead)); }
    _Node*& _Lmost() const { return (_Left(_Myhead)); }
    _Node*& _Rmost() const { return (_Right(_Myhead)); }
    _Node* _Buynode(_Node* _Larg, _Node* _Parg, _Node* _Rarg, const typename Tr::value_type& _Val, char _Carg); // retail 0x00037EBD
    void _Lrotate(_Node* _Wherenode); // retail 0x000ED171 (fold)
    void _Rrotate(_Node* _Wherenode); // retail 0x000181B7 (fold)

    iterator _Insert(bool _Addleft, _Node* _Wherenode, const typename Tr::value_type& _Val)
    {
        if (max_size() - 1 <= _Mysize)
            throw length_error("map/set<T> too long");
        _Node* _Newnode = _Buynode(_Myhead, _Wherenode, _Myhead, _Val, _Red);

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

        for (_Node* _Pnode = _Newnode; _Color(_Parent(_Pnode)) == _Red;)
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

private:
    typename Tr::allocator_type _Alval; // 0x01
    _Node* _Myhead;                    // 0x04
    unsigned int _Mysize;              // 0x08
};
template <class K, class T, class Pr = less<K>, class A = allocator<pair<const K, T> > > class map
    : public _Tree<_Tmap_traits<K, T, Pr, A, false> > {
};
template <class T, class A = allocator<T> > class vector {
public:
    class const_iterator {
    public:
        const_iterator(T* _Ptr) : _Myptr(_Ptr) {}
        const T& operator*() const { return *_Myptr; }
        const_iterator& operator++() { ++_Myptr; return *this; }
        const_iterator operator-(int _Off) const { return const_iterator(_Myptr - _Off); }
        bool operator!=(const const_iterator& _Right) const { return _Myptr != _Right._Myptr; }
        T* _Myptr;
    };
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    const_iterator begin() const { return const_iterator(_Myfirst); }
    const_iterator end() const { return const_iterator(_Mylast); }
    ~vector() { _Tidy(); }
    void push_back(const T& _Val);

protected:
    void _Tidy();

private:
    char _Alval;                       // 0x00
    T* _Myfirst;                       // 0x04
    T* _Mylast;                        // 0x08
    T* _Myend;                         // 0x0C
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class FileSystem { // NAME: proto-pdb:default.pdb
public:
    typedef std::map<SwampString, void*> ZipFiles; // NAME: proto-pdb:default.pdb
    typedef std::vector<SwampString> Directories; // NAME: proto-pdb:default.pdb

    FileSystem();
    ~FileSystem();
    SwampString FindDiskFile(const SwampString& filename) const;
    void* FindFileInBundles(const SwampString& filename) const;

    ZipFiles _ZipFiles;                // 0x00
    Directories _Dirs;                 // 0x0C
    bool _DiskFilesAllowed;            // 0x1C
};
DECOMP_SIZE_ASSERT(FileSystem, 0x20);

// FUNCTION: USA 0x00037AF2
// NAME: proto-pdb:default.pdb
void* FileSystem::FindFileInBundles(const SwampString& filename) const
{
    void* best_bundle = 0;
    unsigned long best_date = 0;
    for (ZipFiles::const_iterator it = _ZipFiles.begin(); it != _ZipFiles.end(); ++it) {
        if (unzLocateFile(it->second, filename.c_str(), 2) == 0) {
            unz_file_info_s fileinfo;
            unzGetCurrentFileInfo(it->second, &fileinfo, 0, 0, 0, 0, 0, 0);
            if (fileinfo.dosDate > best_date) {
                best_date = fileinfo.dosDate;
                best_bundle = it->second;
            }
        }
    }
    return best_bundle;
}

// FUNCTION: USA 0x00037CD0
// NAME: proto-pdb:default.pdb
SwampString FileSystem::FindDiskFile(const SwampString& filename) const
{
    SwampString name(filename);
    std::replace(name.begin(), name.end(), '\\', '/');
    Directories::const_iterator v0 = _Dirs.begin(); // !FAKE: provenance; stand-in local v0; no PDB local for the directory iterator
    if (name.c_str()[0] == '.' || name.c_str()[0] == '/' || name.find(":") != SwampString::npos)
        v0 = _Dirs.end() - 1;
    // !FAKE: c2 loop-invariant hoisting; guarded do/while with the replace chars set once; retail hoists them (its replace body is visible,
    // which here would emit another unit's matched row 0x0003562A)
    if (v0 != _Dirs.end()) {
        const char v3 = '\\'; // !FAKE
        const char v4 = '/'; // !FAKE
        do {
            {
                SwampString fullpath = *v0 + name;
                SwampString searchstring(fullpath);
                std::replace(searchstring.begin(), searchstring.end(), v4, v3);
                _WIN32_FIND_DATAA fdata;
                void* v2 = FindFirstFileA(searchstring.c_str(), &fdata); // !FAKE: provenance; stand-in local v2; no PDB local for the handle
                if (v2 != (void*)-1) {
                    CloseHandle(v2);
                    if ((fdata.dwFileAttributes & 0x10) == 0)
                        return fullpath;
                }
            }
            ++v0;
        } while (v0 != _Dirs.end());
    }
    return SwampString("");
}

// FUNCTION: USA 0x000381BF
// PROTOTYPE: PREVIEW 0x004268B6 identical
// NAME: proto-pdb:default.pdb
FileSystem::~FileSystem()
{
    for (ZipFiles::iterator it = _ZipFiles.begin(); it != _ZipFiles.end(); ++it)
        unzClose(it->second);
}

// FUNCTION: USA 0x000381FD
// PROTOTYPE: PREVIEW 0x004268F4 identical
// NAME: proto-pdb:default.pdb
FileSystem::FileSystem() : _DiskFilesAllowed(true)
{
    _Dirs.push_back("");
}

// FUNCTION: USA 0x00037ACF
// NAME: proto-pdb:default.pdb
template unsigned int std::basic_string<char,std::char_traits<char>,std::allocator<char> >::find(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &,unsigned int)const;

// FUNCTION: USA 0x00037F4E
// NAME: proto-pdb:default.pdb
template std::_Tree<std::_Tmap_traits<SwampString,SwampString,std::less<SwampString >,std::allocator<std::pair<SwampString const ,SwampString > >,0> >::iterator std::_Tree<std::_Tmap_traits<SwampString,SwampString,std::less<SwampString >,std::allocator<std::pair<SwampString const ,SwampString > >,0> >::_Insert(bool,std::_Tree_nod<std::_Tmap_traits<SwampString,SwampString,std::less<SwampString >,std::allocator<std::pair<SwampString const ,SwampString > >,0> >::_Node *,std::pair<SwampString const ,SwampString > const &);

// FUNCTION: USA 0x000380F3
// NAME: proto-pdb:default.pdb
template std::pair<std::_Tree<std::_Tmap_traits<SwampString,SwampString,std::less<SwampString >,std::allocator<std::pair<SwampString const ,SwampString > >,0> >::iterator,bool> std::_Tree<std::_Tmap_traits<SwampString,SwampString,std::less<SwampString >,std::allocator<std::pair<SwampString const ,SwampString > >,0> >::insert(std::pair<SwampString const ,SwampString > const &);

// FUNCTION: USA 0x00037C86
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<SwampString,SwampString,std::less<SwampString >,std::allocator<std::pair<SwampString const ,SwampString > >,0> >::_Init();

// FUNCTION: USA 0x00037CAB
// NAME: proto-pdb:default.pdb
template void std::_Tree<std::_Tmap_traits<SwampString,void *,std::less<SwampString >,std::allocator<std::pair<SwampString const ,void *> >,0> >::_Init();
