#include "../../../../include/decomp.h"
#include <string.h>
#pragma warning(disable: 4530)
#include <algorithm>

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class E, class T, class A> class basic_string {
public:
    ~basic_string() { _Tidy(true); }
    const E* c_str() const { return 16 <= _Myres ? _Bx._Ptr : _Bx._Buf; }

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _pad00[0x04];                 // 0x00
    union {
        E _Buf[16];
        E* _Ptr;
    } _Bx;                             // 0x04
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

void* operator new(unsigned int size, const char* file, int line);

class BeepFile { // NAME: proto-pdb:default.pdb
public:
    BeepFile();
    void* Open(unsigned int);
    bool Open(const void*, unsigned int);

    char field_0[0x20];                // 0x00
};
DECOMP_SIZE_ASSERT(BeepFile, 0x20);

struct HottieFile; // NAME: proto-pdb:default.pdb

extern "C" int uncompress(unsigned char* dest, unsigned long* destLen, const unsigned char* source, unsigned long sourceLen); // NAME: proto-pdb:default.pdb

struct HottieBundle { // NAME: proto-pdb:default.pdb
    const HottieFile* GetFileInfo(const SwampString&) const;
    unsigned int GetFileInfoSlot(const HottieFile* hf) const;
    const void* GetFileDataPtr(unsigned int slot) const;
    BeepFile* OpenBundledFile(const SwampString& filename) const;
    const char* GetString(unsigned int loc) const;

    unsigned int id;                   // 0x00
    unsigned int version;              // 0x04
    unsigned int sizeInfo;             // 0x08
    unsigned int sizeHeaders;          // 0x0C
    unsigned int sizeTotal;            // 0x10
    unsigned int offsetStrings;        // 0x14
    unsigned int numFiles;             // 0x18
};
DECOMP_SIZE_ASSERT(HottieBundle, 0x1C);

struct HottieFile { // NAME: proto-pdb:default.pdb
    bool UnpackData(void* dest, const HottieBundle* hot) const;

    unsigned int locName;              // 0x00
    unsigned int sizeHeader;           // 0x04
    unsigned int offsetHeader;         // 0x08
    unsigned int sizeDataUncompressed; // 0x0C
    unsigned int sizeDataCompressed;   // 0x10
    unsigned int offsetData;           // 0x14
};
DECOMP_SIZE_ASSERT(HottieFile, 0x18);

inline unsigned int HottieBundle::GetFileInfoSlot(const HottieFile* hf) const
{
    return ((const char*)hf - (const char*)(this + 1)) / sizeof(HottieFile);
}

inline const void* HottieBundle::GetFileDataPtr(unsigned int slot) const
{
    return (const char*)this + ((const HottieFile*)(this + 1))[slot].offsetData;
}

inline const char* HottieBundle::GetString(unsigned int loc) const
{
    return (const char*)this + offsetStrings + loc;
}

static const HottieBundle* searchMe; // proto-pdb:default.pdb S_LDATA32 record searchMe (D162: provenance_lint's name set lacks S_LDATA32, so no NAME: tag); pin _searchMe

bool operator<(const HottieFile& hf0, const HottieFile& hf1); // NAME: proto-pdb:default.pdb (retail 0x000DF1C5)

// FUNCTION: USA 0x000DF1C5
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (8.3 T13.c1); precheck relink refused: swamphottie.obj .bss at 0x00238C20 lies in retail .data (_searchMe; `= 0` initializer still .bss)
// need: relink placement of a zero-initialized D162 static that retail holds in .data (tool/rule decision for _searchMe); cause: rule wall
bool operator<(const HottieFile& hf0, const HottieFile& hf1)
{
    return strcmp(searchMe->GetString(hf0.locName), searchMe->GetString(hf1.locName)) < 0;
}
#endif

// FUNCTION: USA 0x000DF25E
// PROTOTYPE: PREVIEW 0x004CA635 identical
// NAME: proto-pdb:default.pdb
template HottieFile const * std::_Lower_bound<HottieFile const *,HottieFile,int>(HottieFile const *,HottieFile const *,HottieFile const &,int *);

namespace BeepLib { // NAME: proto-pdb:default.pdb
SwampString MakeLower(const SwampString& s);
}

// FUNCTION: USA 0x000DF2B5
// PROTOTYPE: PREVIEW 0x004CA68C identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (8.4 T15.c3); guarded: writes _searchMe like 0x000DF1C5, relink refuses `.bss at 0x00238C20 lies in retail .data`
// need: relink placement of a zero D162 static in the retail .data tail (V8.4-R2); cause: rule wall
const HottieFile* HottieBundle::GetFileInfo(const SwampString& name) const
{
    SwampString lowerName = BeepLib::MakeLower(name);
    HottieFile hf;
    hf.locName = lowerName.c_str() - GetString(0);
    searchMe = this;
    // !FAKE: c2 register allocation; neutral local; the PDB records no local for the table end; retail keeps it alone in edi and turns this into the table start (match_one 72.5 -> 100.0)
    const HottieFile* last = (const HottieFile*)(this + 1) + numFiles;
    // !FAKE: c1xx front end; neutral local; the PDB records no local for the found entry
    const HottieFile* p = std::lower_bound((const HottieFile*)(this + 1), last, hf);
    if (p == last || hf < *p)
        p = 0;
    searchMe = 0;
    return p;
}
#endif

// FUNCTION: USA 0x000DF215
// PROTOTYPE: PREVIEW 0x004CA5EC identical
// NAME: proto-pdb:default.pdb
bool HottieFile::UnpackData(void* dest, const HottieBundle* hot) const
{
    // !FAKE: c2 register allocation; neutral stand-in local; retail computes the data pointer into esi before the branch (match_one 63.9 -> 100.0)
    const unsigned char* p =(const unsigned char*)hot + offsetData;
    if (sizeDataCompressed) {
        unsigned long destLen = sizeDataUncompressed;
        return uncompress((unsigned char*)dest, &destLen, p, sizeDataCompressed) == 0;
    }
    memcpy(dest, p, sizeDataUncompressed);
    return true;
}

// FUNCTION: USA 0x000DF337
// PROTOTYPE: PREVIEW 0x004CA70E identical
// NAME: proto-pdb:default.pdb
BeepFile* HottieBundle::OpenBundledFile(const SwampString& filename) const
{
    // !FAKE: c1xx front end; neutral local; the PDB records no local for the file info
    const HottieFile* hf = GetFileInfo(filename);
    if (!hf)
        return 0;
    // !FAKE: c1xx front end; neutral local; the PDB records no local for the new file
    BeepFile* p = new("SwampHottie.cpp", 59) BeepFile;
    if (hf->sizeDataCompressed) {
        // !FAKE: c2 block layout; temporary; retail calls Open before pushing this, sharing the size push with the else arm (match_one 90.2 -> 100.0)
        void* v0 = p->Open(hf->sizeDataUncompressed);
        hf->UnpackData(v0, this);
    } else
        p->Open(GetFileDataPtr(GetFileInfoSlot(hf)), hf->sizeDataUncompressed);
    return p;
}
