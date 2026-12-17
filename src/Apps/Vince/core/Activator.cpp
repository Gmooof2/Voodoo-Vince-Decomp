#include "../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string();
    basic_string(const E* _Ptr);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, (unsigned int)-1); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    const E* c_str() const { return _Myptr(); }
    const E* _Myptr() const { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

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
template <class E, class T, class A>
basic_string<E, T, A> operator+(const basic_string<E, T, A>& _Left, const basic_string<E, T, A>& _Right);
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    const SwampString GetStringRecord(const SwampString& id, const SwampString& def) const;
};
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3;              // NAME: proto-pdb:default.pdb
class SwampSceneNode;        // NAME: proto-pdb:default.pdb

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
    void RegisterFrameTick();

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual SwampString Save();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C (PDB: protected)
public:

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

// FUNCTION: USA 0x00107FBF
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (8.4 T6.c4); precheck relink refused (ctor emits ??_7ActivatorMain)
// need: pin fold alias ?TestActivate@ActivatorMain@@UBE_NXZ at 0x00051F8C (slot +0x04; only CaptainBrusque/Dolly/Generator/PotionOfKnowledge/RidesCannon aliases there); declared: `does not resolve by name`, undeclared: `.rdata digest` (8.4 T6.c4 precheck); slots +0x10 +0x34 +0x4C +0x60 now resolve; cause: rule wall
// ??_GActivatorMain: compiler-generated with the vtable ActivatorMain's ctor emits
#endif
class ActivatorMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    ActivatorMain(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void Message(SwampScript*, int, void*);
    virtual void InvalidateScript();
    virtual bool TestActivate() const;
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0,
        STATE_ACTIVE_NOTREADY = 1,
        STATE_ACTIVE_READY = 2,
        STATE_FADING = 3
    };

    bool _useable;                    // 0xBC
    char field_BD;                     // 0xBD retail-only (ctor stores 0, retail 0x00107F7B); no proto PDB member
    float _alpha;                      // 0xC0
    SwampString _target;               // 0xC4
};
DECOMP_SIZE_ASSERT(ActivatorMain, 0xE0);

void* operator new(unsigned int size, const char* file, int line); // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x00107F5C
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (8.4 T6.c4); precheck relink refused on ??_7ActivatorMain slot +0x04
// need: pin fold alias ?TestActivate@ActivatorMain@@UBE_NXZ at 0x00051F8C (slot +0x04; only CaptainBrusque/Dolly/Generator/PotionOfKnowledge/RidesCannon aliases there); declared: `does not resolve by name`, undeclared: `.rdata digest` (8.4 T6.c4 precheck); slots +0x10 +0x34 +0x4C +0x60 now resolve; cause: rule wall
ActivatorMain::ActivatorMain(SwampSceneNode* node)
    : CritterMain(node), _useable(true), field_BD(0)
{
    _state = 0;
    RegisterFrameTick();
}
#endif

// FUNCTION: USA 0x00107F98
// NAME: proto-pdb:default.pdb
SwampScript* ActivatorMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\Activator.h", 11) ActivatorMain(node);
}

class Vince { // NAME: proto-pdb:default.pdb
public:
    void SetCritterToActivate(const SwampString& v0) { _critterToActivate = v0; }

    char field_0[0x3DC];               // 0x00
    SwampString _critterToActivate;    // 0x3DC proto 0x3C8
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x00108002
// NAME: proto-pdb:default.pdb
void ActivatorMain::InvalidateScript()
{
    if (_state == STATE_ACTIVE_READY || _state == STATE_ACTIVE_NOTREADY)
        pManager->GetVince()->SetCritterToActivate("");
    CritterMain::InvalidateScript();
}


// FUNCTION: USA 0x00108056
// PROTOTYPE: PREVIEW 0x004F29B5 identical
// NAME: proto-pdb:default.pdb
void ActivatorMain::Load(const BeepTDF& tdf)
{
    _target = tdf.GetStringRecord("target", "");
}

// FUNCTION: USA 0x0010851C
// PROTOTYPE: PREVIEW 0x004F2BDD identical
// NAME: proto-pdb:default.pdb
SwampString ActivatorMain::Save()
{
    return CritterMain::Save() + format("\t\ttarget = %s;\n", _target.c_str());
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x00108583
// NAME: proto-pdb:default.pdb
ActivatorMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ActivatorMain", creationFunc);
}
