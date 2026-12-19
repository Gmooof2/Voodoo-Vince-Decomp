#include "../../../../include/decomp.h"
namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* _Ptr);
    basic_string(const basic_string& _Right);
    ~basic_string() { _Tidy(true); }
    int compare(const E* _Ptr) const;

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _pad00[0x1C];
};
template <class T, class A> class deque {
public:
    deque() : _Map(0), _Mapsize(0), _Myoff(0), _Mysize(0) {}
    ~deque() { _Tidy(); }
    unsigned int size() const { return _Mysize; }

protected:
    void _Tidy();

private:
    char _Alval;                       // 0x00
    T** _Map;                          // 0x04
    unsigned int _Mapsize;             // 0x08
    unsigned int _Myoff;               // 0x0C
    unsigned int _Mysize;              // 0x10
};
template <class E, class T, class A>
basic_string<E, T, A> operator+(const basic_string<E, T, A>& _Left, const E* _Right);
template <class E, class T, class A>
inline bool operator==(const basic_string<E, T, A>& _Left, const E* _Right)
{
    return _Left.compare(_Right) == 0;
}
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;
const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    int GetIntRecord(const SwampString&, int) const;
    bool GetBoolRecord(const SwampString&, bool) const;
};
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
struct Quaternion { // NAME: proto-pdb:default.pdb
    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
struct Vector4 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};
struct Matrix { // NAME: proto-pdb:default.pdb
    void Multiply(const Matrix&, Matrix&) const;

    Vector4 row[4];                    // 0x00
};
DECOMP_SIZE_ASSERT(Matrix, 0x40);
struct AABox;                // NAME: proto-pdb:default.pdb
class SwampScript;           // NAME: proto-pdb:default.pdb

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { _RefCount++; }
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    float GetLength() const { return _length; }

    char field_24[0x2C - 0x24];        // 0x24 (_anim, _myAnim; not reached)
    float _length;                     // 0x2C
    int _triggers;                     // 0x30
};
DECOMP_SIZE_ASSERT(AnimationResource, 0x34);

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle& operator=(const ResourceHandle& h);
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    T& operator()() { return *_Resource; }
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }

    T* _Resource;                      // 0x00
};

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
    void SetAnimationTime(float time) { _time = time; }
    float GetAnimationLength() const { return _anim._Resource->_length; }

    ResourceHandle<AnimationResource> _anim; // 0x24
    char field_28[0x38 - 0x28];        // 0x28 (_owner .. _lightEnabled; not reached)
    float _time;                       // 0x38
};

template <class T> class SwampShuffleQueue { // NAME: proto-pdb:default.pdb
public:
    void PushBack(T);
    T Fetch();
    unsigned int Size() const { return _queue.size(); }
    void Shuffle();

    std::deque<T, std::allocator<T> > _queue; // 0x00
};

class MultiAnimation { // NAME: proto-pdb:default.pdb
public:
    void Add(ResourceHandle<AnimationResource> anim);
    ResourceHandle<AnimationResource> FetchAnim() { return _animQueue.Fetch(); }

    SwampShuffleQueue<ResourceHandle<AnimationResource> > _animQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiAnimation, 0x14);

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        Invalid = 0x1,
        DontDraw = 0x2
    };
    void SetOption(unsigned int option, bool value, bool recursive);
    bool GetOption(unsigned int option) const { return (_RenderingOptions & option) != 0; }
    bool IsVisible() const { return !GetOption(DontDraw); }
    void SetVisible(bool visible, bool recursive);
    SwampScript* GetScript() const;
    const Quaternion& SetFacing(const Vector3&);
    const Vector3& SetLocation(const Vector3&);
    void RemoveNodeFromScene();
    void AddChild(SwampSceneNode*);
    void SetScript(const SwampString&);
    unsigned int GetZone() const;
    const SwampString& GetName() const { return _Name; }
    virtual ~SwampSceneNode();                                   // vtable+0x00
    virtual const AABox& GetBounds() const;                      // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                    // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                 // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);               // vtable+0x10

    char field_4[0x8 - 0x4];           // 0x04 (not reached)
    SwampString _Name;                 // 0x08
    char field_24[0x88 - 0x24];        // 0x24 (not reached)
    unsigned int _RenderingOptions;    // 0x88
    char field_8C[0xA4 - 0x8C];        // 0x8C (not reached)
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class FireFlyNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetDeleteWhenDone(bool b) { _deleteWhenDone = b; }

    char field_A4[0xCE - 0xA4];        // 0xA4 (not reached)
    bool _deleteWhenDone;              // 0xCE
    char field_CF[0xE8 - 0xCF];        // 0xCF (not reached)
};
DECOMP_SIZE_ASSERT(FireFlyNode, 0xE8);

class SwampParticleManager { // NAME: proto-pdb:default.pdb
public:
    FireFlyNode* Add(const SwampString&, const SwampString&, unsigned int, bool);
};
extern SwampParticleManager* g_particleManager; // NAME: proto-pdb:default.pdb

class Locator { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetLocation() const { return _pos; }
    const Vector3& GetBasisVector(int i) const { return _basis[i]; }

    Vector3 _pos;                      // 0x00
    char field_C[0x1C - 0xC];          // 0x0C (_rot; not reached)
    Vector3 _basis[3];                 // 0x1C
    char field_40[0x48 - 0x40];        // 0x40 (_zone, _script; not reached)
};
DECOMP_SIZE_ASSERT(Locator, 0x48);

class LocatorManager { // NAME: proto-pdb:default.pdb
public:
    Locator* Find(const SwampString&) const;
};
extern LocatorManager* g_locatorManager; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
};

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    ResourceHandle<AnimationControl> TransitionAnimation(ResourceHandle<AnimationResource>, float, bool, bool);
    ResourceHandle<AnimationControl>& StartSecondaryAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    void OverrideTexture(const SwampString&, const SwampString&);
    void SetAnimSpeed(float);
    Matrix GetBoneOrientation(const SwampString&) const;
    virtual void Render(const Matrix&) const;

    char field_A4[0x200 - 0xA4];      // 0xA4 (not reached)
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    virtual void Load(const BeepTDF&);
    ResourceHandle<AnimationResource> GetDefaultIdleAnim() const;

    float _MaxSpeed;                   // 0x200
    float _CurSpeed;                   // 0x204
    char field_208[0x2C8 - 0x208];     // 0x208 (not reached)
};
DECOMP_SIZE_ASSERT(Critter, 0x2C8);

class CarriedObject; // NAME: proto-pdb:default.pdb

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    void EnableInput() { _inputEnabled = true; }
    CarriedObject* GetCarriedObject() const { return _carriedObject; }
    void DropObjectNow(bool);
    void PlayHint(const SwampString&, const SwampString&);

    char field_2C8[0x2F5 - 0x2C8];     // 0x2C8 (not reached)
    bool _inputEnabled;                // 0x2F5 (proto 0x2E5)
    char field_2F6[0x300 - 0x2F6];     // 0x2F6 (not reached)
    CarriedObject* _carriedObject;     // 0x300 (proto 0x2F0)
};

class CarriedObject : public Critter { // NAME: proto-pdb:default.pdb
public:
    CarriedObject();
    char field_2C8[0x2E4 - 0x2C8];     // 0x2C8 (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObject, 0x2E4);

class SquareObject : public CarriedObject { // NAME: proto-pdb:default.pdb
public:
    virtual void Load(const BeepTDF& tdf);
};
DECOMP_SIZE_ASSERT(SquareObject, 0x2E4);

class Beret : public Critter { // NAME: proto-pdb:default.pdb
public:
    Beret();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    virtual void Load(const BeepTDF& tdf);
    virtual void Render(const Matrix& m) const;
    void SetVisible(bool);
private:
    static SwampSceneNode* creationFunc();

    // retail creationFunc pushes size 0x2D8 (prototype PDB 0x2C8): opaque tail, not reached
    char field_2C8[0x2D8 - 0x2C8];     // 0x2C8 (not reached)
};
DECOMP_SIZE_ASSERT(Beret, 0x2D8); // was 0x2C8 (prototype PDB size)

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class Level { // NAME: proto-pdb:default.pdb
public:
    SwampScript* GetScript() { return _script; }

    char field_0[0xC];                 // 0x00 (not reached)
    SwampScript* _script;              // 0x0C
};

class LevelLoader { // NAME: proto-pdb:default.pdb
public:
    static LevelLoader& Instance();
    Level* GetCurLevel() { return _curLevel; }

    char field_0[0x4];                 // 0x00 (not reached)
    Level* _curLevel;                  // 0x04
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString&);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    AnimationManager& GetAnimationManager() const { return *_animationManager; }

    char field_0[0x18];                        // 0x00 (not reached)
    AnimationManager* _animationManager;       // 0x18
    char field_1C[0x68 - 0x1C];                // 0x1C (not reached)
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class AnimCam { // NAME: proto-pdb:default.pdb
public:
    static void Return(float);
};

class SwampScript { // NAME: proto-pdb:default.pdb
public:
    enum CollisionType { // NAME: proto-pdb:default.pdb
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
    void RegisterTimerEvent(unsigned int, float, bool);
    void RemoveTimerEvents();
protected:
    SwampScript(SwampSceneNode* node);
public:

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual void Message(SwampScript*, int, void*);
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual void Load(const BeepTDF&);
    virtual SwampString Save();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C
    Critter* GetCritter() { return (Critter*)_node; }

    int _state;                       // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class CarriedObjectMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_PICKUP = 0x14,
        MESSAGE_DROP = 0x15,
        MESSAGE_USE = 0x16,
        MESSAGE_CANCELUSE = 0x17,
        MESSAGE_OBJECTSPECIFIC = 0x18
    };
    virtual void Message(SwampScript* source, int message, void* data);

    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class LevelScript : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual bool DoProgressHint(int level, const SwampString& name); // vtable+0x64

    char field_4C[0x64 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class TheSquareRegionMain : public LevelScript { // NAME: proto-pdb:default.pdb
public:
    virtual bool DoProgressHint(int level, const SwampString& name);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

// FUNCTION: USA 0x00073700
// NAME: proto-pdb:default.pdb
bool TheSquareRegionMain::DoProgressHint(int level, const SwampString& name)
{
    // a switch, not an if range test: case-level temporaries get their own slots (frame 0x3c, as bakeryMain's row)
    switch (level) {
    case 0:
    case 1:
    case 2: {
        int touched = 0;
        // !FAKE: c2 schedule; stand-in local (the PDB records none); retail destroys the "clockplatform" temp before GetScript, keeping Find's result in edi
        // Stands in for: pManager->Find("clockplatform")->GetScript()->Message(this, 0x16, &touched);
        Critter* clock = pManager->Find("clockplatform");
        clock->GetScript()->Message(this, 0x16, &touched);
        if (!touched) {
            pManager->GetVince()->PlayHint(name, "");
            if (level == 2)
                return false;
        }
    }
    }
    return true;
}

class MasqueradeMaskMain : public CarriedObjectMain { // NAME: proto-pdb:default.pdb
public:
    MasqueradeMaskMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(MasqueradeMaskMain, 0xF8);

class MoneyMain : public CarriedObjectMain { // NAME: proto-pdb:default.pdb
public:
    MoneyMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(MoneyMain, 0xF8);

class DialogueRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    SwampString _onscreenText;         // 0x4C
    SwampString _dialogueFilename;     // 0x68
    SwampString _camName;              // 0x84
    bool _hintDone;                    // 0xA0
};
DECOMP_SIZE_ASSERT(DialogueRegionMain, 0xA4);

class StoreDialogueRegionMain : public DialogueRegionMain { // NAME: proto-pdb:default.pdb
public:
    virtual void LeavingRegion(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(StoreDialogueRegionMain, 0xA4);

class DialogueJazzRegionMain : public StoreDialogueRegionMain { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    DialogueJazzRegionMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DialogueJazzRegionMain, 0xA4);

class DialoguePawnRegionMain : public StoreDialogueRegionMain { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    DialoguePawnRegionMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DialoguePawnRegionMain, 0xA4);

class DialogueCostumeRegionMain : public StoreDialogueRegionMain { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    DialogueCostumeRegionMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DialogueCostumeRegionMain, 0xA4);

class DialogueBurlesqueRegionMain : public StoreDialogueRegionMain { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    DialogueBurlesqueRegionMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DialogueBurlesqueRegionMain, 0xA4);

class DialogueMovieRegionMain : public StoreDialogueRegionMain { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    DialogueMovieRegionMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DialogueMovieRegionMain, 0xA4);

class Horn : public SquareObject { // NAME: proto-pdb:default.pdb
public:
    bool GetIsJazzCat() const { return _isJazzCat; }

    // retail SquareObject is 0x2F4 (prototype PDB 0x2E4): opaque tail, not reached
    char field_2E4[0x2F4 - 0x2E4];     // 0x2E4 (not reached)
    bool _isJazzCat;                   // 0x2F4 (proto 0x2E4)
};

class HornMain : public CarriedObjectMain { // NAME: proto-pdb:default.pdb
public:
    HornMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    Horn* GetHorn() { return (Horn*)_node; }
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(HornMain, 0xF8);

class PopcornMain : public CarriedObjectMain { // NAME: proto-pdb:default.pdb
public:
    PopcornMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(PopcornMain, 0xF8);

class MuseumGateMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_OPEN = 0x14,
        MESSAGE_QUERY_OPEN = 0x15
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_CLOSED = 0,
        STATE_OPEN = 1
    };
    MuseumGateMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    static SwampScript* creationFunc(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();
    virtual void SetState(int state);
    Critter* GetGate() { return (Critter*)_node; }

    ResourceHandle<AnimationResource> _animOpening; // 0xBC
    ResourceHandle<AnimationResource> _animClosing; // 0xC0
    ResourceHandle<AnimationResource> _animClosed;  // 0xC4
};
DECOMP_SIZE_ASSERT(MuseumGateMain, 0xC8);

class VincePlayHorn : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_ENDHORN = 0x14
    };
    VincePlayHorn(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    virtual void Message(SwampScript* source, int message, void* data);
    Vince* GetVince() { return (Vince*)_node; }
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VincePlayHorn, 0x4C);

class ClockPlatformMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_SHOWTIME = 0x14,
        MESSAGE_HIDETIME = 0x15,
        MESSAGE_QUERY_TOUCHED_ONCE = 0x16
    };
};

// FUNCTION: USA 0x000743A5
// PROTOTYPE: PREVIEW 0x004604B1 identical
// NAME: proto-pdb:default.pdb
// retail ??1 has no vptr store: the class declares no dtor (C0029)
class SkeletonJazzGuyMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_IDLE2 = 0
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0,
        STATE_GIVEHINT = 1,
        STATE_YOUSTINK = 2,
        STATE_IDLE2 = 3
    };
    SkeletonJazzGuyMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    virtual void SoundFinished(const SwampString& name);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
private:
    virtual void SetState(int state);
    static SwampScript* creationFunc(SwampSceneNode* node);

    bool _playedStink;                // 0xBC
    bool _playedNoOpen;                // 0xBD
    ResourceHandle<AnimationResource> _animIdle2; // 0xC0
    MultiAnimation _animsNoHorn;       // 0xC4
    MultiAnimation _animsBadPlaying;   // 0xD8
};
DECOMP_SIZE_ASSERT(SkeletonJazzGuyMain, 0xEC);

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1SkeletonJazzGuyMain@@UAE@XZ here (its ??_G and
// ctor, not matched yet); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_SkeletonJazzGuyMain_dtor(SkeletonJazzGuyMain* p)
{
    p->SkeletonJazzGuyMain::~SkeletonJazzGuyMain();
}

// ??_GDialogueRegionMain 0x000716AB, ??_GVinceKickedOut 0x00073E24, ??_GSkeletonJazzGuyMain 0x00074389 unmatched,
// no draft (5.3 T6.c13): companion wall: a virtual ??_G is emitted only with its class vtable, i.e. the ctor; ??0 of
// DialogueRegionMain (0x001220E8), VinceKickedOut (0x00073D67), SkeletonJazzGuyMain (0x00074151) are not passing rows.
// Lift: match the ctor. ??_GZombieCryptMain 0x00073BE0 unmatched; fold-name wall: this unit emits the fold as
// ??_GStoreDoorMain (with the ctor 0x00073AF7, matched 7.3 T20.c11): match_one bytes match, objdiff None (row named
// ZombieCryptMain); ??_GZombieCryptMain `not defined in theSquare.obj`. Lift: rename the row to ??_GStoreDoorMain.
// 9.2.2 T5.c1: ??0VinceKickedOut now matched, but ??_GVinceKickedOut (0x26 B) calls the deque<string> _Tidy pin
// 0x0002600C, tagged site-corr (pin_rows i10 at the gate, C0571): screened out, no attempt. ??_GDialogueRegionMain:
// ctor matched in DialogueRegion.obj only; match_one `not defined in theSquare.obj` (fold-name wall).

// FUNCTION: USA 0x00073BE0
// NAME: proto-pdb:default.pdb
// ??_GStoreDoorMain (fold-alias pin, symbols_pin.txt); emitted with the vtable of the matched ctor 0x00073AF7
class StoreDoorMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_CLOSED = 0,
        STATE_OPEN = 1
    };
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_QUERY_OPEN = 0x14
    };
    StoreDoorMain(SwampSceneNode* node);
    virtual void SetState(int state);
    virtual void Message(SwampScript* source, int message, void* data);
    Critter* GetDoor() { return (Critter*)_node; }

    ResourceHandle<AnimationResource> _animClosed; // 0xBC
    ResourceHandle<AnimationResource> _animOpen;   // 0xC0
};
DECOMP_SIZE_ASSERT(StoreDoorMain, 0xC4);

class BeretMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_CHECKHAIR = 0x14
    };
    BeretMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    void CheckHair();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(BeretMain, 0xBC);

class VinceKickedOut : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_SPECIAL_COSTUME = 0x14
    };
    enum State { // NAME: proto-pdb:default.pdb
        STATE_LEAVING = 0,
        STATE_TALKING = 1
    };
    VinceKickedOut(SwampSceneNode* node);
    virtual void AnimationFinished();
    virtual void Message(SwampScript* source, int message, void* data);
    Vince* GetVince() { return (Vince*)_node; }

    bool _playSpecialCostumeBall;      // 0x4C
    State _state;                      // 0x50
    SwampShuffleQueue<SwampString> _animNames; // 0x54
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceKickedOut, 0x68);

class CostumeBallRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CostumeBallRegionMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_ENDSUCCESS = 0,
        TIMER_ENDFAILURE = 1
    };
    virtual void TimerEvent(unsigned int timerId);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(CostumeBallRegionMain, 0x4C);

class PawnShopRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    PawnShopRegionMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_ENDSUCCESS = 0,
        TIMER_ENDFAILURE = 1
    };
    virtual void TimerEvent(unsigned int timerId);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(PawnShopRegionMain, 0x4C);

// row-end pin 5.4 T26.c1
// FUNCTION: USA 0x000714CE
// PROTOTYPE: PREVIEW 0x0045D650 identical
// NAME: proto-pdb:default.pdb
SwampScript* MasqueradeMaskMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 48) MasqueradeMaskMain(node);
}

// FUNCTION: USA 0x0007158F
// PROTOTYPE: PREVIEW 0x0045D711 identical
// NAME: proto-pdb:default.pdb
SwampScript* MoneyMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 95) MoneyMain(node);
}

// FUNCTION: USA 0x00071769
// PROTOTYPE: PREVIEW 0x0045D8A4 identical
// NAME: proto-pdb:default.pdb
SwampScript* DialogueJazzRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 504) DialogueJazzRegionMain(node);
}

// FUNCTION: USA 0x00071793
// PROTOTYPE: PREVIEW 0x0045D8CE identical
// NAME: proto-pdb:default.pdb
SwampScript* DialoguePawnRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 505) DialoguePawnRegionMain(node);
}

// FUNCTION: USA 0x000717BD
// PROTOTYPE: PREVIEW 0x0045D8F8 identical
// NAME: proto-pdb:default.pdb
SwampScript* DialogueCostumeRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 506) DialogueCostumeRegionMain(node);
}

// FUNCTION: USA 0x000717E7
// PROTOTYPE: PREVIEW 0x0045D922 identical
// NAME: proto-pdb:default.pdb
SwampScript* DialogueBurlesqueRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 507) DialogueBurlesqueRegionMain(node);
}

// FUNCTION: USA 0x00071BC7
// NAME: proto-pdb:default.pdb
void HornMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_PICKUP:
        if (GetHorn()->GetIsJazzCat()) {
            Beret* beret = (Beret*)pManager->Find("Beret");
            beret->RemoveNodeFromScene();
            pManager->GetVince()->AddChild(beret);
            beret->SetVisible(true);
            beret->SetLocation(Vector3(0.0f, 0.0f, 0.0f));
            beret->SetVisible(true);
        }
        GetHorn()->StartAnimation(ResourceHandle<AnimationResource>(), false, false);
        CarriedObjectMain::Message(source, message, data);
        break;
    case MESSAGE_DROP:
        if (GetHorn()->GetIsJazzCat()) {
            Beret* beret = (Beret*)pManager->Find("Beret");
            beret->SetVisible(false);
        }
        CarriedObjectMain::Message(source, message, data);
        break;
    case MESSAGE_CANCELUSE:
        break;
    default:
        CarriedObjectMain::Message(source, message, data);
        break;
    }
}

// FUNCTION: USA 0x000739B9
// PROTOTYPE: PREVIEW 0x0045FAF7 identical
// NAME: proto-pdb:default.pdb
SwampScript* HornMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 76) HornMain(node);
}

// FUNCTION: USA 0x000739E0
// PROTOTYPE: PREVIEW 0x0045FB1E identical
// NAME: proto-pdb:default.pdb
SwampScript* PopcornMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 113) PopcornMain(node);
}

// row-end pin 5.4 T26.c1
// FUNCTION: USA 0x00073A07
// PROTOTYPE: PREVIEW 0x0045FB45 identical
// NAME: proto-pdb:default.pdb
SwampScript* MuseumGateMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 129) MuseumGateMain(node);
}

// FUNCTION: USA 0x00073AD0
// PROTOTYPE: PREVIEW 0x0045FC0E identical
// NAME: proto-pdb:default.pdb
SwampScript* VincePlayHorn::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("theSquare\\theSquare.cpp", 408) VincePlayHorn(node);
}

// FUNCTION: USA 0x000720CF
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (T20.c11); slot 0 ??_GVincePlayHorn fold 0x00025012 pinned since 7.4 T16 (K18)
// need: pin ?AnimationFinished@VincePlayHorn at boundary_00071473 (vtable 0x001DC398 slot +18; PDB override; 7.4 T19.c10 screen, not prechecked)
VincePlayHorn::VincePlayHorn(SwampSceneNode* node) : SwampScript(node)
{
    GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_playhorn"), true, false);
}
#endif

// FUNCTION: USA 0x00073AF7
// NAME: proto-pdb:default.pdb
StoreDoorMain::StoreDoorMain(SwampSceneNode* node) : CritterMain(node)
{
    SwampString doorname = GetDoor()->GetName();
    _animOpen = g_swamp->GetAnimationManager().Load(doorname + "_open");
    _animClosed = g_swamp->GetAnimationManager().Load(doorname + "_close");
    SetState(STATE_CLOSED);
}

// row-end pin 5.4 T26.c1
// FUNCTION: USA 0x00074455
// PROTOTYPE: PREVIEW 0x00460567 identical
// NAME: proto-pdb:default.pdb
SwampScript* SkeletonJazzGuyMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 155) SkeletonJazzGuyMain(node);
}

// FUNCTION: USA 0x00071282
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyMain::TimerEvent(unsigned int timerId)
{
    if (timerId == TIMER_IDLE2)
        SetState(STATE_IDLE2);
}

// FUNCTION: USA 0x00071401
// NAME: proto-pdb:default.pdb
void MuseumGateMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_OPEN:
        SetState(STATE_OPEN);
        break;
    case MESSAGE_QUERY_OPEN:
        *(bool*)data = _state == STATE_OPEN;
        break;
    }
}

// FUNCTION: USA 0x00071426
// PROTOTYPE: PREVIEW 0x0045D5A8 identical
// NAME: proto-pdb:default.pdb
void MuseumGateMain::SetState(int state)
{
    _state = state;
    switch (state) {
    case STATE_OPEN:
        GetGate()->StartAnimation(_animOpening, false, false);
        GetGate()->SetAnimSpeed(0.1f);
        break;
    case STATE_CLOSED:
        GetGate()->StartAnimation(_animClosed, false, false);
        break;
    }
}

// FUNCTION: USA 0x00071482
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyMain::AnimationFinished()
{
    switch (_state) {
    case STATE_GIVEHINT:
    case STATE_YOUSTINK:
        AnimCam::Return(1.0f);
        SetState(STATE_IDLE);
        break;
    case STATE_IDLE2:
        SetState(STATE_IDLE);
        break;
    }
}

// FUNCTION: USA 0x000714AF
// NAME: proto-pdb:default.pdb
void StoreDoorMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_QUERY_OPEN:
        *(bool*)data = _state == STATE_OPEN;
        break;
    default:
        CritterMain::Message(source, message, data);
    }
}

// FUNCTION: USA 0x0007153C
// NAME: proto-pdb:default.pdb
void StoreDoorMain::SetState(int state)
{
    if (_state != state) {
        switch (state) {
        case STATE_CLOSED: {
            ResourceHandle<AnimationControl> ach = GetDoor()->StartAnimation(_animClosed, false, false);
            ach().SetAnimationTime(_animClosed().GetLength());
            break;
        }
        case STATE_OPEN: {
            ResourceHandle<AnimationControl> ach = GetDoor()->StartAnimation(_animOpen, false, false);
            ach().SetAnimationTime(_animOpen().GetLength());
            break;
        }
        }
    }
    _state = state;
}

// FUNCTION: USA 0x000715B6
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyMain::SoundFinished(const SwampString& name)
{
    if (name == "VincePlaysHornBadly")
        SetState(STATE_YOUSTINK);
}

// FUNCTION: USA 0x00071649
// NAME: proto-pdb:default.pdb
// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1DialogueRegionMain@@UAE@XZ in this unit (no vptr
// store, so no declared dtor, C0029; no matched function odr-uses it); this qualified call odr-uses it instead
// (matched_set [[emitter]] row)
void pin_emit_DialogueRegionMain_dtor(DialogueRegionMain* p)
{
    p->DialogueRegionMain::~DialogueRegionMain();
}

// FUNCTION: USA 0x0007183B
// NAME: proto-pdb:default.pdb
void BeretMain::CheckHair()
{
    Vince* vince = pManager->_vinceCache;
    if (vince)
        vince->GetScript()->Message(this, 0x18, (void*)_node->GetOption(SwampSceneNode::DontDraw));
}

// FUNCTION: USA 0x0007186A
// NAME: proto-pdb:default.pdb
void BeretMain::Message(SwampScript* source, int message, void* data)
{
    if (message == 6 || (message == MESSAGE_CHECKHAIR && pManager->_vinceCache))
        CheckHair();
}

// FUNCTION: USA 0x0007188B
// NAME: proto-pdb:default.pdb
void SquareObject::Load(const BeepTDF& tdf)
{
    CarriedObject::Load(tdf);
    // !FAKE: c1xx front end; stand-in locals; retail inlines SwampSceneNode::SetVisible (CrawdadJimmys.cpp defines it
    // out of line, an inline copy here fails relink LNK2005); the named string keeps retail's temp lifetime past SetOption
    SwampString tmp("visible");
    bool visible = tdf.GetBoolRecord(tmp, true);
    SetOption(DontDraw, !visible, false);
}

// FUNCTION: USA 0x00071945
// NAME: proto-pdb:default.pdb
void Beret::Load(const BeepTDF& tdf)
{
    Critter::Load(tdf);
    SetVisible(tdf.GetBoolRecord("visible", true));
}

// FUNCTION: USA 0x00071A17
// NAME: proto-pdb:default.pdb
void Beret::Render(const Matrix& m) const
{
    if (IsVisible()) {
        // !FAKE: c1xx front end; stand-in locals for the Vince pointer and the product (PDB records only `head`); the
        // explicit Matrix copy gives retail's by-value temp passed to GatorNode::Render
        Vince* v0 = pManager->GetVince();
        Matrix head = v0->GetBoneOrientation("head");
        Matrix v1;
        head.Multiply(m, v1);
        GatorNode::Render(Matrix(v1));
    } else
        GatorNode::Render(m);
}

template <class T> ResourceHandle<T>& ResourceHandle<T>::operator=(const ResourceHandle& h)
{
    if (_Resource)
        _Resource->SubRef();
    _Resource = h._Resource;
    if (_Resource)
        _Resource->AddRef();
    return *this;
}

// FUNCTION: USA 0x00071F8F
// NAME: proto-pdb:default.pdb
MuseumGateMain::MuseumGateMain(SwampSceneNode* node) : CritterMain(node)
{
    _animClosed = ResourceHandle<AnimationResource>();
    _animOpening = g_swamp->GetAnimationManager().Load("museumGate_open");
    _animClosing = g_swamp->GetAnimationManager().Load("museumGate_close");
    SetState(STATE_CLOSED);
}

// FUNCTION: USA 0x0007205F
// NAME: proto-pdb:default.pdb
void MuseumGateMain::Load(const BeepTDF& tdf)
{
    CritterMain::Load(tdf);
    _state = tdf.GetIntRecord("state", 0);
    if (_state == STATE_OPEN) {
        ResourceHandle<AnimationControl> ach = GetGate()->StartAnimation(_animOpening, false, false);
        ach().SetAnimationTime(ach().GetAnimationLength());
    }
}

// FUNCTION: USA 0x00072136
// NAME: proto-pdb:default.pdb
void VincePlayHorn::Message(SwampScript* source, int message, void* data)
{
    if (message == MESSAGE_ENDHORN)
        GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_playhorn_end"), false, false);
}

// FUNCTION: USA 0x00072D16
// PROTOTYPE: PREVIEW 0x0045EE9E identical
// NAME: proto-pdb:default.pdb
void CostumeBallRegionMain::TimerEvent(unsigned int timerId)
{
    switch (timerId) {
    case TIMER_ENDSUCCESS: {
        Vince* vince = pManager->GetVince();
        Critter* money = pManager->Find("Money");
        vince->GetScript()->Message(this, 0x16, money);
        money->SetOption(SwampSceneNode::DontDraw, false, false);
        vince->SetOption(SwampSceneNode::DontDraw, false, false);
        vince->SetScript("VinceLeaveStore1");
        vince->StartSecondaryAnimation(g_swamp->GetAnimationManager().Load("vince_dialog_costumeBall"), false, false);
        Locator* locator = g_locatorManager->Find("locator_costumeBall");
        vince->SetWorldPosition(locator->GetLocation());
        vince->SetFacing(locator->GetBasisVector(2));
        break;
    }
    case TIMER_ENDFAILURE: {
        Vince* vince = pManager->GetVince();
        Locator* locator = g_locatorManager->Find("locator_costumeBall");
        vince->SetWorldPosition(locator->GetLocation());
        vince->SetFacing(locator->GetBasisVector(2));
        vince->SetOption(SwampSceneNode::DontDraw, false, false);
        vince->SetScript("VinceKickedOut");
        vince->GetScript()->Message(this, 0x14, 0);
        SoundManager::PlaySound("qsq_vboot01", 0, _node, true, 0.0f, 0.0f);
        break;
    }
    }
}

// FUNCTION: USA 0x0007309C
// PROTOTYPE: PREVIEW 0x0045F224 identical
// NAME: proto-pdb:default.pdb
void PawnShopRegionMain::TimerEvent(unsigned int timerId)
{
    switch (timerId) {
    case TIMER_ENDSUCCESS: {
        Vince* vince = pManager->GetVince();
        Critter* horn = pManager->Find("Horn");
        // !FAKE: c1xx front end; stand-in local; the assignment loads the manager before GetZone as retail
        // (a plain g_particleManager->Add loads it after the argument pushes; C0218)
        SwampParticleManager* p;
        FireFlyNode* node = (p = g_particleManager)->Add("", "hornAway", horn->GetZone(), true);
        node->SetLocation(horn->GetWorldPosition());
        node->SetDeleteWhenDone(true);
        horn->SetOption(SwampSceneNode::DontDraw, false, false);
        vince->GetScript()->Message(this, 0x16, horn);
        vince->SetOption(SwampSceneNode::DontDraw, false, false);
        vince->SetScript("VinceLeaveStore1");
        vince->StartSecondaryAnimation(g_swamp->GetAnimationManager().Load("vince_dialog_pawnShop"), false, false);
        Locator* locator = g_locatorManager->Find("locator_pawnShop");
        vince->SetWorldPosition(locator->GetLocation());
        vince->SetFacing(locator->GetBasisVector(2));
        break;
    }
    case TIMER_ENDFAILURE: {
        Vince* vince = pManager->GetVince();
        Locator* locator = g_locatorManager->Find("locator_pawnShop");
        vince->SetWorldPosition(locator->GetLocation());
        vince->SetFacing(locator->GetBasisVector(2));
        vince->SetOption(SwampSceneNode::DontDraw, false, false);
        vince->SetScript("VinceKickedOut");
        SoundManager::PlaySound("qsq_vboot02", 0, _node, true, 0.0f, 0.0f);
        break;
    }
    }
}

// FUNCTION: USA 0x0007395E
// NAME: proto-pdb:default.pdb
void StoreDialogueRegionMain::LeavingRegion(SwampSceneNode* node)
{
    if (node == pManager->GetVince()) {
        // !FAKE: c1xx front end; stand-in local; ends the string temporary before GetScript (BumperTargetMain form)
        Critter* tmp = pManager->Find("clockplatform");
        tmp->GetScript()->Message(this, ClockPlatformMain::MESSAGE_HIDETIME, 0);
    }
}

// FUNCTION: USA 0x00073D46
// NAME: proto-pdb:default.pdb
void MultiAnimation::Add(ResourceHandle<AnimationResource> anim)
{
    _animQueue.PushBack(anim);
}

// FUNCTION: USA 0x00073F1B
// PROTOTYPE: PREVIEW 0x00460055 identical
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyMain::SetState(int state)
{
    _state = state;
    Vince* vince = pManager->_vinceCache;
    Critter* critter = GetCritter();
    switch (state) {
    case STATE_IDLE:
        RemoveTimerEvents();
        critter->TransitionAnimation(critter->GetDefaultIdleAnim(), 0.1f, true, false);
        RegisterTimerEvent(TIMER_IDLE2, 8.0f, false);
        break;
    case STATE_IDLE2:
        RemoveTimerEvents();
        critter->TransitionAnimation(_animIdle2, 0.1f, false, false);
        break;
    case STATE_GIVEHINT:
        RemoveTimerEvents();
        critter->TransitionAnimation(_animsNoHorn.FetchAnim(), 0.1f, false, false);
        break;
    case STATE_YOUSTINK:
        RemoveTimerEvents();
        if (!_playedStink) {
            ResourceHandle<AnimationResource> ah = g_swamp->GetAnimationManager().Load("skeletonjazzguy_badplaying01");
            critter->TransitionAnimation(ah, 0.1f, false, false);
            _animsBadPlaying.Add(ah);
            _playedStink = true;
        } else {
            critter->TransitionAnimation(_animsBadPlaying.FetchAnim(), 0.1f, false, false);
        }
        vince->GetScript()->Message(this, 0x14, 0);
        break;
    }
}

// FUNCTION: USA 0x00073D67
// NAME: proto-pdb:default.pdb
VinceKickedOut::VinceKickedOut(SwampSceneNode* node) : SwampScript(node)
{
    GetVince()->_CurSpeed = GetVince()->_MaxSpeed;
    GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_kickedout01.anim"), false, false);
    _state = STATE_LEAVING;
    _playSpecialCostumeBall = false;
    if (_animNames.Size() == 0) {
        for (int i = 0; i < 4; i++)
            _animNames.PushBack(format("vince_dialog_kickedOut%02d", i + 1));
        _animNames.Shuffle();
    }
}

// FUNCTION: USA 0x00073E4A
// NAME: proto-pdb:default.pdb
void VinceKickedOut::AnimationFinished()
{
    switch (_state) {
    case STATE_LEAVING:
        _state = STATE_TALKING;
        if (_playSpecialCostumeBall)
            GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_dialog_kickedOut_costumeBall"), false, false);
        else
            GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load(_animNames.Fetch()), false, false);
        break;
    case STATE_TALKING:
        InvalidateScript();
        GetVince()->EnableInput();
        AnimCam::Return(0.0f);
        break;
    }
}

// FUNCTION: USA 0x00075042
// NAME: proto-pdb:default.pdb
void VinceKickedOut::Message(SwampScript* source, int message, void* data)
{
    if (message == MESSAGE_SPECIAL_COSTUME) {
        bool b;
        LevelLoader::Instance().GetCurLevel()->GetScript()->Message(this, 0x17, &b);
        if (!b) {
            LevelLoader::Instance().GetCurLevel()->GetScript()->Message(this, 0x16, 0);
            _playSpecialCostumeBall = true;
        }
    }
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

class SwampNodeManager { // NAME: proto-pdb:default.pdb
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*func)());
};

class VinceLeaveTheater : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    VinceLeaveTheater(SwampSceneNode* node);
    virtual void AnimationFinished();
    Vince* GetVince() { return (Vince*)_node; }
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    int _stage;                        // 0x4C
};
DECOMP_SIZE_ASSERT(VinceLeaveTheater, 0x50);

// FUNCTION: USA 0x00071CE0
// NAME: proto-pdb:default.pdb
VinceLeaveTheater::VinceLeaveTheater(SwampSceneNode* node) : SwampScript(node), _stage(0)
{
    GetVince()->_CurSpeed = GetVince()->_MaxSpeed;
    GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_carry2_walkstop.anim"), false, false);
}

// FUNCTION: USA 0x00071D5A
// NAME: proto-pdb:default.pdb
void VinceLeaveTheater::AnimationFinished()
{
    switch (_stage) {
    case 0: {
        GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_drinksoda.anim"), false, false);
        // !FAKE: c1xx front end; neutral stand-in local; retail reads the carried object before building the string (match_one 97.45 -> 100.0)
        CarriedObject* p = GetVince()->GetCarriedObject();
        p->StartAnimation(g_swamp->GetAnimationManager().Load("popcorn_drinksoda.anim"), false, false);
        break;
    }
    case 1: {
        // !FAKE: provenance; neutral stand-in local; the PDB records no local for the carried object (ebx in retail, read before the drop)
        CarriedObject* p = GetVince()->GetCarriedObject();
        GetVince()->DropObjectNow(true);
        p->StartAnimation(ResourceHandle<AnimationResource>(), false, false);
        p->SetOption(SwampSceneNode::DontDraw, true, false);
        // !FAKE: provenance; neutral stand-in local; the PDB records no local for the mask (the Find string dies before SetOption in retail)
        Critter* v0 = pManager->Find("masquerademask");
        v0->SetOption(SwampSceneNode::DontDraw, false, false);
        GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_dialog_theater"), false, false);
        break;
    }
    case 2:
        InvalidateScript();
        GetVince()->EnableInput();
        GetVince()->TransitionAnimation(GetVince()->GetDefaultIdleAnim(), 0.1f, false, false);
        AnimCam::Return(0.0f);
        return;
    default:
        return;
    }
    _stage++;
}

class VinceLeaveStore1 : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    VinceLeaveStore1(SwampSceneNode* node);
    virtual void AnimationFinished();
    Vince* GetVince() { return (Vince*)_node; }
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceLeaveStore1, 0x4C);

// FUNCTION: USA 0x00071F19
// NAME: proto-pdb:default.pdb
VinceLeaveStore1::VinceLeaveStore1(SwampSceneNode* node) : SwampScript(node)
{
    GetVince()->_CurSpeed = GetVince()->_MaxSpeed;
    GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_carry1_walkstop.anim"), false, false);
}

// FUNCTION: USA 0x000713E1
// NAME: proto-pdb:default.pdb
void VinceLeaveStore1::AnimationFinished()
{
    InvalidateScript();
    GetVince()->EnableInput();
    AnimCam::Return(0.0f);
}

class BurlesqueClubRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    BurlesqueClubRegionMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(BurlesqueClubRegionMain, 0x4C);

class VinceLeaveBurlesque : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    VinceLeaveBurlesque(SwampSceneNode* node);
    virtual void AnimationFinished();
    Vince* GetVince() { return (Vince*)_node; }
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    int _stage;                        // 0x4C
};
DECOMP_SIZE_ASSERT(VinceLeaveBurlesque, 0x50);

// FUNCTION: USA 0x00072A10
// NAME: proto-pdb:default.pdb
VinceLeaveBurlesque::VinceLeaveBurlesque(SwampSceneNode* node) : SwampScript(node)
{
    GetVince()->_CurSpeed = GetVince()->_MaxSpeed;
    GetVince()->OverrideTexture("vinceSkin", "vinceSkinBurlesque");
    GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_burlesque_exit"), false, false);
    _stage = 0;
}

// FUNCTION: USA 0x00072ACA
// NAME: proto-pdb:default.pdb
void VinceLeaveBurlesque::AnimationFinished()
{
    if (_stage == 0) {
        _stage = 1;
        GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_dialog_burlesque"), false, false);
    } else {
        GetVince()->OverrideTexture("vinceSkin", "");
        GetVince()->EnableInput();
        AnimCam::Return(0.0f);
        InvalidateScript();
    }
}

class JazzClubRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    JazzClubRegionMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(JazzClubRegionMain, 0x4C);

class DoorMovieTheaterMain : public StoreDoorMain { // NAME: proto-pdb:default.pdb
public:
    DoorMovieTheaterMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DoorMovieTheaterMain, 0xC4);

class DoorBurlesqueClubMain : public StoreDoorMain { // NAME: proto-pdb:default.pdb
public:
    DoorBurlesqueClubMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DoorBurlesqueClubMain, 0xC4);

class DoorCostumeBallMain : public StoreDoorMain { // NAME: proto-pdb:default.pdb
public:
    DoorCostumeBallMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DoorCostumeBallMain, 0xC4);

class DoorJazzClubMain : public StoreDoorMain { // NAME: proto-pdb:default.pdb
public:
    DoorJazzClubMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DoorJazzClubMain, 0xC4);

class DoorPawnShopMain : public StoreDoorMain { // NAME: proto-pdb:default.pdb
public:
    DoorPawnShopMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DoorPawnShopMain, 0xC4);

class DialogueHorseRegionMain : public DialogueRegionMain { // NAME: proto-pdb:default.pdb
public:
    DialogueHorseRegionMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DialogueHorseRegionMain, 0xA4);

class Money : public SquareObject { // NAME: proto-pdb:default.pdb
public:
    virtual ~Money();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();

    // retail creationFunc pushes size 0x2F4 (prototype PDB 0x2E4): opaque tail, not reached
    char field_2E4[0x2F4 - 0x2E4];     // 0x2E4 (not reached)
};
DECOMP_SIZE_ASSERT(Money, 0x2F4);

class Popcorn : public SquareObject { // NAME: proto-pdb:default.pdb
public:
    virtual const char* GetAttachToBoneName() const;
    virtual ~Popcorn();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();

    // retail creationFunc pushes size 0x2F4 (prototype PDB 0x2E4): opaque tail, not reached
    char field_2E4[0x2F4 - 0x2E4];     // 0x2E4 (not reached)
};
DECOMP_SIZE_ASSERT(Popcorn, 0x2F4);

class MasqueradeMask : public SquareObject { // NAME: proto-pdb:default.pdb
public:
    virtual const char* GetAttachToBoneName() const;
    virtual ~MasqueradeMask();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();

    // retail creationFunc pushes size 0x2F4 (prototype PDB 0x2E4): opaque tail, not reached
    char field_2E4[0x2F4 - 0x2E4];     // 0x2E4 (not reached)
};
DECOMP_SIZE_ASSERT(MasqueradeMask, 0x2F4);

// FUNCTION: USA 0x00071323
// NAME: proto-pdb:default.pdb
SwampScript* BurlesqueClubRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 323) BurlesqueClubRegionMain(node);
}

// FUNCTION: USA 0x0007134A
// NAME: proto-pdb:default.pdb
SwampScript* CostumeBallRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 359) CostumeBallRegionMain(node);
}

// FUNCTION: USA 0x00071371
// NAME: proto-pdb:default.pdb
SwampScript* PawnShopRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 374) PawnShopRegionMain(node);
}

// FUNCTION: USA 0x00071398
// NAME: proto-pdb:default.pdb
SwampScript* JazzClubRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 389) JazzClubRegionMain(node);
}

// FUNCTION: USA 0x0007173F
// NAME: proto-pdb:default.pdb
SwampScript* DialogueHorseRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 512) DialogueHorseRegionMain(node);
}

// FUNCTION: USA 0x00071811
// NAME: proto-pdb:default.pdb
SwampScript* DialogueMovieRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 508) DialogueMovieRegionMain(node);
}

// FUNCTION: USA 0x00073A31
// NAME: proto-pdb:default.pdb
SwampScript* BeretMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 203) BeretMain(node);
}

// FUNCTION: USA 0x00073A5B
// NAME: proto-pdb:default.pdb
SwampScript* VinceLeaveTheater::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 221) VinceLeaveTheater(node);
}

// FUNCTION: USA 0x00073A82
// NAME: proto-pdb:default.pdb
SwampScript* VinceLeaveStore1::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 241) VinceLeaveStore1(node);
}

// FUNCTION: USA 0x00073AA9
// NAME: proto-pdb:default.pdb
SwampScript* VinceLeaveBurlesque::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 338) VinceLeaveBurlesque(node);
}

// FUNCTION: USA 0x00073C74
// NAME: proto-pdb:default.pdb
SwampScript* DoorMovieTheaterMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 433) DoorMovieTheaterMain(node);
}

// FUNCTION: USA 0x00073C9E
// NAME: proto-pdb:default.pdb
SwampScript* DoorBurlesqueClubMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 444) DoorBurlesqueClubMain(node);
}

// FUNCTION: USA 0x00073CC8
// NAME: proto-pdb:default.pdb
SwampScript* DoorCostumeBallMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 455) DoorCostumeBallMain(node);
}

// FUNCTION: USA 0x00073CF2
// NAME: proto-pdb:default.pdb
SwampScript* DoorJazzClubMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 466) DoorJazzClubMain(node);
}

// FUNCTION: USA 0x00073D1C
// NAME: proto-pdb:default.pdb
SwampScript* DoorPawnShopMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 477) DoorPawnShopMain(node);
}

// FUNCTION: USA 0x0007412A
// NAME: proto-pdb:default.pdb
SwampScript* VinceKickedOut::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 259) VinceKickedOut(node);
}

// FUNCTION: USA 0x000714F5
// NAME: proto-pdb:default.pdb
SwampSceneNode* Beret::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 188) Beret;
}

// FUNCTION: USA 0x000743F5
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, inline-ctor vptr ??_7Money 0x001DCC58 and ??0CarriedObject 0x0010EFA5 are site-corr (9.2.2 T7.c3 precheck; C0571)
SwampSceneNode* Money::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 90) Money;
}
#endif

// FUNCTION: USA 0x00074425
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, inline-ctor vptr ??_7Popcorn 0x001DCCA8 and ??0CarriedObject 0x0010EFA5 are site-corr (9.2.2 T7.c3 precheck; C0571)
SwampSceneNode* Popcorn::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 105) Popcorn;
}
#endif

// FUNCTION: USA 0x0007447F
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, inline-ctor vptr ??_7MasqueradeMask 0x001DCE00 and ??0CarriedObject 0x0010EFA5 are site-corr (9.2.2 T7.c3 precheck; C0571)
SwampSceneNode* MasqueradeMask::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\theSquare.h", 41) MasqueradeMask;
}
#endif

// FUNCTION: USA 0x00074610
// NAME: proto-pdb:default.pdb
TheSquareRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TheSquareRegionMain", creationFunc);
}

// FUNCTION: USA 0x0007464C
// NAME: proto-pdb:default.pdb
MasqueradeMask::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("MasqueradeMask", creationFunc);
}

// FUNCTION: USA 0x00074688
// NAME: proto-pdb:default.pdb
MasqueradeMaskMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("MasqueradeMaskMain", creationFunc);
}

// FUNCTION: USA 0x00074700
// NAME: proto-pdb:default.pdb
HornMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("HornMain", creationFunc);
}

// FUNCTION: USA 0x0007473C
// NAME: proto-pdb:default.pdb
Money::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Money", creationFunc);
}

// FUNCTION: USA 0x00074778
// NAME: proto-pdb:default.pdb
MoneyMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("MoneyMain", creationFunc);
}

// FUNCTION: USA 0x000747B4
// NAME: proto-pdb:default.pdb
Popcorn::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Popcorn", creationFunc);
}

// FUNCTION: USA 0x000747F0
// NAME: proto-pdb:default.pdb
PopcornMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PopcornMain", creationFunc);
}

// FUNCTION: USA 0x0007482C
// NAME: proto-pdb:default.pdb
MuseumGateMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("MuseumGateMain", creationFunc);
}

// FUNCTION: USA 0x00074868
// NAME: proto-pdb:default.pdb
SkeletonJazzGuyMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SkeletonJazzGuyMain", creationFunc);
}

// FUNCTION: USA 0x000748A4
// NAME: proto-pdb:default.pdb
Beret::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Beret", creationFunc);
}

// FUNCTION: USA 0x000748E0
// NAME: proto-pdb:default.pdb
BeretMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BeretMain", creationFunc);
}

// FUNCTION: USA 0x0007491C
// NAME: proto-pdb:default.pdb
VinceLeaveTheater::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceLeaveTheater", creationFunc);
}

// FUNCTION: USA 0x00074958
// NAME: proto-pdb:default.pdb
VinceLeaveStore1::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceLeaveStore1", creationFunc);
}

// FUNCTION: USA 0x00074994
// NAME: proto-pdb:default.pdb
VinceKickedOut::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceKickedOut", creationFunc);
}

// FUNCTION: USA 0x00074A0C
// NAME: proto-pdb:default.pdb
BurlesqueClubRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BurlesqueClubRegionMain", creationFunc);
}

// FUNCTION: USA 0x00074A48
// NAME: proto-pdb:default.pdb
VinceLeaveBurlesque::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceLeaveBurlesque", creationFunc);
}

// FUNCTION: USA 0x00074A84
// NAME: proto-pdb:default.pdb
CostumeBallRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CostumeBallRegionMain", creationFunc);
}

// FUNCTION: USA 0x00074AC0
// NAME: proto-pdb:default.pdb
PawnShopRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PawnShopRegionMain", creationFunc);
}

// FUNCTION: USA 0x00074AFC
// NAME: proto-pdb:default.pdb
JazzClubRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("JazzClubRegionMain", creationFunc);
}

// FUNCTION: USA 0x00074B38
// NAME: proto-pdb:default.pdb
DoorMovieTheaterMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DoorMovieTheaterMain", creationFunc);
}

// FUNCTION: USA 0x00074B74
// NAME: proto-pdb:default.pdb
DoorBurlesqueClubMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DoorBurlesqueClubMain", creationFunc);
}

// FUNCTION: USA 0x00074BB0
// NAME: proto-pdb:default.pdb
DoorCostumeBallMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DoorCostumeBallMain", creationFunc);
}

// FUNCTION: USA 0x00074BEC
// NAME: proto-pdb:default.pdb
DoorJazzClubMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DoorJazzClubMain", creationFunc);
}

// FUNCTION: USA 0x00074C28
// NAME: proto-pdb:default.pdb
DoorPawnShopMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DoorPawnShopMain", creationFunc);
}

// FUNCTION: USA 0x00074C64
// NAME: proto-pdb:default.pdb
DialogueJazzRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DialogueJazzRegionMain", creationFunc);
}

// FUNCTION: USA 0x00074CA0
// NAME: proto-pdb:default.pdb
DialoguePawnRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DialoguePawnRegionMain", creationFunc);
}

// FUNCTION: USA 0x00074CDC
// NAME: proto-pdb:default.pdb
DialogueCostumeRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DialogueCostumeRegionMain", creationFunc);
}

// FUNCTION: USA 0x00074D18
// NAME: proto-pdb:default.pdb
DialogueBurlesqueRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DialogueBurlesqueRegionMain", creationFunc);
}

// FUNCTION: USA 0x00074D54
// NAME: proto-pdb:default.pdb
DialogueMovieRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DialogueMovieRegionMain", creationFunc);
}

// FUNCTION: USA 0x00074D90
// NAME: proto-pdb:default.pdb
DialogueHorseRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DialogueHorseRegionMain", creationFunc);
}

// FUNCTION: USA 0x00074DCC
// NAME: proto-pdb:default.pdb
VincePlayHorn::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VincePlayHorn", creationFunc);
}
