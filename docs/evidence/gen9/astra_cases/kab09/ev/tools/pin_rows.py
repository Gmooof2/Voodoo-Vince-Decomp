# 8.2 T6 (D140 (iv)): hand lines whose (iv) is uncomputable, allowed by (va, name) -> why (slot_pins_8.2.md:76-96).
# A later accepted pin of the base ??_7 makes a line computable; State.iv_uncomputable is the copy a control patches.
# 8.3 T11 (V8.3-R13, W5): narrowed from 7 to the 2 lines still waived. Dropped, computable since re-cut t83r's
# class V rows (SwampSceneNode ??_7 0x001EAFDC, ActivatorMain ??_7 0x001EF888): 0x000946F7 Render and
# UpdateAnimation@SwampSceneNode, 0x0011C7BC Update@SwampSceneNode, 0x001080C6 FrameTick and 0x001083E6
# Message@ActivatorMain.
IV_UNCOMPUTABLE = {
    (0x00037178, "?Write@ZipFileHandler@@UAE_NPBXI@Z"):
        "fold (3 publics) at MemoryFileHandler slot 0; ZipFileHandler's proto slot 0 holds another public "
        "(base-proto-slot-other-public); matched (D123)",
    (0x00138E4E, "?GetDefaultState@BasicDoorMain@@UBEHXZ"):
        "fold (4 publics); BasicDoorMain has no accepted retail ??_7 (no-accepted-retail-vt)",
}
PP = "proto-pdb-public+"
