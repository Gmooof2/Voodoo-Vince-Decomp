// HEADER: named for PDB class SwampSceneNode; no file recorded
// Partial: declares only what matched units use so far.
#ifndef SWAMPSCENENODE_H
#define SWAMPSCENENODE_H

#include "include/decomp.h"
#include "Libs/SwampShared/SwampVector.h"
#include "Libs/SwampShared/SwampString.h"

struct AABox;  // NAME: proto-pdb:default.pdb
struct Matrix; // NAME: proto-pdb:default.pdb
class SwampScript; // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum SwampSceneNodeTypes { // NAME: proto-pdb:default.pdb
        UI = 0x9
    };
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        Invalid = 0x1,
        DontDraw = 0x2
    };
    void SetOption(unsigned int option, bool value, bool recursive);
    void RemoveTreeFromScene();
    void AddChild(SwampSceneNode* node);
    SwampScript* GetScript() const;
    bool PopScript();
    void InvalidateAllSubScripts();
    void SetScript(const SwampString& name);
    void SetScript(SwampScript* script);
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3& pos);             // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
protected:
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20
public:

    const Vector3& SetLocation(const Vector3&);
    const Quaternion& SetRotation(const Quaternion& q);
    void SetScale(Vector3);
    const Vector3& GetScale() const { return _Scale; }
    const Quaternion& SetFacing(const Vector3& facing);
    SwampSceneNode* GetParent() { return _Parent; }
    bool GetRenderingOption(unsigned int option) const { return (_RenderingOptions & option) != 0; }
    bool IsValid() const { return !GetRenderingOption(Invalid); }

    int _Type;                         // 0x04
    SwampString _Name;                 // 0x08
    SwampSceneNode* _Parent;           // 0x24
    char field_28[0x50 - 0x28];        // 0x28
    Vector3 _Scale;                    // 0x50
    char field_5C[0x88 - 0x5C];        // 0x5C
    unsigned int _RenderingOptions;    // 0x88
    char field_8C[0xA4 - 0x8C];        // 0x8C
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

#endif
