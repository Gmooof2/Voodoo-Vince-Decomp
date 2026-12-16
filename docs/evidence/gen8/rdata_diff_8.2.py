# 8.2 T12.c1: list differing dwords of .rdata between retail and a relinked xbe (VAs + target names only)
import pathlib, struct, sys
ROOT = pathlib.Path(__file__).resolve().parents[3]  # usage: PY <this> <relinked.xbe> (precheck with PRECHECK_KEEP=1)
sys.path.insert(0, str(ROOT / "tools"))
import vv_inputs, xbe_info
rd = vv_inputs.input_path("retail_xbe").read_bytes(); ld = pathlib.Path(sys.argv[1]).read_bytes()
rx = xbe_info.parse_xbe(rd); lx = xbe_info.parse_xbe(ld)
names = {}
for f in ("symbols.txt", "symbols_pin.txt"):
    for ln in (ROOT / "config/retail" / f).read_text(encoding="utf-8").splitlines():
        w = ln.split()
        if len(w) >= 4 and w[0].startswith("0x"):
            names.setdefault(int(w[0], 16), []).append(w[3])
sec = [s for s in rx["sections"] if s.get("name") == ".rdata"][0]
va0 = sec["virtualAddr"]; n = sec["rawSize"]
ro = xbe_info.va_to_off(rx, va0); lo = xbe_info.va_to_off(lx, va0)
done = set()
for i in range(n):
    if rd[ro + i] != ld[lo + i]:
        a = (i // 4) * 4
        if a in done: continue
        done.add(a)
        r = struct.unpack_from("<I", rd, ro + a)[0]; o = struct.unpack_from("<I", ld, lo + a)[0]
        print(f"0x{va0 + a:08X} retail->{r:08X} {names.get(r, ['?'])[-1][:60]} | ours->{o:08X} {names.get(o, ['?'])[-1][:60]}")
