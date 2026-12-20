class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
};
class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetAnimSpeed(float);
    char field_4[0xF4 - 0x4];          // 0x04 (not reached)
    int _shadowBone;                   // 0xF4
};
struct Vector3 {
    float x, y; // 0x00
    float z; // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);
template <class T> class Holder {
    T* p; // 0x00
};
struct NotInPdbXyz {
    int a; // 0x00
};
namespace std {
struct NotStdThing { int q; };
}
void f()
{
    struct Local { int z; };
}
