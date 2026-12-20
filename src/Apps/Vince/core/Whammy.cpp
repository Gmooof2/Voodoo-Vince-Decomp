// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include "Libs/SwampShared/SwampVector.h"
#include "Libs/SwampShared/SwampResource.h"
#include "Libs/SwampShared/Matrix.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Libs/Swamp/include/SwampInput.h"
#include "Libs/Swamp/include/SwampSceneNode.h"
#include "Libs/Swamp/include/SwampGatorNode.h"
#include "Libs/Swamp/include/SwampScript.h"
#include "Libs/Swamp/include/SwampScriptManager.h"
#include "Libs/Swamp/include/SoundNode.h"
#include "Libs/Swamp/include/SwampSoundResource.h"
#include "Apps/Vince/core/Critter.h"
#include "Apps/Vince/core/CritterMain.h"
#include "Apps/Vince/core/CritterManager.h"
#include "Apps/Vince/core/Vince.h"
#include "Apps/Vince/core/Globals.h"
#include "Apps/Vince/core/GameCam.h"
#include "Apps/Vince/core/CameraManager.h"
#include "Apps/Vince/core/Whammy.h"
#include <string.h>
#include <ctype.h>

extern "C" int __cdecl _strnicmp(const char*, const char*, unsigned int);

enum {
    MESSAGE_DAMAGE = 0x0,
    MESSAGE_WHAMMY_START = 0x9,
    MESSAGE_WHAMMY_FINISH = 0xA
};

#ifdef NON_MATCHING // D78, D117: default.pdb records no free Vector3 operator (5.2 T20)
inline Vector3 operator+(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Vector3 operator*(float f, const Vector3& v) { return Vector3(v.x * f, v.y * f, v.z * f); }
#endif

namespace BeepLib {
unsigned int Random();
double RandomFloat(float min, float max);
}

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class FireFlyNode : public SwampSceneNode {
public:
    char field_A4[0xE8 - 0xA4];        // 0xA4 (not reached)
};
DECOMP_SIZE_ASSERT(FireFlyNode, 0xE8);

class SwampParticleManager {
public:
    FireFlyNode* Create(const SwampString& s, const SwampString& type, bool autostart);
};
extern SwampParticleManager* g_particleManager;

class SwampScene {
public:
    void AddNode(SwampSceneNode* node, unsigned int);
};

class MonsterGiblets : public GatorNode {
public:
    MonsterGiblets(const ResourceHandle<ModelResource>& mh);
    void Explode();

    char field_200[0x218 - 0x200];     // 0x200 (_giblets, _alive, _age; not reached)
};
DECOMP_SIZE_ASSERT(MonsterGiblets, 0x218);

class VinceCam : public GameCam {
public:
    void SetBaseFOV(float fov, float delay);
};

// A SwampScript this unit only registers (RegisterMe adds creationFunc to SwampScriptManager); it holds _knockDir
// and _age.
class WaitForWhammyProjectileMain : public SwampScript {
public:
    WaitForWhammyProjectileMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    Vector3 _knockDir;                 // 0x4C
    float _age;                        // 0x58
};
DECOMP_SIZE_ASSERT(WaitForWhammyProjectileMain, 0x5C);

// Moves its node along a cubic curve (_coeff, from _p1, _p2, _r1, _r2) from Vince to the critter named _target;
// each FrameTick adds the elapsed time to _age and places and turns the node at _age / _ageMax. Past the end it gives
// the target the script _scriptName, stops _soundNode and invalidates itself.
class WhammyProjectileMain : public SwampScript {
public:
    enum Messages {
        MESSAGE_SET_TARGET = 0x14,
        MESSAGE_SET_RESPONSE_SCRIPT = 0x15
    };
    enum Timers {
        TIMER_DELAY = 0x0
    };
    WhammyProjectileMain(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void TimerEvent(unsigned int timerId);
    virtual void Message(SwampScript* source, int message, void* data);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
    void InitCurve();
    void UpdateCoefficients();

    static int _soundCount;

    FireFlyNode* _effect;              // 0x4C
    Vector3 _p1;                       // 0x50
    Vector3 _p2;                       // 0x5C
    Vector3 _r1;                       // 0x68
    Vector3 _r2;                       // 0x74
    Vector3 _coeff[4];                 // 0x80
    float _age;                        // 0xB0
    float _ageMax;                     // 0xB4
    SwampString _target;               // 0xB8
    SwampString _scriptName;           // 0xD4
    SoundNode* _soundNode;             // 0xF0
};
DECOMP_SIZE_ASSERT(WhammyProjectileMain, 0xF4);

// FUNCTION: USA 0x00133D9D
// PROTOTYPE: PREVIEW 0x0051DFC0 identical
class WhammyResultScript;

// FUNCTION: USA 0x001349D9
// PROTOTYPE: PREVIEW 0x0051E7EA identical
// ??1WhammyResultFrozenMain: compiler-generated (implicit, no vptr store); emitted through the class vtable, which the
// matched ctor 0x0013469C references (its ??_G slot calls ??1)
class WhammyResultFrozenMain;

// FUNCTION: USA 0x001349BD
// ??_GWhammyResultFrozenMain: compiler-generated with the vtable WhammyResultFrozenMain's ctor emits (C0024)
class WhammyResultFrozenMain;

// FUNCTION: USA 0x00135F1E
// ??_GWhammyPropMain: compiler-generated with the vtable WhammyPropMain's ctor emits (C0024; 7.4 T19.c1)
class WhammyPropMain;

// FUNCTION: USA 0x00134E35
// NAME: proto-pdb:default.pdb
// ??_GVinceWhammyMain (alias ??_EVinceWhammyMain): compiler-generated with the vtable VinceWhammyMain's ctor emits
class VinceWhammyMain;

// ??_GWhammyPropMain 0x00135F1E was unmatched, no
// draft (5.3 T6.c15): companion wall: a virtual ??_G is emitted only with its class vtable; the retail ??1 of each is
// implicit (no vptr store) and the ctors (0x00134D1B, 0x00135939) are not passing rows. Lift: match the
// class ctor (??_GVinceWhammyMain 0x00134E35 lifted so, 9.2.2 T5.c1). ??_GWhammyResultFrozenMain 0x001349BD (7.1 T15.c1) and ??_GWhammyProjectileMain 0x00133F3D (7.2 T9.c1):
// lifted this way, emitted with the vtable of the matched ctor (0x0013469C, 0x00133E96); the dtor scaffolds are gone.
// ??_GVinceFlat 0x001348F8 unmatched, no draft: unsized pin (size `-`, precheck ADD refuses) and fold-name wall
// (VinceFlat/BasketStopper* live in other units; the fold also holds this unit's WhammyResult{Flatten,Poke,Jackhammer,
// Toxic,Twister}Main, whose ctors are not rows). Lift: size the pin, pin a this-unit name, match that class's ctor.
// 5.4 T6.c4: pin sized (0x1C), ??0VinceFlat 0x0012177A now matched in VinceFlat.cpp; ??_GVinceFlat still not claimable:
// the cut gives 0x001348F8 to Whammy.obj, match_one objdiff 0.0 (fold-name wall as above)
// 9.2.2 T5.c1: all five WhammyResult*Main ctors now matched here; ??_GWhammyResultFlattenMain (fold-alias pin) match_one
// bytes match, objdiff None: the cut names the VA ??_GVinceFlat in Whammy.obj, which this unit cannot emit (cut-name
// wall). Lift: re-cut with the VA named for a this-unit alias (recut.py), then claim it.
// 9.3 T7.c1: unchanged after the t93p re-cut (delink obj still names the VA ??_GVinceFlat); match_one
// ??_GWhammyResultFlattenMain best: bytes match, objdiff None.

// FUNCTION: USA 0x001338F3
// PROTOTYPE: PREVIEW 0x0051DB07 identical
void WhammyResultDisintegrateMain::TimerEvent(unsigned int timerId)
{
    switch (timerId) {
    case TIMER_FINISH:
        AnimationFinished();
        break;
    }
}

// FUNCTION: USA 0x00133902
// PROTOTYPE: PREVIEW 0x0051DB16 identical
void WhammyResultTwisterMain::AnimationFinished()
{
    KillMonsterNow();
    InvalidateScript();
}

// FUNCTION: USA 0x00133912
// PROTOTYPE: PREVIEW 0x0051DB35 identical
WhammyResultScript::WhammyResultScript(SwampSceneNode* node) : SwampScript(node)
{
}

// FUNCTION: USA 0x0013392E
// PROTOTYPE: PREVIEW 0x0051DB51 identical
#ifdef NON_MATCHING
// best: match_one objdiff 67.72, bytes mismatch; wall: retail's totarget length is inline-asm sqrt
// (rsqrtss + fcompi/fcmovbe/ffree), D116 forbids __asm (C0219)
void WhammyProjectileMain::InitCurve()
{
    Critter* critter = pManager->Find(_target);
    if (critter) {
        Vince* vince = pManager->GetVince();
        _p1 = vince->GetWorldPosition();
        _p1.y += vince->GetHeight() * 0.5f;
        _p2 = critter->GetWorldPosition();
        _p2.y += critter->GetHeight() * 0.5f;
        Vector3 totarget = _p2 - _p1;
        float length = totarget.Length();
        _r1 = 4.0f * totarget;
        _r1.RotateJ(BeepLib::RandomFloat(-1.03672564f, 1.03672564f));
        _r2 = _r1;
        _r1.y += length;
        _r2.y -= length;
        _ageMax = length / gSettings._whammyProjectileSpeed;
    }
}
#endif

// FUNCTION: USA 0x00133A87
// PROTOTYPE: PREVIEW 0x0051DCAA identical
void WhammyProjectileMain::UpdateCoefficients()
{
    Critter* critter = pManager->Find(_target);
    _p2 = critter->GetWorldPosition();
    _p2.y += critter->GetHeight() * 0.5f;
    _coeff[0].x = _p1.x;
    _coeff[0].y = _p1.y;
    _coeff[0].z = _p1.z;
    _coeff[1].x = _r1.x;
    _coeff[1].y = _r1.y;
    _coeff[1].z = _r1.z;
    _coeff[2].x = 3.0f * _p2.x - 3.0f * _p1.x - 2.0f * _r1.x - _r2.x;
    _coeff[2].y = 3.0f * _p2.y - 3.0f * _p1.y - 2.0f * _r1.y - _r2.y;
    _coeff[2].z = 3.0f * _p2.z - 3.0f * _p1.z - 2.0f * _r1.z - _r2.z;
    _coeff[3].x = 2.0f * _p1.x - 2.0f * _p2.x + _r1.x + _r2.x;
    _coeff[3].y = 2.0f * _p1.y - 2.0f * _p2.y + _r1.y + _r2.y;
    _coeff[3].z = 2.0f * _p1.z - 2.0f * _p2.z + _r1.z + _r2.z;
}

// FUNCTION: USA 0x00133D00
// PROTOTYPE: PREVIEW 0x0051DF23 identical
void VinceWhammyMain::SetState(int state)
{
    _state = state;
    if (state == STATE_WHAMMY_ANIM)
        GetCritter()->StartAnimation(_animPowerUp, true, false);
}

// FUNCTION: USA 0x00133D20
// PROTOTYPE: PREVIEW 0x0051DF43 identical
void WhammyResultScript::KillMonsterNow()
{
    // !FAKE: c2 register allocation; stand-in local (no PDB local); retail keeps _node in edi across both virtual calls
    Critter* critter = (Critter*)_node;
    if (_modelRestore.IsValid())
        critter->SetModel(_modelRestore);
    _parent->Message(this, 0x14, 0);
    critter->SetEdgeGlow(false);
    critter->MakeDead(true);
}

// FUNCTION: USA 0x00133D57
// PROTOTYPE: PREVIEW 0x0051DF7A identical
void WhammyResultFrozenMain::TimerEvent(unsigned int timerId)
{
    if (timerId == TIMER_FINISH) {
        // !FAKE: c2 register allocation; stand-in local (no PDB local); trial 5.2 T14: without it the zero moves ebx->edx (no push ebx) and _node is reloaded into ecx before StartAnimation
        Critter* critter = (Critter*)_node;
        critter->SetEdgeGlow(false);
        if (_animRecover.IsValid())
            critter->StartAnimation(_animRecover, false, false);
        else
            AnimationFinished();
    }
}

// FUNCTION: USA 0x00133D85
// PROTOTYPE: PREVIEW 0x0051DFA8 identical
void WhammyResultFrozenMain::AnimationFinished()
{
    // !FAKE: c1xx evaluation order; stand-in local (no PDB local); trial 5.2 T14: without it _parent loads after the InvalidateScript call and esi holds this instead of _parent
    SwampScript* parent = _parent;
    InvalidateScript();
    parent->Message(0, MESSAGE_WHAMMY_FINISH, 0);
}

// FUNCTION: USA 0x00134BA3
void WhammyProjectileMain::TimerEvent(unsigned int timerId)
{
    switch (timerId) {
    case TIMER_DELAY:
        RegisterFrameTick();
        _node->SetOption(SwampSceneNode::DontDraw, false, false);
        if (_soundCount < 3) {
            _soundCount++;
            _soundNode = SoundManager::CreateSound("powprojectile", 0, GetNode(), true);
            _soundNode->Play();
        }
        _effect = g_particleManager->Create("powprojectile", "powprojectile", true);
        _node->AddChild(_effect);
        ((GatorNode*)GetNode())->StartAnimation(g_swamp->GetAnimationManager().Load("projectileSkull_cackle"), true, false);
        break;
    }
}

// FUNCTION: USA 0x00135295
void WhammyResultFrozenMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_DAMAGE: {
        FireFlyNode* p = g_particleManager->Create("monsterburst", "monsterburst", true);
        g_swamp->GetScene().AddNode(p, 0);
        p->SetWorldPosition(_node->GetWorldPosition());
        p->SetRotation(_node->GetWorldRotation());
        KillMonsterNow();
        InvalidateScript();
        break;
    }
    }
}

// FUNCTION: USA 0x0013533B
// WhammyResultPokeMain::AnimationFinished: retail's folded body, the same bytes as this one (fold-alias pin; the
// delinked object names the fold ?AnimationFinished@WhammyResultToxicMain, match_one objdiff None for Poke's name)
void WhammyResultToxicMain::AnimationFinished()
{
    FireFlyNode* p = g_particleManager->Create("monsterburst", "monsterburst", true);
    g_swamp->GetScene().AddNode(p, 0);
    p->SetWorldPosition(_node->GetWorldPosition());
    p->SetRotation(_node->GetWorldRotation());
    KillMonsterNow();
    InvalidateScript();
}

// FUNCTION: USA 0x001353D6
// PROTOTYPE: PREVIEW 0x0051F5C6 near-identical
void WhammyResultBurstMain::FrameTick()
{
    // !FAKE: c2 register allocation; stand-in local (the PDB lists none); retail loads _node once into esi before the strings
    SwampSceneNode* p = _node;
    FireFlyNode* ffnode = g_particleManager->Create("monsterburst", "monsterburst", true);
    g_swamp->GetScene().AddNode(ffnode, 0);
    ffnode->SetWorldPosition(p->GetWorldPosition());
    ffnode->SetRotation(p->GetWorldRotation());
    ResourceHandle<ModelResource> mh = _modelGiblets;
    if (mh.IsValid()) {
        // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
        MonsterGiblets* g = new("core\\Whammy.cpp", 1236) MonsterGiblets(mh);
        g->SetWorldPosition(p->GetWorldPosition());
        g->SetScale(p->GetScale());
        g->Explode();
        g_swamp->GetScene().AddNode(g, 0);
    }
    KillMonsterNow();
    InvalidateScript();
}

// FUNCTION: USA 0x00133DC5
// PROTOTYPE: PREVIEW 0x0051DFE8 identical
SwampScript* WaitForWhammyProjectileMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("core\\Whammy.cpp", 256) WaitForWhammyProjectileMain(node);
}

// FUNCTION: USA 0x001362D6
WaitForWhammyProjectileMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WaitForWhammyProjectileMain", creationFunc);
}

// FUNCTION: USA 0x00133E96
WhammyProjectileMain::WhammyProjectileMain(SwampSceneNode* node)
    : SwampScript(node), _effect(0), _age(0.0f), _ageMax(0.0f), _soundNode(0)
{
    RegisterTimerEvent(TIMER_DELAY, gSettings._whammyProjectileDelay, false);
    _node->SetOption(SwampSceneNode::DontDraw, true, false);
}

// FUNCTION: USA 0x00133F16
// PROTOTYPE: PREVIEW 0x0051E139 identical
SwampScript* WhammyProjectileMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("core\\Whammy.cpp", 31) WhammyProjectileMain(node);
}

// FUNCTION: USA 0x0013629A
WhammyProjectileMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyProjectileMain", creationFunc);
}

// FUNCTION: USA 0x00133F59
// PROTOTYPE: PREVIEW 0x0051E17C identical
// ??1WhammyProjectileMain: compiler-generated (implicit, no vptr store); emitted through the class vtable, which the
// matched ctor 0x00133E96 references (its ??_G slot calls ??1)
class WhammyProjectileMain;

// FUNCTION: USA 0x00133F3D
// ??_GWhammyProjectileMain: compiler-generated with the vtable WhammyProjectileMain's ctor emits (C0024)
class WhammyProjectileMain;

// 9.3 T8.c2: 11c117c60 gave Matrix its PDB field `Vector4 row[4]` (was char field_0[0x40]; Vector4 has a user ctor):
// 92.11 -> 86.14 with that header alone (rebuilt at e975f6070 + Matrix.h/SwampVector.h of 11c117c60); the PDB type
// stays (D78). Was best (before 9.3 T8.c2): match_one objdiff 92.11, bytes mismatch (forward's x87 schedule, early &pos push)
// FUNCTION: USA 0x00133F82
// PROTOTYPE: PREVIEW 0x0051E1A5 identical
#ifdef NON_MATCHING
// best: match_one objdiff 86.141556, bytes REFUSED extent 0x28D != listed 0x285 (9.3 T8.c2, tracked; cause above); retail inlines nested free
// Vector3 operator+/operator* (no PDB record, D78) that our /O1 keeps out of line; hand forms below
void WhammyProjectileMain::FrameTick()
{
    _age += g_swamp->GetInput().GetElapsedTime();
    float pct = _age / _ageMax;
    Critter* critter = pManager->Find(_target);
    if (!critter) {
        InvalidateScript();
    } else if (pct > 1.0f) {
        critter->GetScript()->InvalidateScript();
        critter->SetScript(_scriptName);
        if (_soundNode) {
            _soundNode->Stop();
            _soundNode->Invalidate();
            _soundNode = 0;
            _soundCount--;
        }
        InvalidateScript();
    } else {
        UpdateCoefficients();
        Matrix m;
        Vector3 pos;
        float xr, yr;
        Vector3 dCoeff[3];
        dCoeff[2] = Vector3(_coeff[3].x * 3.0f, _coeff[3].y * 3.0f, _coeff[3].z * 3.0f);
        dCoeff[1] = Vector3(_coeff[2].x * 2.0f, _coeff[2].y * 2.0f, _coeff[2].z * 2.0f);
        dCoeff[0] = _coeff[1];
        Vector3 forward;
        {
            // !FAKE: inliner; hand form of retail's inlined free Vector3 operators; stand-ins v0-v2 (92.11 with, 66.4 without)
            // Stands in for: forward = (dCoeff[1] + dCoeff[2] * pct) * pct + dCoeff[0];   no Vector3 operator+ or operator* in the PDB; v0-v2 are our names.
            Vector3 v0(dCoeff[2].x * pct, dCoeff[2].y * pct, dCoeff[2].z * pct);
            Vector3 v1(dCoeff[1].x + v0.x, dCoeff[1].y + v0.y, dCoeff[1].z + v0.z);
            Vector3 v2(v1.x * pct, v1.y * pct, v1.z * pct);
            forward.x = v2.x + dCoeff[0].x;
            forward.y = v2.y + dCoeff[0].y;
            forward.z = v2.z + dCoeff[0].z;
        }
        float zr;
        m.Orient(forward, Vector3(0.0f, 1.0f, 0.0f));
        m.Euler(xr, yr, zr);
        {
            // !FAKE: inliner; hand form of retail's inlined Quaternion(float, float, float); stand-in q; no before/after recorded
            // Stands in for: _node->SetRotation(Quaternion(xr, yr, zr));
            Quaternion q;
            q.Set(xr, yr, zr);
            _node->SetRotation(q);
        }
        {
            // !FAKE: inliner; hand form of retail's inlined free Vector3 operators; stand-ins v3-v9 (88.93 -> 92.11 with refs)
            // Stands in for: pos = ((_coeff[3] * pct + _coeff[2]) * pct + _coeff[1]) * pct + _coeff[0];   no Vector3 operator+ or operator* in the PDB; v3-v9 are our names.
            Vector3 v3(_coeff[3].x * pct, _coeff[3].y * pct, _coeff[3].z * pct);
            Vector3 v4(v3.x + _coeff[2].x, v3.y + _coeff[2].y, v3.z + _coeff[2].z);
            Vector3 v5(v4.x * pct, v4.y * pct, v4.z * pct);
            const Vector3& v6 = _coeff[1];
            Vector3 v7(v5.x + v6.x, v5.y + v6.y, v5.z + v6.z);
            Vector3 v8(v7.x * pct, v7.y * pct, v7.z * pct);
            const Vector3& v9 = _coeff[0];
            pos.x = v8.x + v9.x;
            pos.y = v8.y + v9.y;
            pos.z = v8.z + v9.z;
        }
        _node->SetWorldPosition(pos);
    }
}
#endif

// FUNCTION: USA 0x00134207
void WhammyPropMain::AnimationFinished()
{
    if (_cameraShake < 0.0f) {
        // !FAKE: provenance; stand-in local (the PDB lists none); trial 5.2 T14: not removable, cam is a Find call result used twice (test and call), inlining it repeats the call
        GameCam* cam = g_CameraManager->Find(_cameraName);
        if (cam)
            cam->SetShakeFactor(0.0f, -1.0f);
    }
    _node->SetOption(SwampSceneNode::DontDraw, true, false);
    _finished = true;
    // !FAKE: c2 register allocation; stand-in local (the PDB lists none); trial 5.2 T14: without it edi no longer holds vince, _vinceCache is reloaded from pManager at each later use
    Vince* vince = pManager->GetVince();
    vince->GetScript()->InvalidateScript();
    if (_restoreVinceModel)
        vince->SetModel(_modelVince);
    vince->GetScript()->Message(0, VinceMain::MESSAGE_WHAMMY_CLEANUP, 0);
}

class MonsterMain : public CritterMain {
public:
    enum StandardAnimTypes {
        STANDARD_ANIM_FLATTEN = 0x4,
        STANDARD_ANIM_FROZEN = 0x5,
        STANDARD_ANIM_FROZEN_RECOVER = 0x6,
        STANDARD_ANIM_DISINTEGRATE = 0x7,
        STANDARD_ANIM_CUT_HORIZONTAL = 0x8,
        STANDARD_ANIM_CUT_VERTICAL = 0x9,
        STANDARD_ANIM_TWISTER = 0xA,
        STANDARD_ANIM_POKE = 0xB,
        STANDARD_ANIM_TOXIC = 0xC,
        STANDARD_ANIM_JACKHAMMER = 0xD
    };
    enum StandardModelTypes {
        STANDARD_MODEL_DISINTEGRATE = 0x0,
        STANDARD_MODEL_CUT_HORIZONTAL = 0x1,
        STANDARD_MODEL_CUT_VERTICAL = 0x2,
        STANDARD_MODEL_GIBLETS = 0x3
    };
    ResourceHandle<AnimationResource> GetStandardAnimation(int);
    ResourceHandle<ModelResource> GetStandardModel(int);
};

// FUNCTION: USA 0x00134299
WhammyResultFlattenMain::WhammyResultFlattenMain(SwampSceneNode* node) : WhammyResultScript(node)
{
    // !FAKE: c1xx front end; dummy local; GetScript is called before the GetStandardAnimation arguments are pushed only with it (probe va_dis obj: +0x14 differs without, no difference with)
    MonsterMain* p = (MonsterMain*)node->GetScript();
    _animFlatten = p->GetStandardAnimation(MonsterMain::STANDARD_ANIM_FLATTEN);
    ((GatorNode*)node)->StartAnimation(_animFlatten, false, false);
    if (!_animFlatten.IsValid())
        RegisterTimerEvent(TIMER_FINISH, 1.98f, false);
}

// FUNCTION: USA 0x00134309
WhammyResultCutHorizontalMain::WhammyResultCutHorizontalMain(SwampSceneNode* node) : WhammyResultScript(node)
{
    MonsterMain* monsterScript = (MonsterMain*)node->GetScript();
    _modelCutHorizontal = monsterScript->GetStandardModel(MonsterMain::STANDARD_MODEL_CUT_HORIZONTAL);
    if (_modelCutHorizontal.IsValid()) {
        _modelRestore = ((GatorNode*)node)->GetModel();
        ((GatorNode*)node)->SetModel(_modelCutHorizontal);
        ((GatorNode*)node)->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
        _animCutHorizontal = monsterScript->GetStandardAnimation(MonsterMain::STANDARD_ANIM_CUT_HORIZONTAL);
        ((GatorNode*)node)->StartAnimation(_animCutHorizontal, false, false);
    }
    if (!_animCutHorizontal.IsValid())
        RegisterTimerEvent(TIMER_FINISH, 1.98f, false);
}

// FUNCTION: USA 0x001343E1
WhammyResultCutVerticalMain::WhammyResultCutVerticalMain(SwampSceneNode* node) : WhammyResultScript(node)
{
    MonsterMain* monsterScript = (MonsterMain*)node->GetScript();
    _modelCutVertical = monsterScript->GetStandardModel(MonsterMain::STANDARD_MODEL_CUT_VERTICAL);
    if (_modelCutVertical.IsValid()) {
        _modelRestore = ((GatorNode*)node)->GetModel();
        ((GatorNode*)node)->SetModel(_modelCutVertical);
        ((GatorNode*)node)->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
        _animCutVertical = monsterScript->GetStandardAnimation(MonsterMain::STANDARD_ANIM_CUT_VERTICAL);
        ((GatorNode*)node)->StartAnimation(_animCutVertical, false, false);
    }
    if (!_animCutVertical.IsValid())
        RegisterTimerEvent(TIMER_FINISH, 1.98f, false);
}

// FUNCTION: USA 0x001344B6
WhammyResultCutMain::WhammyResultCutMain(SwampSceneNode* node) : WhammyResultScript(node)
{
    MonsterMain* monsterScript = (MonsterMain*)node->GetScript();
    unsigned int v0 = BeepLib::Random() & 1;
    for (int n = 0; n < 2; n++) {
        int v1;
        int animIndex;
        if (v0 == 0) {
            v1 = MonsterMain::STANDARD_MODEL_CUT_HORIZONTAL;
            animIndex = MonsterMain::STANDARD_ANIM_CUT_HORIZONTAL;
        } else {
            v1 = MonsterMain::STANDARD_MODEL_CUT_VERTICAL;
            animIndex = MonsterMain::STANDARD_ANIM_CUT_VERTICAL;
        }
        _modelCut = monsterScript->GetStandardModel(v1);
        if (_modelCut.IsValid()) {
            _modelRestore = ((GatorNode*)node)->GetModel();
            ((GatorNode*)node)->SetModel(_modelCut);
            ((GatorNode*)node)->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
            _animCut = monsterScript->GetStandardAnimation(animIndex);
            ((GatorNode*)node)->StartAnimation(_animCut, false, false);
            break;
        }
        v0 ^= 1;
    }
    if (!_animCut.IsValid())
        RegisterTimerEvent(TIMER_FINISH, 1.98f, false);
}

// FUNCTION: USA 0x001345C7
WhammyResultDisintegrateMain::WhammyResultDisintegrateMain(SwampSceneNode* node) : WhammyResultScript(node)
{
    MonsterMain* monsterScript = (MonsterMain*)node->GetScript();
    _modelDisintegrate = monsterScript->GetStandardModel(MonsterMain::STANDARD_MODEL_DISINTEGRATE);
    if (_modelDisintegrate.IsValid()) {
        _modelRestore = ((GatorNode*)node)->GetModel();
        ((GatorNode*)node)->SetModel(_modelDisintegrate);
        ((GatorNode*)node)->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
        _animDisintegrate = monsterScript->GetStandardAnimation(MonsterMain::STANDARD_ANIM_DISINTEGRATE);
        ((GatorNode*)node)->StartAnimation(_animDisintegrate, false, false);
    }
    if (!_animDisintegrate.IsValid())
        RegisterTimerEvent(TIMER_FINISH, 1.98f, false);
}

// FUNCTION: USA 0x0013469C
WhammyResultFrozenMain::WhammyResultFrozenMain(SwampSceneNode* node) : WhammyResultScript(node), _finished(false)
{
    MonsterMain* monsterScript = (MonsterMain*)node->GetScript();
    _animFrozen = monsterScript->GetStandardAnimation(MonsterMain::STANDARD_ANIM_FROZEN);
    _animRecover = monsterScript->GetStandardAnimation(MonsterMain::STANDARD_ANIM_FROZEN_RECOVER);
    ((GatorNode*)node)->StartAnimation(_animFrozen, true, false);
    RegisterTimerEvent(TIMER_FINISH, gSettings._whammyFrozenEffectDuration, false);
}

// FUNCTION: USA 0x00134738
WhammyResultTwisterMain::WhammyResultTwisterMain(SwampSceneNode* node) : WhammyResultScript(node)
{
    // !FAKE: c1xx front end; dummy local; GetScript is called before the GetStandardAnimation arguments are pushed only with it (probe va_dis obj: +0x14 differs without, no difference with)
    MonsterMain* p = (MonsterMain*)node->GetScript();
    _animTwister = p->GetStandardAnimation(MonsterMain::STANDARD_ANIM_TWISTER);
    ((GatorNode*)node)->StartAnimation(_animTwister, false, false);
    if (!_animTwister.IsValid())
        RegisterTimerEvent(TIMER_FINISH, 1.98f, false);
}

// FUNCTION: USA 0x001347A8
WhammyResultPokeMain::WhammyResultPokeMain(SwampSceneNode* node) : WhammyResultScript(node)
{
    // !FAKE: c1xx front end; dummy local; GetScript is called before the GetStandardAnimation arguments are pushed only with it (probe va_dis obj: +0x14 differs without, no difference with)
    MonsterMain* p = (MonsterMain*)node->GetScript();
    _animPoke = p->GetStandardAnimation(MonsterMain::STANDARD_ANIM_POKE);
    ((GatorNode*)node)->StartAnimation(_animPoke, false, false);
    if (!_animPoke.IsValid())
        RegisterTimerEvent(TIMER_FINISH, 1.98f, false);
}

// FUNCTION: USA 0x00134818
WhammyResultJackhammerMain::WhammyResultJackhammerMain(SwampSceneNode* node) : WhammyResultScript(node)
{
    // !FAKE: c1xx front end; dummy local; GetScript is called before the GetStandardAnimation arguments are pushed only with it (probe va_dis obj: +0x14 differs without, no difference with)
    MonsterMain* p = (MonsterMain*)node->GetScript();
    _animJackhammer = p->GetStandardAnimation(MonsterMain::STANDARD_ANIM_JACKHAMMER);
    ((GatorNode*)node)->StartAnimation(_animJackhammer, false, false);
    if (!_animJackhammer.IsValid())
        RegisterTimerEvent(TIMER_FINISH, 1.98f, false);
}

// FUNCTION: USA 0x00134888
WhammyResultToxicMain::WhammyResultToxicMain(SwampSceneNode* node) : WhammyResultScript(node)
{
    // !FAKE: c1xx front end; dummy local; GetScript is called before the GetStandardAnimation arguments are pushed only with it (probe va_dis obj: +0x14 differs without, no difference with)
    MonsterMain* p = (MonsterMain*)node->GetScript();
    _animToxic = p->GetStandardAnimation(MonsterMain::STANDARD_ANIM_TOXIC);
    ((GatorNode*)node)->StartAnimation(_animToxic, false, false);
    if (!_animToxic.IsValid())
        RegisterTimerEvent(TIMER_FINISH, 1.98f, false);
}

// FUNCTION: USA 0x00134914
WhammyResultBurstMain::WhammyResultBurstMain(SwampSceneNode* node) : WhammyResultScript(node)
{
    MonsterMain* monsterScript = (MonsterMain*)node->GetScript();
    _modelGiblets = monsterScript->GetStandardModel(MonsterMain::STANDARD_MODEL_GIBLETS);
    if (_modelGiblets.IsValid()) {
        _modelRestore = ((GatorNode*)node)->GetModel();
        ((GatorNode*)node)->SetModel(_modelGiblets);
        ((GatorNode*)node)->StartAnimation(ResourceHandle<AnimationResource>(), false, false);
        ((GatorNode*)node)->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
    }
    RegisterFrameTick();
}

// FUNCTION: USA 0x001349FC
// PROTOTYPE: PREVIEW 0x0051EC00 identical
SwampScript* WhammyResultFlattenMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 98) WhammyResultFlattenMain(node);
}

// FUNCTION: USA 0x00136006
WhammyResultFlattenMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyResultFlattenMain", creationFunc);
}

// FUNCTION: USA 0x00134A20
// PROTOTYPE: PREVIEW 0x0051EC24 identical
SwampScript* WhammyResultFrozenMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 119) WhammyResultFrozenMain(node);
}

// FUNCTION: USA 0x00136042
WhammyResultFrozenMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyResultFrozenMain", creationFunc);
}

// FUNCTION: USA 0x00134A44
// PROTOTYPE: PREVIEW 0x0051EC48 identical
SwampScript* WhammyResultCutHorizontalMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 142) WhammyResultCutHorizontalMain(node);
}

// FUNCTION: USA 0x0013607E
WhammyResultCutHorizontalMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyResultCutHorizontalMain", creationFunc);
}

// FUNCTION: USA 0x00134A6B
// PROTOTYPE: PREVIEW 0x0051EC6F identical
SwampScript* WhammyResultCutVerticalMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 163) WhammyResultCutVerticalMain(node);
}

// FUNCTION: USA 0x001360BA
WhammyResultCutVerticalMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyResultCutVerticalMain", creationFunc);
}

// FUNCTION: USA 0x00134A92
// PROTOTYPE: PREVIEW 0x0051EC96 identical
SwampScript* WhammyResultCutMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 184) WhammyResultCutMain(node);
}

// FUNCTION: USA 0x001360F6
WhammyResultCutMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyResultCutMain", creationFunc);
}

// FUNCTION: USA 0x00134AB9
// PROTOTYPE: PREVIEW 0x0051ECBD identical
SwampScript* WhammyResultDisintegrateMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 205) WhammyResultDisintegrateMain(node);
}

// FUNCTION: USA 0x00136132
WhammyResultDisintegrateMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyResultDisintegrateMain", creationFunc);
}

// FUNCTION: USA 0x00134AE0
SwampScript* WhammyResultTwisterMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 226) WhammyResultTwisterMain(node);
}

// FUNCTION: USA 0x0013616E
WhammyResultTwisterMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyResultTwisterMain", creationFunc);
}

// FUNCTION: USA 0x00134B07
// PROTOTYPE: PREVIEW 0x0051ED0B identical
SwampScript* WhammyResultPokeMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 246) WhammyResultPokeMain(node);
}

// FUNCTION: USA 0x001361AA
WhammyResultPokeMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyResultPokeMain", creationFunc);
}

// FUNCTION: USA 0x00134B2E
// PROTOTYPE: PREVIEW 0x0051ED32 identical
SwampScript* WhammyResultJackhammerMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 266) WhammyResultJackhammerMain(node);
}

// FUNCTION: USA 0x001361E6
WhammyResultJackhammerMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyResultJackhammerMain", creationFunc);
}

// FUNCTION: USA 0x00134B55
// PROTOTYPE: PREVIEW 0x0051ED59 identical
SwampScript* WhammyResultToxicMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 286) WhammyResultToxicMain(node);
}

// FUNCTION: USA 0x00136222
WhammyResultToxicMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyResultToxicMain", creationFunc);
}

// FUNCTION: USA 0x00134B7C
// PROTOTYPE: PREVIEW 0x0051ED80 identical
SwampScript* WhammyResultBurstMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 306) WhammyResultBurstMain(node);
}

// FUNCTION: USA 0x0013625E
WhammyResultBurstMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyResultBurstMain", creationFunc);
}

// FUNCTION: USA 0x00134CAB
// PROTOTYPE: PREVIEW 0x0051EEAF identical
void WhammyProjectileMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_SET_TARGET:
        _target = SwampString((const char*)data);
        InitCurve();
        break;
    case MESSAGE_SET_RESPONSE_SCRIPT:
        _scriptName = SwampString((const char*)data);
        break;
    }
}

// FUNCTION: USA 0x00134D1B
VinceWhammyMain::VinceWhammyMain(SwampSceneNode* node) : CritterMain(node), _prop(0)
{
    Vince* vince = (Vince*)node;
    if (vince->_invincibleTimer != 0.0f) {
        vince->_invincibleTimer = 0.0f;
        vince->SetOption(8, false, true);
    }
    _animPowerUp = g_swamp->GetAnimationManager().Load("vince_powerUpIdle");
    SetState(STATE_WHAMMY_ANIM);
    pManager->NotifyAllCritters(0, MESSAGE_WHAMMY_START, 0);
    vince->_inputEnabled = false;
    VinceCam* cam = (VinceCam*)g_CameraManager->Find("vincecam");
    cam->SetBaseFOV((gSettings._whammyPctIncreaseFOV * 0.01f + 1.0f) * gSettings.FOV, gSettings._whammyFOVChangeTime);
}

// FUNCTION: USA 0x00134E51
// PROTOTYPE: PREVIEW 0x0051F055 identical
// !FAKE: c1xx front end; scaffold call; retail emits the implicit ~VinceWhammyMain in this unit (no matched
// function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_VinceWhammyMain_dtor(VinceWhammyMain* p)
{
    p->VinceWhammyMain::~VinceWhammyMain();
}

// FUNCTION: USA 0x00134E78
// PROTOTYPE: PREVIEW 0x0051F07C near-identical
void VinceWhammyMain::InvalidateScript()
{
    if (_prop)
        _prop->Invalidate();
    VinceCam* cam = (VinceCam*)g_CameraManager->Find("vincecam");
    if (cam)
        cam->SetBaseFOV(gSettings.FOV, gSettings._whammyFOVChangeTime);
    pManager->NotifyAllCritters(this, MESSAGE_WHAMMY_FINISH, 0);
    pManager->GetVince()->_inputEnabled = true;
    CritterMain::InvalidateScript();
}

// FUNCTION: USA 0x00134F0A
// PROTOTYPE: PREVIEW 0x0051F0FA identical
void VinceWhammyMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_SET_WHAMMY_NAME:
        _whammyName = (const char*)data;
        CreateProp();
        break;
    case MESSAGE_KILL_WHAMMY:
        _prop->Invalidate();
        InvalidateScript();
        break;
    }
}

// FUNCTION: USA 0x00134F47
void WhammyPropMain::AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone)
{
    if (strncmp("vince_anim_", name.c_str(), 11) == 0) {
        SwampString animName(name.c_str() + 11);
        // !FAKE: c2 register allocation; neutral stand-in local (no PDB local); retail keeps animName.size() in edi
        unsigned int v3 = animName.size();
        // !FAKE: c2 register allocation; neutral stand-in local (no PDB local); retail keeps the last character in ebx
        int v0 = animName.c_str()[v3 - 1];
        if (v0 >= '1' && v0 <= '9' && tolower(animName.c_str()[v3 - 2]) == 'x' && tolower(animName.c_str()[v3 - 3]) == 'x') {
            // !FAKE: c2 register allocation; neutral stand-in local (no PDB local); retail calls Random before the stores
            unsigned int v1 = BeepLib::Random() % (v0 - '0') + 1;
            // !FAKE: other; hand form of operator[]; SwampString.h (shared) declares no non-const operator[]
            // Stands in for: animName[v3 - 3] = '0'; animName[v3 - 2] = '0'; animName[v3 - 1] = '0' + v1
            ((char*)animName.c_str())[v3 - 3] = '0';
            ((char*)animName.c_str())[v3 - 2] = '0';
            ((char*)animName.c_str())[v3 - 1] = (char)('0' + v1);
        }
        // !FAKE: c2 register allocation; stand-in local (the PDB lists none); retail loads _vinceCache into esi before Load
        Vince* vince = pManager->GetVince();
        ResourceHandle<AnimationResource> ah = g_swamp->GetAnimationManager().Load(animName);
        if (ah.IsValid())
            vince->StartAnimation(ah, false, false);
    } else if (strncmp("vince_model_", name.c_str(), 12) == 0) {
        // !FAKE: schedule; neutral stand-in local (no PDB local); retail computes name.c_str() before loading _vinceCache
        // Stands in for: g_swamp->GetModelManager().Load(name.c_str() + 12)
        const char* p = name.c_str() + 12;
        // !FAKE: c2 register allocation; stand-in local (the PDB lists none); retail loads _vinceCache into ebx before Load
        Vince* vince = pManager->GetVince();
        ResourceHandle<ModelResource> mh = g_swamp->GetModelManager().Load(p);
        if (mh.IsValid()) {
            _restoreVinceModel = true;
            vince->SetModel(mh);
            vince->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
        }
    } else if (strncmp("monster_react_", name.c_str(), 14) == 0) {
        std::map<SwampString, SwampString>::iterator rit = _resultMap.find(name.c_str() + 14);
        if (rit != _resultMap.end()) {
            _scriptName = rit->second;
            RegisterFrameTick();
            _effect = g_particleManager->Create("", "powDeathArea", true);
            _node->AddChild(_effect);
            _radius = 0.0f;
        }
    } else if (name.compare("screenshake") == 0) {
        // !FAKE: c2 register allocation; neutral stand-in local (no PDB local); retail keeps the GetCurCam result in edi
        GameCam* v2 = g_CameraManager->GetCurCam();
        if (_cameraShake < 0.0f && value >= 0.0f) {
            v2->SetShakeFactor(-_cameraShake, -1.0f);
            _cameraShake = 0.0f;
            _cameraName.clear();
        } else {
            _cameraShake = value;
            v2->SetShakeFactor(value, -1.0f);
            _cameraName = v2->_Name;
        }
    }
}

// FUNCTION: USA 0x00135502
// PROTOTYPE: PREVIEW 0x0051F6F2 identical
SwampScript* VinceWhammyMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 16) VinceWhammyMain(node);
}

// FUNCTION: USA 0x00135F8E
VinceWhammyMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceWhammyMain", creationFunc);
}

// FUNCTION: USA 0x00135529
// PROTOTYPE: PREVIEW 0x0051F719 identical
void VinceWhammyMain::CreateProp()
{
    if (_strnicmp(_whammyName.c_str(), "whammy", 6) == 0) {
        SwampString propName(_whammyName, 6, (unsigned int)-1);
        SwampString modelName = propName + "_base";
        SwampString animName = propName + "_attack001";
        ResourceHandle<ModelResource> model = g_swamp->GetModelManager().Load(modelName);
        ResourceHandle<AnimationResource> anim = g_swamp->GetAnimationManager().Load(animName);
        if (model.IsValid() && anim.IsValid()) {
            _prop = pManager->Create(propName, "WhammyProp", propName.c_str(), model,
                Vector3(0.0f, 0.0f, 0.0f), Quaternion(0.0f, 0.0f, 0.0f, 1.0f), 0);
            _prop->RemoveTreeFromScene();
            _node->AddChild(_prop);
            _prop->_animTriggerFlags = 0x100;
            _prop->StartAnimation(anim, false, false);
            return;
        }
    }
    InvalidateScript();
}

// FUNCTION: USA 0x00135939
// PROTOTYPE: PREVIEW 0x0051FB29 identical
WhammyPropMain::WhammyPropMain(SwampSceneNode* node)
    : SwampScript(node), _restoreVinceModel(false), _cameraShake(0.0f), _finished(false)
{
    if (_resultMap.size() == 0) {
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("disen", "whammyresultdisintegratemain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("disintegrate", "whammyresultdisintegratemain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("flatten", "whammyresultflattenmain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("poke", "whammyresultpokemain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("cuthorz", "whammyresultcuthorizontalmain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("cutvert", "whammyresultcutverticalmain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("frozen", "whammyresultfrozenmain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("jackhammer", "whammyresultjackhammermain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("twister", "whammyresulttwistermain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("toxic", "whammyresulttoxicmain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("blindness", "whammyresultblindnessmain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("hypno", "whammyresulthypnomain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("burst", "whammyresultburstmain"));
        _resultMap.insert(std::map<SwampString, SwampString>::value_type("cut", "whammyresultcutmain"));
    }
    ((GatorNode*)node)->SetEdgeGlowParams(ResourceHandle<ModelResource>(), Vector3(0.698f, 0.31f, 0.902f), 0.025f, 0.025f, 0.0f);
    ((GatorNode*)node)->_edgeGlow = true;
    _modelVince = pManager->GetVince()->GetModel();
}

// FUNCTION: USA 0x00135F3A
// PROTOTYPE: PREVIEW 0x0052012A identical
// !FAKE: c1xx front end; scaffold call; retail emits the implicit ~WhammyPropMain in this unit (no matched
// function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_WhammyPropMain_dtor(WhammyPropMain* p)
{
    p->WhammyPropMain::~WhammyPropMain();
}

// FUNCTION: USA 0x00135F67
// PROTOTYPE: PREVIEW 0x00520157 identical
SwampScript* WhammyPropMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Whammy.h", 54) WhammyPropMain(node);
}

// FUNCTION: USA 0x00135FCA
WhammyPropMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WhammyPropMain", creationFunc);
}
