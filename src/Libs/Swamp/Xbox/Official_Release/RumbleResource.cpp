// !FAKE: c2 intrinsics; file-scope pragma; retail inlines fsin in RumbleResource::GenSamples under /O1 /Oy (C0181)
extern "C" double __cdecl sin(double);
#pragma intrinsic(sin)
#include "../../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string();
    basic_string(const E* _Ptr);
    basic_string(const basic_string& _Right);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, npos); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    static const unsigned int npos = (unsigned int)(-1);
    const E* c_str() const { return _Myptr(); }
    const E* _Myptr() const { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }

protected:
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
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}

private:
    char _Alval;                       // 0x00
    T* _Myfirst;                       // 0x04
    T* _Mylast;                        // 0x08
    T* _Myend;                         // 0x0C
};
template <class T> struct less {};
template <class T1, class T2> struct pair {
    T1 first;                          // 0x00
    T2 second;
};
template <class K, class T, class Pr, class A, bool Mfl> class _Tmap_traits {
public:
    typedef pair<const K, T> value_type;
};
template <class Tr> class _Tree {
    struct _Node;

protected:
    _Tree() { _Init(); }
    void _Init();

private:
    char _Alval;                       // 0x00
    _Node* _Myhead;                    // 0x04
    unsigned int _Mysize;              // 0x08
};
template <class K, class T, class Pr = less<K>, class A = allocator<pair<const K, T> > > class multimap
    : public _Tree<_Tmap_traits<K, T, Pr, A, true> > {
public:
    multimap() {}
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    ~BeepTDF();
    int GetIntRecord(const SwampString& id, int def) const;
    double GetFloatRecord(const SwampString& id, double def) const;
    const SwampString GetStringRecord(const SwampString& id, const SwampString& def) const;
    bool GetBoolRecord(const SwampString& id, bool def) const;
    const BeepTDF* FindBlock(const SwampString& name, bool recurse) const;
};

namespace BeepLib { // NAME: proto-pdb:default.pdb
SwampString StripPath(const SwampString& path);
unsigned int Random();
}

extern "C" int __cdecl _stricmp(const char*, const char*); // NAME: proto-pdb:default.pdb

class ResourceBase { // NAME: proto-pdb:default.pdb
protected:
    ResourceBase(const SwampString& name);

public:
    SwampString _Name;                 // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class RumbleResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    RumbleResource(const SwampString& name);
    ~RumbleResource();
    unsigned int SamplesRequired() const;
    void GenerateSamples(unsigned short* samples, bool& looped) const;

private:
    void GenSamples(const BeepTDF* motor, unsigned short* samples, unsigned short count, int channel) const;

public:
    BeepTDF* _rumble;                  // 0x24
    float _duration;                   // 0x28
    unsigned int _rate;                // 0x2C
};
DECOMP_SIZE_ASSERT(RumbleResource, 0x30);

extern "C" double __cdecl ceil(double); // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x000D1AE8
// NAME: proto-pdb:default.pdb
unsigned int RumbleResource::SamplesRequired() const
{
    return (unsigned int)ceil(_rate * _duration);
}

// FUNCTION: USA 0x000D1B0E
// PROTOTYPE: PREVIEW 0x004BCDC9 identical
// NAME: proto-pdb:default.pdb
RumbleResource::~RumbleResource()
{
    delete _rumble;
}

class BundleWrapper;

template <class T> class Ptr { // NAME: proto-pdb:default.pdb
public:
    T* _Object;                        // 0x00
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    typedef std::multimap<SwampString, T*> NameMap;
    struct ResourceBundle { // NAME: proto-pdb:default.pdb
        Ptr<BundleWrapper> _bundle;    // 0x00
        bool _dontDiscard;             // 0x04
    };

    ResourceManager();
    BeepTDF* GetTDFInBundle(const SwampString& name);
    void SetExtension(const SwampString& ext) { _Extension = ext; }

    NameMap _Objects;                              // 0x00
    SwampString _basePath;                         // 0x0C
    SwampString _Extension;                        // 0x28
    std::vector<ResourceBundle> _bundles;          // 0x44
    bool _missingResourceMessages;                 // 0x54
};

// C0231: the verbatim body (SwampResourceManager.cpp); the call's fold VA 0x000C1028 is that unit's matched row,
// so our byte-equal copy rides its hole as a fold duplicate
template <class T> ResourceManager<T>::ResourceManager() : _missingResourceMessages(true)
{
}

class RumbleManager : public ResourceManager<RumbleResource> { // NAME: proto-pdb:default.pdb
private:
    RumbleManager();
};
DECOMP_SIZE_ASSERT(RumbleManager, 0x58);

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetRumbleScale() const { return _rumbleScale; }

    char field_0[0x30];                // 0x00
    float _rumbleScale;                // 0x30
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }
    RumbleManager& GetRumbleManager() const { return *_rumbleManager; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0x18];                // 0x08
    RumbleManager* _rumbleManager;     // 0x20
};
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x000D1B35
// PROTOTYPE: PREVIEW 0x004BCDF0 identical
// NAME: proto-pdb:default.pdb
RumbleResource::RumbleResource(const SwampString& name) : ResourceBase(name), _rumble(0), _duration(0.0f), _rate(0)
{
    {
        SwampString shortname = BeepLib::StripPath(name);
        _rumble = g_swamp->GetRumbleManager().GetTDFInBundle(shortname);
    }
    if (_rumble) {
        int version = _rumble->GetIntRecord("Version", 0);
        if (version == 1) {
            _duration = _rumble->GetFloatRecord("Duration", 0.0);
            _rate = _rumble->GetIntRecord("SampleRate", 10);
            if (_rate != 0 && _duration != 0.0f)
                _valid = true;
        }
    }
}

// FUNCTION: USA 0x000D1C32
// PROTOTYPE: PREVIEW 0x004BCEED near-identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 99.958595, bytes mismatch +0x49D (T12.c3, 10 runs + ~400 probe_form forms): only the
// prototype->retail delta is left: once samples and offset die, ours reuses samples' home 0x74 first (the prototype's
// choice), retail offset's 0x7C (decayt, sustaint, fild temps), and the square/fallback stores load samples first;
// invariant to index form, names, const params, adsr declaration order/dead inits, counter types (log T12.c3)
void RumbleResource::GenSamples(const BeepTDF* block, unsigned short* samples, unsigned short nsamples, int offset) const
{
    unsigned int vscale = (unsigned int)(g_swamp->GetInput().GetRumbleScale() * 65535.0f);
    unsigned int minValue = (block->GetIntRecord("min", 0) < 0 ? 0 : block->GetIntRecord("min", 0)) * vscale / 100 > 0xFFFF
        ? 0xFFFF
        : (block->GetIntRecord("min", 0) < 0 ? 0 : block->GetIntRecord("min", 0)) * vscale / 100;
    unsigned int maxValue = (block->GetIntRecord("max", 0) < 0 ? 0 : block->GetIntRecord("max", 0)) * vscale / 100 > 0xFFFF
        ? 0xFFFF
        : (block->GetIntRecord("max", 0) < 0 ? 0 : block->GetIntRecord("max", 0)) * vscale / 100;
    if (minValue > maxValue) {
        // !FAKE: c1xx; neutral stand-in local; the PDB records no local for the swap retail does in eax
        unsigned int v1 = minValue;
        minValue = maxValue;
        maxValue = v1;
    }
    SwampString pattern = block->GetStringRecord("pattern", "");
    float cycleLen = block->GetFloatRecord("cyclelength", 0.0);
    float cycleOffset = block->GetFloatRecord("cycleoffset", 0.0);
    if (!_stricmp(pattern.c_str(), "fixed")) {
        for (int i = 0; i < nsamples; i++)
            samples[i * 2 + offset] = maxValue;
    } else if (!_stricmp(pattern.c_str(), "random")) {
        for (int i = 0; i < nsamples; i++) {
            // !FAKE: c1xx; neutral stand-in local; the PDB records no local for the value retail keeps in edx
            unsigned int v2 = minValue == maxValue ? minValue : BeepLib::Random() % (maxValue - minValue) + minValue;
            samples[i * 2 + offset] = v2 > 0xFFFF ? 0xFFFF : v2;
        }
    } else if (!_stricmp(pattern.c_str(), "sine") && cycleLen > 0.0f) {
        // !FAKE: c1xx; neutral stand-in local; the PDB records no local for the amplitude retail keeps on the x87 stack
        float v3 = minValue != maxValue ? (maxValue - minValue) * 0.5f : 0.0f;
        float spc = cycleLen * _rate;
        // !FAKE: c1xx; neutral stand-in local; the PDB records no local for the offset retail keeps on the x87 stack
        float v5 = _rate * cycleOffset;
        for (int i = 0; i < nsamples; i++) {
            unsigned int v2 = (unsigned int)(((float)sin((i + v5) / spc * 2 * 3.14159265358979323846) + 1.0f) * v3) + minValue;
            samples[offset + i * 2] = v2 > 0xFFFF ? 0xFFFF : v2;
        }
    } else if (!_stricmp(pattern.c_str(), "square") && cycleLen > 0.0f) {
        float spc = cycleLen * _rate;
        float v5 = _rate * cycleOffset;
        for (int i = 0; i < nsamples; i++) {
            // !FAKE: c1xx; neutral stand-in local; the PDB records no local for the sine retail keeps on the x87 stack
            float v6 = (float)sin((i + v5) / spc * 2 * 3.14159265358979323846);
            unsigned int v2 = v6 >= 0.0f ? maxValue : minValue;
            samples[offset + i * 2] = v2 > 0xFFFF ? 0xFFFF : v2;
        }
    } else if (!_stricmp(pattern.c_str(), "sawtoothleft") && cycleLen > 0.0f) {
        float v3 = minValue != maxValue ? (float)(maxValue - minValue) : 0.0f;
        // !FAKE: c1xx; neutral stand-in local; the PDB records no local for the cycle length retail keeps in ebx
        unsigned int v4 = (unsigned int)(cycleLen * _rate);
        int so = (int)(_rate * cycleOffset);
        for (int i = 0; i < nsamples; i++) {
            unsigned int v2 = (unsigned int)((so + i) % v4 / (float)v4 * v3) + minValue;
            samples[offset + i * 2] = v2 > 0xFFFF ? 0xFFFF : v2;
        }
    } else if (!_stricmp(pattern.c_str(), "sawtoothright") && cycleLen > 0.0f) {
        float v3 = minValue != maxValue ? (float)(maxValue - minValue) : 0.0f;
        unsigned int v4 = (unsigned int)(cycleLen * _rate);
        int so = (int)(_rate * cycleOffset);
        for (int i = 0; i < nsamples; i++) {
            unsigned int v2 = (unsigned int)((1.0f - (so + i) % v4 / (float)v4) * v3) + minValue;
            samples[i * 2 + offset] = v2 > 0xFFFF ? 0xFFFF : v2;
        }
    } else if (!_stricmp(pattern.c_str(), "adsr")) {
        unsigned int n = 0;
        // !FAKE: c2 loop strength reduction; stand-in pointer local; the PDB records no local for the pointer retail walks in ebx
        unsigned short* v7 = samples;
        unsigned int sustainValue = (block->GetIntRecord("sustain", 0) < 0 ? 0 : block->GetIntRecord("sustain", 0)) * vscale / 100 > 0xFFFF
            ? 0xFFFF
            : (block->GetIntRecord("sustain", 0) < 0 ? 0 : block->GetIntRecord("sustain", 0)) * vscale / 100;
        float attackt = block->GetFloatRecord("attacktime", 0.0);
        int ns = (int)(_rate * attackt);
        if (ns > 0) {
            float v3 = minValue != maxValue ? (float)(maxValue - minValue) : 0.0f;
            for (int i = 0; i < ns && n < nsamples; i++, n++, v7 += 2) {
                unsigned int v2 = (unsigned int)((float)i / ns * v3 + minValue);
                v7[offset] = v2 > 0xFFFF ? 0xFFFF : v2;
            }
        }
        float decayt = block->GetFloatRecord("decaytime", 0.0);
        ns = (int)(_rate * decayt);
        if (ns > 0) {
            float v3 = sustainValue != maxValue ? (float)(maxValue - sustainValue) : 0.0f;
            for (int i = 0; i < ns && n < nsamples; i++, n++, v7 += 2) {
                unsigned int v2 = (unsigned int)((1.0f - (float)i / ns) * v3 + sustainValue);
                v7[offset] = v2 > 0xFFFF ? 0xFFFF : v2;
            }
        }
        float sustaint = block->GetFloatRecord("sustaintime", 0.0);
        ns = (int)(_rate * sustaint);
        if (ns > 0) {
            for (int i = 0; i < ns && n < nsamples; i++, n++, v7 += 2) {
                v7[offset] = sustainValue;
            }
        }
        float releaset = block->GetFloatRecord("releasetime", 0.0);
        ns = (int)(_rate * releaset);
        if (ns > 0) {
            float v3 = minValue != sustainValue ? (float)(sustainValue - minValue) : 0.0f;
            for (int i = 0; i < ns && n < nsamples; i++, n++, v7 += 2) {
                unsigned int v2 = (unsigned int)((1.0f - (float)i / ns) * v3 + minValue);
                v7[offset] = v2 > 0xFFFF ? 0xFFFF : v2;
            }
        }
        unsigned int v2 = minValue > 0xFFFF ? 0xFFFF : minValue;
        for (; n < nsamples; n++, v7 += 2)
            v7[offset] = v2;
    } else {
        for (int i = 0; i < nsamples; i++)
            samples[i * 2 + offset] = 0;
    }
}
#endif

// FUNCTION: USA 0x000D273A
// PROTOTYPE: PREVIEW 0x004BD9F5 identical
// NAME: proto-pdb:default.pdb
void RumbleResource::GenerateSamples(unsigned short* samples, bool& looped) const
{
    // !FAKE: c1xx; neutral stand-in local; the PDB records no local for the count retail keeps in ebx
    unsigned int v1 = SamplesRequired();
    looped = _rumble->GetBoolRecord("Looped", false);
    const BeepTDF* left = _rumble->FindBlock("LeftMotor", false);
    if (left) {
        GenSamples(left, samples, v1, 0);
    } else {
        // !FAKE: c2 loop strength reduction; stand-in pointer local; retail walks a pointer here, the index form keeps [ecx+eax*4]
        unsigned short* v3 = samples;
        for (unsigned int v2 = 0; v2 < v1; v2++) {
            *v3 = 0;
            v3 += 2;
        }
    }
    const BeepTDF* right = _rumble->FindBlock("RightMotor", false);
    if (right) {
        GenSamples(right, samples, v1, 1);
    } else {
        for (unsigned int v2 = 0; v2 < v1; v2++)
            samples[v2 * 2 + 1] = 0;
    }
}

// FUNCTION: USA 0x000D2821
// PROTOTYPE: PREVIEW 0x004BDADC identical
// NAME: proto-pdb:default.pdb
RumbleManager::RumbleManager()
{
    SetExtension(".rbl");
}
