# 8.4 T11.c2: 0x000C9AE6 RegionTrigger::Save, shared lever (one assigned local for the Save() temp; retail gives it typeStrings' dead slot)
{
    "base": [],
    "shared": [(
        '    s += GetScript()->Save();',
        '    SwampString v0; // !FAKE: assigned, not initialised: holds the Save() result\n'
        '    v0 = GetScript()->Save();\n'
        '    s += v0;')],
}
