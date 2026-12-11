# FireFlyResource ctor early-return forms (T5.c2 scratch)
import sys
out = sys.argv[1]
cur = ("    if (_bin) {\n        if (_bin->id != 0x594C4646 || _bin->version != 3 || _bin->dataSize != 0x14C) // retail constants\n"
       "            _bin = 0;\n        if (_bin)\n            _valid = true;\n    }\n")
c = "_bin->id != 0x594C4646 || _bin->version != 3 || _bin->dataSize != 0x14C"
spec = {
 "r1": [(cur, "    if (_bin) {\n        if (%s) {\n            _bin = 0;\n            return;\n        }\n        _valid = true;\n    }\n" % c)],
 "r2": [(cur, "    if (!_bin)\n        return;\n    if (%s) {\n        _bin = 0;\n        return;\n    }\n    _valid = true;\n" % c)],
 "r3": [(cur, "    if (_bin) {\n        if (%s) {\n            _bin = 0;\n            return;\n        }\n        if (_bin)\n            _valid = true;\n    }\n" % c)],
 "r4": [(cur, "    if (_bin == 0)\n        return;\n    if (%s)\n        _bin = 0;\n    else\n        _valid = true;\n" % c)],
}
open(out, "w").write(repr(spec))
