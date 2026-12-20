// NAMES: proto-pdb:default.pdb
#include "../include/decomp.h"
#include "Libs/Swamp/include/Swamp.h"
#include "local.h"
#include <string>
#include <vector>
/* block comment T1.c1
   still block */
class Fwd;
class Base { // NAME: proto-pdb:default.pdb
public:
    int a; // 0x00
    char _pad04[0x4];
    int field_8; // 0x08
};
struct Derived
    : public Base
{
    float f; // 0x0C
};
static int s_var = 3;
static inline int Helper(int x)
{
    return x; // 2 probes, fable
}
static int Decl(int);
namespace std {
inline void swap2(int& a, int& b) { int t = a; a = b; b = t; }
}
// above the matched function, task T12.c29 and C0220 and D78
// FUNCTION: USA 0x00125F88
// NAME: proto-pdb:default.pdb
void GameOptions::BackupState()
{
    const char* s = "not // a comment";
    // !FAKE: c2 register allocation; hand form of a+b; no before/after recorded
    // Stands in for: a + b
    int v0 = 1; // !FAKE: c2; dummy local; match_one 97.1 -> 100.0
    // objdiff note 1a2b3c4d in body
}

// file-scope free text R5.1-023 V9.4-Z
// FUNCTION: USA 0x00000001
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING // draft header comment
// best: match_one objdiff 100.0, bytes match (T3.c4)
// continuation of best, 3 attempts, opus
#if 1
// nested if inside draft, gemini
#else
// nested else inside draft
#endif
void Draft()
{
    int x = 0; // !FAKE: c2 block layout; reordered statement; no before/after recorded
}
#else
// else branch of ifdef NON_MATCHING: compiled code, not draft
#endif
#ifndef NON_MATCHING
// ifndef branch: compiled
#else
// else of ifndef: draft
#endif
#if 0
// dead
#endif
