#include "../../../include/decomp.h"

struct GLYPH_ATTR { // NAME: proto-pdb:default.pdb
    float tu1;                         // 0x00
    float tv1;                         // 0x04
    float tu2;                         // 0x08
    float tv2;                         // 0x0C
    short wOffset;                     // 0x10
    short wWidth;                      // 0x12
    short wAdvance;                    // 0x14
};
DECOMP_SIZE_ASSERT(GLYPH_ATTR, 0x18);

struct _D3DDEVICE_CREATION_PARAMETERS { // NAME: proto-pdb:default.pdb
    unsigned int AdapterOrdinal;       // 0x00
    int DeviceType;                    // 0x04 enum _D3DDEVTYPE
    void* hFocusWindow;                // 0x08 HWND__*
    unsigned long BehaviorFlags;       // 0x0C
};
DECOMP_SIZE_ASSERT(_D3DDEVICE_CREATION_PARAMETERS, 0x10);

extern "C" void __stdcall D3DDevice_GetCreationParameters(_D3DDEVICE_CREATION_PARAMETERS* pParameters); // src proto-pdb:default.pdb D3DDevice_GetCreationParameters
void* operator new[](unsigned int size, const char* file, int line);

struct XBRESOURCE;  // NAME: proto-pdb:default.pdb
struct D3DBaseTexture; // NAME: proto-pdb:default.pdb

enum _D3DTEXTURESTAGESTATETYPE { // NAME: proto-pdb:default.pdb
    D3DTSS_MAGFILTER = 0x3,
    D3DTSS_MINFILTER = 0x4,
    D3DTSS_MAX = 0x20
};
extern "C" unsigned long D3D__DirtyFlags; // src proto-pdb:default.pdb D3D__DirtyFlags
extern "C" unsigned long D3D__TextureState[4][D3DTSS_MAX]; // src proto-pdb:default.pdb D3D__TextureState
extern "C" void __stdcall D3DDevice_End(); // src proto-pdb:default.pdb D3DDevice_End
extern "C" void __stdcall D3DDevice_SetTexture(unsigned long, D3DBaseTexture*); // src proto-pdb:default.pdb D3DDevice_SetTexture
extern "C" void __fastcall D3DDevice_SetRenderState_Simple(unsigned long, unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_Simple
extern "C" void __stdcall D3DDevice_SetRenderState_FillMode(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_FillMode
extern "C" void __stdcall D3DDevice_SetRenderState_CullMode(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_CullMode
extern "C" void __stdcall D3DDevice_SetRenderState_ZEnable(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_ZEnable
extern "C" void __stdcall D3DDevice_SetRenderState_StencilEnable(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_StencilEnable
extern "C" void __stdcall D3DDevice_SetRenderState_EdgeAntiAlias(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetRenderState_EdgeAntiAlias
extern "C" void __stdcall D3DDevice_SetPixelShader(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetPixelShader
extern "C" unsigned long D3D__RenderState[]; // src proto-pdb:default.pdb D3D__RenderState
extern "C" void __stdcall D3DDevice_GetPixelShader(unsigned long*); // src proto-pdb:default.pdb D3DDevice_GetPixelShader
extern "C" void __stdcall D3DDevice_SetVertexShader(unsigned long); // src proto-pdb:default.pdb D3DDevice_SetVertexShader
extern "C" void __stdcall D3DDevice_Begin(unsigned long); // src proto-pdb:default.pdb D3DDevice_Begin
struct D3DTexture;  // NAME: proto-pdb:default.pdb
struct D3DResource;

extern "C" void __stdcall D3DResource_Register(D3DResource* pThis, void* pBase); // src proto-pdb:default.pdb D3DResource_Register
extern "C" unsigned long __stdcall D3DResource_AddRef(D3DResource* pThis); // src proto-pdb:default.pdb D3DResource_AddRef

struct D3DResource { // NAME: proto-pdb:default.pdb
    unsigned long AddRef() { return D3DResource_AddRef(this); }
    void Register(void* pBase) { D3DResource_Register(this, pBase); }

    unsigned long Common;              // 0x00
    unsigned long Data;                // 0x04
    unsigned long Lock;                // 0x08
};

namespace std {

template<class _Elem>
struct char_traits {};

template<class _Ty>
class allocator {};

template<class _Elem, class _Traits = char_traits<_Elem>, class _Ax = allocator<_Elem> >
class basic_string {
public:
    const _Elem* c_str() const { return _Myptr(); }
    unsigned int size() const { return _Mysize; }

    enum { _BUF_SIZE = 16 / sizeof(_Elem) < 1 ? 1 : 16 / sizeof(_Elem) };

protected:
    _Ax _Alval;         // 0x00
    union _Bxty { // src proto-pdb:default.pdb _Bxty
        _Elem _Buf[_BUF_SIZE];
        _Elem* _Ptr;
    } _Bx;              // 0x04

public:
    const _Elem* _Myptr() const { return (_BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf); }

    unsigned int _Mysize; // 0x14
    unsigned int _Myres;  // 0x18
};

}

extern "C" unsigned int __cdecl mbstowcs(unsigned short*, const char*, unsigned int); // src proto-pdb:default.pdb mbstowcs

class CXBPackedResource { // NAME: proto-pdb:default.pdb
public:
    CXBPackedResource();
    ~CXBPackedResource();
    D3DResource* RegisterResource(D3DResource* pResource) const;
    void Destroy();

    unsigned char* m_pSysMemData;      // 0x00
    unsigned long m_dwSysMemDataSize;  // 0x04
    unsigned char* m_pVidMemData;      // 0x08
    unsigned long m_dwVidMemDataSize;  // 0x0C
    XBRESOURCE* m_pResourceTags;       // 0x10
    unsigned long m_dwNumResourceTags; // 0x14
};

DECOMP_SIZE_ASSERT(CXBPackedResource, 0x18);

class CXBFont { // NAME: proto-pdb:default.pdb
public:
    CXBFont();
    ~CXBFont();
    long Destroy();
    long Create(D3DTexture* pFontTexture, void* pFontData);
    long CreateShaders();
    long Begin();
    long End();
    void SetScaleFactors(float fXScaleFactor, float fYScaleFactor);
    void SetBaseScaleFactors(float fXScaleFactor, float fYScaleFactor);
    float GetScalingCode(const unsigned short* str) const;
    float GetTextWidth(const unsigned short* strText) const;
    long DrawText(float fOriginX, float fOriginY, unsigned long dwColor, const unsigned short* strText, unsigned long dwFlags, float fMaxPixelWidth);
    long DrawText(float sx, float sy, unsigned long dwColor, const std::basic_string<char>& str, unsigned long dwFlags, float fMaxPixelWidth);

    float m_fFontHeight;                // 0x00
    float m_fFontTopPadding;            // 0x04
    float m_fFontBottomPadding;         // 0x08
    float m_fFontYAdvance;              // 0x0C
    float m_fXScaleFactor;              // 0x10
    float m_fYScaleFactor;              // 0x14
    float m_fSlantFactor;               // 0x18
    float m_verticalSpacing;            // 0x1C
    float m_fXBaseScaleFactor;          // 0x20
    float m_fYBaseScaleFactor;          // 0x24
    float m_fCursorX;                   // 0x28
    float m_fCursorY;                   // 0x2C
    unsigned short m_cMaxGlyph;         // 0x30
    short* m_TranslatorTable;           // 0x34
    unsigned long m_dwNumGlyphs;        // 0x38
    GLYPH_ATTR* m_Glyphs;               // 0x3C
    int m_bSaveState;                   // 0x40
    unsigned long m_dwSavedState[16];   // 0x44
    CXBPackedResource m_xprResource;    // 0x84
    D3DTexture* m_pFontTexture;         // 0x9C
    unsigned long m_dwNestedBeginCount; // 0xA0

    static unsigned long m_dwFontVertexShader;
    static unsigned long m_dwFontPixelShader;
};

DECOMP_SIZE_ASSERT(CXBFont, 0xA4);

#ifdef NON_MATCHING
// name: proto PDB S_LDATA32 g_CurrentFont (module symbols, type const CXBFont*); pinned _g_CurrentFont 0x00239964
// (D162, docs/evidence/compiler_pin.md:919); helper of the guarded WordWrapCallback below
static const CXBFont* g_CurrentFont;
#endif

// FUNCTION: USA 0x000FF5F3
// PROTOTYPE: PREVIEW 0x004EA1A0 identical
// NAME: proto-pdb:default.pdb
D3DResource* CXBPackedResource::RegisterResource(D3DResource* pResource) const
{
    if (pResource && (pResource->Common & 0xFFFF) == 1) {
        pResource->Register(m_pVidMemData);
        pResource->AddRef();
    }
    return pResource;
}

// FUNCTION: USA 0x000FF61D
// PROTOTYPE: PREVIEW 0x004EA1CA identical
// NAME: proto-pdb:default.pdb
CXBFont::CXBFont()
{
    m_fFontHeight = 36.0f;
    m_fFontTopPadding = 0.0f;
    m_fFontBottomPadding = 0.0f;
    m_fFontYAdvance = 36.0f;
    m_pFontTexture = 0;
    m_dwNumGlyphs = 0;
    m_Glyphs = 0;
    m_cMaxGlyph = 0;
    m_TranslatorTable = 0;
    m_fCursorX = 0.0f;
    m_fCursorY = 0.0f;
    m_fXScaleFactor = 1.0f;
    m_fYScaleFactor = 1.0f;
    m_fSlantFactor = 0.0f;
    m_verticalSpacing = 0.0f;
    m_fXBaseScaleFactor = 1.0f;
    m_fYBaseScaleFactor = 1.0f;
    m_dwNestedBeginCount = 0;
}

// FUNCTION: USA 0x000FF74D
// PROTOTYPE: PREVIEW 0x004EA2FA identical
// NAME: proto-pdb:default.pdb
long CXBFont::Create(D3DTexture* pFontTexture, void* pFontData)
{
    m_pFontTexture = pFontTexture;
    // !FAKE: c2 register allocation; stand-in local; the data cursor (no PDB local)
    unsigned char* p = (unsigned char*)pFontData + 8;
    // !FAKE: c2 register allocation; stand-in local; the file version (no PDB local)
    unsigned long v0 = *(unsigned long*)p;
    p += 4;
    if (v0 == 4) {
        m_fFontHeight = (float)*(unsigned long*)p;
        p += 4;
        m_fFontYAdvance = m_fFontHeight;
        float fTexWidth = (float)*(unsigned long*)p;
        p += 4;
        float fTexHeight = (float)*(unsigned long*)p;
        p += 4;
        p += 4;
        // !FAKE: c2 register allocation; stand-in local; the low glyph kept in di (no PDB local)
        unsigned short v1 = *(unsigned short*)p;
        p += 2;
        m_cMaxGlyph = *(unsigned short*)p;
        p += 2;
        p += 4;
        m_Glyphs = (GLYPH_ATTR*)p;
        // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__, ours differs
        m_TranslatorTable = new("\\beep\\vendor\\Microsoft\\XbCommon\\xbfont.cpp", 259) short[m_cMaxGlyph + 1];
        // !FAKE: c2 loop; stand-in loop counter; no PDB local
        for (unsigned short v2 = 0; v2 <= m_cMaxGlyph; v2++) {
            if (v2 < v1) {
                m_TranslatorTable[v2] = 0;
            } else {
                m_TranslatorTable[v2] = v2 - v1;
                // !FAKE: c2 register allocation; stand-in local; the glyph kept in eax (no PDB local)
                GLYPH_ATTR* v3 = &m_Glyphs[m_TranslatorTable[v2]];
                v3->wWidth++;
                v3->tu1 *= (fTexWidth - 1.0f) / fTexWidth;
                v3->tv1 *= (fTexHeight - 1.0f) / fTexHeight;
                v3->tu2 *= (fTexWidth - 1.0f) / fTexWidth;
                v3->tv2 *= (fTexHeight - 1.0f) / fTexHeight;
            }
        }
        m_fFontHeight += 1.0f;
    } else if (v0 == 5) {
        m_fFontHeight = *(float*)p;
        p += 4;
        m_fFontTopPadding = *(float*)p;
        p += 4;
        m_fFontBottomPadding = *(float*)p;
        p += 4;
        m_fFontYAdvance = *(float*)p;
        p += 4;
        m_cMaxGlyph = *(unsigned short*)p;
        p += 2;
        m_TranslatorTable = (short*)p;
        p += 2 * (m_cMaxGlyph + 1);
        m_dwNumGlyphs = *(unsigned long*)p;
        p += 4;
        m_Glyphs = (GLYPH_ATTR*)p;
    } else {
        return 0x80004005;
    }
    if (CreateShaders() < 0)
        return 0x80004005;
    _D3DDEVICE_CREATION_PARAMETERS d3dcp;
    D3DDevice_GetCreationParameters(&d3dcp);
    m_bSaveState = 1;
    return 0;
}

// FUNCTION: USA 0x000FF8C4
// PROTOTYPE: PREVIEW 0x004EA471 identical
// NAME: proto-pdb:default.pdb
long CXBFont::Destroy()
{
    m_xprResource.Destroy();
    m_fFontHeight = 0.0f;
    m_fFontTopPadding = 0.0f;
    m_fFontBottomPadding = 0.0f;
    m_fFontYAdvance = 0.0f;
    m_pFontTexture = 0;
    m_dwNumGlyphs = 0;
    m_Glyphs = 0;
    m_cMaxGlyph = 0;
    m_TranslatorTable = 0;
    m_dwNestedBeginCount = 0;
    return 0;
}

// FUNCTION: USA 0x000FF902
// PROTOTYPE: PREVIEW 0x004EA4AF identical
// NAME: proto-pdb:default.pdb
void CXBFont::SetScaleFactors(float fXScaleFactor, float fYScaleFactor)
{
    m_fXScaleFactor = fXScaleFactor;
    m_fYScaleFactor = fYScaleFactor;
}

// FUNCTION: USA 0x000FF913
// PROTOTYPE: PREVIEW 0x004EA4C0 identical
// NAME: proto-pdb:default.pdb
void CXBFont::SetBaseScaleFactors(float fXScaleFactor, float fYScaleFactor)
{
    m_fXBaseScaleFactor = fXScaleFactor;
    m_fYBaseScaleFactor = fYScaleFactor;
}

// FUNCTION: USA 0x000FF924
// NAME: proto-pdb:default.pdb
long CXBFont::Begin()
{
    if (m_dwNestedBeginCount == 0) {
        if (m_bSaveState) {
            // !FAKE: inliner; hand forms of the XDK inline D3DDevice::GetRenderState/GetTextureStageState bodies (D3D__RenderState reads); retail expands them here, no before/after recorded
            // Stands in for: D3DDevice::GetRenderState(D3DRS_ALPHABLENDENABLE, &m_dwSavedState[0]); ... (SRCBLEND, DESTBLEND, ALPHATESTENABLE, ALPHAREF, ALPHAFUNC, FILLMODE, CULLMODE, ZENABLE, STENCILENABLE, EDGEANTIALIAS: [1]..[10]); GetTextureStageState(0, D3DTSS_MINFILTER, &[11]), (0, D3DTSS_MAGFILTER, &[12])
            m_dwSavedState[0] = D3D__RenderState[0x3B];
            m_dwSavedState[1] = D3D__RenderState[0x3E];
            m_dwSavedState[2] = D3D__RenderState[0x3F];
            m_dwSavedState[3] = D3D__RenderState[0x3C];
            m_dwSavedState[4] = D3D__RenderState[0x3D];
            m_dwSavedState[5] = D3D__RenderState[0x3A];
            m_dwSavedState[6] = D3D__RenderState[0x8B];
            m_dwSavedState[7] = D3D__RenderState[0x93];
            m_dwSavedState[8] = D3D__RenderState[0x8F];
            m_dwSavedState[9] = D3D__RenderState[0x90];
            m_dwSavedState[10] = D3D__RenderState[0x97];
            m_dwSavedState[11] = D3D__TextureState[0][D3DTSS_MINFILTER];
            m_dwSavedState[12] = D3D__TextureState[0][D3DTSS_MAGFILTER];
            D3DDevice_GetPixelShader(&m_dwSavedState[13]);
        }
        D3DDevice_SetTexture(0, (D3DBaseTexture*)m_pFontTexture);
        D3DDevice_SetVertexShader(m_dwFontVertexShader);
        D3DDevice_SetPixelShader(m_dwFontPixelShader);
        // !FAKE: inliner; hand forms of the XDK inline D3DDevice::SetRenderState bodies (encoded simple-state methods); retail expands them here, no before/after recorded
        // Stands in for: D3DDevice::SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE); ... (SRCBLEND, DESTBLEND, ALPHATESTENABLE, ALPHAREF, ALPHAFUNC, FILLMODE, CULLMODE, ZENABLE, STENCILENABLE, EDGEANTIALIAS)
        D3DDevice_SetRenderState_Simple(0x40304, 1);
        D3DDevice_SetRenderState_Simple(0x40344, 0x302);
        D3DDevice_SetRenderState_Simple(0x40348, 0x303);
        D3DDevice_SetRenderState_Simple(0x40300, 1);
        D3DDevice_SetRenderState_Simple(0x40340, 8);
        D3DDevice_SetRenderState_Simple(0x4033C, 0x206);
        D3DDevice_SetRenderState_FillMode(0x1B02);
        D3DDevice_SetRenderState_CullMode(0x901);
        D3DDevice_SetRenderState_ZEnable(0);
        D3DDevice_SetRenderState_StencilEnable(0);
        D3DDevice_SetRenderState_EdgeAntiAlias(0);
        // !FAKE: inliner; hand form of the XDK inline D3DDevice::SetTextureStageState bodies; retail expands them here, no before/after recorded
        // Stands in for: D3DDevice::SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_LINEAR); SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
        D3D__DirtyFlags |= 1 << 0;
        D3D__TextureState[0][D3DTSS_MINFILTER] = 2;
        D3D__DirtyFlags |= 1 << 0;
        D3D__TextureState[0][D3DTSS_MAGFILTER] = 2;
        D3DDevice_Begin(8);
    }
    m_dwNestedBeginCount++;
    return 0;
}

// FUNCTION: USA 0x000FFA6E
// PROTOTYPE: PREVIEW 0x004EA61B identical
// NAME: proto-pdb:default.pdb
long CXBFont::End()
{
    if (m_dwNestedBeginCount == 0)
        return 0x80004005;
    if (--m_dwNestedBeginCount)
        return 1;
    D3DDevice_End();
    if (m_bSaveState) {
        D3DDevice_SetTexture(0, 0);
        // !FAKE: inliner; hand forms of the XDK inline D3DDevice::SetRenderState bodies (encoded simple-state methods); retail expands them here, no before/after recorded
        // Stands in for: D3DDevice::SetRenderState(D3DRS_ALPHABLENDENABLE, m_dwSavedState[0]); ... (D3DRS_SRCBLEND, DESTBLEND, ALPHATESTENABLE, ALPHAREF, ALPHAFUNC, FILLMODE, CULLMODE, ZENABLE, STENCILENABLE, EDGEANTIALIAS: [1]..[10])
        D3DDevice_SetRenderState_Simple(0x40304, m_dwSavedState[0]);
        D3DDevice_SetRenderState_Simple(0x40344, m_dwSavedState[1]);
        D3DDevice_SetRenderState_Simple(0x40348, m_dwSavedState[2]);
        D3DDevice_SetRenderState_Simple(0x40300, m_dwSavedState[3]);
        D3DDevice_SetRenderState_Simple(0x40340, m_dwSavedState[4]);
        D3DDevice_SetRenderState_Simple(0x4033C, m_dwSavedState[5]);
        D3DDevice_SetRenderState_FillMode(m_dwSavedState[6]);
        D3DDevice_SetRenderState_CullMode(m_dwSavedState[7]);
        D3DDevice_SetRenderState_ZEnable(m_dwSavedState[8]);
        D3DDevice_SetRenderState_StencilEnable(m_dwSavedState[9]);
        D3DDevice_SetRenderState_EdgeAntiAlias(m_dwSavedState[10]);
        // !FAKE: inliner; neutral argument locals; the inline's Value is loaded before its body (match_one 96.72 -> 100.0)
        // Stands in for: D3DDevice::SetTextureStageState(0, D3DTSS_MINFILTER, m_dwSavedState[11]);
        unsigned long v0 = m_dwSavedState[11];
        D3D__DirtyFlags |= 1 << 0;
        D3D__TextureState[0][D3DTSS_MINFILTER] = v0;
        // !FAKE: inliner; neutral argument local; the inline's Value is loaded before its body (match_one 96.72 -> 100.0)
        // Stands in for: D3DDevice::SetTextureStageState(0, D3DTSS_MAGFILTER, m_dwSavedState[12]);
        unsigned long v1 = m_dwSavedState[12];
        D3D__DirtyFlags |= 1 << 0;
        D3D__TextureState[0][D3DTSS_MAGFILTER] = v1;
        D3DDevice_SetPixelShader(m_dwSavedState[13]);
    }
    return 0;
}

// FUNCTION: USA 0x000FFB46
// PROTOTYPE: PREVIEW 0x004EA6F3 identical
// NAME: proto-pdb:default.pdb
float CXBFont::GetScalingCode(const unsigned short* str) const
{
    if (str && str[0] && str[1] && str[2] && str[0] >= '0' && str[0] <= '9' && str[1] == '.' && str[2] >= '0'
        && str[2] <= '9')
        return (str[2] - '0') * 0.1f + (double)(str[0] - '0');
    return -1.0f;
}

// FUNCTION: USA 0x000FFBB4
// PROTOTYPE: PREVIEW 0x004EA761 identical
// NAME: proto-pdb:default.pdb
CXBFont::~CXBFont()
{
    Destroy();
}

// FUNCTION: USA 0x000FFE20
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match; wall: relink refuses `xbfont.obj: .bss at 0x00239964 lies in retail .data`:
// the D162 static g_CurrentFont emits to .bss (also with `= 0`), retail holds it in .data; an extern "C" form relinks but
// fails provenance src-pdb (`g_CurrentFont` not in default.pdb names). Lift: a relink/D162 rule for zero statics in .data
float WordWrapCallback(unsigned short c)
{
    unsigned short myString[2];
    myString[0] = c;
    myString[1] = 0;
    return g_CurrentFont->GetTextWidth(myString);
}
#endif

// FUNCTION: USA 0x0010020A
// NAME: proto-pdb:default.pdb
long CXBFont::DrawText(float sx, float sy, unsigned long dwColor, const std::basic_string<char>& str, unsigned long dwFlags, float fMaxPixelWidth)
{
    unsigned short buf[512];
    mbstowcs(buf, str.c_str(), str.size() + 1);
    return DrawText(sx, sy, dwColor, buf, dwFlags, fMaxPixelWidth);
}
