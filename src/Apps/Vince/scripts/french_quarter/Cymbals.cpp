// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
class SwampScript;
struct AABox;      // NAME: proto-pdb:default.pdb
struct Quaternion; // NAME: proto-pdb:default.pdb

struct Vector3 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

class Matrix; // NAME: proto-pdb:default.pdb
class ModelResource; // NAME: proto-pdb:default.pdb
template <class T> class ResourceHandle;
float FastReciprocalSquareRoot(float); // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3& pos);             // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20
    SwampScript* GetScript() const;

    int _Type;                         // 0x04
    SwampString _Name;                 // 0x08
};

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

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    virtual void Load(const BeepTDF&);                             // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40
    virtual void ReturnToHome();                                   // vtable+0x44
    bool IsOnFloor() const { return _OnFloor; }

    char field_24[0x250 - 0x24];       // 0x24 (not reached)
    bool _OnFloor;                     // 0x250
};

class RegionManager { // NAME: proto-pdb:default.pdb
public:
    void CheckForRegionCrossings(SwampSceneNode* node, const Vector3& start, const Vector3& end, bool testEndOnly) const;
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    RegionManager& GetRegionManager() const { return *_regionManager; }

    char field_0[0x30];                // 0x00 (not reached)
    RegionManager* _regionManager;     // 0x30
};
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class CarriedObject : public Critter { // NAME: proto-pdb:default.pdb
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_254[0x300 - 0x254];     // 0x254 (not reached)
    CarriedObject* _carriedObject;     // 0x300 (proto 0x2F0)
    char field_304[0x3DC - 0x304];     // 0x304 (not reached)
    SwampString _critterToActivate;    // 0x3DC proto 0x3C8
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }
    Critter* Find(const SwampString& s);

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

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

    SwampString _name;                 // 0x04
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
    Critter* GetCritter() { return (Critter*)_node; }

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class CarriedObjectMain : public CritterMain {
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_PICKUP = 0x14,
        MESSAGE_DROP = 0x15,
        MESSAGE_USE = 0x16,
        MESSAGE_CANCELUSE = 0x17,
        MESSAGE_OBJECTSPECIFIC = 0x18
    };
    virtual void FrameTick();
    virtual void Message(SwampScript* source, int message, void* data);

    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class CymbalsMain : public CarriedObjectMain {
public:
    CymbalsMain(SwampSceneNode* node);
    virtual bool TestActivate() const;
    virtual void Activate();
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void FrameTick();
    virtual void AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(CymbalsMain, 0xF8);

class NocymbaldropRegionMain : public SwampScript {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    NocymbaldropRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(NocymbaldropRegionMain, 0x4C);

// FUNCTION: USA 0x0007DD43
SwampScript* NocymbaldropRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("docks\\Cymbals.cpp", 167) NocymbaldropRegionMain(node);
}

// FUNCTION: USA 0x0007DD6A
// NAME: proto-pdb:default.pdb
void CymbalsMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_DROP: {
        CarriedObjectMain::Message(source, MESSAGE_DROP, data);
        // !FAKE: c2 register allocation; neutral stand-in local (no PDB local); retail loads _node once into esi for all three uses
        // Stands in for: g_swamp->GetRegionManager().CheckForRegionCrossings(_node, _node->GetWorldPosition(), _node->GetWorldPosition(), true)
        SwampSceneNode* v1 = _node;
        g_swamp->GetRegionManager().CheckForRegionCrossings(v1, v1->GetWorldPosition(), v1->GetWorldPosition(), true);
        break;
    }
    case MESSAGE_USE: {
        // !FAKE: c2 frame layout; neutral stand-in local (no PDB local); retail passes the address of a byte in a dead argument home ([ebp+0xf])
        bool v0;
        CarriedObjectMain::Message(this, MESSAGE_USE, &v0);
        // !FAKE: c2 register allocation; neutral stand-in local (no PDB local); retail computes the name address into esi first
        // Stands in for: *(bool*)data = (pManager->GetVince()->_critterToActivate.compare(_node->_Name) == 0) & v0
        const SwampString& v2 = _node->_Name;
        *(bool*)data = (pManager->GetVince()->_critterToActivate.compare(v2) == 0) & v0;
        break;
    }
    case MESSAGE_CANCELUSE: {
        // !FAKE: c2 register allocation; neutral stand-in local (no PDB local); retail computes the name address before pManager
        // Stands in for: if (pManager->GetVince()->_critterToActivate.compare(_node->_Name) != 0) break;
        const SwampString& v2 = _node->_Name;
        if (pManager->GetVince()->_critterToActivate.compare(v2) != 0)
            break;
    }
    default:
        CarriedObjectMain::Message(source, message, data);
    }
}

// FUNCTION: USA 0x0007E02E
// NAME: proto-pdb:default.pdb
void NocymbaldropRegionMain::EnteringRegion(SwampSceneNode* node)
{
    if (node->_Name == "cymbals") {
        // !FAKE: c1xx front end; dummy local; the Find key string dies before the vcall only with it (probe va_dis obj: +0x19 differs without, no difference with)
        Locator* p = g_locatorManager->Find("locator_noCymbalDrop");
        node->SetWorldPosition(p->GetLocation());
    }
}

// FUNCTION: USA 0x0007E22A
// PROTOTYPE: PREVIEW 0x0046A134 identical
SwampScript* CymbalsMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("docks\\Cymbals.cpp", 29) CymbalsMain(node);
}

// FUNCTION: USA 0x0007DE31
// PROTOTYPE: PREVIEW 0x00469DAB identical
// NAME: proto-pdb:default.pdb
void CymbalsMain::Activate()
{
    Vince* vince = pManager->GetVince();
    // VC 7.1 <string> inline std::operator==(const basic_string&, const E*) (SwampString.h): retail binds the name's
    // address before pushing the literal; `compare` on the member gives 83.13 / 93.33 (6.4 T10.c2)
    if (vince->GetScript()->_name == "vincemain")
        vince->GetScript()->Message(this, 0x19, 0); // VinceMain::MESSAGE_USEOBJECT
}

// 7.1 T10.c2: re-test unchanged (94.35, first diff +0x7 push esi vs retail push edi); early-return form and --control
// "/O1 /Oy /Ob1" unchanged: retail saves esi inside the if block only (same class as VinceGatekeeperJam::SetState)
// FUNCTION: USA 0x0007DE6D
#ifdef NON_MATCHING
// best: match_one objdiff 94.35, bytes mismatch +0x7 (6.5 T11.c5; 7.1 T10.c2 re-test same); wall: codegen class (register save placement), retail saves esi only inside the if block (_node CSE'd through eax, then mov esi, eax), ours keeps _node in esi from the floor check and saves it in the prologue; rest byte-equal in probe; forms tried: _node args, a block-local critter, ==true/==false, nested ifs, a bool for the check (unchanged); `!v0 && IsOnFloor()` moves the save into the block but tests in the wrong order
// NAME: proto-pdb:default.pdb
void CymbalsMain::FrameTick()
{
    // !FAKE: c2 code order; stand-in local; no PDB local, the floor flag is read before the base FrameTick (no before/after recorded)
    bool v0 = GetCritter()->IsOnFloor();
    CarriedObjectMain::FrameTick();
    if (GetCritter()->IsOnFloor() && !v0) {
        g_swamp->GetRegionManager().CheckForRegionCrossings(GetCritter(), GetCritter()->GetWorldPosition(), GetCritter()->GetWorldPosition(), true);
        // !FAKE: c2 code order; stand-in local; no PDB local, the doors critter outlives the name temporary (no before/after recorded)
        Critter* v1 = pManager->Find("bigPigExitDoors");
        // !FAKE: inliner; hand form of retail's inlined Vector3 difference and Length (C0191); no PDB-recorded operator- (no before/after recorded)
        // Stands in for: if ((v1->GetWorldPosition() - GetCritter()->GetWorldPosition()).Length() < 1.8f)
        const Vector3* p0 = &GetCritter()->GetWorldPosition();
        const Vector3* p1 = &v1->GetWorldPosition();
        float dx = p1->x - p0->x;
        float dy = p1->y - p0->y;
        float dz = p1->z - p0->z;
        float l = dx * dx + dy * dy + dz * dz;
        if (FastReciprocalSquareRoot(l) * l < 1.8f)
            GetCritter()->ReturnToHome();
    }
}
#endif

// FUNCTION: USA 0x0007DF60
// NAME: proto-pdb:default.pdb
bool CymbalsMain::TestActivate() const
{
    if (pManager->GetVince()->_carriedObject == _node) {
        Critter* v0 = pManager->Find("bigpig");
        if (v0) {
            // !FAKE: c2 frame layout; neutral stand-in local (no PDB local); retail passes the address of a byte frame slot ([ebp-1])
            bool v1;
            v0->GetScript()->Message((SwampScript*)this, 0x14, &v1); // BigPigMain::MESSAGE_QUERYSLEEPING
            if (v1)
                return true;
        }
    }
    return false;
}

// FUNCTION: USA 0x0007DFD0
// NAME: proto-pdb:default.pdb
void CymbalsMain::AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone)
{
    if (name.compare("beepattackcymbal") == 0) {
        // !FAKE: c2 code order; neutral stand-in local; the Find key string dies before GetScript (no PDB local)
        Critter* v0 = pManager->Find("bigpig");
        v0->GetScript()->Message(this, 0x15, 0); // BigPigMain::MESSAGE_CYMBALCRASH
    }
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

class Cymbals {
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

// FUNCTION: USA 0x0007E251
Cymbals::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Cymbals", creationFunc);
}

// FUNCTION: USA 0x0007E28D
CymbalsMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CymbalsMain", creationFunc);
}

// FUNCTION: USA 0x0007E2C9
NocymbaldropRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("NocymbaldropRegionMain", creationFunc);
}
