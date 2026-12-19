// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"
#include "Libs/SwampShared/SwampString.h"

class VinceSwitch : public SwampScript {
public:
    VinceSwitch(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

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

class MusicRegionMain : public SwampScript {
public:
    MusicRegionMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(MusicRegionMain, 0x4C);

class DustMoteMain : public CritterMain {
public:
    DustMoteMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_BC[0xD4 - 0xBC];        // 0xBC (not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(DustMoteMain, 0xD4);

class Settings {
public:
    ~Settings();

    char field_0[0x34];                // 0x00 (not reached)
};
DECOMP_SIZE_ASSERT(Settings, 0x34);

class Globals : public Settings {
public:
    char field_34[0x1AC - 0x34];       // 0x34 (not reached)
    SwampString _miscPostBossMusic;    // 0x1AC
    char field_1C8[0x32C - 0x1C8];     // 0x1C8 (not reached)
    SwampString _gatekeeperNoteSequence; // 0x32C
    SwampString _gatekeeperNoteTiming; // 0x348
    // 0x364 .. end not reached
};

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

class Vince : public Critter {
public:
    Vince();
private:
    static SwampSceneNode* creationFunc();

    // !FAKE: opaque tail; size from the retail creationFunc push (0x5C8); the PDB says 0x598, not reached
    char field_2C8[0x598 - 0x2C8];     // 0x2C8 (not reached)
    char field_598[0x5C8 - 0x598];     // 0x598 (not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(Vince, 0x5C8); // was 0x598 (prototype PDB size)

class VinceShared : public CritterMain {

    char field_BC[0xE4 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(VinceShared, 0xE4);

class DustMote : public Critter {
public:
    DustMote();
private:
    static SwampSceneNode* creationFunc();

    // !FAKE: opaque tail; size from the retail creationFunc push (0x2D8); the PDB says 0x2C8, not reached
    char field_2C8[0x2D8 - 0x2C8];     // 0x2C8 (not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(DustMote, 0x2D8); // was 0x2C8 (prototype PDB size)

class VinceMain : public VinceShared {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceMain(SwampSceneNode* node);
private:
    char field_E4[0x18C - 0xE4];       // 0xE4 (not reached)
};
DECOMP_SIZE_ASSERT(VinceMain, 0x18C);

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;
class SwampSceneNode;

class SwingHookTargetMain : public CritterMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    SwingHookTargetMain(SwampSceneNode* node);
private:
    char field_BC[0xC0 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(SwingHookTargetMain, 0xC0);

// FUNCTION: USA 0x000F2BAB
SwampScript* SwingHookTargetMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\common\\SwingHook.h", 22) SwingHookTargetMain(node);
}

// FUNCTION: USA 0x000F2C1B
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x000FC462 ??0Vince is site-corr (9.2.2 T7.c3 precheck; C0571)
SwampSceneNode* Vince::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Vince.h", 58) Vince;
}
#endif

// FUNCTION: USA 0x000F2C3D
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x000FCBC3 ??0VinceMain is site-corr (9.2.2 T7.c3 precheck; C0571)
SwampScript* VinceMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Vince.h", 493) VinceMain(node);
}
#endif

// FUNCTION: USA 0x000F2D1E
SwampScript* VinceSwitch::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\VinceSwitch.h", 11) VinceSwitch(node);
}

// FUNCTION: USA 0x000F2EB9
// PROTOTYPE: PREVIEW 0x004DE118 identical
SwampScript* MusicRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Music.h", 40) MusicRegionMain(node);
}

// FUNCTION: USA 0x000F2F2B
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x0012C49A ??0DustMote is site-corr (9.2.2 T7.c3 precheck; C0571)
SwampSceneNode* DustMote::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\../scripts/common/DustMote.h", 10) DustMote;
}
#endif

// FUNCTION: USA 0x000F2F4D
// PROTOTYPE: PREVIEW 0x004DE1AC identical
SwampScript* DustMoteMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\../scripts/common/DustMote.h", 19) DustMoteMain(node);
}

// FUNCTION: USA 0x000F2F74
// PROTOTYPE: PREVIEW 0x004DE1D3 identical
// ??1Globals: compiler-generated (implicit); emitted by pin_emit_Globals_dtor
class Globals;

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1Globals@@QAE@XZ in this unit (no matched
// function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_Globals_dtor(Globals* p)
{
    p->Globals::~Globals();
}

class CarriedObjectMain : public CritterMain {

    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class CarriedObject : public Critter {

    char field_2C8[0x2E4 - 0x2C8];     // 0x2C8 (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObject, 0x2E4);

class BoomerangMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class VinceDeath : public SwampScript {
public:
    VinceDeath(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_4C[0x54 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(VinceDeath, 0x54);

class VinceHang : public SwampScript {
public:
    VinceHang(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_4C[0x7C - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(VinceHang, 0x7C);

class VinceHardLanding {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class VinceSoftLanding {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class VinceFadeIn {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class VinceSwing : public CritterMain {
public:
    VinceSwing(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_BC[0x188 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(VinceSwing, 0x188);

class VinceDrinkjug : public CritterMain {
public:
    VinceDrinkjug(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceDrinkjug, 0xBC);

class VinceCarryHeavy : public VinceMain {
public:
    VinceCarryHeavy(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_18C[0x1AC - 0x18C];     // 0x18C (not reached)
};
DECOMP_SIZE_ASSERT(VinceCarryHeavy, 0x1AC);

class VinceCutScene : public CritterMain {
public:
    VinceCutScene(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceCutScene, 0xBC);

class VinceCarryLight : public VinceMain {
public:
    VinceCarryLight(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_18C[0x1A8 - 0x18C];     // 0x18C (not reached)
};
DECOMP_SIZE_ASSERT(VinceCarryLight, 0x1A8);

class CutsceneRegionMain : public SwampScript {
public:
    CutsceneRegionMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_4C[0x6C - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(CutsceneRegionMain, 0x6C);

class ShimmerRegionMain : public SwampScript {
public:
    ShimmerRegionMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_4C[0x50 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(ShimmerRegionMain, 0x50);

class WaterRegionMain : public SwampScript {
public:
    WaterRegionMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_4C[0x7C - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(WaterRegionMain, 0x7C);

class PuddleRegionMain : public SwampScript {
public:
    PuddleRegionMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_4C[0x7C - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(PuddleRegionMain, 0x7C);

class PotionOfKnowledgeMain : public CritterMain {
public:
    PotionOfKnowledgeMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(PotionOfKnowledgeMain, 0xF8);

class AreaLoadRegionMain : public SwampScript {
public:
    AreaLoadRegionMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_4C[0xC0 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(AreaLoadRegionMain, 0xC0);

class HealthWaypointRegionMain : public SwampScript {
public:
    HealthWaypointRegionMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_4C[0x84 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(HealthWaypointRegionMain, 0x84);

class WeaponMain : public CarriedObjectMain {
public:
    WeaponMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_F8[0x180 - 0xF8];       // 0xF8 (not reached)
};
DECOMP_SIZE_ASSERT(WeaponMain, 0x180);

class DustClusterMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class SwingHookTarget : public Critter {
public:
    SwingHookTarget();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();

    // !FAKE: opaque tail; size from the retail creationFunc push (0x2D8); the PDB says 0x2C8, not reached
    char field_2C8[0x2D8 - 0x2C8];     // 0x2C8 (not reached)
};
DECOMP_SIZE_ASSERT(SwingHookTarget, 0x2D8); // was 0x2C8 (prototype PDB size)

class SwampNodeManager {
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*creationFunc)());
};

// FUNCTION: USA 0x000F2B89
SwampSceneNode* SwingHookTarget::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\common\\SwingHook.h", 13) SwingHookTarget;
}

// FUNCTION: USA 0x000F2C67
// PROTOTYPE: PREVIEW 0x004DDEC6 identical
SwampScript* VinceCarryHeavy::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\VinceCarryHeavy.h", 14) VinceCarryHeavy(node);
}

// FUNCTION: USA 0x000F2C8E
// PROTOTYPE: PREVIEW 0x004DDEED identical
SwampScript* VinceDeath::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\VinceDeath.h", 11) VinceDeath(node);
}

// FUNCTION: USA 0x000F2CB2
// PROTOTYPE: PREVIEW 0x004DDF11 identical
SwampScript* VinceHang::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\VinceHang.h", 11) VinceHang(node);
}

// FUNCTION: USA 0x000F2D66
// PROTOTYPE: PREVIEW 0x004DDFC5 identical
SwampScript* VinceSwing::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\VinceSwing.h", 15) VinceSwing(node);
}

// FUNCTION: USA 0x000F2D8D
// PROTOTYPE: PREVIEW 0x004DDFEC identical
SwampScript* VinceDrinkjug::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\VinceDrinkjug.h", 5) VinceDrinkjug(node);
}

// FUNCTION: USA 0x000F2DB4
// PROTOTYPE: PREVIEW 0x004DE013 identical
SwampScript* VinceCarryLight::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("./scripts/common\\VinceCarryLight.h", 9) VinceCarryLight(node);
}

// FUNCTION: USA 0x000F2DDB
// PROTOTYPE: PREVIEW 0x004DE03A identical
SwampScript* VinceCutScene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("./scripts/common\\VinceCutScene.h", 8) VinceCutScene(node);
}

// FUNCTION: USA 0x000F2E02
// PROTOTYPE: PREVIEW 0x004DE061 identical
SwampScript* CutsceneRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Cutscene.h", 84) CutsceneRegionMain(node);
}

// FUNCTION: USA 0x000F2E26
// PROTOTYPE: PREVIEW 0x004DE085 identical
SwampScript* ShimmerRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\EffectRegions.h", 18) ShimmerRegionMain(node);
}

// FUNCTION: USA 0x000F2E4A
// PROTOTYPE: PREVIEW 0x004DE0A9 identical
SwampScript* WaterRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\WaterRegion.h", 18) WaterRegionMain(node);
}

// FUNCTION: USA 0x000F2E6E
// PROTOTYPE: PREVIEW 0x004DE0CD identical
SwampScript* PuddleRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\WaterRegion.h", 53) PuddleRegionMain(node);
}

// FUNCTION: USA 0x000F2E92
// PROTOTYPE: PREVIEW 0x004DE0F1 identical
SwampScript* PotionOfKnowledgeMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\PotionOfKnowledge.h", 12) PotionOfKnowledgeMain(node);
}

// FUNCTION: USA 0x000F2EDD
// PROTOTYPE: PREVIEW 0x004DE13C identical
SwampScript* WeaponMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Weapon.h", 19) WeaponMain(node);
}

// FUNCTION: USA 0x000F2FAC
// PROTOTYPE: PREVIEW 0x004DE20B identical
SwampScript* AreaLoadRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\GameRegions.h", 11) AreaLoadRegionMain(node);
}

// FUNCTION: USA 0x000F2FD3
// PROTOTYPE: PREVIEW 0x004DE232 identical
SwampScript* HealthWaypointRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\GameRegions.h", 40) HealthWaypointRegionMain(node);
}

// FUNCTION: USA 0x000F2FFA
SwingHookTarget::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("SwingHookTarget", creationFunc);
}

// FUNCTION: USA 0x000F3036
SwingHookTargetMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SwingHookTargetMain", creationFunc);
}

class Boomerang : public CarriedObject {
public:
    Boomerang();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();

    // !FAKE: opaque tail; size from the retail creationFunc push (0x2F4); the PDB says 0x2E4, not reached
    char field_2E4[0x2F4 - 0x2E4];     // 0x2E4 (not reached)
};
DECOMP_SIZE_ASSERT(Boomerang, 0x2F4); // was 0x2E4 (prototype PDB size)

// FUNCTION: USA 0x000F2BD2
SwampSceneNode* Boomerang::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("./scripts/common\\Boomerang.h", 11) Boomerang;
}

// FUNCTION: USA 0x000F3072
Boomerang::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Boomerang", creationFunc);
}

// FUNCTION: USA 0x000F30AE
BoomerangMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BoomerangMain", creationFunc);
}

// FUNCTION: USA 0x000F30EA
Vince::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Vince", creationFunc);
}

// FUNCTION: USA 0x000F3126
VinceMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceMain", creationFunc);
}

// FUNCTION: USA 0x000F3162
VinceCarryHeavy::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceCarryHeavy", creationFunc);
}

// FUNCTION: USA 0x000F319E
VinceDeath::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceDeath", creationFunc);
}

// FUNCTION: USA 0x000F31DA
VinceHang::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceHang", creationFunc);
}

// FUNCTION: USA 0x000F3216
VinceHardLanding::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceHardLanding", creationFunc);
}

// FUNCTION: USA 0x000F3252
VinceSoftLanding::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceSoftLanding", creationFunc);
}

// FUNCTION: USA 0x000F328E
VinceSwitch::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceSwitch", creationFunc);
}

// FUNCTION: USA 0x000F32CA
VinceFadeIn::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceFadeIn", creationFunc);
}

// FUNCTION: USA 0x000F3306
VinceSwing::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceSwing", creationFunc);
}

// FUNCTION: USA 0x000F3342
VinceDrinkjug::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceDrinkjug", creationFunc);
}

// FUNCTION: USA 0x000F337E
VinceCarryLight::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceCarryLight", creationFunc);
}

// FUNCTION: USA 0x000F33BA
VinceCutScene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceCutScene", creationFunc);
}

// FUNCTION: USA 0x000F33F6
CutsceneRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CutsceneRegionMain", creationFunc);
}

// FUNCTION: USA 0x000F3432
ShimmerRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ShimmerRegionMain", creationFunc);
}

// FUNCTION: USA 0x000F346E
WaterRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WaterRegionMain", creationFunc);
}

// FUNCTION: USA 0x000F34AA
PuddleRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PuddleRegionMain", creationFunc);
}

// FUNCTION: USA 0x000F34E6
PotionOfKnowledgeMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PotionOfKnowledgeMain", creationFunc);
}

// FUNCTION: USA 0x000F3522
AreaLoadRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("AreaLoadRegionMain", creationFunc);
}

// FUNCTION: USA 0x000F355E
HealthWaypointRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("HealthWaypointRegionMain", creationFunc);
}

// FUNCTION: USA 0x000F359A
MusicRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("MusicRegionMain", creationFunc);
}

// FUNCTION: USA 0x000F35D6
WeaponMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WeaponMain", creationFunc);
}

// FUNCTION: USA 0x000F3612
DustClusterMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DustClusterMain", creationFunc);
}

// FUNCTION: USA 0x000F364E
DustMote::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("DustMote", creationFunc);
}

// FUNCTION: USA 0x000F368A
DustMoteMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DustMoteMain", creationFunc);
}
