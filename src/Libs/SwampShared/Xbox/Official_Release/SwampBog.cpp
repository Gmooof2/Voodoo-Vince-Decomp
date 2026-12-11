#include "../../../../include/decomp.h"
#include <string.h>
#include <malloc.h>
// !FAKE: preprocessor; #pragma intrinsic(memset) compiler directive; retail has the inline stosd memset form
#pragma intrinsic(memset)

struct BogVertex; // NAME: proto-pdb:default.pdb

struct Vector3 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Vector4 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Vector4, 0x10);

struct BogTriangle { // NAME: proto-pdb:default.pdb
    unsigned short material;           // 0x00
    unsigned short indices[3];         // 0x02
};
DECOMP_SIZE_ASSERT(BogTriangle, 0x8);

struct BogNode { // NAME: proto-pdb:default.pdb
    const BogNode* GetFrontChild() const { return offsetFrontChild ? (const BogNode*)((const char*)this + offsetFrontChild) : 0; }
    const BogNode* GetBackChild() const { return offsetBackChild ? (const BogNode*)((const char*)this + offsetBackChild) : 0; }
    const BogTriangle* GetTriangles() const { return (const BogTriangle*)(this + 1); }
    const BogTriangle* GetFrontTriangles() const { return GetTriangles(); }
    const BogTriangle* GetBackTriangles() const { return GetTriangles() + numTrisFront; }

    unsigned int planeID;              // 0x00
    unsigned short numTrisFront;       // 0x04
    unsigned short numTrisBack;        // 0x06
    int offsetFrontChild;              // 0x08
    int offsetBackChild;               // 0x0C
};
DECOMP_SIZE_ASSERT(BogNode, 0x10);

struct D3DResource { // NAME: proto-pdb:default.pdb
    unsigned long Common;              // 0x00
    unsigned long Data;                // 0x04
    unsigned long Lock;                // 0x08
};
DECOMP_SIZE_ASSERT(D3DResource, 0xC);

struct D3DVertexBuffer : public D3DResource { // NAME: proto-pdb:default.pdb
};
DECOMP_SIZE_ASSERT(D3DVertexBuffer, 0xC);

extern "C" void __stdcall D3DResource_Register(D3DResource*, void*);

struct BOG_HEADER { // NAME: proto-pdb:default.pdb
    unsigned int magic;                // 0x00
    unsigned int version;              // 0x04
    unsigned int totalSize;            // 0x08
    unsigned int numNodes;             // 0x0C
    unsigned int numTriangles;         // 0x10
    unsigned int numPlanes;            // 0x14
    unsigned int numVertices;          // 0x18
    unsigned int offsetVertices;       // 0x1C
    unsigned int offsetPlanes;         // 0x20
    unsigned int offsetRootNode;       // 0x24
    unsigned int maxDepth;             // 0x28
    unsigned int flags;                // 0x2C

    BogNode* GetRootNode() { return (BogNode*)((char*)this + offsetRootNode); }
    const BogVertex* GetVertices() const { return (const BogVertex*)((const char*)this + offsetVertices); }
    const Vector4* GetPlanes() const { return (const Vector4*)((const char*)this + offsetPlanes); }
};
DECOMP_SIZE_ASSERT(BOG_HEADER, 0x30);

class Bog { // NAME: proto-pdb:default.pdb
public:
    Bog(void* fileImage);
    BogNode* GetRoot();
    unsigned int GetMaxTriCount() const;
    unsigned int GetFlags() const;
    const BogVertex* GetVertices() const;
    unsigned int SortGeometry(const Vector3& camPos, BogTriangle* dest) const;

private:
    BOG_HEADER* _bog;                  // 0x00
    D3DVertexBuffer _vb;               // 0x04
};
DECOMP_SIZE_ASSERT(Bog, 0x10);

// FUNCTION: USA 0x000DF3B0
// PROTOTYPE: PREVIEW 0x004CA787 identical
// NAME: proto-pdb:default.pdb
BogNode* Bog::GetRoot()
{
    return _bog ? _bog->GetRootNode() : 0;
}

// FUNCTION: USA 0x000DF3BF
// PROTOTYPE: PREVIEW 0x004CA796 identical
// NAME: proto-pdb:default.pdb
unsigned int Bog::GetMaxTriCount() const
{
    return _bog ? _bog->numTriangles : 0;
}

// FUNCTION: USA 0x000DF3CC
// PROTOTYPE: PREVIEW 0x004CA7A3 identical
// NAME: proto-pdb:default.pdb
unsigned int Bog::GetFlags() const
{
    return _bog ? _bog->flags : 0;
}

// FUNCTION: USA 0x000DF3D9
// PROTOTYPE: PREVIEW 0x004CA7B0 identical
// NAME: proto-pdb:default.pdb
const BogVertex* Bog::GetVertices() const
{
    return _bog ? _bog->GetVertices() : 0;
}

// FUNCTION: USA 0x000DF3E8
// PROTOTYPE: PREVIEW 0x004CA7BF identical
// NAME: proto-pdb:default.pdb
Bog::Bog(void* fileImage)
{
    _bog = (BOG_HEADER*)fileImage;
    // !FAKE: c1xx front end; stand-in bool; retail lays the else block first and reloads ecx before GetVertices
    // (if/else forms 76.85, 4.3 T16.c5; 5.2 T12.c16 probe: byte-equal)
    bool v0 = _bog->magic == 0x20474F42 && _bog->version == 2;
    if (!v0) {
        _bog = 0;
    } else {
        memset(&_vb, 0, sizeof(_vb));
        _vb.Common = 1;
        D3DResource_Register(&_vb, (void*)GetVertices());
    }
}

// FUNCTION: USA 0x000DF42A
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 99.56, bytes mismatch: the 7 side-array byte accesses encode [ecx+ebx] (base = top), retail
// [ebx+ecx] (base = the array; the prototype too); forms tried: char, v3[v2], top declared first, ++/-- in subscripts,
// const pointers, sides declared first; 7.2 T11.c1: probe 0x00141C10 now pinned; do-while, (int) address both
// orders, `register` sides all 99.56, SIB base/index ignores source form (C0195); need: unknown lever
unsigned int Bog::SortGeometry(const Vector3& camPos, BogTriangle* dest) const
{
    if (!_bog)
        return 0;
    // !FAKE: c1xx front end; neutral stand-ins; the PDB records no local for the node stack, its sides or its top
    unsigned int v0 = _bog->maxDepth * 2 + 1;
    const BogNode** v1 = (const BogNode**)_alloca(v0 * sizeof(BogNode*));
    unsigned char* v2 = (unsigned char*)_alloca(v0);
    int v3 = 0;
    v1[0] = _bog->GetRootNode();
    v2[0] = 0;
    unsigned int trisAdded = 0;
    while (v3 >= 0) {
        unsigned char v4 = v2[v3];
        const BogNode* v5 = v1[v3];
        v3--;
        if (v4 == 0) {
            const Vector4& v6 = _bog->GetPlanes()[v5->planeID];
            if (v6.z * camPos.z + v6.y * camPos.y + v6.x * camPos.x + v6.w >= 0.0f) {
                const BogNode* v7 = v5->GetFrontChild();
                if (v7) {
                    v3++;
                    v1[v3] = v7;
                    v2[v3] = 0;
                }
                if (v5->numTrisFront) {
                    v3++;
                    v1[v3] = v5;
                    v2[v3] = 1;
                }
                v7 = v5->GetBackChild();
                if (v7) {
                    v3++;
                    v1[v3] = v7;
                    v2[v3] = 0;
                }
            } else {
                const BogNode* v7 = v5->GetBackChild();
                if (v7) {
                    v3++;
                    v1[v3] = v7;
                    v2[v3] = 0;
                }
                if (v5->numTrisBack) {
                    v3++;
                    v1[v3] = v5;
                    v2[v3] = 2;
                }
                v7 = v5->GetFrontChild();
                if (v7) {
                    v3++;
                    v1[v3] = v7;
                    v2[v3] = 0;
                }
            }
        } else {
            const BogTriangle* tris;
            unsigned int numTris;
            if (v4 == 1) {
                tris = v5->GetFrontTriangles();
                numTris = v5->numTrisFront;
            } else {
                tris = v5->GetBackTriangles();
                numTris = v5->numTrisBack;
            }
            for (unsigned int i = 0; i < numTris; i++)
                dest[trisAdded++] = tris[i];
        }
    }
    return trisAdded;
}
#endif
