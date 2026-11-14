// HEADER: SDK stand-in; named for PDB class tWAVEFORMATEX; no file recorded
// NAMES: proto-pdb:default.pdb
// Partial: declares only what matched units use so far.
#ifndef XDK_TWAVEFORMATEX_H
#define XDK_TWAVEFORMATEX_H

#pragma pack(push, 1)
struct tWAVEFORMATEX {
    unsigned short wFormatTag;         // 0x00
    unsigned short nChannels;          // 0x02
    unsigned long nSamplesPerSec;      // 0x04
    unsigned long nAvgBytesPerSec;     // 0x08
    unsigned short nBlockAlign;        // 0x0C
    unsigned short wBitsPerSample;     // 0x0E
    unsigned short cbSize;             // 0x10
};
#pragma pack(pop)
DECOMP_SIZE_ASSERT(tWAVEFORMATEX, 0x12);

#endif
