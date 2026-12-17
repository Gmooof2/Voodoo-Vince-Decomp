// HEADER: proto-pdb:default.pdb file apps\vince\core\gamecam.h
// Partial: declares only what matched units use so far.
#ifndef GAMECAM_H
#define GAMECAM_H

#include "Libs/Swamp/include/SwampSceneNode.h"
class SwampCamera : public SwampSceneNode {
};
class GameCam : public SwampCamera { // NAME: proto-pdb:default.pdb
public:
    void SetShakeFactor(float shake, float duration);
};

#endif
