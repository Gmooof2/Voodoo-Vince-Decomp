// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include <math.h>
// !FAKE: c2 intrinsic; file-scope pragma; retail inlines atan2 as fpatan (no before/after recorded)
#pragma intrinsic(atan2)

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;
class SwampSceneNode;
class Critter;
class Vince; // NAME: proto-pdb:default.pdb
class SwampScript;
class GameCam; // NAME: proto-pdb:default.pdb

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Normalize();

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion { // NAME: proto-pdb:default.pdb
    void Apply(const Vector3&, Vector3&) const;
    Vector3 Apply(const Vector3&) const;

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

struct AABox; // NAME: proto-pdb:default.pdb
struct Matrix; // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
protected:
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20
public:
    unsigned int GetZone() const;
    SwampScript* GetScript() const;
    const SwampString& GetName() const { return _Name; }
    void SetName(const SwampString& name) { _Name = name; }

    int _Type;                         // 0x04
    SwampString _Name;                 // 0x08
    char field_24[0xA4 - 0x24];        // 0x24 (not reached)
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class Critter : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    bool IsOnFloor() const { return _OnFloor; }

    char field_A4[0x250 - 0xA4];       // 0xA4 (not reached)
    bool _OnFloor;                     // 0x250
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
};

class SwampCamera : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampCamera();
    virtual Vector3 GetViewPosition() const;                       // vtable+0x24
    virtual Matrix GetViewMatrix() const;                          // vtable+0x28
    virtual const Matrix& GetProjectionMatrix() const;             // vtable+0x2C
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C

    char field_A4[0x10C - 0xA4];       // 0xA4 (not reached)
};
DECOMP_SIZE_ASSERT(SwampCamera, 0x10C);

class GameCam : public SwampCamera { // NAME: proto-pdb:default.pdb
public:
    GameCam();
    virtual ~GameCam() {}
    virtual void Activate();                                       // vtable+0x30
    virtual void LosingControl();                                  // vtable+0x34
    virtual Vector3 GetViewPosition() const;                       // vtable+0x24
protected:
    virtual void Update();                                         // vtable+0x1C
public:
    char field_10C[0x11C - 0x10C];     // 0x10C (not reached)
};
DECOMP_SIZE_ASSERT(GameCam, 0x11C);

class MuseumUpperDeckCam : public GameCam { // NAME: proto-pdb:default.pdb
public:
    MuseumUpperDeckCam();
private:
    virtual void Update();                                         // vtable+0x1C
public:

    Vector3 _center;                   // 0x11C
};
DECOMP_SIZE_ASSERT(MuseumUpperDeckCam, 0x128);

class Locator { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetLocation() const { return _pos; }

    Vector3 _pos;                      // 0x00
};

class LocatorManager { // NAME: proto-pdb:default.pdb
public:
    Locator* Find(const SwampString&) const;
};

extern LocatorManager* g_locatorManager; // NAME: proto-pdb:default.pdb

class SwampScene { // NAME: proto-pdb:default.pdb
public:
    void AddNode(SwampSceneNode* node, unsigned int);
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    char field_0[0xC];                 // 0x00
    SwampScene* _scene;                // 0x0C
    char field_10[0x68 - 0x10];        // 0x10
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class CutsceneDriver { // NAME: proto-pdb:default.pdb
public:
    static void SetStream(const SwampString& wav, bool looped);
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }
    Critter* Find(const SwampString& s);
    void ActivateMatching(const SwampString& s, unsigned int zone);

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class VinceCam { // NAME: proto-pdb:default.pdb
public:
    void CopyCamera(GameCam* pcam);
};

class CameraManager { // NAME: proto-pdb:default.pdb
public:
    GameCam* Find(const SwampString&) const;
    void SetCurCam(const SwampString&, float);
    void SetDefaultCam(const SwampString&);
    void AddCamera(const SwampString& s, GameCam* p);
    const SwampString& GetCurCamName() const { return _curCamName; }

    char field_0[0xC];                 // 0x00
    SwampString _curCamName;           // 0x0C
    SwampString _defaultCamName;       // 0x28
    char field_44[0x74 - 0x44];        // 0x44
};
DECOMP_SIZE_ASSERT(CameraManager, 0x74);

namespace BeepLib { // NAME: proto-pdb:default.pdb
SwampString MakeLower(const SwampString&);
}
extern CameraManager* g_CameraManager; // NAME: proto-pdb:default.pdb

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
    void UnRegisterFrameTick();
    void RegisterFrameTick();
protected:
    SwampScript(SwampSceneNode* node);
public:

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

// Retail layout: the second PDB record (ti 0x1408d, size 0x64).
class LevelScript : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual void EnteringRegion(SwampSceneNode* node);

    bool _isZone;                      // 0x4C
    bool _inRegion;                    // 0x4D
    char field_4E[0x64 - 0x4E];        // 0x4E (_progressHintLevel, _progressHints; not reached)
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_VINCEDIED = 0x2
};

// Retail layout: the second PDB record (ti 0x14100, size 0x50), base SwampScript.
class MuseumStartBattleRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    MuseumStartBattleRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);

    bool _started;                     // 0x4C
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(MuseumStartBattleRegionMain, 0x50);

// Retail layout: the second PDB record (ti 0x140fe, size 0xEC).
class MuseumRegionMain : public LevelScript { // NAME: proto-pdb:default.pdb
public:
    MuseumRegionMain(SwampSceneNode* node);
    Critter* GetDeckPiece(float angle);
    void AddDeckPiece(Critter* node);
    virtual void EnteringRegion(SwampSceneNode* node);
protected:
    int GetIndexFromAngle(float angle);

    int _switchesOn;                   // 0x64
    Critter* _deckPiece[32];           // 0x68
    bool _entered;                     // 0xE8
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(MuseumRegionMain, 0xEC);

// Retail layout: the second PDB record (ti 0x14102, size 0x6C), base SwampScript.
class MuseumUpperDeckRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    MuseumUpperDeckRegionMain(SwampSceneNode* node);
    virtual void LeavingRegion(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void Message(SwampScript* source, int message, void* data);

    SwampString _oldCamName;           // 0x4C
    bool _cameraOn;                    // 0x68
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(MuseumUpperDeckRegionMain, 0x6C);

// FUNCTION: USA 0x00075089
// NAME: proto-pdb:default.pdb
MuseumStartBattleRegionMain::MuseumStartBattleRegionMain(SwampSceneNode* node)
    : SwampScript(node), _started(false)
{
}

// FUNCTION: USA 0x000750A5
// PROTOTYPE: PREVIEW 0x0046113C identical
// NAME: proto-pdb:default.pdb
void MuseumStartBattleRegionMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_VINCEDIED:
        _started = false;
        break;
    }
}

// FUNCTION: USA 0x000750B4
// NAME: proto-pdb:default.pdb
int MuseumRegionMain::GetIndexFromAngle(float angle)
{
    if (angle < 0.0f)
        angle += 6.2831855f;
    else if (angle >= 6.2831855f)
        angle -= 6.2831855f;
    return (int)(angle * (32.0f / 6.2831855f));
}

// FUNCTION: USA 0x000750F4
// PROTOTYPE: PREVIEW 0x0046118B identical
// NAME: proto-pdb:default.pdb
Critter* MuseumRegionMain::GetDeckPiece(float angle)
{
    int index = GetIndexFromAngle(angle) + 1;
    if (index >= 32)
        index -= 32;
    else if (index < 0)
        index += 32;
    return _deckPiece[index];
}

// FUNCTION: USA 0x00075233
// NAME: proto-pdb:default.pdb
float GetRotationFromQuat(const Quaternion& qrot)
{
    Vector3 facing(0.0f, 0.0f, 1.0f);
    // !FAKE: inliner; dummy local; the inline Apply(v) stays out of line here (match_one 98.12 -> 100.0)
    // Stands in for: facing = qrot.Apply(facing);
    Vector3 v1;
    qrot.Apply(facing, v1);
    facing = v1;
    facing.y = 0.0f;
    facing.Normalize();
    return (float)atan2((double)facing.x, (double)facing.z);
}

// FUNCTION: USA 0x000752B4
// NAME: proto-pdb:default.pdb
void MuseumStartBattleRegionMain::EnteringRegion(SwampSceneNode* node)
{
    if (!pManager->Find("DinoBoss"))
        return;
    if (!_started) {
        pManager->Find("doorEntrance")->GetScript()->Message(this, 0x15, 0);
        pManager->ActivateMatching("DinoBoss", 0);
        pManager->ActivateMatching("TerraDactyl", 0);
        CutsceneDriver::SetStream("vinceBeatsDinoCutscene", false);
    }
    _started = true;
}

// FUNCTION: USA 0x0007527C
// NAME: proto-pdb:default.pdb
void MuseumRegionMain::AddDeckPiece(Critter* node)
{
    _deckPiece[GetIndexFromAngle(GetRotationFromQuat(node->GetWorldRotation()) - 6.2831855f / 64.0f)] = node;
}

// FUNCTION: USA 0x0007540D
// NAME: proto-pdb:default.pdb
void MuseumRegionMain::EnteringRegion(SwampSceneNode* node)
{
    if (!_inRegion) {
        LevelScript::EnteringRegion(node);
        _node->GetZone();
        CutsceneDriver::SetStream("vinceMeetsDinoCutscene", false);
    }
}

// FUNCTION: USA 0x00075457
// NAME: proto-pdb:default.pdb
void CameraManager::SetDefaultCam(const SwampString& s)
{
    _defaultCamName = BeepLib::MakeLower(s);
}

// FUNCTION: USA 0x000753BD
// PROTOTYPE: PREVIEW 0x00461463 identical
MuseumUpperDeckCam::MuseumUpperDeckCam()
{
    // !FAKE: c2 block layout; pointer local; the name temporary is destroyed before the copy (match_one 74.19 -> 100)
    Locator* p = g_locatorManager->Find("locator_center");
    _center = p->GetLocation();
}

// FUNCTION: USA 0x0007548C
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: relink .rdata digest FAIL (3 differing byte offsets) with this row alone, pin_rows
// clear (9.2.2 T7.c3 precheck); earlier wall: vtable slot 0 is fold 0x000223AC (T19.c1, C0039)
MuseumUpperDeckRegionMain::MuseumUpperDeckRegionMain(SwampSceneNode* node) : SwampScript(node)
{
    // !FAKE: provenance; stand-in local; the PDB proc records no local for the new camera (no before/after recorded)
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    MuseumUpperDeckCam* p = new("museum\\Museum.cpp", 149) MuseumUpperDeckCam;
    p->SetName("UPPERDECKCAM");
    g_CameraManager->AddCamera(p->GetName(), p);
    g_swamp->_scene->AddNode(p, 0);
    _cameraOn = false;
}
#endif

// FUNCTION: USA 0x0007552A
// NAME: proto-pdb:default.pdb
void MuseumUpperDeckRegionMain::LeavingRegion(SwampSceneNode* node)
{
    // !FAKE: provenance; cast; Vince derives from SwampSceneNode (Critter, GatorNode), bases not declared here
    // Stands in for: if (node == pManager->GetVince()) {
    if (node == (SwampSceneNode*)pManager->GetVince()) {
        VinceCam* vincecam = (VinceCam*)g_CameraManager->Find("VINCECAM");
        vincecam->CopyCamera(g_CameraManager->Find(g_CameraManager->GetCurCamName()));
        g_CameraManager->SetCurCam(_oldCamName, 1.5f);
        UnRegisterFrameTick();
        g_CameraManager->SetDefaultCam("VINCECAM");
        _cameraOn = false;
    }
}

// FUNCTION: USA 0x000755D8
// NAME: proto-pdb:default.pdb
void MuseumUpperDeckRegionMain::FrameTick()
{
    if (!_cameraOn && pManager->GetVince()->IsOnFloor()) {
        _oldCamName = g_CameraManager->GetCurCamName();
        g_CameraManager->SetCurCam("UPPERDECKCAM", 1.5f);
        g_CameraManager->SetDefaultCam("UPPERDECKCAM");
        _cameraOn = true;
        // !FAKE: c2 code order; stand-in local; no PDB local here, the found critter is kept past the name temporary's dtor (probe without it: two Find calls)
        Critter* v0 = pManager->Find("dinoboss");
        if (v0)
            v0->GetScript()->Message(this, 0x14, 0);
    }
}

// FUNCTION: USA 0x000756B3
// NAME: proto-pdb:default.pdb
void MuseumUpperDeckRegionMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_VINCEDIED:
        if (_cameraOn) {
            UnRegisterFrameTick();
            VinceCam* vincecam = (VinceCam*)g_CameraManager->Find("VINCECAM");
            vincecam->CopyCamera(g_CameraManager->Find(g_CameraManager->GetCurCamName()));
            g_CameraManager->SetDefaultCam("VINCECAM");
            g_CameraManager->SetCurCam(_oldCamName, 0.0f);
            _cameraOn = false;
        }
        break;
    }
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x0007575E
// PROTOTYPE: PREVIEW 0x00461804 identical
SwampScript* MuseumUpperDeckRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("museum\\Museum.cpp", 128) MuseumUpperDeckRegionMain(node);
}

// FUNCTION: USA 0x0007511E
// PROTOTYPE: PREVIEW 0x004611B5 ambiguous
SwampScript* MuseumStartBattleRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("museum\\Museum.cpp", 22) MuseumStartBattleRegionMain(node);
}

// FUNCTION: USA 0x0007586A
// PROTOTYPE: PREVIEW 0x00461910 identical
SwampScript* MuseumRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\museum\\Museum.h", 16) MuseumRegionMain(node);
}

// FUNCTION: USA 0x00075891
MuseumRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("MuseumRegionMain", creationFunc);
}

// FUNCTION: USA 0x000758CD
MuseumStartBattleRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("MuseumStartBattleRegionMain", creationFunc);
}

// FUNCTION: USA 0x00075909
MuseumUpperDeckRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("MuseumUpperDeckRegionMain", creationFunc);
}
