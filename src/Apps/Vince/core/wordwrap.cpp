// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"

extern float (*GetWidthW)(unsigned short);
extern unsigned int (*Reserved)();

// FUNCTION: USA 0x001376D9
void WordWrap_SetCallback(float (*pGetWidthW)(unsigned short), unsigned int (*pReserved)())
{
    if (pGetWidthW)
        GetWidthW = pGetWidthW;
    if (pReserved)
        Reserved = pReserved;
}
