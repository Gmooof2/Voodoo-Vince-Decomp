// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Apps/Vince/core/CritterMain.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Libs/BeepLib/include/BeepLib.h"

class CarriedObject;
class FireFlyNode;
class SoundNode;

struct Vector2 {
    float u;                           // 0x00
    float v;                           // 0x04
};
DECOMP_SIZE_ASSERT(Vector2, 0x8);

struct _XINPUT_GAMEPAD {
    unsigned short wButtons;           // 0x00
    unsigned char bAnalogButtons[8];   // 0x02
    short sThumbLX;                    // 0x0A
    short sThumbLY;                    // 0x0C
    short sThumbRX;                    // 0x0E
    short sThumbRY;                    // 0x10
};
DECOMP_SIZE_ASSERT(_XINPUT_GAMEPAD, 0x12);

class SwampGamePad {
public:
    Vector2 GetRightStick() const;

private:
    static void AdjustForDeadzone(Vector2&);

public:
    char field_0[0x2C];                // 0x00 (_handle .. _rumblePattern; not reached)
    _XINPUT_GAMEPAD _current;          // 0x2C
    _XINPUT_GAMEPAD _previous;         // 0x3E
    char field_50[0x98 - 0x50];        // 0x50 (not reached)
};
DECOMP_SIZE_ASSERT(SwampGamePad, 0x98);

class SoundManager {
public:
    static void PlaySound(const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach, float minDist3D, float maxDist3D);
};

enum {
    MESSAGE_GAMESTART = 0x6,
    MESSAGE_WHAMMY_START = 0x9,
    MESSAGE_ENEMY_KILLED = 0xB
};

enum VinceAnimState {
    ANIM_STATE_THROW = 0x14,
    STATE_PICKINGUP = 0x15
};

class FireFlyNode : public SwampSceneNode {
public:
    void StopSpawning();

    char field_A4[0xCE - 0xA4];        // 0xA4 (_spawnTime .. _playing; not reached)
    bool _deleteWhenDone;              // 0xCE
    char field_CF[0xE8 - 0xCF];        // 0xCF (not reached)
};
DECOMP_SIZE_ASSERT(FireFlyNode, 0xE8);

namespace std {
template <class T> class allocator {
};
template <class T, class A = allocator<T> > class deque {
public:
    unsigned int size() const { return _Mysize; }

    A _Alval;                          // 0x00
    T** _Map;                          // 0x04
    unsigned int _Mapsize;             // 0x08
    unsigned int _Myoff;               // 0x0C
    unsigned int _Mysize;              // 0x10
};
template <class T, class A = allocator<T> > class vector {
public:
    unsigned int size() const;

    A _Alval;                          // 0x00
    T* _Myfirst;                       // 0x04
    T* _Mylast;                        // 0x08
    T* _Myend;                         // 0x0C
};
}

class MusicManager {
public:
    struct Overlay;

    void PopOverlay(const SwampString& name);
    void ClearOverlays();

    char field_0[0x88];                // 0x00 (_stream1 .. ; not reached)
    std::vector<Overlay> _overlay;     // 0x88
    char field_98[0xC0 - 0x98];        // 0x98 (_time ..; not reached)
};
DECOMP_SIZE_ASSERT(MusicManager, 0xC0);

template <class T> class SwampShuffleQueue {
public:
    unsigned int Size() const { return _queue.size(); }

    std::deque<T> _queue;              // 0x00
};

class Globals {
public:
    float GetGravity() const { return Gravity; }
    float GetVinceSlopTime() const { return _vinceSlopTime; }

    char field_0[0x8C];                // 0x00 (Settings .. _whammyBeads; not reached)
    float Gravity;                     // 0x8C
    char field_90[0xF4 - 0x90];        // 0x90 (not reached)
    float _vinceSlopTime;              // 0xF4
};
extern Globals gSettings;

class DumbBase {
public:
    void SubRef() { --_RefCount; }

    int _RefCount;                     // 0x00
};

class BSPQueryResultObject : public DumbBase {
public:
    char field_4[0x8 - 0x4];           // 0x04 (_tag; not reached)
    float _pct;                        // 0x08
};

class CollisionResultObject : public BSPQueryResultObject {
};

template <class T> class Ptr {
public:
    ~Ptr()
    {
        if (_Object)
            _Object->SubRef();
    }
    T* operator->() { return _Object; }

    T* _Object;                        // 0x00
};

class SwampCollide {
public:
    static Ptr<CollisionResultObject> CheckLine(const Vector3& start, const Vector3& end, float radius, const GatorNode* me, unsigned int flags);
};

class CritterCollision {
public:
    Ptr<CollisionResultObject> _wall;  // 0x00
    Ptr<CollisionResultObject> _floor; // 0x04
};
DECOMP_SIZE_ASSERT(CritterCollision, 0x8);

Quaternion Slerp(const Quaternion& qstart, const Quaternion& qend, float alpha);

class HUDUI {
public:
    static HUDUI& Instance() { return *_self; }
    void DeactivateCaption() { _captionActive = false; }

    char field_0[0x2B4];               // 0x00 (not reached)
    bool _captionActive;               // 0x2B4 (proto 0x2AC)

private:
    static HUDUI* _self;
};

class CarriedObjectMain : public CritterMain {
public:
    enum Messages {
        MESSAGE_PICKUP = 0x14
    };
public:
    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

// Retail layout: Critter grew by 0x10 (proto offsets in comments)
class CarriedObject : public Critter {
public:
    char field_2C8[0x2E8 - 0x2C8];     // 0x2C8 (not reached)
    bool _attached;                    // 0x2E8 (proto 0x2D8)
};

// Retail layout: Critter grew by 0x10 and Vince by 4 more above _whammySkills (proto offsets in comments)
class Vince : public Critter {
public:
    enum QuipTypes {
        QUIP_MONSTERKILLED = 0x3
    };
    bool DoQuip(int type);
    bool IsOnFire() const;
    void SetWhammyReady(bool b);
    void PickUpObjectNow(CarriedObject* object);
    void SetTrulyDead(bool b, bool killScripts);

    char field_2C8[0x2F7 - 0x2C8];     // 0x2C8 (not reached)
    bool _trulyDead;                   // 0x2F7 (proto 0x2E7)
    bool _trulyDeadScripts;            // 0x2F8 (proto 0x2E8)
    char field_2F9[0x2FB - 0x2F9];     // 0x2F9 (_doomed, _readyToRespawn; not reached)
    bool _readyToUseObject;            // 0x2FB (proto 0x2EB)
    char field_2FC[0x300 - 0x2FC];     // 0x2FC (_edgeGlowOverride; not reached)
    CarriedObject* _carriedObject;     // 0x300 (proto 0x2F0)
    char field_304[0x328 - 0x304];     // 0x304 (not reached)
    FireFlyNode* _flames;              // 0x328 (proto 0x318)
    char field_32C[0x418 - 0x32C];     // 0x32C (not reached)
    SwampShuffleQueue<SwampString> _whammySkills; // 0x418 (proto 0x404)
    char field_42C[0x448 - 0x42C];     // 0x42C (_nextWhammy; not reached)
    bool _whammyReady;                 // 0x448 (proto 0x434)
};

class VinceShared : public CritterMain {
public:
    Vince* GetVince() { return (Vince*)_node; }
    void BeginPickUpObject(CarriedObject* object);
    virtual void Message(SwampScript* from, int message, void* data);
protected:
    void LoadFootPrints();
    virtual void SetState(int state);

public:
    char field_BC[0xE4 - 0xBC];        // 0xBC (_dropRespawn .. _footprintGrass; not reached)
};
DECOMP_SIZE_ASSERT(VinceShared, 0xE4);

class VinceMain : public VinceShared {
public:
    void ThrowBoomerang();
    void DoRaspberry();
protected:
    void DestroyFloatSparks();
    bool RecentlyOnFloor();

public:
    char field_E4[0x14C - 0xE4];       // 0xE4 (not reached)
    FireFlyNode* _floatSparks;         // 0x14C
    SoundNode* _floatSound;            // 0x150
    float _timeInAir;                  // 0x154
    bool _readyToMove;                 // 0x158
    bool _inAttack;                    // 0x159
    bool _playingRaspberry;            // 0x15A
    char field_15B[0x18C - 0x15B];     // 0x15B (not reached)
};
DECOMP_SIZE_ASSERT(VinceMain, 0x18C);

class SoundNode : public SwampSceneNode {
};

class CritterManager {
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager;

class VinceCelebrate : public CritterMain {
public:
    virtual void FrameTick();

    Quaternion _startRot;              // 0xBC
    Quaternion _destRot;               // 0xCC
    float _slerp;                      // 0xDC
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceCelebrate(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceCelebrate, 0xE0);

class VinceFallOfDoom : public CritterMain {
public:
    virtual void FrameTick();
    Vince* GetVince() { return pManager->GetVince(); }

    float _doomedTimer;                // 0xBC
    float _pushRadius;                 // 0xC0
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceFallOfDoom(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceFallOfDoom, 0xC4);

// FUNCTION: USA 0x000F562B
void VinceCelebrate::FrameTick()
{
    Vince* pvince = pManager->GetVince();
    // !FAKE: inliner; hand form of the Critter velocity accessor; Critter::_Velocity (0x20C) sits in Critter.h's opaque field_200 span
    // Stands in for: Vector3 vel = pvince->GetVelocity();
    Vector3 vel = *(Vector3*)(pvince->field_200 + 0xC);
    vel.z = 0.0f;
    vel.x = 0.0f;
    // !FAKE: inliner; hand form of the Critter velocity accessor; Critter::_Velocity (0x20C) sits in Critter.h's opaque field_200 span
    // Stands in for: pvince->SetVelocity(vel);
    *(Vector3*)(pvince->field_200 + 0xC) = vel;
    _slerp += g_swamp->GetInput().GetElapsedTime() * 4.0f;
    if (_slerp > 1.0f)
        _slerp = 1.0f;
    pvince->SetRotation(Slerp(_startRot, _destRot, _slerp));
    MoveMe(gSettings.GetGravity());
}

// FUNCTION: USA 0x000F52AF
// PROTOTYPE: PREVIEW 0x004E05B4 identical
void VinceMain::ThrowBoomerang()
{
    SetState(ANIM_STATE_THROW);
}

// FUNCTION: USA 0x000F52B7
// PROTOTYPE: PREVIEW 0x004E05BC near-identical
bool Vince::IsOnFire() const
{
    return _flames != 0;
}

// FUNCTION: USA 0x000F5381
// PROTOTYPE: PREVIEW 0x004E069C identical
bool VinceMain::RecentlyOnFloor()
{
    return _timeInAir < gSettings.GetVinceSlopTime();
}

// FUNCTION: USA 0x000F5466
// PROTOTYPE: PREVIEW 0x004E0781 identical
void VinceMain::DestroyFloatSparks()
{
    if (_floatSparks) {
        _floatSparks->StopSpawning();
        _floatSparks->_deleteWhenDone = true;
        _floatSparks = 0;
    }
    if (_floatSound) {
        _floatSound->Invalidate();
        _floatSound = 0;
    }
}

// FUNCTION: USA 0x000F5609
// PROTOTYPE: PREVIEW 0x004E0947 near-identical
void Vince::SetWhammyReady(bool b)
{
    if (_whammySkills.Size()) {
        if (_whammyReady != b) {
            _whammyReady = b;
            SetEdgeGlow(b);
        }
    }
}

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class WeaponMain : public CarriedObjectMain {

    char field_F8[0x180 - 0xF8];       // 0xF8 (not reached)
};
DECOMP_SIZE_ASSERT(WeaponMain, 0x180);

class HeadslamWeaponMain : public WeaponMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    HeadslamWeaponMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(HeadslamWeaponMain, 0x180);

// FUNCTION: USA 0x000F594A
#ifdef NON_MATCHING
// i10: site-corr pin 0x000F57E2 ??0VinceCelebrate@@QAE@PAVSwampSceneNode@@@Z; retag (C0436) needs a pin pass + re-cut
SwampScript* VinceCelebrate::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Vince.h", 590) VinceCelebrate(node);
}
#endif

// FUNCTION: USA 0x000F5974
#ifdef NON_MATCHING
// i10: site-corr pin 0x000F58CA ??0VinceFallOfDoom@@QAE@PAVSwampSceneNode@@@Z; retag (C0436) needs a pin pass + re-cut
SwampScript* VinceFallOfDoom::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Vince.h", 609) VinceFallOfDoom(node);
}
#endif

// FUNCTION: USA 0x000F5C79
// PROTOTYPE: PREVIEW 0x004E1139 near-identical
void Vince::PickUpObjectNow(CarriedObject* object)
{
    if (!object->_attached) {
        _carriedObject = object;
        object->RemoveTreeFromScene();
        AddChild(object);
        object->_attached = true;
        object->SetLocation(Vector3(0.0f, 0.0f, 0.0f));
        object->SetRotation(Quaternion(0.0f, 0.0f, 0.0f, 1.0f));
        object->GetScript()->Message(GetScript(), CarriedObjectMain::MESSAGE_PICKUP, 0);
        // !FAKE: inliner; hand form of CollidableNode::SetCollidable; _collidable (0xA8) sits in SwampGatorNode.h's opaque field_A4 span
        // Stands in for: object->SetCollidable(false);
        object->field_A4[4] = false;
        _readyToUseObject = true;
        HUDUI::Instance().DeactivateCaption();
    }
}

// FUNCTION: USA 0x000F6ADD
// PROTOTYPE: PREVIEW 0x004E1EE8 near-identical
void Vince::SetTrulyDead(bool b, bool killScripts)
{
    _trulyDead = b;
    _trulyDeadScripts = killScripts;
    // !FAKE: inliner; hand form of GetModel()->GetName() and operator!=; GatorNode::_model (0xB4) and ResourceBase::_Name
    // (0x00) sit in opaque spans of the shared headers, std::operator!= is not declared in SwampString.h
    // Stands in for: if (BeepLib::StripExtension(BeepLib::StripPath(GetModel()->GetName())) != "vince_base") {
    if (!(BeepLib::StripExtension(BeepLib::StripPath(*(SwampString*)(*(ResourceHandle<ModelResource>*)field_B4)._Resource->field_0)) == "vince_base")) {
        SetModel(g_swamp->GetModelManager().Load("vince_base"));
        StartAnimation(ResourceHandle<AnimationResource>(), false, false);
        StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
    }
}

// FUNCTION: USA 0x000F5D48
// PROTOTYPE: PREVIEW 0x004E1208 identical
void VinceShared::BeginPickUpObject(CarriedObject* object)
{
    if (_state != STATE_PICKINGUP) {
        GetVince()->PickUpObjectNow(object);
        if (GetVince()->GetScript() == this) {
            SetState(STATE_PICKINGUP);
        }
    }
}

// FUNCTION: USA 0x000F530F
// PROTOTYPE: PREVIEW 0x004E062A identical
Vector2 SwampGamePad::GetRightStick() const
{
    Vector2 result;
    result.u = _current.sThumbRX * (1.0f / 32767.0f);
    result.v = _current.sThumbRY * (1.0f / 32767.0f);
    AdjustForDeadzone(result);
    return result;
}

// FUNCTION: USA 0x000F5EBF
// PROTOTYPE: PREVIEW 0x004E14C8 identical
void MusicManager::ClearOverlays()
{
    while (_overlay.size()) {
        PopOverlay("");
    }
}

// FUNCTION: USA 0x000F7AD0
// PROTOTYPE: PREVIEW 0x004E2D70 identical
void VinceMain::DoRaspberry()
{
    if (!_playingRaspberry) {
        _playingRaspberry = true;
        SoundManager::PlaySound("intnowhammy", 0x20, _node, true, 0.0f, 0.0f);
    }
}

// FUNCTION: USA 0x000F82B5
SwampScript* HeadslamWeaponMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("core\\Vince.cpp", 819) HeadslamWeaponMain(node);
}

// FUNCTION: USA 0x000FA22C
// PROTOTYPE: PREVIEW 0x004E53F1 identical
void VinceShared::Message(SwampScript* from, int message, void* data)
{
    switch (message) {
    case MESSAGE_GAMESTART:
        CritterMain::Message(from, MESSAGE_GAMESTART, data);
        LoadFootPrints();
        break;
    case MESSAGE_WHAMMY_START:
        break;
    case MESSAGE_ENEMY_KILLED:
        GetVince()->DoQuip(Vince::QUIP_MONSTERKILLED);
        break;
    default:
        CritterMain::Message(from, message, data);
        break;
    }
}

// FUNCTION: USA 0x000F8041
#ifdef NON_MATCHING
// best: match_one objdiff 98.63, bytes mismatch +0x163 (newloc -= delta * s: retail fld [delta.y]; fmul st(2), ours fld st(1); fmul [delta.y])
void VinceFallOfDoom::FrameTick()
{
    Vince* pvince = GetVince();
    float elapsed = g_swamp->GetInput().GetElapsedTime();
    // !FAKE: inliner; hand form of the Critter velocity accessor; Critter::_Velocity (0x20C) sits in Critter.h's opaque field_200 span
    // Stands in for: Vector3 vel = pvince->GetVelocity();
    Vector3 vel = *(Vector3*)(pvince->field_200 + 0xC);
    vel.z = 0.0f;
    vel.x = 0.0f;
    vel.y -= gSettings.GetGravity() * elapsed;
    // !FAKE: inliner; hand form of the free operator* and operator+; free inline operators have no PDB record (I52)
    // Stands in for: Vector3 newloc = pvince->GetWorldPosition() + vel * elapsed;
    Vector3 v0(vel.x * elapsed, vel.y * elapsed, vel.z * elapsed);
    // !FAKE: inliner; pointer local to the by-value return; GetWorldPosition returns Vector3 by value (D117 allowed form)
    const Vector3* v1 = &pvince->GetWorldPosition();
    Vector3 newloc(v0.x + v1->x, v0.y + v1->y, v0.z + v1->z);
    // !FAKE: inliner; hand form of the Critter velocity accessor; Critter::_Velocity (0x20C) sits in Critter.h's opaque field_200 span
    // Stands in for: pvince->SetVelocity(vel);
    *(Vector3*)(pvince->field_200 + 0xC) = vel;
    _pushRadius += elapsed * 0.1f;
    if (_pushRadius > 0.1f)
        _pushRadius = 0.1f;
    float angle = 0.0f;
    for (int i = 0; i < 8; i++) {
        Vector3 delta;
        {
            // !FAKE: inliner; hand form of Quaternion(axis, angle).Apply(v); SwampVector.h has neither body and takes declarations only
            // Stands in for: delta = Quaternion(Vector3(0.0f, 1.0f, 0.0f), angle).Apply(Vector3(0.0f, 0.0f, _pushRadius));
            Vector3 v2(0.0f, 0.0f, _pushRadius);
            Quaternion q;
            q.Set(Vector3(0.0f, 1.0f, 0.0f), angle);
            Vector3 v3;
            q.Apply(v2, v3);
            delta = v3;
        }
        // !FAKE: inliner; hand form of the free operator+; free inline operators have no PDB record (I52)
        // Stands in for: newloc + delta
        Ptr<CollisionResultObject> result1 = SwampCollide::CheckLine(newloc, Vector3(newloc.x + delta.x, newloc.y + delta.y, newloc.z + delta.z), _pushRadius, pvince, 0);
        {
            // !FAKE: inliner; hand form of Vector3::operator-= and the free operator*; SwampVector.h has no body for either
            // Stands in for: newloc -= delta * (1.0f - result1->_pct);
            float v4 = 1.0f - result1->_pct;
            Vector3 v5(delta.x * v4, delta.y * v4, delta.z * v4);
            newloc.x -= v5.x;
            newloc.y -= v5.y;
            newloc.z -= v5.z;
        }
        angle += 0.7853982f;
    }
    pvince->SetWorldPosition(newloc);
    _doomedTimer -= elapsed;
    if (_doomedTimer < 0.0f) {
        pvince->InvalidateAllSubScripts();
        pvince->SetTrulyDead(true, true);
    }
}
#endif

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x000FC372
VinceCelebrate::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceCelebrate", creationFunc);
}

// FUNCTION: USA 0x000FC3AE
VinceFallOfDoom::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceFallOfDoom", creationFunc);
}

class HeadslamWeapon {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

class SwampNodeManager {
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*creationFunc)());
};

// FUNCTION: USA 0x000FC3EA
HeadslamWeapon::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("HeadslamWeapon", creationFunc);
}

// FUNCTION: USA 0x000FC426
HeadslamWeaponMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("HeadslamWeaponMain", creationFunc);
}
