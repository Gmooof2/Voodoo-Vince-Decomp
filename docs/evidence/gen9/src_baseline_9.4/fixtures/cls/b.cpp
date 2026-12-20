class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    char field_B4[0xC1 - 0xB4];        // 0xB4
    bool _acceptsShadows;              // 0xC1
    char field_C2[0xF4 - 0xC2];        // 0xC3 (self-mismatch on purpose)
    int _shadowBone;                   // 0xF4
    char field_F8[0x204 - 0xF8];       // 0xF8 (oversize on purpose)
};
DECOMP_SIZE_ASSERT(GatorNode, 0x204);
struct Vector3 {
    float x; // 0x00
    float y; // 0x08
    float z; // 0x0C
};
template <class T> class Holder { T* p; };
struct NotInPdbXyz { int a; };
struct SwampSceneNode {
    int _Type; // 0x04
};
