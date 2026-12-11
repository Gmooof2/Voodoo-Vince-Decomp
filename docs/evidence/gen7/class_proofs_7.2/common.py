"""7.2 T3.c3 scratch: shared helpers for check_v.py and check_s.py (read-only over the repo; writes only beside itself).
State = tools/pin_rows.State (the gate's own parse of PDB, PE, XBE, symbols.txt, symbols_pin.txt)."""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
sys.path.insert(0, str(REPO / "tools"))
import pin_rows  # noqa: E402

CAND = REPO / "derived" / "candidates" / "candidates.jsonl"


def state():
    return pin_rows.state(None)


def accepted_vas(s, name):
    """Retail VAs carrying `name` with an accepted status: symbols.txt (every status is a resolving one for
    candidates), or a pin row with an ACCEPTED_STATUS and no fail."""
    out = set(s.sy_name.get(name, ()))
    for r in s.by_row_name.get(name, ()):
        if r.get("status") in pin_rows.ACCEPTED_STATUS and not r["fails"] and r.get("va") is not None:
            out.add(r["va"])
    return out


def retail_size(s, name, va, proto_len):
    """Size of a retail function row: symbols_pin size, else symbols.txt size, else the proto proc length."""
    for r in s.by_row_name.get(name, ()):
        if r.get("va") == va and r.get("size"):
            return r["size"]
    return SYMSIZE(s).get((va, name)) or proto_len


_SYMSIZE = {}


def SYMSIZE(s):
    if id(s) not in _SYMSIZE:
        d = {}
        for _i, _ln, f in pin_rows.table_lines(pin_rows.SYMS):
            if f[1] == "func" and f[2] != "-":
                d[(int(f[0], 16), " ".join(f[3:-2]))] = int(f[2], 16)
        _SYMSIZE[id(s)] = d
    return _SYMSIZE[id(s)]


def proc_at(s, va):
    """Proto proc (start, length) containing va, else None."""
    import bisect
    if not hasattr(s, "_proc_sorted"):
        s._proc_sorted = sorted(s.procs)
    i = bisect.bisect_right(s._proc_sorted, va) - 1
    if i >= 0:
        p = s._proc_sorted[i]
        if p <= va < p + s.procs[p]:
            return p, s.procs[p]
    return None


def freed_rows(settled_vas, matched):
    """candidates.jsonl rows not in matched (symbol), whose only failing check is reloc, whose sites have no
    unresolved target (resolved None), and whose provisional (site-corr) targets all lie in settled_vas.
    -> (freed [(va, symbol, lane)], blocked_by_settled_only_partly count)."""
    freed, partial = [], 0
    for ln in CAND.read_text(encoding="utf-8").splitlines():
        r = json.loads(ln)
        if r["symbol"] in matched:
            continue
        ch = r["checks"]
        if ch["reloc"]["pass"] or any(not ch[k]["pass"] for k in ch if k != "reloc"):
            continue
        prov = {x["target"] for x in r["sites"] if x.get("resolved") == "site-corr"}
        if not prov or any(x.get("resolved") is None for x in r["sites"]):
            continue
        if prov <= settled_vas:
            freed.append((r["va"], r["symbol"], r["lane"]))
        elif prov & settled_vas:
            partial += 1
    return sorted(freed), partial


def write_pin_copy(dst, edits):
    """Copy symbols_pin.txt to dst with edits {line number: new line or None (drop)}."""
    lines = pin_rows.PIN.read_text(encoding="utf-8").splitlines()
    out = []
    for i, ln in enumerate(lines, 1):
        if i in edits:
            if edits[i] is not None:
                out.append(edits[i])
        else:
            out.append(ln)
    Path(dst).write_text("\n".join(out) + "\n", encoding="utf-8")
    return Path(dst)


def row_line(r, name=None, tag=None, status=None):
    size = "-" if r["size"] is None else f"0x{r['size']:X}"
    return f"0x{r['va']:08X} {r['kind']} {size} {name or r['name']} {tag or r['tag']} {status or r['status']}"
