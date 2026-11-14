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

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }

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
    const SwampString& GetCurCamName() const { return _curCamName; }

    char field_0[0xC];                 // 0x00
    SwampString _curCamName;           // 0x0C
    char field_28[0x74 - 0x28];        // 0x28
};
DECOMP_SIZE_ASSERT(CameraManager, 0x74);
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

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

// Retail layout: the second PDB record (ti 0x1408d, size 0x64).
class LevelScript : public SwampScript { // NAME: proto-pdb:default.pdb

    char field_4C[0x64 - 0x4C];        // 0x4C (_isZone .. _progressHints; not reached)
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_VINCEDIED = 0x2
};

// Retail layout: the second PDB record (ti 0x14100, size 0x50), base SwampScript.
class MuseumStartBattleRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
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
    Critter* GetDeckPiece(float angle);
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
    virtual void LeavingRegion(SwampSceneNode* node);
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
