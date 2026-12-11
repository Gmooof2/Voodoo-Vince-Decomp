"""7.3 T5.c1 P4: census of retail reads of a global (default g_swamp) and the gap between consecutive reads.

Every `func` row of config/retail/symbols.txt is decoded (iced-x86, retail XBE bytes [va, va+size)). A read is an
instruction whose used memory (InstructionInfoFactory) reads the absolute address VA (no base/index). For each pair
of consecutive reads in address order in one function the gap is classed, first that applies:
  call   - a call instruction between
  store  - a memory write (not push/call stack traffic) between
  branch - no call/store, but a branch or a branch target lies between (paths may differ: not a plain CSE)
  nothing- straight-line redundant reload
Rows are tagged matched when their VA is in config/matched_set.toml. Prints VAs/names/counts only (D46).
Usage: PY gswamp_census.py [--va 0x002369CC] [--list-unmatched]
"""
import argparse
import re
import sys
import tomllib
from pathlib import Path

REPO = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(REPO / "tools"))
import vv_inputs  # noqa: E402
import xbe_info  # noqa: E402
from iced_x86 import Decoder, FlowControl, InstructionInfoFactory, Mnemonic, OpAccess, Register  # noqa: E402

READS = (OpAccess.READ, OpAccess.COND_READ, OpAccess.READ_WRITE, OpAccess.READ_COND_WRITE)
WRITES = (OpAccess.WRITE, OpAccess.COND_WRITE, OpAccess.READ_WRITE, OpAccess.READ_COND_WRITE)
BRANCH = (FlowControl.CONDITIONAL_BRANCH, FlowControl.UNCONDITIONAL_BRANCH, FlowControl.INDIRECT_BRANCH,
          FlowControl.RETURN)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--va", default="0x002369CC")
    ap.add_argument("--list-unmatched", action="store_true")
    a = ap.parse_args()
    gva = int(a.va, 16)
    xb = vv_inputs.input_path("retail_xbe", cfg=vv_inputs.load_config(None)).read_bytes()
    x = xbe_info.parse_xbe(xb)
    matched = {f["va"] for f in tomllib.loads((REPO / "config/matched_set.toml").read_text(encoding="utf-8"))
               .get("function", [])}
    funcs = []
    for ln in (REPO / "config/retail/symbols.txt").read_text(encoding="utf-8").splitlines():
        m = re.match(r"0x([0-9A-F]{8}) func 0x([0-9a-fA-F]+) (\S+)", ln)
        if m:
            funcs.append((int(m.group(1), 16), int(m.group(2), 16), m.group(3)))
    fac = InstructionInfoFactory()
    counts = {"call": 0, "store": 0, "branch": 0, "nothing": 0}
    mcounts = dict.fromkeys(counts, 0)
    nfunc = nmatched = nloads = 0
    rows = []
    for va, size, name in funcs:
        off = xbe_info.va_to_off(x, va)
        if off is None:
            continue
        ins = list(Decoder(32, xb[off:off + size], ip=va))
        targets = {i.near_branch_target for i in ins if i.flow_control in (FlowControl.CONDITIONAL_BRANCH,
                                                                           FlowControl.UNCONDITIONAL_BRANCH)}
        loads, events = [], []
        for i in ins:
            info = fac.info(i)
            rd = False
            st = False
            for mem in info.used_memory():
                if mem.base == Register.NONE and mem.index == Register.NONE and mem.displacement == gva \
                        and mem.access in READS:
                    rd = True
                if mem.access in WRITES and i.mnemonic not in (Mnemonic.PUSH, Mnemonic.CALL):
                    st = True
            if rd:
                loads.append(i.ip)
            if i.flow_control == FlowControl.CALL or i.flow_control == FlowControl.INDIRECT_CALL:
                events.append((i.ip, "call"))
            elif st and not rd:
                events.append((i.ip, "store"))
            if i.flow_control in BRANCH:
                events.append((i.ip, "branch"))
        if not loads:
            continue
        nfunc += 1
        ism = va in matched
        nmatched += ism
        nloads += len(loads)
        cls_here = []
        for p, q in zip(loads, loads[1:]):
            kinds = {k for ip, k in events if p < ip < q}
            if any(p < t <= q for t in targets):
                kinds.add("branch")
            c = next(k for k in ("call", "store", "branch", "nothing") if k in kinds or k == "nothing")
            counts[c] += 1
            if ism:
                mcounts[c] += 1
            cls_here.append((p, q, c))
        rows.append((va, name, ism, len(loads), cls_here))
    print(f"global {gva:#010x}: {nfunc} functions read it ({nmatched} matched), {nloads} reads")
    print("pairs all:     " + " ".join(f"{k} {v}" for k, v in counts.items()))
    print("pairs matched: " + " ".join(f"{k} {v}" for k, v in mcounts.items()))
    fn_nothing = [r for r in rows if any(c == "nothing" for *_, c in r[4])]
    fn_call = [r for r in rows if any(c == "call" for *_, c in r[4])]
    print(f"functions with a straight-line redundant reload: {len(fn_nothing)} "
          f"({sum(r[2] for r in fn_nothing)} matched); with a reload after a call: {len(fn_call)} "
          f"({sum(r[2] for r in fn_call)} matched)")
    print("== matched rows with a redundant reload (nothing between)")
    for va, name, ism, n, cl in fn_nothing:
        if ism:
            print(f"  {va:#010x} {name} " + " ".join(f"{p:#x}->{q:#x}" for p, q, c in cl if c == "nothing"))
    print("== matched rows with a reload after a call (call between)")
    for va, name, ism, n, cl in fn_call:
        if ism:
            print(f"  {va:#010x} {name} pairs {sum(c == 'call' for *_, c in cl)}")
    if a.list_unmatched:
        print("== unmatched rows with a redundant reload")
        for va, name, ism, n, cl in fn_nothing:
            if not ism:
                print(f"  {va:#010x} {name} " + " ".join(f"{p:#x}->{q:#x}" for p, q, c in cl if c == "nothing"))
        print("== unmatched rows with a reload after a call")
        for va, name, ism, n, cl in fn_call:
            if not ism:
                print(f"  {va:#010x} {name} pairs {sum(c == 'call' for *_, c in cl)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
