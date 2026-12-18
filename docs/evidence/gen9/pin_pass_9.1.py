"""9.1 T4.c1 (read-only, nothing applied): every existing naming and unit route run dry at HEAD, the 8.4 plateau's
642 route rows reconciled against what those routes give today, the 140 provisional rows traced to their blocking
pins, and K43's four held lines (packet_8.4/held.md P1-P3) drafted and tried on scratch copies.

Method: name_sites.py (default, --near, each --ambiguous class, --literal-content, --promote-data, --promote-corr
with and without --bss, --promote-class) and units_seed.py --route --class C (every class --help lists) run as
subprocesses, dry; every return code is checked (D26). Their proposal files are read for VAs, and the files a route
wrote under .run/ are deleted after. config/ is hashed before and after: a changed file stops the run. The 642 rows
come from docs/evidence/gen8/plateau_8.4_rows.md; HEAD's lane rows come from candidates.compute (in memory). The K43
lines are planted the way docs/evidence/gen8/packet_8.4/held.py plants (C0511; its helpers are imported): copies of
symbols_pin.txt, pin_hand.txt and compiler_pin.md under <scratch>/<trial>/, pin_rows State.replant over the copies.
A control trial (three wrong lines, C0514) must refuse all three or the run stops. Copies are deleted at the end.
Usage: pin_pass_9.1.py --scratch <dir under .run/>. Writes pin_pass_9.1.md beside it (prints whether it changed).
Exit 0 green; 2 a route failed, config changed, an evidence assertion or a control failed.
Prints names, VAs and counts only (D46); string and float literal names are never printed.
"""
import argparse
import copy
import hashlib
import importlib.util
import json
import re
import shutil
import subprocess
import sys
import tomllib
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[2]
OUT = HERE / "pin_pass_9.1.md"
PY = sys.executable
HEADING = "### Hand pins (9.1 T4)"
HTAG = "proto-pdb-public+retail-disasm"
FTAG = "proto-pdb-public+fold-alias+callee-bytes"
AMB = ["bracket", "fold-alias", "fold-k1", "k1", "D115", "D113", "caller-xref", "registerme", "abs-site"]
CLASSES = ["inconsistent", "end-ambiguous", "start-ambiguous", "near-identical", "identical", "excluded", "no-range",
           "near-edge"]
ROWS84 = REPO / "docs" / "evidence" / "gen8" / "plateau_8.4_rows.md"
HELD_MD = REPO / "docs" / "evidence" / "gen8" / "packet_8.4" / "held.md"
NS = REPO / "derived" / "name_sites"


def load(name, path):
    sp = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(sp)
    sp.loader.exec_module(m)
    return m


held = load("held_84", REPO / "docs" / "evidence" / "gen8" / "packet_8.4" / "held.py")  # puts tools/ on sys.path
hx = held.hx


def die(msg):
    print(f"REFUSED {msg}")
    sys.exit(2)


def masked(name):
    return "<literal name masked>" if name.startswith(("??_C@", "__real@")) else name


def cfg_hash():
    h = {}
    for f in sorted((REPO / "config").rglob("*")):
        if f.is_file():
            h[str(f.relative_to(REPO))] = hashlib.sha256(f.read_bytes()).hexdigest()
    return h


def run_tool(args):
    r = subprocess.run([PY] + args, cwd=REPO, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if r.returncode != 0:
        die(f"{' '.join(args)} exit {r.returncode}: {(r.stdout + r.stderr).strip()[-400:]}")
    return r.stdout


def pin_lines(path):
    """Pin-format file (VA kind size name tag status) -> [(va, name, kind, tag, status)]."""
    out = []
    for ln in Path(path).read_text(encoding="utf-8").splitlines():
        f = ln.split()
        if len(f) >= 6 and f[0].startswith("0x") and not ln.startswith("#"):
            out.append((int(f[0], 16), f[3], f[1], f[4], f[5]))
    return out


def written(out):
    """Files a route says it wrote under .run/ -> [Path]."""
    ps = re.findall(r"wrote (?:\d+ line\(s\) to )?(\.run/\S+\.txt)", out)
    return [REPO / p for p in dict.fromkeys(ps)]


# -- 1. dry runs

def dry_runs(pinset):
    R = {}  # route -> dict(summary, lines [(va, name, kind, tag, status)], new)
    print("PROGRESS: routes 1/24", flush=True)
    o = run_tool(["tools/name_sites.py"])
    ln = pin_lines(NS / "pins.txt")
    R["name_sites (default)"] = dict(summary=o.splitlines()[0], lines=ln)
    print("PROGRESS: routes 2/24", flush=True)
    o = run_tool(["tools/name_sites.py", "--near"])
    R["name_sites --near"] = dict(summary=o.splitlines()[0], lines=pin_lines(NS / "near_pins.txt"))
    near = {}
    for x in (NS / "near.jsonl").read_text(encoding="utf-8").splitlines():
        d = json.loads(x)
        near.setdefault(int(d["va"], 16), d)
    k = 2
    for c in AMB:
        k += 1
        print(f"PROGRESS: routes {k}/24", flush=True)
        o = run_tool(["tools/name_sites.py", "--ambiguous", c])
        files = written(o)
        main = [f for f in files if f.name == f"ambiguous_{c}.txt"]
        if len(main) != 1:
            die(f"--ambiguous {c}: proposal file not named in its output")
        lines = pin_lines(main[0])
        m = re.search(r"wrote (\d+) line\(s\)", o)
        if not m or int(m.group(1)) != len(lines):
            die(f"--ambiguous {c}: file has {len(lines)} lines, output says {m.group(1) if m else '?'}")
        R[f"name_sites --ambiguous {c}"] = dict(summary=" ".join(x.strip() for x in o.splitlines()[:2]),
                                                 lines=lines, wrote=files)
        for f in files:
            f.unlink()
    k += 1
    print(f"PROGRESS: routes {k}/24", flush=True)
    o = run_tool(["tools/name_sites.py", "--literal-content"])
    files = written(o)
    if len(files) != 1:
        die("--literal-content: proposal file not named in its output")
    lit = []
    for x in files[0].read_text(encoding="utf-8").splitlines():
        f = x.split()
        if f and f[0].startswith("0x"):
            lit.append((int(f[0], 16), f[4] if len(f) > 4 else "-", "data", "literal-content", f[1]))
    R["name_sites --literal-content"] = dict(summary=o.splitlines()[0], lines=lit, wrote=files)
    files[0].unlink()
    for args, key, fn in ((["--promote-data"], "name_sites --promote-data", "promote.jsonl"),
                          (["--promote-corr"], "name_sites --promote-corr", "corr.jsonl"),
                          (["--promote-corr", "--bss"], "name_sites --promote-corr --bss", "corr.jsonl"),
                          (["--promote-class"], "name_sites --promote-class", None)):
        k += 1
        print(f"PROGRESS: routes {k}/24", flush=True)
        o = run_tool(["tools/name_sites.py"] + args)
        js = []
        if fn:
            js = [json.loads(x) for x in (NS / fn).read_text(encoding="utf-8").splitlines() if x.strip()]
        passing = [(int(d["va"], 16), d.get("name", "-"), d.get("kind", "-"), d.get("route", "-"), "pass")
                   for d in js if d.get("verdict") == "pass"]
        R[key] = dict(summary=o.splitlines()[0], lines=passing, detail=[x.strip() for x in o.splitlines()[1:]
                                                                       if not x.startswith(("  wrote", "  would"))],
                      js=js)
    for c in CLASSES:
        k += 1
        print(f"PROGRESS: routes {k}/24", flush=True)
        o = run_tool(["tools/units_seed.py", "--route", "--class", c])
        m = re.search(rf"class {re.escape(c)}: (\d+) units; delink=true before (\d+), route releases (\d+), keeps (\d+)",
                      o)
        if not m:
            die(f"units_seed --class {c}: no summary line")
        rel = re.findall(r"^RELEASE (\S+)#(\d+) (0x[0-9A-F]+)-(0x[0-9A-F]+) (.*)$", o, re.M)
        keep = re.findall(r"^KEEP (\S+)#(\d+):", o, re.M)
        R[f"units_seed --route --class {c}"] = dict(
            summary=m.group(0), units=int(m.group(1)), before=int(m.group(2)), releases=int(m.group(3)),
            keeps=int(m.group(4)), rel=[(n, int(i), int(a, 16), int(b, 16), t) for n, i, a, b, t in rel],
            keep=[(n, int(i)) for n, i in keep], lines=[])
    for key, r in R.items():
        r["new"] = [x for x in r["lines"] if (x[0], x[1]) not in pinset]
    return R, near


# -- 2-3. the 642 and the 140

def rows84():
    out = []
    for ln in ROWS84.read_text(encoding="utf-8").splitlines():
        if not ln.startswith("- 0x"):
            continue
        f = ln[2:].split(" | ")
        if len(f) >= 5 and f[2] == "route":
            va, name = f[0].split(" ", 1)
            out.append(dict(va=int(va, 16), name=name, size=int(f[1]), sub=re.sub(r" \(.*", "", f[3]), src=f[4]))
    return out


def group(sub):
    if sub in ("landed; unit release", "pinned; unit release", "unit release"):
        return "unit release"
    if sub == "route provisional":
        return "provisional"
    if sub == "outside lane: name not admitted":
        return "near admit"
    return "smaller"


def blockers(r, ok):
    """Lane row sites whose target status the row's lane does not accept -> {va: status}."""
    return {s["target"]: s["resolved"] for s in r.get("sites", ()) if s.get("resolved") not in ok}


# -- 4-5. K43 lines and the scratch trial

def plant(p, st, scr, name, rows, hand_fold=False):
    """held.py's plant with the 9.1 heading: rows dicts va, name, size, kind ('hand' or 'fold'), bullet, before.
    hand_fold: also give the fold rows a pin_hand line (the brief's form, tried as a diagnostic)."""
    pr = p.pr
    d = Path(scr) / name
    d.mkdir(parents=True, exist_ok=True)
    pin_l = pr.PIN.read_text(encoding="utf-8").rstrip("\n").split("\n")
    hand_l = pr.HAND.read_text(encoding="utf-8").rstrip("\n").split("\n")
    ev_l = pr.EVID.read_text(encoding="utf-8").rstrip("\n").split("\n") + ["", HEADING, INTRO]
    pin_l.append("# 9.1 T4 K43 hand pins (packet_8.4/held.md P1-P3; pin_hand.txt; compiler_pin.md " + HEADING + ")")
    hand_l.append("# 9.1 T4: K43 lines (packet_8.4/held.md P2, P3 capacity; compiler_pin.md " + HEADING + ")")
    for e in rows:
        tag = HTAG if e["kind"] == "hand" else FTAG
        e["pinrow"] = f"{hx(e['va'])} func 0x{e['size']:X} {e['name']} {tag} disasm-verified"
        ev_l.append(e["bullet"])
        e["evline"] = len(ev_l)
        if e["kind"] == "hand" or hand_fold:
            e["handrow"] = "\t".join([hx(e["va"]), e["name"], "func", tag, "evidence-found",
                                      f"compiler_pin.md:{len(ev_l)} {HEADING}"])
            hand_l.append(e["handrow"])
        else:
            e["handrow"] = None
        if e.get("before"):
            hit = [i for i, x in enumerate(pin_l) if x.startswith(e["before"])]
            if len(hit) != 1:
                die(f"{name}: insert point `{e['before'][:60]}` matches {len(hit)} rows")
            pin_l.insert(hit[0], e["pinrow"])
        else:
            pin_l.append(e["pinrow"])
    pc, hc, ec = d / "symbols_pin.txt", d / "pin_hand.txt", d / "compiler_pin.md"
    pc.write_text("\n".join(pin_l) + "\n", encoding="utf-8", newline="\n")
    hc.write_text("\n".join(hand_l) + "\n", encoding="utf-8", newline="\n")
    ec.write_text("\n".join(ev_l) + "\n", encoding="utf-8", newline="\n")
    base_fail = set(st.row_fail_lines())
    s2 = copy.copy(st)
    s2.hand_path, s2.evid = hc, ec.read_text(encoding="utf-8")
    s2 = s2.replant(pc)
    new_fail = [x for x in s2.row_fail_lines() if x not in base_fail]
    for e in rows:
        line = pin_l.index(e["pinrow"]) + 1
        r = next((r for r in s2.rows if r["line"] == line), None)
        if r is None or r["name"] != e["name"]:
            die(f"{name}: planted row {e['name'][:40]} not found at line {line}")
        f = sorted(set(r["fails"] + [x.split(": ", 1)[-1][:110] for x in new_fail
                                      if hx(e["va"]) in x and e["name"][:20] in x]))
        e["verdict"] = "admitted" if not f else "refused: " + "; ".join(f)
    other = [x for x in new_fail if not any(hx(e["va"]) in x for e in rows)]
    stale = [x for x in new_fail if "hand-stale" in x]
    # the cut label at a fold VA is the last pin line there (C0199)
    labels = {}
    for x in pin_l:
        f = x.split()
        if len(f) >= 4 and f[0].startswith("0x") and not x.startswith("#"):
            labels[f[0]] = f[3]
    return other, stale, labels


INTRO = ("Hand lines for 9.1 T4 (K43: packet_8.4/held.md P1-P3; D156 fold alias, D103/C0130 fold alias, C0517 caller "
         "correspondence; docs/evidence/gen9/pin_pass_9.1.md). Addresses, names and counts only, no bytes (D46).")


def k43(p, st):
    lk = p.lk
    T = lk.tab(held.VCH)
    r1 = p.slots.triple(lk, T, held.VCH, 0x00, held.P1VA)
    if T["tva"] != held.VCH7 or r1["c3"] or not (r1["c1"] and r1["c2"]):
        die(f"P1 triple changed: {r1['c1']}{r1['c2']}{r1['c3']}")
    pv1 = T["slots"][0][0]
    pubs1 = sorted(st.pubs.get(pv1, ()))
    if pubs1 != ["??_EVinceCarryHeavy@@UAEPAXI@Z", "??_GVinceCarryHeavy@@UAEPAXI@Z"]:
        die(f"P1 proto publics {pubs1}")
    ln1 = st.procs.get(pv1)
    sz1 = lk.gsize.get(held.P1VA) or ln1
    meq1 = p.img.match(pv1, held.P1VA, ln1) is not None
    if not meq1:
        die("P1 proto body no longer masked-equal")
    acc1 = [n for n, _w in p.acc(held.P1VA)]
    T2 = lk.tab(held.ACT)
    r2 = p.slots.triple(lk, T2, held.ACT, 0x04, held.P2VA)
    aname = "?TestActivate@ActivatorMain@@UBE_NXZ"
    pv2 = sorted(st.byname.get(aname, ()))
    if T2["tva"] != held.ACT7 or r2.get("fold") != aname or len(pv2) != 1:
        die(f"P2 evidence changed: fold {r2.get('fold')}, proto VAs {len(pv2)}")
    pv2 = pv2[0]
    ln2 = st.procs.get(pv2)
    np2 = len(st.pubs.get(pv2, ()))
    if p.img.match(pv2, held.P2VA, ln2) is None:
        die("P2 proto body no longer masked-equal")
    acc2 = [n for n, _w in p.acc(held.P2VA)]
    va3, what, pfold, mva = held.P3[1]
    pubs3 = sorted(st.pubs.get(pfold, ()))
    sl = [n for n in pubs3 if "USlot@LevelLoader" in n and n.startswith(f"?{what}@")]
    if len(sl) != 1:
        die(f"P3 capacity: Slot publics at proto {hx(pfold)}: {len(sl)}")
    secs = held.text_bytes(p)
    calls = held.call_sites(p, secs, va3)
    callers = sorted({held.owner(p, c) for c in calls if held.owner(p, c) is not None})
    sz3 = lk.gsize.get(va3) or 0x18
    meq3 = p.img.match(pfold, va3, st.procs.get(pfold) or 0x18) is not None
    meqm = p.img.match(pfold, mva, st.procs.get(pfold) or 0x18) is not None
    acc3 = [n for n, _w in p.acc(va3)]
    E = dict(pv1=pv1, ln1=ln1, sz1=sz1, acc1=acc1, c2d=r1["c2d"], pv2=pv2, ln2=ln2, np2=np2, acc2=acc2, name3=sl[0],
             pfold=pfold, np3=len(pubs3), mva=mva, ncalls=len(calls), callers=callers, sz3=sz3, meq3=meq3,
             meqm=meqm, acc3=acc3, held3=sorted(lk.name_vas(sl[0])), held2=sorted(lk.name_vas(aname)))
    rows = []
    for n in pubs1:
        rows.append(dict(va=held.P1VA, name=n, size=sz1, kind="fold", tag=f"P1 D156 fold-alias row {n[:4]}", bullet=(
            f"- `{n}` {hx(held.P1VA)} (size 0x{sz1:X}; D156 fold alias, {FTAG}): retail ??_7VinceCarryHeavy@@6B@ "
            f"{hx(held.VCH7)} slot 0 (+0x00), corr-verified; slot counts {r1['c2d']}; proto slot target {hx(pv1)} "
            f"(proc length 0x{ln1:X}) holds 2 publics ??_EVinceCarryHeavy@@UAEPAXI@Z, ??_GVinceCarryHeavy@@UAEPAXI@Z, "
            f"masked-equal to retail {hx(held.P1VA)}; cl emits ??_E as a weak external defaulting to ??_G, so the two "
            f"names are one body (packet_8.4/held.md P1, C0554); no name_sites route proposes it (9.1 T4.c1 dry runs; "
            f"C0507); D156.")))
    rows.append(dict(va=held.P2VA, name=aname, size=ln2, kind="hand", tag="P2 D103 fold-alias hand line",
                     before=f"{hx(held.P2VA)} func 0x3 ?TestActivate@RidesCannonMain@@UBE_NXZ ", bullet=(
            f"- `{aname}` {hx(held.P2VA)} (size 0x{ln2:X}; D103 fold alias, C0130): retail ??_7ActivatorMain@@6B@ "
            f"{hx(held.ACT7)} slot 1 (+0x04); proto PDB public at proto {hx(pv2)} ({np2} publics incl. this one, proc "
            f"length 0x{ln2:X}), that proto body masked-equal to retail {hx(held.P2VA)}; the same fold as "
            f"?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ (### Hand pins (8.4 T3)); no name_sites route proposes it "
            f"(9.1 T4.c1 dry runs); row inserted before ?TestActivate@RidesCannonMain@@UBE_NXZ so that name stays the "
            f"cut label (C0199); D103/C0130.")))
    rows.append(dict(va=va3, name=sl[0], size=sz3, kind="hand", tag="P3 capacity caller-corr hand line", bullet=(
        f"- `{sl[0]}` {hx(va3)} (size 0x{sz3:X}, pin_size; caller correspondence, C0517): proto fold {hx(pfold)} of "
        f"{len(pubs3)} publics (Slot, MapInfo), masked-equal to the MapInfo copy {hx(mva)} "
        f"({'y' if meqm else 'n'}) and to this body ({'y' if meq3 else 'n'}): retail split the fold, so bytes do not "
        f"pick the name; direct calls {len(calls)} from the bodies {', '.join(hx(c) for c in callers)}; the element "
        f"stride (C0517) names the Slot instance (packet_8.4/held.md P3); the form of the Slot _Buy line 0x001030F8 "
        f"under ### Hand pins (8.3 T10).")))
    return E, rows


def controls(pubs_e):
    va, ln = held.P2VA, 0x3
    before = f"{hx(held.P2VA)} func 0x3 ?TestActivate@RidesCannonMain@@UBE_NXZ "

    def ab(n, cited):
        return (f"- `{n}` {hx(cited)} (size 0x{ln:X}; D103 fold alias, C0130): control line (9.1 T4.c1), planted "
                f"wrong.")
    return [dict(va=va, name="?TestActivate@ChopperMain@@UBE_NXZ", size=ln, kind="hand", before=before,
                 bullet=ab("?TestActivate@ChopperMain@@UBE_NXZ", va + 1), tag="control wrong VA in a non-slot bullet",
                 want="hand-va-not-in-evidence"),
            dict(va=va, name="?TestActivate@HammersMain@@UBE_NXZ", size=ln, kind="hand", before=before,
                 bullet=ab("?TestActivate@CymbalMonkeyMain@@UBE_NXZ", va), tag="control name missing from its bullet",
                 want="hand-name-not-in-evidence"),
            dict(va=held.P1VA, name=pubs_e, size=0x2D, kind="hand", tag="control wrong slot", want="hand-va-cited-slot",
                 bullet=(f"- `{pubs_e}` {hx(held.P1VA)} (size 0x2D; D140): retail ??_7VinceCarryHeavy@@6B@ "
                         f"{hx(held.VCH7)} slot 1 (+0x04); planted wrong slot (control)."))]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--scratch", required=True, help="scratch dir under .run/ (trial copies made and deleted there)")
    a = ap.parse_args()
    scr = Path(a.scratch).resolve()
    if REPO / ".run" not in scr.parents:
        die(f"--scratch {scr} is not under {REPO / '.run'}")
    scr.mkdir(parents=True, exist_ok=True)
    try:
        md = run(scr)
    finally:
        for x in ("ctl", "K43", "K43h"):
            shutil.rmtree(scr / x, ignore_errors=True)
    text = "\n".join(md) + "\n"
    old = OUT.read_text(encoding="utf-8") if OUT.is_file() else None
    OUT.write_text(text, encoding="utf-8", newline="\n")
    print(f"pin_pass: wrote {OUT.relative_to(REPO).as_posix()} ({'unchanged' if old == text else 'changed'})")


def run(scr):
    import pin_rows as pr
    h0 = cfg_hash()
    pinset = {(va, n) for va, n, *_ in pin_lines(pr.PIN)}
    R, near = dry_runs(pinset)
    if cfg_hash() != h0:
        die("a dry run changed a file under config/")
    print("PROGRESS: steps 1/5", flush=True)
    st = pr.state()
    p = held.H(st)
    cnd = p.cand
    lane_rows = held.rows_of(p, None)
    ok_lane = {"near": set(cnd.NEAR_STATUSES)}
    print("PROGRESS: steps 2/5", flush=True)
    mset = {f["va"] for f in tomllib.loads((REPO / "config" / "matched_set.toml").read_text(encoding="utf-8"))
            .get("function", [])}
    units = tomllib.loads((REPO / "config" / "retail" / "units.toml").read_text(encoding="utf-8"))["unit"]

    def unit_at(va):
        return next((u for u in units if u.get("text_start", -1) <= va < u.get("text_end", -1)), None)
    released = {}
    for key, r in R.items():
        for n, i, s, e, t in r.get("rel", ()):
            released.setdefault(i, (n, s, e, t, key))
    kept = defaultdict(set)
    for key, r in R.items():
        for _n, i in r.get("keep", ()):
            kept[i].add(key.split()[-1])
    prop = defaultdict(set)  # va -> routes proposing a line there (new lines only)
    for key, r in R.items():
        for x in r["new"]:
            prop[x[0]].add(key)
    # -- 642
    rows = rows84()
    G = defaultdict(list)
    for r in rows:
        G[group(r["sub"])].append(r)
    if len(rows) != 642 or [len(G[g]) for g in ("unit release", "provisional", "near admit", "smaller")] != [
            357, 140, 108, 37]:
        die(f"plateau rows: {len(rows)}; groups {[len(G[g]) for g in G]}")
    res = {}
    for r in rows:
        va = r["va"]
        lr = lane_rows.get(va)
        bl = blockers(lr, ok_lane.get(lr.get("lane"), set(cnd.PIN_STATUSES))) if lr else {}
        routes = sorted(set(prop.get(va, ())) | {k for t in bl for k in prop.get(t, ())})
        u = unit_at(va)
        ustate = ("no unit" if u is None else f"{u.get('kind')} unit" if u.get("kind") != "game"
                  else "game unit delink=true" if u.get("delink") else "game unit not delinked")
        if va in mset:
            key = head = "matched since 8.4 (matched_set.toml)"
        elif routes:
            key, head = "proposed at HEAD", "proposed at HEAD: " + ", ".join(routes)
        elif lr is not None and lr.get("pass"):
            key = head = "lane row passes at HEAD"
        elif r["sub"] == "outside lane: name not admitted" or "near outside the lane" in r["src"]:
            d = near.get(va)
            key = head = f"near route: {d['verdict']} ({d['reason']})" if d else "near route: no near row at HEAD"
        elif lr is None:
            key = head = "no lane row at HEAD"
        else:
            key, head = "held at HEAD (lane row fails)", "held at HEAD: " + cnd.fails(lr)[:90]
        if group(r["sub"]) == "unit release" and va not in mset and not routes:
            ui = u.get("index") if u else None
            if u is not None and u.get("kind") == "game" and not u.get("delink"):
                if ui in released:
                    key, head = "units_seed releases its unit", "units_seed releases its unit: " + released[ui][4]
                else:
                    key = "unit not delinked, no route releases it"
                    head = (f"unit {u['name'].split(chr(92))[-1]}#{ui} not released ("
                            + ("KEEP in units_seed class " + ", ".join(sorted(kept[ui])) if ui in kept else "in no route class") + ")")
            else:
                key, head = f"{ustate}; {key}", f"{ustate}; " + head
        res[va] = dict(r, head=head, key=key, lane=lr, bl=bl, ustate=ustate)
    print("PROGRESS: steps 3/5", flush=True)
    # -- 140: blocking targets and the routes that see them
    corr = {}
    for d in R["name_sites --promote-corr --bss"]["js"]:
        corr.setdefault(int(d["va"], 16), d)
    pdata = {int(d["va"], 16): d for d in R["name_sites --promote-data"]["js"]}
    pinrow = {}
    for va, n, kind, tag, status in pin_lines(pr.PIN):
        pinrow.setdefault(va, []).append((n, kind, tag, status))
    prov = G["provisional"]
    tgt = defaultdict(set)
    nmis = 0
    for r in prov:
        x = res[r["va"]]
        m = re.search(r"provisional: (\d+) target", cnd.fails(x["lane"])) if x["lane"] else None
        nprov = sum(1 for s in x["bl"].values() if s in ("site-corr", "near-corr"))
        if m and int(m.group(1)) != nprov:
            nmis += 1
        for t, s in x["bl"].items():
            if s in ("site-corr", "near-corr"):
                tgt[t].add(r["va"])
    tsee = {}
    for t in sorted(tgt):
        pr_ = pinrow.get(t, [])
        st_ = ",".join(sorted({s for _n, _k, _t, s in pr_})) or "no pin row"
        kd = ",".join(sorted({k for _n, k, _t, _s in pr_})) or "-"
        seen = []
        if t in corr:
            seen.append(f"--promote-corr {corr[t]['verdict']} ({corr[t]['reason']})")
        if t in pdata:
            seen.append(f"--promote-data {pdata[t]['verdict']} ({pdata[t]['reason']})")
        if t in prop:
            seen.append("proposed: " + ", ".join(sorted(prop[t])))
        if not seen:
            seen.append("data site-corr row: --promote-class domain (per-VA verdicts not listed by the tool)"
                        if kd == "data" and "site-corr" in st_ else "no route examines it")
        tsee[t] = (kd, st_, "; ".join(seen))
    print("PROGRESS: steps 4/5", flush=True)
    # -- K43
    E, K = k43(p, st)
    ctl = controls("??_EVinceCarryHeavy@@UAEPAXI@Z")
    oc, _sc, _lc = plant(p, st, scr, "ctl", ctl)
    for c in ctl:
        if not c["verdict"].startswith("refused") or c["want"] not in c["verdict"]:
            die(f"{c['tag']}: {c['verdict'][:160]} (want {c['want']}): the replant does not read the copies")
    ok_, stale_k, labels = plant(p, st, scr, "K43", K)
    Kh = copy.deepcopy(K)
    okh, staleh, _lh = plant(p, st, scr, "K43h", Kh, hand_fold=True)
    if labels.get(hx(held.P2VA)) != "?TestActivate@RidesCannonMain@@UBE_NXZ":
        die(f"cut label at {hx(held.P2VA)} would be {labels.get(hx(held.P2VA))}")
    print("PROGRESS: steps 5/5", flush=True)
    if cfg_hash() != h0:
        die("a file under config/ changed during the run")
    resid = residue()
    return render(R, rows, G, res, prov, tgt, tsee, nmis, E, K, Kh, ctl, oc, ok_, stale_k, okh, staleh, labels,
                  resid)


def residue():
    txt = HELD_MD.read_text(encoding="utf-8").splitlines()
    out, sec = {}, None
    for i, ln in enumerate(txt, 1):
        m = re.match(r"## (P\d)", ln)
        if m:
            sec = m.group(1)
        elif ln.startswith("## "):
            sec = None
        if sec in ("P1", "P2", "P3") and ln.startswith("- silent residue"):
            out[sec] = (i, ln[2:])
    if sorted(out) != ["P1", "P2", "P3"]:
        die(f"held.md silent residue lines found for {sorted(out)}")
    return out


def render(R, rows, G, res, prov, tgt, tsee, nmis, E, K, Kh, ctl, oc, ok_, stale_k, okh, staleh, labels, resid):
    L = ["# 9.1 T4.c1 pin pass: routes dry at HEAD, the 8.4 plateau's 642 reconciled, K43's lines tried", "",
         "Generated by `PY docs/evidence/gen9/pin_pass_9.1.py --scratch <dir under .run/>`; do not hand-edit. Nothing "
         "applied: every route ran dry, config/ hashed unchanged before and after; the K43 lines were planted on "
         "scratch copies of symbols_pin.txt, pin_hand.txt and compiler_pin.md (deleted after). Names, VAs and counts "
         "only (D46); literal names masked.", "",
         "## 1. Routes dry at HEAD", "",
         "`lines` = lines the route would write (or pass verdicts it would apply); `new` = lines whose (VA, name) is "
         "not already in symbols_pin.txt.", ""]
    for key, r in R.items():
        if key.startswith("units_seed"):
            continue
        L.append(f"- {key}: lines {len(r['lines'])}, new {len(r['new'])} | {r['summary']}")
        for d in r.get("detail", ()):
            L.append(f"  - {d}")
        for x in sorted(set(r["new"])):
            L.append(f"  - new {hx(x[0])} `{masked(x[1])}` {x[3]}")
    L += ["", "units_seed `--route --class C` (classes from `--help`); `already` = RELEASE lines whose unit is "
          "delink=true in units.toml before the route (no new release).", ""]
    udl = {u.get("index"): bool(u.get("delink")) for u in tomllib.loads(
        (REPO / "config" / "retail" / "units.toml").read_text(encoding="utf-8"))["unit"]}
    for key, r in R.items():
        if not key.startswith("units_seed"):
            continue
        new = [x for x in r["rel"] if "units.toml already" not in x[4]]
        L.append(f"- {key}: units {r['units']}, releases {r['releases']} (delink=true before {r['before']}), keeps "
                 f"{r['keeps']}; RELEASE lines not marked already: {len(new)}"
                 + ("".join(f"; {n}#{i} {x} (units.toml at HEAD: delink={udl.get(i)})" for n, i, _s, _e, x in new)))
    ov = defaultdict(set)
    for key, r in R.items():
        for x in r["new"]:
            ov[(x[0], x[1])].add(key.replace("name_sites ", ""))
    multi = {k: v for k, v in ov.items() if len(v) > 1}
    L += ["", f"Distinct new (VA, name) lines over all name_sites routes: {len(ov)}; proposed by more than one route: "
          f"{len(multi)}" + "".join(f"; {hx(va)} `{masked(n)[:60]}` by {', '.join(sorted(v))}"
                                    for (va, n), v in sorted(multi.items())), ""]
    # 642
    L += ["## 2. The 642 (plateau_8.4.md:44, :72-73) at HEAD", "",
          "Rows from docs/evidence/gen8/plateau_8.4_rows.md (category route). Per row, first that applies: matched "
          "since 8.4; a route's new line names the row or a target its HEAD lane row does not accept; the lane row "
          "passes; the near route's verdict (off-pool near rows); held with its HEAD fail; unit-release rows: the "
          "unit's HEAD state and units_seed's verdict.", ""]
    for g in ("unit release", "provisional", "near admit", "smaller"):
        rs = G[g]
        c = Counter(res[r["va"]]["key"] for r in rs)
        L.append(f"- {g} {len(rs)} (8.4 sub-classes: " + ", ".join(f"{s} {n}" for s, n in sorted(
            Counter(r["sub"] for r in rs).items(), key=lambda x: (-x[1], x[0]))) + ")")
        for s, n in sorted(c.items(), key=lambda x: (-x[1], x[0])):
            L.append(f"  - {s}: {n}")
    L += ["", "Per-row verdicts (VA | 8.4 sub-class | HEAD):", ""]
    for g in ("unit release", "provisional", "near admit", "smaller"):
        L.append(f"### {g}")
        for r in sorted(G[g], key=lambda r: r["va"]):
            L.append(f"- {hx(r['va'])} | {r['sub']} | {res[r['va']]['head']}")
        L.append("")
    # 140
    n_rows_t = sum(1 for r in prov if any(s in ("site-corr", "near-corr") for s in res[r["va"]]["bl"].values()))
    seen = Counter(v[2].split(" (")[0].split(";")[0] for v in tsee.values())
    L += ["## 3. The 140 provisional rows", "",
          f"The provisional route is retired (name_sites.py:41). At HEAD {n_rows_t} of the 140 rows carry a site-corr "
          f"or near-corr target their lane does not accept: {len(tgt)} distinct target pins; rows whose reloc fail "
          f"count differs from these targets: {nmis}. Which route sees each target (counts):", ""]
    for s, n in sorted(seen.items(), key=lambda x: (-x[1], x[0])):
        L.append(f"- {s}: {n}")
    L += ["", "Targets (VA | pin kind | status | route verdict | rows):", ""]
    for t in sorted(tgt):
        kd, st_, s = tsee[t]
        L.append(f"- {hx(t)} | {kd} | {st_} | {s} | {len(tgt[t])}")
    L.append("")
    # K43
    L += ["## 4. K43 lines (packet_8.4/held.md P1-P3), text to paste", "",
          "Not 0x001005BE (Slot size: held, R1396). P1 is two D156 fold-alias rows: symbols_pin.txt rows only, no "
          "pin_hand.txt line, as held.py planted them and as the 7.4 T16 K14 fold-alias rows stand; the brief's pin_hand "
          "form for them was tried too (trial K43h below).", "",
          "symbols_pin.txt (P2 row inserted directly before "
          f"`{hx(held.P2VA)} func 0x3 ?TestActivate@RidesCannonMain@@UBE_NXZ ...`; the rest appended under the comment):",
          "", "```", "# 9.1 T4 K43 hand pins (packet_8.4/held.md P1-P3; pin_hand.txt; compiler_pin.md " + HEADING + ")"]
    L += [e["pinrow"] for e in K] + ["```", "", "config/pin_hand.txt (appended):", "", "```",
                                     "# 9.1 T4: K43 lines (packet_8.4/held.md P2, P3 capacity; compiler_pin.md "
                                     + HEADING + ")"]
    L += [e["handrow"].replace("\t", "<TAB>") for e in K if e["handrow"]] + [
        "```", "", "docs/evidence/compiler_pin.md (appended after line 927, a blank line first; the pin_hand line "
        "numbers assume this placement):", "", "```", HEADING, INTRO] + [e["bullet"] for e in K] + ["```", ""]
    L += ["## 5. Scratch trial (C0511: pin_rows State.replant over the copies)", "",
          "Controls (C0514), planted alone: " + "; ".join(f"{c['tag']} -> {c['verdict'].split(';')[0]}" for c in ctl)
          + f"; new FAIL lines naming no planted VA {len(oc)}.", "",
          f"Trial K43 (the four lines above, together): new FAIL lines naming no planted VA {len(ok_)}; hand-stale "
          f"lines {len(stale_k)}; cut label at {hx(held.P2VA)} stays `{labels.get(hx(held.P2VA))}` (C0199).", ""]
    for e in K:
        L.append(f"- {e['tag']}: `{e['name']}` {hx(e['va'])} -> {e['verdict']}")
    L += ["", f"Trial K43h (P1's fold rows also given pin_hand lines): new FAIL lines naming no planted VA {len(okh)}; "
          f"hand-stale lines {len(staleh)}.", ""]
    for e in Kh:
        L.append(f"- {e['tag']}: `{e['name']}` {hx(e['va'])} -> {e['verdict']}")
    for x in staleh:
        L.append(f"  - {x[:160]}")
    L += ["", "Evidence re-read at HEAD: "
          f"P1 accepted names at {hx(held.P1VA)} {len(E['acc1'])}; slot counts {E['c2d']}; proto slot target "
          f"{hx(E['pv1'])} proc length 0x{E['ln1']:X}. P2 accepted names at {hx(held.P2VA)} {len(E['acc2'])}; name held "
          f"at {len(E['held2'])} VA(s); proto {hx(E['pv2'])} {E['np2']} publics. P3 capacity accepted names "
          f"{len(E['acc3'])}; name held at {len(E['held3'])} VA(s); proto fold {hx(E['pfold'])} {E['np3']} publics, "
          f"masked-equal to MapInfo copy {hx(E['mva'])} {'y' if E['meqm'] else 'n'}, to {hx(held.P3[1][0])} "
          f"{'y' if E['meq3'] else 'n'}; direct calls {E['ncalls']}.", "",
          "## 6. Silent residue (packet_8.4/held.md)", ""]
    for k in ("P1", "P2", "P3"):
        i, t = resid[k]
        L.append(f"- {k} (held.md:{i}): {t}")
    return L


if __name__ == "__main__":
    main()
