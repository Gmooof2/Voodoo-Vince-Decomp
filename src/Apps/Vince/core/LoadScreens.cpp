#include "../../../include/decomp.h"
#include <math.h>
// !FAKE: preprocessor; #pragma intrinsic(fmod) compiler directive; retail calls __CIfmod (VinceLoadScreen::RenderLoadScene)
#pragma intrinsic(fmod)

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* s);
    ~basic_string() { _Tidy(true); }
    const E* c_str() const { return _Myptr(); }
protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);
    const E* _Myptr() const { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }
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
}

namespace BeepLib { // NAME: proto-pdb:default.pdb
double GetTime();
}

template <class T> class ResourceHandle; // NAME: proto-pdb:default.pdb
class PixelShaderResource;              // NAME: proto-pdb:default.pdb

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetSessionTime() const { return _sessionTimePublic; }

    char field_0[0xC];                 // 0x00
    float _sessionTimePublic;          // 0x0C
};

struct Matrix { // NAME: proto-pdb:default.pdb
    Matrix() {}

    char field_0[0x40];                // 0x00
};
DECOMP_SIZE_ASSERT(Matrix, 0x40);

struct Vector2 { // NAME: proto-pdb:default.pdb
    Vector2() {}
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

struct DetailVtx { // NAME: proto-pdb:default.pdb
    DetailVtx();
    static unsigned long FormatFlags() { return 0x344; } // retail

    Vector4 loc;                       // 0x00
    unsigned int color;                // 0x10
    Vector2 tex[2];                    // 0x14
};
DECOMP_SIZE_ASSERT(DetailVtx, 0x24);

class SwampRenderer { // NAME: proto-pdb:default.pdb
public:
    void ClearScreen(unsigned int, bool, bool, bool) const;
    long SetVertexShader(unsigned long);
    long SetPixelShader(const ResourceHandle<PixelShaderResource>&);
    void SetBasicPixelShader();
    bool EnableDepthBuffering(bool);
    int GetScreenWidth() const { return _screenWidth; }
    int GetScreenHeight() const { return _screenHeight; }
    int GetScreenSafeWidth() const { return _screenSafeWidth; }

    char field_0[0x2C];                // 0x00
    int _screenWidth;                  // 0x2C
    int _screenHeight;                 // 0x30
    int _screenSafeWidth;              // 0x34
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
};

class PixelShaderManager : public ResourceManager<PixelShaderResource> { // NAME: proto-pdb:default.pdb
};

class SwampScene { // NAME: proto-pdb:default.pdb
public:
    float UpdateScene();
    float RenderScene();
};

class SwampCamera; // NAME: proto-pdb:default.pdb

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }
    SwampRenderer& GetRenderer() const { return *_renderer; }
    SwampScene& GetScene() const { return *_scene; }
    PixelShaderManager& GetPixelShaderManager() const { return *_pixelShaderManager; }
    SwampCamera* GetCamera() const { return _currentCamera; }
    SwampCamera* SetCamera(SwampCamera* camera) { _currentCamera = camera; return camera; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    SwampRenderer* _renderer;          // 0x08
    SwampScene* _scene;                // 0x0C
    char field_10[0x2C - 0x10];        // 0x10
    PixelShaderManager* _pixelShaderManager; // 0x2C
    char field_30[0x40 - 0x30];        // 0x30
    SwampCamera* _currentCamera;       // 0x40
    char field_44[0x68 - 0x44];        // 0x44
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class GameCam; // NAME: proto-pdb:default.pdb

class CameraManager { // NAME: proto-pdb:default.pdb
public:
    void Update() const;
    GameCam* GetBlendedCamera() const;
};

extern CameraManager* g_CameraManager; // NAME: proto-pdb:default.pdb

struct AABox;                // NAME: proto-pdb:default.pdb
struct Vector3;              // NAME: proto-pdb:default.pdb
struct Quaternion;           // NAME: proto-pdb:default.pdb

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
};

class UINode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class HUDUI : public UINode { // NAME: proto-pdb:default.pdb
public:
    static HUDUI& Instance() { return *_self; }
private:
    static HUDUI* _self;
};

struct D3DResource; // NAME: proto-pdb:default.pdb

class CXBPackedResource { // NAME: proto-pdb:default.pdb
public:
    void* GetData(const char* strName) const;
    D3DResource* GetResource(const char* strName) const;
    D3DResource* RegisterResource(D3DResource* pResource) const;

    char field_0[0x18];                // 0x00
};
DECOMP_SIZE_ASSERT(CXBPackedResource, 0x18);

class CXBFont { // NAME: proto-pdb:default.pdb
public:
    long DrawText(float, float, unsigned long, const unsigned short*, unsigned long, float);
};

struct D3DBaseTexture; // NAME: proto-pdb:default.pdb

enum _D3DPRIMITIVETYPE { // NAME: proto-pdb:default.pdb
    D3DPT_QUADLIST = 8
};

extern "C" void __stdcall D3DDevice_SetTexture(unsigned long, D3DBaseTexture*); // NAME: proto-pdb:default.pdb
extern "C" void __stdcall D3DDevice_DrawVerticesUP(_D3DPRIMITIVETYPE, unsigned int, const void*, unsigned int); // NAME: proto-pdb:default.pdb
extern "C" unsigned long D3D__DirtyFlags; // NAME: proto-pdb:default.pdb
extern "C" unsigned long D3D__TextureState[4][0x20]; // NAME: proto-pdb:default.pdb

class TextureResource; // NAME: proto-pdb:default.pdb

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};

class PixelShaderResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template<class T>
class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }
    bool IsValid() const { return _Resource != 0; }
    T* _Resource;                      // 0x00
};
DECOMP_SIZE_ASSERT(ResourceHandle<TextureResource>, 0x4);

class LoadScreen { // NAME: proto-pdb:default.pdb
public:
    virtual ~LoadScreen();                                         // vtable+0x00
    virtual void RenderGameScene() = 0;                            // vtable+0x04
    virtual void RenderLoadScene() = 0;                            // vtable+0x08

    void RenderPersisted() const;
    bool HasPersistedImage() const { return _persistedScreen.IsValid(); }

    char field_4[0x2C - 0x4];          // 0x04
    ResourceHandle<TextureResource> _persistedScreen; // 0x2C
};
DECOMP_SIZE_ASSERT(LoadScreen, 0x30);

class VinceLoadScreen : public LoadScreen { // NAME: proto-pdb:default.pdb
public:
    virtual ~VinceLoadScreen();        // vtable+0x00
    virtual void RenderGameScene();    // vtable+0x04
    virtual void RenderLoadScene();    // vtable+0x08
    void SetToSaving();
    void SetToLoading();

    CXBFont* _fontBig;                 // 0x30
    CXBFont* _fontSmall;               // 0x34
    CXBPackedResource _loadScreenResources; // 0x38
    std::basic_string<unsigned short, std::char_traits<unsigned short>, std::allocator<unsigned short> > _savingMessage;  // 0x50
    std::basic_string<unsigned short, std::char_traits<unsigned short>, std::allocator<unsigned short> > _loadingMessage; // 0x6C
    std::basic_string<unsigned short, std::char_traits<unsigned short>, std::allocator<unsigned short> > _levelName;      // 0x88
    std::basic_string<unsigned short, std::char_traits<unsigned short>, std::allocator<unsigned short> > _areaName;       // 0xA4
    unsigned int _clearColor;          // 0xC0
    bool _bInitialLoad;                // 0xC4
    bool _bSaving;                     // 0xC5
    char field_C6[0x2];                // 0xC6
    float _saveMsgTimeStarted;         // 0xC8
    float _yTop;                       // 0xCC
    float _yBot;                       // 0xD0
    float _yMsg;                       // 0xD4
};
DECOMP_SIZE_ASSERT(VinceLoadScreen, 0xD8);

// FUNCTION: USA 0x00125528
// PROTOTYPE: PREVIEW 0x0050E053 identical
// NAME: proto-pdb:default.pdb
void VinceLoadScreen::SetToLoading()
{
    _bSaving = false;
}

// FUNCTION: USA 0x00125558
// PROTOTYPE: PREVIEW 0x0050E083 identical
// NAME: proto-pdb:default.pdb
void VinceLoadScreen::SetToSaving()
{
    _saveMsgTimeStarted = g_swamp->GetInput().GetSessionTime();
    _bSaving = true;
}

// FUNCTION: USA 0x00125540
// PROTOTYPE: PREVIEW 0x0050E06B identical
// NAME: proto-pdb:default.pdb
D3DResource* CXBPackedResource::GetResource(const char* strName) const
{
    return RegisterResource((D3DResource*)GetData(strName));
}

// FUNCTION: USA 0x00125571
// NAME: proto-pdb:default.pdb
DetailVtx::DetailVtx()
{
}

// FUNCTION: USA 0x001255DB
// PROTOTYPE: PREVIEW 0x0050E106 identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 96.19, bytes mismatch (retail reloads g_swamp after the GetCamera test; ours reuses eax;
// T10.c1 also tried early returns, == 0, camera local, const Swamp* local, named Matrix, no v0 (76.5): <= 96.19)
// T12.c17: goto, do/while(0), while-break, empty then, member read, bool local, scene ref: all CSE g_swamp (96.19); at-stop 20
// 7.4 T20 M17: WALL D116 (both models): reload needs the barred volatile read
void VinceLoadScreen::RenderGameScene()
{
    if (HasPersistedImage()) {
        RenderPersisted();
    } else {
        g_swamp->GetRenderer().ClearScreen(0, true, true, true);
        if (g_swamp->GetCamera()) {
            g_swamp->GetScene().UpdateScene();
            g_CameraManager->Update();
            // !FAKE: c2 register allocation; pointer local; retail loads g_swamp into esi before GetBlendedCamera
            Swamp* v0 = g_swamp;
            v0->SetCamera((SwampCamera*)g_CameraManager->GetBlendedCamera());
            HUDUI::Instance().Update();
            g_swamp->GetScene().RenderScene();
            HUDUI::Instance().Render(Matrix());
        }
    }
}
#endif

#ifdef NON_MATCHING
// name: proto PDB S_LDATA32 LOADING_STRIP_U_RATE, SAVING_MESSAGE_DISPLAY_TIME; pinned _LOADING_STRIP_U_RATE 0x001F3418,
// _SAVING_MESSAGE_DISPLAY_TIME 0x001F341C (D162); read only by RenderLoadScene
static const float LOADING_STRIP_U_RATE = 1.0f;
static const float SAVING_MESSAGE_DISPLAY_TIME = 3.0f;
#endif

// FUNCTION: USA 0x00125854
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 99.26, +0x1B5: "BasicTwoTexture" push/lea scheduled before the tex[0].v store (retail after); cause: schedule
// 8.4 T7.c1+c7 (0 att, ~38 probes, normdiff 9+): v7/v8 forms, fmod/const/ref/dead-init, C0538 string/handle ptr, stmt orders

void VinceLoadScreen::RenderLoadScene()
{
    SwampRenderer& renderer = g_swamp->GetRenderer();
    renderer.ClearScreen(_clearColor, true, false, false);
    if (!_bInitialLoad) {
        DetailVtx v[4];
        renderer.SetVertexShader(DetailVtx::FormatFlags());
        renderer.SetBasicPixelShader();
        // !FAKE: inliner; hand form of the XDK inline D3DDevice_SetTextureStageState body; retail encoding, constant-folded
        // Stands in for: D3DDevice_SetTextureStageState(0, 0xC, 4); (XDK inline, retail state index)
        D3D__DirtyFlags |= 0x800;
        D3D__TextureState[0][0xC] = 4;
        bool wasBuffered = renderer.EnableDepthBuffering(false);
        // !FAKE: c1xx front end; dummy local; the PDB records no loop index
        for (int v1 = 0; v1 < 2; v1++) {
            v[0].tex[v1].Set(0.0f, 0.0f);
            v[1].tex[v1].Set(1.0f, 0.0f);
            v[2].tex[v1].Set(1.0f, 1.0f);
            v[3].tex[v1].Set(0.0f, 1.0f);
        }
        // !FAKE: c2 register allocation; stand-in locals for the half screen size; no PDB local
        int v3 = renderer.GetScreenHeight();
        int v2 = renderer.GetScreenWidth() / 2;
        v[0].loc.Set(v2 - 128, v3 / 2 - 128, 0.0f, 1.0f);
        v[1].loc.Set(v2 + 128, v3 / 2 - 128, 0.0f, 1.0f);
        v[2].loc.Set(v2 + 128, v3 / 2 + 128, 0.0f, 1.0f);
        v[3].loc.Set(v2 - 128, v3 / 2 + 128, 0.0f, 1.0f);
        // !FAKE: c1xx front end; dummy local; the PDB records no loop index
        for (int v6 = 0; v6 < 4; v6++)
            v[v6].color = 0xFFFFFFFF;
        D3DDevice_SetTexture(0, (D3DBaseTexture*)_loadScreenResources.GetResource("LoadScreen"));
        D3DDevice_DrawVerticesUP(D3DPT_QUADLIST, 4, v, sizeof(DetailVtx));
        if (!(g_swamp->GetInput().GetSessionTime() - _saveMsgTimeStarted < SAVING_MESSAGE_DISPLAY_TIME) && !_bSaving) {
            // !FAKE: c2 x87 scheduling; stand-in locals for the time and the strip offset; no PDB local
            float v8 = BeepLib::GetTime();
            float v7 = fmod((double)v8, 1.0);
            v[0].tex[0].Set(v7, 0.0f);
            v[1].tex[0].Set(v7 + LOADING_STRIP_U_RATE, 0.0f);
            v[2].tex[0].Set(v7 + LOADING_STRIP_U_RATE, 1.0f);
            v[3].tex[0].Set(v7, 1.0f);
            v[0].loc.Set(257.0f, 342.0f, 0.0f, 1.0f);
            v[1].loc.Set(385.0f, 342.0f, 0.0f, 1.0f);
            v[2].loc.Set(385.0f, 350.0f, 0.0f, 1.0f);
            v[3].loc.Set(257.0f, 350.0f, 0.0f, 1.0f);
            renderer.SetPixelShader(g_swamp->GetPixelShaderManager().Load("BasicTwoTexture"));
            D3DDevice_SetTexture(0, (D3DBaseTexture*)_loadScreenResources.GetResource("LoadStrip"));
            D3DDevice_SetTexture(1, (D3DBaseTexture*)_loadScreenResources.GetResource("LoadStripDetail"));
            D3DDevice_DrawVerticesUP(D3DPT_QUADLIST, 4, v, sizeof(DetailVtx));
            D3DDevice_SetTexture(1, 0);
            _fontBig->DrawText(renderer.GetScreenWidth() / 2, _yMsg, 0xFFFFFFFF, _loadingMessage.c_str(), 2,
                               renderer.GetScreenSafeWidth());
            _fontSmall->DrawText(renderer.GetScreenWidth() / 2, _yTop, 0xFFFFFFFF, _levelName.c_str(), 2, 0.0f);
            _fontBig->DrawText(renderer.GetScreenWidth() / 2, _yBot, 0xFFFFFFFF, _areaName.c_str(), 2, 0.0f);
        } else
            _fontBig->DrawText(renderer.GetScreenWidth() / 2, _yMsg, 0xFFFFFFFF, _savingMessage.c_str(), 2,
                               renderer.GetScreenSafeWidth());
        // !FAKE: inliner; hand form of the XDK inline D3DDevice_SetTextureStageState body; retail encoding, constant-folded
        // Stands in for: D3DDevice_SetTextureStageState(0, 0xC, 1); (XDK inline, retail state index)
        D3D__DirtyFlags |= 0x800;
        D3D__TextureState[0][0xC] = 1;
        renderer.EnableDepthBuffering(wasBuffered);
    }
}
#endif
