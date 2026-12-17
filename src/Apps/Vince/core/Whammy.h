// HEADER: proto-pdb:default.pdb file apps\vince\core\whammy.h
// NAMES: proto-pdb:default.pdb
// Partial: declares only what matched units use so far.
#ifndef WHAMMY_H
#define WHAMMY_H

#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include "Libs/SwampShared/SwampResource.h"
#include "Libs/Swamp/include/SwampSceneNode.h"
#include "Libs/Swamp/include/SwampScript.h"
#include "Apps/Vince/core/Critter.h"
#include "Apps/Vince/core/CritterMain.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class T> struct less;
template <class T1, class T2> struct pair {
    pair(const T1& _Val1, const T2& _Val2) : first(_Val1), second(_Val2) {}
    T1 first;                          // 0x00
    T2 second;
};
template <class K, class T, class Pr, class A, bool Mfl> class _Tmap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
};
template <class Tr> class _Tree_nod : public Tr {
public:
    typedef typename Tr::value_type value_type;
    struct _Node {
        _Node* _Left;                  // 0x00
        _Node* _Parent;                // 0x04
        _Node* _Right;                 // 0x08
        value_type _Myval;             // 0x0C
        char _Color;
        char _Isnil;
    };
};
template <class Tr> class _Tree : public _Tree_nod<Tr> {
public:
    typedef typename Tr::key_type key_type;
    typedef typename Tr::value_type value_type;
    typedef typename _Tree_nod<Tr>::_Node _Node;
    class iterator {
    public:
        iterator(_Node* _Pnode) : _Ptr(_Pnode) {}
        value_type& operator*() const { return ((_Node*)_Ptr)->_Myval; }
        value_type* operator->() const { return &**this; }
        bool operator==(const iterator& _Right) const { return _Ptr == _Right._Ptr; }
        bool operator!=(const iterator& _Right) const { return !(*this == _Right); }

        void* _Ptr;                    // 0x00
    };
    // retail calls insert out of line (0x000380F3, named): declared only
    pair<iterator, bool> insert(const value_type& _Val);
    // retail calls find out of line (0x000EEA2C, fold alias): declared only
    iterator find(const key_type& _Keyval);
    iterator end() { return iterator(_Myhead); }
    unsigned int size() const { return _Mysize; }

private:
    char _Alval;                       // 0x00
    _Node* _Myhead;                    // 0x04
    unsigned int _Mysize;              // 0x08
};
template <class K, class T, class Pr = less<K>, class A = allocator<pair<const K, T> > > class map
    : public _Tree<_Tmap_traits<K, T, Pr, A, false> > {
};
}

// Base of the WhammyResult*Main scripts. KillMonsterNow puts _modelRestore back on the node when it is valid,
// sends message 0x14 to _parent, clears the node's edge glow and kills the critter (MakeDead).
class WhammyResultScript : public SwampScript {
public:
    WhammyResultScript(SwampSceneNode* node);
    virtual void KillMonsterNow();                                // vtable+0x64

    ResourceHandle<ModelResource> _modelRestore; // 0x4C
};
DECOMP_SIZE_ASSERT(WhammyResultScript, 0x50);

// Overrides TimerEvent and AnimationFinished (retail's shared bodies at 0x001338E4, 0x00133902); beyond
// WhammyResultScript it holds _animFlatten.
class WhammyResultFlattenMain : public WhammyResultScript {
public:
    enum Timers {
        TIMER_FINISH = 0x0
    };
    WhammyResultFlattenMain(SwampSceneNode* node);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animFlatten; // 0x50
};
DECOMP_SIZE_ASSERT(WhammyResultFlattenMain, 0x54);

// Holds _animFrozen, _animRecover and _finished. On TIMER_FINISH it clears the edge glow and plays _animRecover
// (with none, it finishes at once); AnimationFinished invalidates the script and sends message 10 to _parent.
class WhammyResultFrozenMain : public WhammyResultScript {
public:
    enum Timers {
        TIMER_FINISH = 0x0
    };
    WhammyResultFrozenMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animFrozen;  // 0x50
    ResourceHandle<AnimationResource> _animRecover; // 0x54
    bool _finished;                    // 0x58
};
DECOMP_SIZE_ASSERT(WhammyResultFrozenMain, 0x5C);

// Overrides TimerEvent and AnimationFinished (retail's shared bodies at 0x001338F3, 0x00133902); beyond
// WhammyResultScript it holds _animCutHorizontal and _modelCutHorizontal.
class WhammyResultCutHorizontalMain : public WhammyResultScript {
public:
    enum Timers {
        TIMER_FINISH = 0x1
    };
    WhammyResultCutHorizontalMain(SwampSceneNode* node);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animCutHorizontal; // 0x50
    ResourceHandle<ModelResource> _modelCutHorizontal;    // 0x54
};
DECOMP_SIZE_ASSERT(WhammyResultCutHorizontalMain, 0x58);

// Overrides TimerEvent and AnimationFinished (retail's shared bodies at 0x001338F3, 0x00133902); beyond
// WhammyResultScript it holds _animCutVertical and _modelCutVertical.
class WhammyResultCutVerticalMain : public WhammyResultScript {
public:
    enum Timers {
        TIMER_FINISH = 0x1
    };
    WhammyResultCutVerticalMain(SwampSceneNode* node);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animCutVertical; // 0x50
    ResourceHandle<ModelResource> _modelCutVertical;    // 0x54
};
DECOMP_SIZE_ASSERT(WhammyResultCutVerticalMain, 0x58);

// Overrides TimerEvent and AnimationFinished (retail's shared bodies at 0x001338F3, 0x00133902); beyond
// WhammyResultScript it holds _animCut and _modelCut.
class WhammyResultCutMain : public WhammyResultScript {
public:
    enum Timers {
        TIMER_FINISH = 0x1
    };
    WhammyResultCutMain(SwampSceneNode* node);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animCut; // 0x50
    ResourceHandle<ModelResource> _modelCut;    // 0x54
};
DECOMP_SIZE_ASSERT(WhammyResultCutMain, 0x58);

// Adds the timers TIMER_STARTANIM and TIMER_FINISH; its TimerEvent acts on TIMER_FINISH only (AnimationFinished).
// Holds _animDisintegrate and _modelDisintegrate.
class WhammyResultDisintegrateMain : public WhammyResultScript {
public:
    enum Timers {
        TIMER_STARTANIM = 0x0,
        TIMER_FINISH = 0x1
    };
    WhammyResultDisintegrateMain(SwampSceneNode* node);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animDisintegrate; // 0x50
    ResourceHandle<ModelResource> _modelDisintegrate;    // 0x54
};
DECOMP_SIZE_ASSERT(WhammyResultDisintegrateMain, 0x58);

// Overrides TimerEvent (retail's shared body at 0x001338E4) and AnimationFinished; it holds _animPoke.
class WhammyResultPokeMain : public WhammyResultScript {
public:
    enum Timers {
        TIMER_FINISH = 0x0
    };
    WhammyResultPokeMain(SwampSceneNode* node);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animPoke; // 0x50
};
DECOMP_SIZE_ASSERT(WhammyResultPokeMain, 0x54);

// Overrides TimerEvent and AnimationFinished (retail's shared bodies at 0x001338E4, 0x00133902); beyond
// WhammyResultScript it holds _animJackhammer.
class WhammyResultJackhammerMain : public WhammyResultScript {
public:
    enum Timers {
        TIMER_FINISH = 0x0
    };
    WhammyResultJackhammerMain(SwampSceneNode* node);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animJackhammer; // 0x50
};
DECOMP_SIZE_ASSERT(WhammyResultJackhammerMain, 0x54);

// Overrides TimerEvent (retail's shared body at 0x001338E4) and AnimationFinished; it holds _animToxic.
class WhammyResultToxicMain : public WhammyResultScript {
public:
    enum Timers {
        TIMER_FINISH = 0x0
    };
    WhammyResultToxicMain(SwampSceneNode* node);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animToxic; // 0x50
};
DECOMP_SIZE_ASSERT(WhammyResultToxicMain, 0x54);

// No override of its own; beyond WhammyResultScript it holds _animBurst and _modelGiblets.
class WhammyResultBurstMain : public WhammyResultScript {
public:
    WhammyResultBurstMain(SwampSceneNode* node);
    virtual void FrameTick();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animBurst; // 0x50
    ResourceHandle<ModelResource> _modelGiblets;  // 0x54
};
DECOMP_SIZE_ASSERT(WhammyResultBurstMain, 0x58);

// Holds _animTwister; AnimationFinished kills the critter (KillMonsterNow) and invalidates the script.
class WhammyResultTwisterMain : public WhammyResultScript {
public:
    enum Timers {
        TIMER_FINISH = 0x0
    };
    WhammyResultTwisterMain(SwampSceneNode* node);
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

public:
    ResourceHandle<AnimationResource> _animTwister; // 0x50
};
DECOMP_SIZE_ASSERT(WhammyResultTwisterMain, 0x54);

// A CritterMain: MESSAGE_SET_WHAMMY_NAME builds a prop critter from the name after "whammy" (CreateProp) as a
// child of the node, MESSAGE_KILL_WHAMMY invalidates the prop and the script; STATE_WHAMMY_ANIM plays _animPowerUp.
class VinceWhammyMain : public CritterMain {
public:
    enum Messages {
        MESSAGE_SET_WHAMMY_NAME = 0x14,
        MESSAGE_KILL_WHAMMY = 0x15
    };
    enum States {
        STATE_WHAMMY_ANIM = 0x0,
        STATE_WHAMMY_REACT_ANIM = 0x1
    };
    VinceWhammyMain(SwampSceneNode* node);
    virtual void InvalidateScript();
    virtual void SetState(int state);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void CreateProp();                                     // vtable+0x70
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    Critter* _prop;                    // 0xBC
    ResourceHandle<AnimationResource> _animPowerUp; // 0xC0
    SwampString _whammyName;           // 0xC4
};
DECOMP_SIZE_ASSERT(VinceWhammyMain, 0xE0);

// Script of the prop CreateProp makes ("WhammyProp"). AnimationFinished sets DontDraw on the node and _finished,
// invalidates Vince's script, puts _modelVince back on Vince when _restoreVinceModel is set and sends his script
// MESSAGE_WHAMMY_CLEANUP; with a negative _cameraShake it first sets camera _cameraName's shake to 0.
class WhammyPropMain : public SwampScript {
public:
    WhammyPropMain(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void AnimationFinished();
    virtual void AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

protected:
    static std::map<SwampString, SwampString> _resultMap;

private:

    bool _restoreVinceModel;           // 0x4C
    ResourceHandle<ModelResource> _modelVince; // 0x50
    float _cameraShake;                // 0x54
    SwampString _cameraName;           // 0x58
    float _radius;                     // 0x74
    class FireFlyNode* _effect;        // 0x78
    SwampString _scriptName;           // 0x7C
    bool _finished;                    // 0x98
};
DECOMP_SIZE_ASSERT(WhammyPropMain, 0x9C);

#endif
