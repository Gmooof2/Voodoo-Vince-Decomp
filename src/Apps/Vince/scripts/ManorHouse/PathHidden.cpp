// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;
class SwampSceneNode;

class SwampScript {
public:
    enum CollisionType {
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

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class PathHiddenMain : public CritterMain {
public:
    PathHiddenMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(PathHiddenMain, 0xBC);

class SwampSceneNode {
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00

    char field_4[0xA4 - 0x4];          // 0x04 (not reached)
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class CollidableNode : public SwampSceneNode {

    char field_A4[0xAC - 0xA4];        // 0xA4 (not reached)
};
DECOMP_SIZE_ASSERT(CollidableNode, 0xAC);

class CollidableCylinder : public CollidableNode {

    char field_AC[0xB4 - 0xAC];        // 0xAC (not reached)
};
DECOMP_SIZE_ASSERT(CollidableCylinder, 0xB4);

class GatorNode : public CollidableCylinder {

    char field_B4[0x200 - 0xB4];       // 0xB4 (not reached)
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

class Critter : public GatorNode {

    char field_200[0x2C8 - 0x200];     // 0x200 (not reached)
};
DECOMP_SIZE_ASSERT(Critter, 0x2C8);

class PathHidden : public Critter {
public:
    PathHidden();
private:
    static SwampSceneNode* creationFunc();

    // !FAKE: opaque tail; size from the retail creationFunc push (0x2E8); the PDB says 0x2D8, not reached
    char field_2C8[0x2D8 - 0x2C8];     // 0x2C8 (not reached)
    char field_2D8[0x2E8 - 0x2D8];     // 0x2D8 (not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(PathHidden, 0x2E8); // was 0x2D8 (prototype PDB size)

enum _D3DTEXTURESTAGESTATETYPE {
    D3DTSS_DEFERRED_TEXTURE_STATE_MAX = 0xC,
    D3DTSS_DEFERRED_MAX = 0x16,
    D3DTSS_BUMPENVLOFFSET = 0x1B,
    D3DTSS_TEXCOORDINDEX = 0x1C,
    D3DTSS_BORDERCOLOR = 0x1D,
    D3DTSS_COLORKEYCOLOR = 0x1E,
    D3DTSS_MAX = 0x20
};
extern "C" unsigned long D3DDIRTYFROMTEXTURESTATE[]; // src proto-pdb:default.pdb D3DDIRTYFROMTEXTURESTATE
extern "C" unsigned long D3D__DirtyFlags; // src proto-pdb:default.pdb D3D__DirtyFlags
extern "C" unsigned long D3D__TextureState[4][D3DTSS_MAX]; // src proto-pdb:default.pdb D3D__TextureState
extern "C" void __stdcall D3DDevice_SetTextureState_TexCoordIndex(unsigned long, unsigned long); // src proto-pdb:default.pdb D3DDevice_SetTextureState_TexCoordIndex
extern "C" void __stdcall D3DDevice_SetTextureState_BorderColor(unsigned long, unsigned long); // src proto-pdb:default.pdb D3DDevice_SetTextureState_BorderColor
extern "C" void __stdcall D3DDevice_SetTextureState_ColorKeyColor(unsigned long, unsigned long); // src proto-pdb:default.pdb D3DDevice_SetTextureState_ColorKeyColor
extern "C" void __stdcall D3DDevice_SetTextureState_BumpEnv(unsigned long, _D3DTEXTURESTAGESTATETYPE, unsigned long); // src proto-pdb:default.pdb D3DDevice_SetTextureState_BumpEnv

class SwampRenderer {
public:
    void SetTextureStageState(unsigned long stage, _D3DTEXTURESTAGESTATETYPE type, unsigned long value);
};

// 7.1 T10.c3: still match_one objdiff 100, bytes provisional (masked 1): the 7.1 pin pass wrote no
// _D3D__TextureState pin; 0x001672E0 is still D3D_g_DeferredTextureState (xbsymdb unverified) in symbols.txt
// 7.2 T7.c5: T2 landed the _D3D__TextureState 0x001672E0 pin (corr-verified): match_one 100, bytes match (masked 0)
// FUNCTION: USA 0x0008FD62
void SwampRenderer::SetTextureStageState(unsigned long stage, _D3DTEXTURESTAGESTATETYPE type, unsigned long value)
{
    // !FAKE: inliner; hand form of the XDK inline D3DDevice_SetTextureStageState body; retail expands it here
    if (type < D3DTSS_DEFERRED_TEXTURE_STATE_MAX) {
        D3D__DirtyFlags |= 1 << stage;
        D3D__TextureState[stage][type] = value;
    } else if (type < D3DTSS_DEFERRED_MAX) {
        D3D__DirtyFlags |= D3DDIRTYFROMTEXTURESTATE[type];
        D3D__TextureState[stage][type] = value;
    } else if (type == D3DTSS_TEXCOORDINDEX)
        D3DDevice_SetTextureState_TexCoordIndex(stage, value);
    else if (type == D3DTSS_BORDERCOLOR)
        D3DDevice_SetTextureState_BorderColor(stage, value);
    else if (type == D3DTSS_COLORKEYCOLOR)
        D3DDevice_SetTextureState_ColorKeyColor(stage, value);
    else if (type <= D3DTSS_BUMPENVLOFFSET)
        D3DDevice_SetTextureState_BumpEnv(stage, type, value);
}

// FUNCTION: USA 0x0008FEFB
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x0008FDEE ??0PathHidden is site-corr (9.2.2 T7.c3 precheck; C0571)
SwampSceneNode* PathHidden::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\PathHidden.h", 14) PathHidden;
}
#endif

// FUNCTION: USA 0x0008FF42
// PROTOTYPE: PREVIEW 0x0047B656 identical
SwampScript* PathHiddenMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\PathHidden.h", 41) PathHiddenMain(node);
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

class SwampNodeManager {
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*creationFunc)());
};

// FUNCTION: USA 0x00090204
PathHidden::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("PathHidden", creationFunc);
}

// FUNCTION: USA 0x00090240
PathHiddenMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PathHiddenMain", creationFunc);
}
