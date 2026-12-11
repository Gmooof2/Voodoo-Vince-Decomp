// HEADER: proto-pdb:default.pdb file apps\vince\core\critter.h
// Partial: declares only what matched units use so far.
#ifndef CRITTER_H
#define CRITTER_H

#include "include/decomp.h"
#include "Libs/Swamp/include/SwampGatorNode.h"

class BeepTDF; // NAME: proto-pdb:default.pdb

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    virtual void Load(const BeepTDF&);                             // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40
    virtual void ReturnToHome();                                   // vtable+0x44
    void MakeDead(bool killedbyvince);
    void SetDefaultIdleAnim(ResourceHandle<AnimationResource>);
    void SetVelocity(const Vector3& v) { _Velocity = v; }

    char field_200[0x20C - 0x200];     // 0x200 (not reached)
    Vector3 _Velocity;                 // 0x20C
    char field_218[0x2C8 - 0x218];     // 0x218 (not reached)
};
DECOMP_SIZE_ASSERT(Critter, 0x2C8);

#endif
