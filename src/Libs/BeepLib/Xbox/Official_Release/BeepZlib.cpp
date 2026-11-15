
typedef void *voidpf;

void BeepFree(void *ptr); // NAME: proto-pdb:default.pdb
void *BeepCalloc(unsigned int num, unsigned int size, const char *file, int line); // NAME: proto-pdb:default.pdb
void *BeepMalloc(unsigned int size, const char *file, int line); // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x00039184
// NAME: proto-pdb:default.pdb
extern "C" void *BeepZLIB_Alloc(int bytes, const char *file, int line)
{
    return BeepMalloc(bytes, file, line);
}

// FUNCTION: USA 0x00039189
// NAME: proto-pdb:default.pdb
extern "C" void BeepZLIB_Free(void *p)
{
    BeepFree(p);
}

// FUNCTION: USA 0x0003918E
// PROTOTYPE: PREVIEW 0x00427885 identical
// NAME: proto-pdb:default.pdb
extern "C" voidpf zcalloc(voidpf opaque, unsigned items, unsigned size)
{
    return BeepCalloc(items, size, "BeepZlib.cpp", 35);
}

// FUNCTION: USA 0x000391A6
// PROTOTYPE: PREVIEW 0x0042789D identical
// NAME: proto-pdb:default.pdb
extern "C" void zcfree(voidpf opaque, voidpf ptr)
{
    BeepFree(ptr);
}
