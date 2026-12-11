// HEADER: proto-pdb:default.pdb file libs\swamp\include\swampgatornode.h
// Partial: declares only what matched units use so far.
#ifndef SWAMPGATORNODE_H
#define SWAMPGATORNODE_H

#include "include/decomp.h"
#include "Libs/SwampShared/SwampVector.h"
#include "Libs/SwampShared/SwampResource.h"
#include "Libs/Swamp/include/SwampSceneNode.h"
#include "Libs/Swamp/include/SwampScript.h"

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3& start, const Vector3& end, float radius) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode* jorge, const Vector3& delta) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode* jorge, bool bHorizontal) const; // vtable+0x2C

    char field_A4[0xAC - 0xA4];        // 0xA4
};
DECOMP_SIZE_ASSERT(CollidableNode, 0xAC);

class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
public:
    float GetHeight() const { return _height; }

    float _height;                     // 0xAC
    float _radius;                     // 0xB0
};
DECOMP_SIZE_ASSERT(CollidableCylinder, 0xB4);

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    virtual void SetModel(const ResourceHandle<ModelResource>& mh); // vtable+0x30
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>& anim, bool looped, bool reverse);
    ResourceHandle<AnimationControl>& StartSecondaryAnimation(const ResourceHandle<AnimationResource>& anim, bool looped, bool reverse);
    void SetAnimSpeed(float speed);
    void SetStripControl(const SwampString& name, bool on);
    void SetShadow(bool b, float radius);
    void SetShadowTexture(const ResourceHandle<TextureResource>& tex);
    void SetProjectedShadow(const ResourceHandle<ModelResource>& mh);
    void SetEdgeGlowParams(const ResourceHandle<ModelResource>& mh, const Vector3& color, float sizeMin, float sizeMax, float pulseFactor);
    void SetEdgeGlow(bool edgeGlow) { _edgeGlow = edgeGlow; }
    void GetBoneOrientation(int, Quaternion&, Vector3&) const;
    const ResourceHandle<ModelResource>& GetModel() const;

    char field_B4[0xC1 - 0xB4];        // 0xB4 (_model .. _movingPlatform; not reached)
    bool _acceptsShadows;              // 0xC1
    char field_C2[0xC5 - 0xC2];        // 0xC2 (_useAllLights .. _dirtyAnimation; not reached)
    bool _edgeGlow;                    // 0xC5
    char field_C6[0xF4 - 0xC6];        // 0xC6 (not reached)
    int _shadowBone;                   // 0xF4
    char field_F8[0x18C - 0xF8];       // 0xF8 (not reached)
    unsigned int _animTriggerFlags;    // 0x18C
    char field_190[0x200 - 0x190];     // 0x190 (not reached)
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

// !FAKE: c1xx front end; cast-temporary; GatorNode::_model (0xB4) sits in the opaque span at 0xB4 (Vince.cpp reads
// it the same way); a typed member makes GatorNode's implicit members non-trivial in the units that include this header
inline const ResourceHandle<ModelResource>& GatorNode::GetModel() const
{
    return *(const ResourceHandle<ModelResource>*)(&field_B4[0]);
}

#endif
