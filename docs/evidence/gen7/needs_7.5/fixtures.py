"""7.5 T4.c1: fixtures for `naming_levers.py --needs-control` (known answers 1 and 2). Usage: `PY fixtures.py` from any
directory; writes fixture_bubbatrap.json and fixture_mixed.json beside this file. VAs, names, statuses, off/kind only
(D46): no bytes. Per fixture: the row's sites (off, kind, target) from derived/candidates/candidates.jsonl (retail-byte
facts, the same at both commits), each target's status as candidates.resolve_target reads it from config/retail/symbols.txt
+ symbols_pin.txt at the fixture's commit (`git show`; member extents not replayed: exact VA, else a sized data extent),
`self`/`constant` kept from the candidates row; the row's pool_notes entry at that commit (NOTES by symbol, else NOTES_VA);
pins at each note token VA then. BubbaTrap ctor 0x0003E1A5 at 7.4 T9's close 0011d3c2f (matched since); mixed row: a live
held row with one unresolved and one provisional target, at the commit HEAD was when this ran."""
import json
import re
import subprocess
import sys
import tomllib
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
sys.path.insert(0, str(REPO / "tools"))
import candidates  # noqa: E402
import name_sites  # noqa: E402  (safe: D46 mask for ??_C@ names)

T9 = "0011d3c2f94b237e4877c23c41fdcc4760567213"  # 7.4 T9 close: `git log --oneline --grep T9 -- phase-ends/` in 7.4
BUBBA = 0x0003E1A5
MIXED = 0x000DDA7D  # Matrix::Euler: unresolved 0x001EC620, provisional 0x00141EA8 at HEAD 9d45f41c7
VA_RE = re.compile(r"(?<![+\w])0x[0-9A-Fa-f]{5,8}\b")


def show(rev, path):
    return subprocess.run(["git", "-C", str(REPO), "show", f"{rev}:{path}"], capture_output=True, text=True,
                          encoding="utf-8", check=True).stdout


def tables(rev):
    funcs, data, lines = {}, [], {}
    for path in ("config/retail/symbols.txt", "config/retail/symbols_pin.txt"):
        for ln in show(rev, path).splitlines():
            if not ln.strip() or ln.startswith("#"):
                continue
            f = ln.split()
            va, kind, size, name, status = int(f[0], 16), f[1], f[2], " ".join(f[3:-2]), f[-1]
            lines.setdefault(va, []).append({"name": name_sites.safe(name), "kind": kind, "status": status})
            if kind == "func":
                funcs[va] = {"name": name, "status": status}
            else:
                data.append((va, va + (int(size, 16) if size != "-" else 1), status, name))
    return funcs, sorted(data), lines


def fixture(rev, va, why):
    row = next(r for r in candidates.load_jsonl(candidates.need(candidates.OUT)) if r["va"] == va)
    funcs, data, lines = tables(rev)
    sites = []
    for s in row["sites"]:
        t = s["target"]
        if s["resolved"] in ("self", "constant"):
            st, owner, oname = s["resolved"], None, None
        elif t in funcs:
            st, owner, oname = funcs[t]["status"], t, funcs[t]["name"]
        else:
            d = [x for x in data if x[0] <= t < x[1]]
            st, owner, oname = (d[-1][2], d[-1][0], d[-1][3]) if d else (None, None, None)
        sites.append({"off": s["off"], "kind": s["kind"], "target": f"0x{t:08X}", "status": st,
                      "owner": f"0x{owner:08X}" if owner is not None else None, "oname": name_sites.safe(oname) if oname else None,
                      "accepted": bool(st is not None and candidates.accepted(st, t, funcs))})
    pn = tomllib.loads(show(rev, "config/pool_notes.toml"))
    note = pn["NOTES"].get(row["symbol"])
    nkey = row["symbol"]
    if note is None:
        nkey = next((k for k in pn["NOTES_VA"] if int(k, 16) == va), None)
        note = pn["NOTES_VA"].get(nkey) if nkey else None
    toks = sorted({int(x, 16) for x in VA_RE.findall(note[1])}) if note else []
    return {"why": why, "commit": rev, "va": f"0x{va:08X}", "symbol": row["symbol"], "name": sorted(row["names"])[0],
            "size": row["size"], "lane": row.get("lane", "identical"), "sites": sites,
            "note": {"key": nkey, "bucket": note[0], "text": note[1]} if note else None,
            "token_pins": {f"0x{t:08X}": lines.get(t, []) for t in toks}}


def main():
    head = subprocess.run(["git", "-C", str(REPO), "rev-parse", "HEAD"], capture_output=True, text=True,
                          check=True).stdout.strip()
    out = {"fixture_bubbatrap.json": fixture(T9, BUBBA, "known answer 1: two needs, from its pool_notes need clauses"),
           "fixture_mixed.json": fixture(head, MIXED, "known answer 2 fallback: one unresolved + one provisional target")}
    for name, fx in out.items():
        (HERE / name).write_text(json.dumps(fx, indent=1, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
        print("wrote", name, fx["va"], fx["name"], "sites", len(fx["sites"]), "note", bool(fx["note"]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
