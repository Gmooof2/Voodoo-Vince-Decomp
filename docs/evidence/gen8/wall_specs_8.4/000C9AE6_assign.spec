# 8.4 T11.c2: 0x000C9AE6 RegionTrigger::Save, assign lever (initialised array split into declaration + assignments)
{
    "base": [],
    "assign": [(
        '    const char* typeStrings[6] = { "Cube", "Plane", "Sphere", "Cube", "Cylinder", "Other" };',
        '    const char* typeStrings[6]; // !FAKE: assigned, not initialised\n'
        '    typeStrings[0] = "Cube";\n    typeStrings[1] = "Plane";\n    typeStrings[2] = "Sphere";\n'
        '    typeStrings[3] = "Cube";\n    typeStrings[4] = "Cylinder";\n    typeStrings[5] = "Other";')],
}
