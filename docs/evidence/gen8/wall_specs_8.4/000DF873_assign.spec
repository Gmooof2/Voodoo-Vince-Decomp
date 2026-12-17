# 8.4 T11.c2: 0x000DF873 BSPnode::SphereHitTag, assign lever (initialised pct, bInside split into declaration + assignment)
{
    "base": [],
    "assign": [(
        '        float pct = -3.402823466e+38f;\n        bool bInside = true;',
        '        float pct; // !FAKE: assigned, not initialised\n        pct = -3.402823466e+38f;\n'
        '        bool bInside; // !FAKE: assigned, not initialised\n        bInside = true;')],
}
