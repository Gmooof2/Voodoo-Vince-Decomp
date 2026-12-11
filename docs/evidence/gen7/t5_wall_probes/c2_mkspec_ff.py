# FireFlyResource ctor 2x2 (T5.c2 scratch)
import sys
out = sys.argv[1]
cur = ("    if (_bin) {\n        if (_bin->id != 0x594C4646 || _bin->version != 3 || _bin->dataSize != 0x14C) // retail constants\n"
       "            _bin = 0;\n        if (_bin)\n            _valid = true;\n    }\n")
a1 = ("    if (_bin) {\n        if (_bin->id != 0x594C4646 || _bin->version != 3 || _bin->dataSize != 0x14C) // retail constants\n"
      "            _bin = 0;\n        else\n            _valid = true;\n    }\n")
a2 = ("    if (_bin) {\n        if (_bin->id == 0x594C4646 && _bin->version == 3 && _bin->dataSize == 0x14C) // retail constants\n"
      "            _valid = true;\n        else\n            _bin = 0;\n    }\n")
blk_old = ("    {\n        SwampString shortname = BeepLib::StripPath(name);\n"
           "        HottieRawData rawData = g_swamp->_fireFlyManager->GetDataInBundle(shortname);\n"
           "        _bin = (const FFlyBinFile*)rawData.data;\n    }\n")
blk_new = ("    SwampString shortname = BeepLib::StripPath(name);\n"
           "    HottieRawData rawData = g_swamp->_fireFlyManager->GetDataInBundle(shortname);\n"
           "    _bin = (const FFlyBinFile*)rawData.data;\n")
B = [(blk_old, blk_new)]
spec = {"A0B0": [], "A1B0": [(cur, a1)], "A2B0": [(cur, a2)],
        "A0B1": B, "A1B1": [(cur, a1)] + B, "A2B1": [(cur, a2)] + B}
open(out, "w").write(repr(spec))
