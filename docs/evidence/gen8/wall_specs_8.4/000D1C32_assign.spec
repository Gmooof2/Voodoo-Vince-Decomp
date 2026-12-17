# 8.4 T11.c2: 0x000D1C32 RumbleResource::GenSamples, assign lever (initialised adsr floats split in place)
{
    "base": [],
    "assign": [
        ('        float attackt = block->GetFloatRecord("attacktime", 0.0);',
         '        float attackt; // !FAKE: assigned, not initialised\n        attackt = block->GetFloatRecord("attacktime", 0.0);'),
        ('        float decayt = block->GetFloatRecord("decaytime", 0.0);',
         '        float decayt;\n        decayt = block->GetFloatRecord("decaytime", 0.0);'),
        ('        float sustaint = block->GetFloatRecord("sustaintime", 0.0);',
         '        float sustaint;\n        sustaint = block->GetFloatRecord("sustaintime", 0.0);'),
        ('        float releaset = block->GetFloatRecord("releasetime", 0.0);',
         '        float releaset;\n        releaset = block->GetFloatRecord("releasetime", 0.0);')],
}
