// HEADER: named for PDB class CritterMain; no file recorded
// Partial: declares only what matched units use so far.
#ifndef CRITTERMAIN_H
#define CRITTERMAIN_H

#include "include/decomp.h"
#include "Libs/SwampShared/SwampVector.h"
#include "Libs/Swamp/include/SwampScript.h"
#include "Apps/Vince/core/Critter.h"

class CritterCollision; // NAME: proto-pdb:default.pdb

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    Critter* GetCritter() { return (Critter*)_node; }
    CritterCollision MoveMe(float gravity);
    virtual ~CritterMain();
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void CollidedWith(CollisionType type, SwampSceneNode* critterHit, const Ptr<CollisionResultObject>& cr);
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();
    virtual bool CanChaseTo(const Vector3& point);                 // vtable+0x64
    virtual bool CanPatrolTo(const Vector3& point);                // vtable+0x68
protected:
    virtual void SetState(int state);                              // vtable+0x6C
public:

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

#endif
