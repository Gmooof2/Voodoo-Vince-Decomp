#include "../../../include/decomp.h"
#include <stddef.h>
#pragma warning(disable: 4530) // no /EH in the unit flags; as LevelLoader.cpp
#include <string>

class SwampDiary { // NAME: proto-pdb:default.pdb
public:
    SwampDiary();
    ~SwampDiary();

protected:
    void CleanUp();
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
