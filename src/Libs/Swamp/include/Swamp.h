// HEADER: named for PDB class Swamp; no file recorded
// Partial: declares only what matched units use so far.
#ifndef SWAMP_H
#define SWAMP_H

#include "Libs/SwampShared/SwampResource.h"
#include "Libs/Swamp/include/SwampInput.h"

class SoundManager; // NAME: proto-pdb:default.pdb
class SwampCamera;  // NAME: proto-pdb:default.pdb
class SwampScene;   // NAME: proto-pdb:default.pdb
class RegionManager; // NAME: proto-pdb:default.pdb

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }
    AnimationManager& GetAnimationManager() const { return *_animationManager; }
    ModelManager& GetModelManager() const { return *_modelManager; }
    TextureManager& GetTextureManager() const { return *_textureManager; }
    RegionManager& GetRegionManager() const { return *_regionManager; }
    SwampScene& GetScene() const { return *_scene; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0xC - 0x8];           // 0x08 (_renderer; not reached)
    SwampScene* _scene;                // 0x0C
    char field_10[0x14 - 0x10];        // 0x10
    class DiskArbitrator* _diskArbitrator; // 0x14
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x28 - 0x1C];        // 0x1C
    ModelManager* _modelManager;       // 0x28
    char field_2C[0x30 - 0x2C];        // 0x2C (_pixelShaderManager; not reached)
    RegionManager* _regionManager;     // 0x30
    SoundManager* _soundManager;       // 0x34
    TextureManager* _textureManager;   // 0x38
    char field_3C[0x40 - 0x3C];        // 0x3C (_vertexShaderManager; not reached)
    SwampCamera* _currentCamera;       // 0x40
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

#endif
