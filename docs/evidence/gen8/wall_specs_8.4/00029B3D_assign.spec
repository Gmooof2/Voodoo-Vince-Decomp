# 8.4 T11.c2: 0x00029B3D WindyBits::Render, assign lever (Opus: `Matrix view; view = ...`; in this draft view is already
# uninitialised, so the initialised Matrix viewproj is split)
{
    "base": [],
    "assign": [(
        '        Matrix viewproj = v0;',
        '        Matrix viewproj; // !FAKE: assigned, not initialised\n        viewproj = v0;')],
}
