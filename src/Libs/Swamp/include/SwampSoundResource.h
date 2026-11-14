// HEADER: proto-pdb:default.pdb file libs\swamp\include\swampsoundresource.h
// Partial: declares only what matched units use so far.
#ifndef SWAMPSOUNDRESOURCE_H
#define SWAMPSOUNDRESOURCE_H

#include "Libs/SwampShared/SwampString.h"
#include "Libs/Swamp/include/SwampSceneNode.h"
#include "Libs/Swamp/include/SoundNode.h"

class SoundStreamer; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static SoundNode* CreateSound(const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach);

private:
    void Stopped(SoundStreamer* obj);
    friend class SoundStreamer;
};

#endif
