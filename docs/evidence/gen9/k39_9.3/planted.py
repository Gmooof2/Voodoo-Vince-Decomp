"""9.3 T5 (written by T5.c1): statics.md part d's 7 planted `_placed` cases (a `.bss` of ours) through tracked relink and the copy.
Expect: tracked refuses 7; copy admits only the 2 tail VAs. exit 0 when both hold, else 1."""
import contextlib
import importlib.util
import io
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]


def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


if len(sys.argv) != 2:  # 9.3 T5: the changed copy (tools/relink.py with k39_9.3.patch.txt applied) is the argument
    raise SystemExit("usage: planted.py <patched relink.py>")
copy = load("relink_t5c1", Path(sys.argv[1]).resolve())
tracked = load("relink_tracked", REPO / "tools" / "relink.py")
cfg = copy.vv_inputs.load_config(None)
rx = copy.vv_inputs.input_path("retail_xbe", cfg=cfg).read_bytes()
layout = copy._retail_layout(rx)[0]
d = next(s for s in layout if s["name"] == ".data")
lo, raw_end, v_end = d["va"], d["va"] + d["raw"], d["va"] + d["vsize"]
x = copy.xbe_info.parse_xbe(rx)


def word(va):
    return struct.unpack_from("<I", rx, copy.xbe_info.va_to_off(x, va))[0]


def find(pred, step=4):
    va = lo
    while va + 8 <= raw_end:
        if pred(va):
            return va
        va += step
    raise SystemExit(f"planted: no .data VA for a case")


cases = [  # (label, va, size, copy should admit)
    ("tail _searchMe", 0x00238C20, 4, True),
    ("tail _g_CurrentFont", 0x00239964, 4, True),
    ("stored zero w8", find(lambda v: word(v) == 0 and word(v + 4) == 0), 8, False),
    ("stored non-zero w4", find(lambda v: word(v) != 0), 4, False),
    ("zero then non-zero w8", find(lambda v: word(v) == 0 and word(v + 4) != 0), 8, False),
    ("straddling raw end", raw_end - 4, 8, False),
    ("past vsize end", v_end - 4, 8, False),
]
print(f".data va 0x{lo:08X} raw end 0x{raw_end:08X} vsize end 0x{v_end:08X}")
ok = True
for label, va, size, want in cases:
    res = []
    for m in (tracked, copy):
        lay = m._retail_layout(rx)[0]
        buf = io.StringIO()
        try:
            with contextlib.redirect_stderr(buf):
                r = m._placed(Path("plant.obj"), lay, ".bss", va, {"size": size}, 1)
            res.append(f"admit sec {r['sec']} rsec {r['rsec']} bss {r.get('bss', False)}")
        except SystemExit:
            res.append("refuse " + buf.getvalue().strip())
    good = res[0].startswith("refuse") and res[1].startswith("admit") == want
    ok = ok and good
    print(f"{label} 0x{va:08X} w{size}: tracked {res[0]} | copy {res[1]} | {'OK' if good else 'FAIL'}")
print(f"planted: {'OK' if ok else 'FAIL'}")
sys.exit(0 if ok else 1)
