#include "../../../include/decomp.h"
#include <stddef.h>
#pragma warning(disable: 4530) // no /EH in the unit flags; as LevelLoader.cpp
#include <xstring>
#ifndef NON_MATCHING
// !FAKE: c1xx front end; declaration-only explicit specializations (C0212); retail calls these out of line from Diary::Load
// and Diary::Save (rows of other units); their header bodies would emit copies here that relink refuses (overlap at 0x000111D6)
template <> std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string(const char*);
template <> std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
template <> void std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Tidy(bool, unsigned int);
template <> void std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Eos(unsigned int);
template <> std::basic_string<char, std::char_traits<char>, std::allocator<char> >&
std::basic_string<char, std::char_traits<char>, std::allocator<char> >::assign(const char*);
#endif
#include <string> // after the declaration-only specializations above (its operator+ bodies use them)
#ifndef NON_MATCHING
// !FAKE: c1xx front end; declaration-only explicit specialization (C0212); retail calls operator+ out of line from
// Diary::Save (0x00029ABD, another unit's row); declared inside namespace std unqualified (C0212 ICE trap)
namespace std {
template <> basic_string<char, char_traits<char>, allocator<char> > operator+(
    const basic_string<char, char_traits<char>, allocator<char> >&, const char*);
}
// !FAKE: inliner; hand form of the default ctor with _Tidy(false, 0) expanded; retail inlines it in Diary::Load while _Tidy
// stays decl-only above (header ctor: call _Tidy, bytes mismatch at +0x9 -> 100.0)
// Stands in for: basic_string() : _Mybase() { _Tidy(); }
template <> inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string() : _Mybase()
{
    _Myres = _BUF_SIZE - 1;
    _Eos(0);
}
#endif
#pragma intrinsic(strcat) // !FAKE: preprocessor; #pragma intrinsic(strcat) compiler directive; retail Diary::Load inlines strcat (rep movsd/movsb), no before/after recorded

extern "C" unsigned long __stdcall XCreateSaveGame(const char* lpRootPathName, const wchar_t* lpSaveGameName, unsigned long dwCreationDisposition, unsigned long dwCreateFlags, char* lpPathBuffer, unsigned int uSize); // src proto-pdb:default.pdb XCreateSaveGame
extern "C" unsigned long __stdcall XDeleteSaveGame(const char* lpRootPathName, const wchar_t* lpSaveGameName); // src proto-pdb:default.pdb XDeleteSaveGame

static const char* SAVE_ROOT = "u:\\"; // proto-pdb:default.pdb S_LDATA32 record SAVE_ROOT (D162: no NAME: tag); pin _SAVE_ROOT
static const char* DIARY_FILENAME = "JohnnyKissedMe.diary"; // proto-pdb:default.pdb S_LDATA32 record DIARY_FILENAME (D162: no NAME: tag); pin _DIARY_FILENAME

class LevelLoader { // NAME: proto-pdb:default.pdb
public:
    static bool GenerateFileSignature(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& filename, bool roamable);
    static bool VerifyFileSignature(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& filename, bool roamable);
};

class SwampDiary { // NAME: proto-pdb:default.pdb
public:
    SwampDiary();
    ~SwampDiary();

protected:
    void CleanUp();
    bool SaveData(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& filename, int padToSize);
    bool LoadData(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& filename);

public:

    char field_0[0x1C]; // 0x00
};
DECOMP_SIZE_ASSERT(SwampDiary, 0x1C);

class Diary : public SwampDiary { // NAME: proto-pdb:default.pdb
public:
    Diary();
    ~Diary();
    void New(const wchar_t* title, const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& initializationFilename);
    bool Load(const wchar_t* title, std::basic_string<char, std::char_traits<char>, std::allocator<char> >& path);
    bool Save(const wchar_t* title, std::basic_string<char, std::char_traits<char>, std::allocator<char> >& path);

    char _path[48];                   // 0x1C
    wchar_t _currTitle[128];          // 0x4C
};
DECOMP_SIZE_ASSERT(Diary, 0x14C);

// FUNCTION: USA 0x0010026A
// PROTOTYPE: PREVIEW 0x004EADF2 identical
// NAME: proto-pdb:default.pdb
Diary::Diary()
{
    _currTitle[0] = 0;
}

// FUNCTION: USA 0x0010027B
// NAME: proto-pdb:default.pdb
Diary::~Diary()
{
}

void ReadErrorHalt(); // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x00100280
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match; pin wall: near-corr row pin has no lane (T16)
void Diary::New(const wchar_t* title, const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& initializationFilename)
{
    CleanUp();
    wcscpy(_currTitle, title);
    if (initializationFilename.size() != 0 && !LoadData(initializationFilename))
        ReadErrorHalt();
}
#endif

// FUNCTION: USA 0x001002B6
// NAME: proto-pdb:default.pdb
bool Diary::Load(const wchar_t* title, std::basic_string<char, std::char_traits<char>, std::allocator<char> >& path)
{
    New(L"", std::basic_string<char, std::char_traits<char>, std::allocator<char> >());
    if (XCreateSaveGame(SAVE_ROOT, title, 3, 0, _path, sizeof(_path)) != 0)
        return false;
    path = _path;
    strcat(_path, DIARY_FILENAME);
    // !FAKE: c2 schedule; named block local for the temporary and a result local; retail builds the string before pushing roamable and reloads its address (match_one 97.22 -> 100.0)
    // Stands in for: if (!LevelLoader::VerifyFileSignature(std::basic_string<char>(_path), true)) return false;
    bool v1;
    {
        // !FAKE: c2 schedule; named block local; the string built before roamable is pushed (match_one 97.22 -> 100.0)
        std::basic_string<char, std::char_traits<char>, std::allocator<char> > v0(_path);
        v1 = !LevelLoader::VerifyFileSignature(v0, true);
    }
    if (v1)
        return false;
    if (!LoadData(std::basic_string<char, std::char_traits<char>, std::allocator<char> >(_path)))
        return false;
    wcscpy(_currTitle, title);
    return true;
}

// FUNCTION: USA 0x001003C3
// NAME: proto-pdb:default.pdb
bool Diary::Save(const wchar_t* title, std::basic_string<char, std::char_traits<char>, std::allocator<char> >& path)
{
    char savePath[48];
    XDeleteSaveGame(SAVE_ROOT, _currTitle);
    if (XCreateSaveGame(SAVE_ROOT, title, 4, 0, savePath, sizeof(savePath)) != 0)
        return false;
    path = savePath;
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > fullDiaryFilename = std::basic_string<char, std::char_traits<char>, std::allocator<char> >(savePath) + DIARY_FILENAME;
    if (!SaveData(std::basic_string<char, std::char_traits<char>, std::allocator<char> >(fullDiaryFilename), 0x40000))
        return false;
    if (!LevelLoader::GenerateFileSignature(fullDiaryFilename, true))
        return false;
    wcscpy(_currTitle, title);
    return true;
}
