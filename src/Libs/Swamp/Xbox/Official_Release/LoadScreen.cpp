#include "../../../../include/decomp.h"
#include <xmmintrin.h>

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { _RefCount++; }
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

struct D3DTexture; // NAME: proto-pdb:default.pdb
struct D3DDevice; // NAME: proto-pdb:default.pdb

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    D3DTexture* GetTexture() const;

    char field_24[0x30 - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(TextureResource, 0x30);

class TextureResource;

template<class T>
class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle&);
    T& operator()() { return *_Resource; }
    bool IsValid() const { return _Resource != 0; }
    T* _Resource;                      // 0x00
};
DECOMP_SIZE_ASSERT(ResourceHandle<TextureResource>, 0x4);

// visible body: cl 13.10 /O1 elides a null temporary's dtor after operator= only with it (C0136)
template <class T> ResourceHandle<T>& ResourceHandle<T>::operator=(const ResourceHandle& h)
{
    if (_Resource)
        _Resource->SubRef();
    _Resource = h._Resource;
    if (_Resource)
        _Resource->AddRef();
    return *this;
}

struct D3DResource { // NAME: proto-pdb:default.pdb
    unsigned long Release();

    unsigned long Common;              // 0x00
    unsigned long Data;                // 0x04
    unsigned long Lock;                // 0x08
};
DECOMP_SIZE_ASSERT(D3DResource, 0xC);

struct D3DPixelContainer : public D3DResource { // NAME: proto-pdb:default.pdb
    unsigned long Format;              // 0x0C
    unsigned long Size;                // 0x10
};
DECOMP_SIZE_ASSERT(D3DPixelContainer, 0x14);

struct D3DBaseTexture; // NAME: proto-pdb:default.pdb

struct D3DSurface : public D3DPixelContainer { // NAME: proto-pdb:default.pdb
    D3DBaseTexture* Parent;            // 0x14
};
DECOMP_SIZE_ASSERT(D3DSurface, 0x18);

enum _D3DFORMAT { // NAME: proto-pdb:default.pdb
    D3DFMT_LIN_X8R8G8B8 = 0x1E,
};

struct _D3DSURFACE_DESC { // NAME: proto-pdb:default.pdb
    _D3DFORMAT Format;                 // 0x00
    unsigned long Type;                // 0x04 enum _D3DRESOURCETYPE
    unsigned long Usage;               // 0x08
    unsigned int Size;                 // 0x0C
    unsigned long MultiSampleType;     // 0x10
    unsigned int Width;                // 0x14
    unsigned int Height;               // 0x18
};
DECOMP_SIZE_ASSERT(_D3DSURFACE_DESC, 0x1C);

extern "C" D3DSurface* __stdcall D3DDevice_GetPersistedSurface2(); // NAME: proto-pdb:default.pdb
extern "C" D3DSurface* __stdcall D3DDevice_GetDepthStencilSurface2(); // NAME: proto-pdb:default.pdb
extern "C" long __stdcall D3DDevice_SetRenderTarget(D3DSurface* pRenderTarget, D3DSurface* pNewZStencil); // NAME: proto-pdb:default.pdb
extern "C" long __stdcall D3DSurface_GetDesc(D3DSurface* pSurface, _D3DSURFACE_DESC* pDesc); // NAME: proto-pdb:default.pdb
extern "C" D3DSurface* __stdcall D3DTexture_GetSurfaceLevel2(D3DTexture* pTexture, unsigned int Level); // NAME: proto-pdb:default.pdb
extern "C" unsigned long __stdcall D3DResource_Release(D3DResource* pResource); // NAME: proto-pdb:default.pdb
extern "C" long __stdcall D3DXCheckTextureRequirements(D3DDevice* pDevice, unsigned int* pWidth, unsigned int* pHeight, unsigned int* pNumMipLevels, unsigned long Usage, _D3DFORMAT* pFormat, unsigned long Pool); // NAME: proto-pdb:default.pdb
extern "C" long __stdcall D3DXLoadSurfaceFromSurface(D3DSurface* pDestSurface, const void* pDestPalette, const void* pDestRect, D3DSurface* pSrcSurface, const void* pSrcPalette, const void* pSrcRect, unsigned long Filter, unsigned long ColorKey); // NAME: proto-pdb:default.pdb

inline unsigned long D3DResource::Release() { return D3DResource_Release(this); }

struct D3DBaseTexture; // NAME: proto-pdb:default.pdb
extern "C" void __fastcall D3DDevice_SetRenderState_Simple(unsigned long, unsigned long); // NAME: proto-pdb:default.pdb
extern "C" void __stdcall D3DDevice_SetTexture(unsigned long, D3DBaseTexture*); // NAME: proto-pdb:default.pdb
extern "C" void __stdcall D3DDevice_DrawVerticesUP(unsigned long, unsigned int, const void*, unsigned int); // NAME: proto-pdb:default.pdb
extern "C" unsigned long D3D__DirtyFlags; // NAME: proto-pdb:default.pdb
extern "C" unsigned long D3D__TextureState[4][0x20]; // NAME: proto-pdb:default.pdb

struct Vector2 { // NAME: proto-pdb:default.pdb
    void Set(float u_, float v_) { u = u_; v = v_; }

    float u;                           // 0x00
    float v;                           // 0x04
};
DECOMP_SIZE_ASSERT(Vector2, 0x8);

struct Vector4 { // NAME: proto-pdb:default.pdb
    void Set(float x_, float y_, float z_, float w_) { x = x_; y = y_; z = z_; w = w_; }

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Vector4, 0x10);

struct Vertex2D { // NAME: proto-pdb:default.pdb
    Vertex2D() {}
    static unsigned int FormatFlags() { return 0x144; }

    Vector4 loc;                       // 0x00
    unsigned int color;                // 0x10
    Vector2 tex;                       // 0x14
};
DECOMP_SIZE_ASSERT(Vertex2D, 0x1C);

struct D3DTexture { // NAME: proto-pdb:default.pdb
    long GetSurfaceLevel(unsigned int Level, D3DSurface** ppSurfaceLevel) { *ppSurfaceLevel = D3DTexture_GetSurfaceLevel2(this, Level); return 0; }
};

struct D3DDevice { // NAME: proto-pdb:default.pdb
    static long GetDepthStencilSurface(D3DSurface** ppZStencilSurface) { *ppZStencilSurface = D3DDevice_GetDepthStencilSurface2(); return 0; }
    static long GetPersistedSurface(D3DSurface** ppSurface) { *ppSurface = D3DDevice_GetPersistedSurface2(); return 0; }
};

namespace BeepLib { // NAME: proto-pdb:default.pdb
double GetTime();
}

class TextureManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<TextureResource> CreateTexture(const void*, int, int, _D3DFORMAT, bool);
};

class SwampRenderer { // NAME: proto-pdb:default.pdb
public:
    D3DDevice* GetDevice() const { return _D3DDevice; }
    int GetScreenWidth() const { return _screenWidth; }
    int GetScreenHeight() const { return _screenHeight; }
    bool EnableDepthBuffering(bool);
    void RenderToScreen();
    long SetVertexShader(unsigned long handle);
    void SetBasicPixelShader();
    void SetTexture(unsigned long stage, const ResourceHandle<TextureResource>& tex);
    void SetEmptyTexture(unsigned long stage);

    char field_0[0x20];                // 0x00
    D3DDevice* _D3DDevice;             // 0x20
    char field_24[0x2C - 0x24];        // 0x24
    int _screenWidth;                  // 0x2C
    int _screenHeight;                 // 0x30
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    void IgnoreInput(bool ignore) { _ignoreInput = ignore; }
    float GetSessionTime() const { return _sessionTimePublic; }

    char field_0[0xC];                 // 0x00
    float _sessionTimePublic;          // 0x0C
    char field_10[0x38 - 0x10];        // 0x10
    bool _ignoreInput;                 // 0x38
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    void BeginScene();
    void EndScene();
    SwampInput& GetInput() const { return *_input; }
    SwampRenderer& GetRenderer() const { return *_renderer; }
    TextureManager& GetTextureManager() const { return *_textureManager; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    SwampRenderer* _renderer;          // 0x08
    char field_C[0x38 - 0xC];          // 0x0C
    TextureManager* _textureManager;   // 0x38
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x000DC273
// NAME: proto-pdb:default.pdb
// ??_GLoadScreen: compiler-generated with the vtable LoadScreen's ctor emits (C0024)
class LoadScreen { // NAME: proto-pdb:default.pdb
public:
    LoadScreen();
    virtual ~LoadScreen();                                         // vtable+0x00
    virtual void RenderGameScene() = 0;                            // vtable+0x04
    virtual void RenderLoadScene() = 0;                            // vtable+0x08
    virtual void Update();                                         // vtable+0x10
    virtual void Update(bool, float);                              // vtable+0x0C
    virtual void EndOfTransition(bool);                            // vtable+0x14

    void Transition(bool, float);
    void DisplayLoadScreen();
    void RenderPersisted() const;
    bool HasPersistedImage() const { return _persistedScreen.IsValid(); }

    float _startDisplayTime;           // 0x04
    float _minimumDisplayTime;         // 0x08
    float _loadTime;                   // 0x0C
    float _loadRate;                   // 0x10
    D3DSurface _loadScreen;            // 0x14
    ResourceHandle<TextureResource> _persistedScreen; // 0x2C
private:
    void RenderScreen(float, bool) const;
};
DECOMP_SIZE_ASSERT(LoadScreen, 0x30);

// FUNCTION: USA 0x000DC10A
// PROTOTYPE: PREVIEW 0x004C7641 identical
// NAME: proto-pdb:default.pdb
LoadScreen::~LoadScreen()
{
}

// FUNCTION: USA 0x000DC11B
// PROTOTYPE: PREVIEW 0x004C7653 identical
// NAME: proto-pdb:default.pdb
void LoadScreen::DisplayLoadScreen()
{
    double time = BeepLib::GetTime();
    if (_loadTime > 0.0f && _loadTime + _loadRate > time)
        return;
    _loadTime = time;
    Update();
    g_swamp->BeginScene();
    RenderLoadScene();
    g_swamp->EndScene();
}

// 7.1 T10.c3: re-test 97.64 unchanged, first diff +0x33 (retail stores txtmgr, then reloads g_swamp); no pin need,
// a codegen-order wall; PDB locals/types already as drafted
// 7.3 T19.c3: re-check 97.64, first diff +0x33 (g_swamp reload) unchanged
// FUNCTION: USA 0x000DC16E
// PROTOTYPE: PREVIEW 0x004C76A6 identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 97.64, bytes mismatch (retail reloads g_swamp after storing txtmgr; ours reuses it, -5 B) (4.3 T9.c3);
// 4.4 T4.c6: vtable slots now pinned, codegen wall only; tried dev after GetPersistedSurface: 91.92, reverted
LoadScreen::LoadScreen()
    : _startDisplayTime(0.0f), _minimumDisplayTime(0.0f), _loadTime(0.0f), _loadRate(0.33f)
{
    TextureManager& txtmgr = g_swamp->GetTextureManager();
    D3DDevice* dev = g_swamp->GetRenderer().GetDevice();
    D3DSurface* surf;
    D3DDevice::GetPersistedSurface(&surf);
    if (surf) {
        _D3DSURFACE_DESC desc;
        D3DSurface_GetDesc(surf, &desc);
        unsigned int width = desc.Width;
        unsigned int height = desc.Height;
        unsigned int mips = 1;
        _D3DFORMAT format = desc.Format;
        D3DXCheckTextureRequirements(dev, &width, &height, &mips, 0, &format, 1);
        _persistedScreen = txtmgr.CreateTexture(0, width, height, D3DFMT_LIN_X8R8G8B8, false);
        // !FAKE: c1xx front end; stand-in local; the PDB records no local for the level surface
        D3DSurface* p;
        _persistedScreen().GetTexture()->GetSurfaceLevel(0, &p);
        D3DXLoadSurfaceFromSurface(p, 0, 0, surf, 0, 0, 1, 0);
        p->Release();
    }
    // !FAKE: c1xx front end; stand-in local; the PDB records no local for the depth surface
    D3DSurface* tmp;
    D3DDevice::GetDepthStencilSurface(&tmp);
    _loadScreen = *tmp;
    tmp->Release();
    _loadScreen.Format &= ~0xFF00;
    _loadScreen.Format |= D3DFMT_LIN_X8R8G8B8 << 8;
}
#endif

// FUNCTION: USA 0x000DC46C
// PROTOTYPE: PREVIEW 0x004C79A4 identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 93.07, bytes mismatch +0xB (5.2 T12.c22; was 79.41): body from `xor ebx, ebx` on is byte-equal; only the
// first 0x28 B differ: retail loads and stores renderer first, then reloads g_swamp for the input; renderer declared first
// keeps it in ebx (no ebx = 0), declared after the input lines gives retail's allocation but its load comes last (LoadScreen() same reload wall)
// 7.4 T20 M17 fable: volatile local renderer read first: lands in [ebp-8] with ebx = 0, g_swamp reload for the input still absent (275 vs 280 B), 1 run, 95.48; WALL D116 (the reload needs the barred volatile read); draft kept in the baselined form
void LoadScreen::Transition(bool bFromGame, float time)
{
    // !FAKE: c2 register allocation; stand-in local; the PDB records no local for the input (edi in retail)
    SwampInput* p = &g_swamp->GetInput();
    p->IgnoreInput(true);
    float startTime = p->GetSessionTime();
    // !FAKE: c2 register allocation; declared after the input lines so renderer stays in memory (retail loads it first)
    SwampRenderer& renderer = g_swamp->GetRenderer();
    // !FAKE: c2 loop shape; stand-in local; the PDB records no local for the session time (one load at the loop head in retail)
    for (;;) {
        float v1 = p->GetSessionTime();
        if (v1 - startTime > time)
            break;
        float transition = 1.0f;
        if (time != 0.0f)
            transition = (v1 - startTime) / time;
        Update();
        Update(bFromGame, transition);
        g_swamp->BeginScene();
        RenderGameScene();
        bool wasDepth = renderer.EnableDepthBuffering(false);
        D3DDevice_SetRenderTarget(&_loadScreen, 0);
        RenderLoadScene();
        renderer.RenderToScreen();
        RenderScreen(bFromGame ? transition : 1.0f - transition, false);
        renderer.EnableDepthBuffering(wasDepth);
        g_swamp->EndScene();
    }
    _startDisplayTime = _loadTime = BeepLib::GetTime();
    if (HasPersistedImage())
        _persistedScreen = ResourceHandle<TextureResource>();
    p->IgnoreInput(false);
    EndOfTransition(bFromGame);
}
#endif

// FUNCTION: USA 0x000DC28F
// NAME: proto-pdb:default.pdb
void LoadScreen::RenderScreen(float alpha, bool usePersistedScreen) const
{
    // !FAKE: c2 register allocation; stand-in local; renderer held in esi (no PDB local)
    SwampRenderer& renderer = g_swamp->GetRenderer();
    renderer.SetVertexShader(Vertex2D::FormatFlags());
    renderer.SetBasicPixelShader();
    D3DDevice_SetRenderState_Simple(0x40344, 0x302);
    D3DDevice_SetRenderState_Simple(0x40348, 0x303);
    D3DDevice_SetRenderState_Simple(0x40304, 1);
    bool wasDepth = renderer.EnableDepthBuffering(false);
    Vertex2D v[4];
    {
        // !FAKE: c2 float conversion; stand-in local for the cvttss2si operand; no PDB local
        float v1 = alpha * 255.5f;
        // !FAKE: provenance; neutral stand-in loop index; the PDB records no local
        for (int v2 = 0; v2 < 4; v2++)
            v[v2].color = (_mm_cvtt_ss2si(_mm_load_ss(&v1)) << 24) | 0xFFFFFF;
    }
    if (usePersistedScreen)
        renderer.SetTexture(0, _persistedScreen);
    else
        D3DDevice_SetTexture(0, (D3DBaseTexture*)&_loadScreen);
    // !FAKE: inliner; hand form of the inline SwampRenderer::SetTextureStageState bodies; retail constant-folds them
    // Stands in for: renderer.SetTextureStageState(0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP); (0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP)
    D3D__DirtyFlags |= 1 << 0;
    D3D__TextureState[0][0] = 3;
    D3D__TextureState[0][1] = 3;
    const int width = renderer.GetScreenWidth();
    const int height = renderer.GetScreenHeight();
    v[0].tex.Set(0.0f, 0.0f);
    v[1].tex.Set(width, 0.0f);
    v[2].tex.Set(width, height);
    v[3].tex.Set(0.0f, height);
    v[0].loc.Set(0.0f, 0.0f, 0.0f, 1.0f);
    v[1].loc.Set(width - 1, 0.0f, 0.0f, 1.0f);
    v[2].loc.Set(width - 1, height - 1, 0.0f, 1.0f);
    v[3].loc.Set(0.0f, height - 1, 0.0f, 1.0f);
    D3DDevice_DrawVerticesUP(8, 4, v, sizeof(Vertex2D));
    if (usePersistedScreen)
        renderer.SetEmptyTexture(0);
    else
        D3DDevice_SetTexture(0, 0);
    // !FAKE: inliner; hand form of the inline SwampRenderer::SetTextureStageState bodies; retail constant-folds them
    // Stands in for: renderer.SetTextureStageState(0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP); (0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP)
    D3D__DirtyFlags |= 1 << 0;
    D3D__TextureState[0][0] = 1;
    D3D__TextureState[0][1] = 1;
    D3DDevice_SetRenderState_Simple(0x40304, 0);
    renderer.EnableDepthBuffering(wasDepth);
}

// FUNCTION: USA 0x000DC584
// PROTOTYPE: PREVIEW 0x004C7ABC identical
// NAME: proto-pdb:default.pdb
void LoadScreen::RenderPersisted() const
{
    if (HasPersistedImage())
        RenderScreen(1.0f, true);
}
