"""8.4 T10.c1 wall classes (read-only on src/; probes only, D89): every config/pool_notes.toml entry with bucket
"wall-thinker" plus T7's 8 code walls, classed by one probe_form run of the row's guarded draft.

Prior: the note's last `cause:` clause, else the row's class in docs/evidence/gen7/wall_causes_7.5.md, else unknown.
Prior `rule wall` rows go to the T12 list (not probed). Other rows with a `// FUNCTION: USA 0x<VA>` marker in src/:
`probe_form.py <unit> --symbol <mangled> --va <VA> --at <first definition line after the marker> -n 9999
--out <scratch>/probe/<va>` (own guard flipped); on COMPILE FAIL once more with every helper guard (no FUNCTION marker
in its block or 3 lines above, C0053) flipped through a spec replacement (C0427). The normdiff rows are kinded and the
row classed by RULE below. No marker -> `no draft` (prior only).
Writes docs/evidence/gen8/wall_classes_8.4.md (VAs, symbol shorts, counts and classes only, D46) and
<scratch>/rows.tsv (va, note key, class, has-cause) for the pool_notes step.
usage: wall_classes_8.4.py [--scratch .run/8.4/t10/c1]  (8.4 T10.c2: RULE v2, see RULE)
<scratch>/rows.tsv also carries the v1 class per row.
"""
import re
import subprocess
import sys
import tomllib
from pathlib import Path

REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "build.py").is_file())
PY = sys.executable
SRC = REPO / "src"
NOTES = REPO / "config/pool_notes.toml"
OUT_MD = REPO / "docs/evidence/gen8/wall_classes_8.4.md"
T7_WALLS = ["0002A9F6", "000C7BC4", "000406CC", "000408A9", "00029B3D", "000BD419", "0003BA7A", "00125854"]
GUARD = "#ifdef NON_MATCHING"
CLASSES = ["x87 order", "register choice", "stack layout", "merged tail", "inlining", "rule wall",
           "schedule/block layout", "unknown"]

RULE_V1 = """Each normdiff row is ONE kind, first that applies: slot (texts equal after masking every `[esp|ebp +/- disp]` \
displacement), x87 (an f* mnemonic on either side), reg (equal after masking register names incl. 8/16-bit), call \
(`call` on exactly one side), struct (the rest, incl. one side empty). S = slot + hidden ebp; X = x87; R = reg; \
C = call; B = struct + hidden target. delta = |ours B - retail B|. Class: rc 0 and normdiff 0 and hidden 0 -> \
`equal draft` (re-measure flag, not a wall); else C >= 1 and delta >= 8 -> inlining; else normdiff 0 and S+B = 0 -> \
`unknown (reloc/imm)`; else argmax over x87 order X, register choice R, stack layout S, schedule/block layout B, ties \
in that order. Merged tail is not separable by counts: it stays a prior."""

RULE = """Each normdiff row is ONE kind, first that applies: slot (texts equal after masking every `[esp|ebp +/- disp]` \
displacement), x87 (an f* mnemonic on BOTH sides; f* on one side only falls through), reg (equal after masking \
register names incl. 8/16-bit), call \
(`call` on exactly one side), struct (the rest, incl. one side empty). S = slot + hidden ebp; X = x87; R = reg; \
C = call; B = struct + hidden target. delta = |ours B - retail B|. Class: rc 0 and normdiff 0 and hidden 0 -> \
`equal draft` (re-measure flag, not a wall); else C >= 1 and delta >= 8 and the ordered call-target lists differ -> \
inlining (lists: every `call` in each column of the full .dis, in order; ours' direct/memory targets by the obj \
relocation at the call, retail's by address through config/retail/symbols.txt, else the hex address; register-indirect \
calls by operand with registers masked; equal lists -> no inlining; an unreadable list counts as not differing); else \
normdiff 0 and S+B = 0 -> `unknown (reloc/imm)`; else argmax over x87 order X, register choice R, stack layout S, \
schedule/block layout B, ties in that order. Merged tail is not separable by counts: it stays a prior."""

OWN = re.compile(r" · 8\.4 T10: [^·\"]*")  # this script's own pool_notes clause: not a prior, not a stage tag
SLOT = re.compile(r"\[\s*(esp|ebp)\b[^\]]*\]")
REG = re.compile(r"\b(e?[abcd]x|[abcd][lh]|e?(si|di|bp|sp))\b")


def syms():
    by_va, by_name = {}, {}
    for p in (REPO / "config/retail/symbols.txt", REPO / "config/retail/symbols_pin.txt"):
        for ln in p.read_text(encoding="utf-8").splitlines():
            t = ln.split()
            if len(t) >= 4 and t[0].startswith("0x") and t[1] == "func":
                va = t[0][2:].upper().zfill(8)
                by_va.setdefault(va, t[3])
                by_name.setdefault(t[3], []).append(va)
    return by_va, by_name


def short(m):
    if not m:
        return "-"
    if not m.startswith("?"):
        return m.lstrip("_").split("@")[0]
    if m.startswith("??"):
        mm = re.match(r"\?\?([01])(\w+)@", m)
        if mm:
            return f"{mm.group(2)}::{'~' if mm.group(1) == '1' else ''}{mm.group(2)}"
        return m[:24]
    parts = m[1:].split("@@")[0].split("@")
    return "::".join(reversed(parts))


def prior_of(note, va, causes75):
    cs = re.findall(r"cause: ([^;·\"]*)", note)
    if cs:
        c = cs[-1].strip()
        return next((k for k in CLASSES if c.startswith(k)), c)
    return causes75.get(va, "unknown")


def load_causes75():
    out, cur = {}, None
    for ln in (REPO / "docs/evidence/gen7/wall_causes_7.5.md").read_text(encoding="utf-8").splitlines():
        m = re.match(r"## (.+?) \(\d+\)", ln)
        if m:
            cur = m.group(1)
        m = re.match(r"- 0x([0-9A-Fa-f]{8})", ln)
        if m and cur:
            out[m.group(1).upper()] = cur
    return out


def rows_list(by_va, by_name):
    d = tomllib.loads(NOTES.read_text(encoding="utf-8"))
    rows, seen = [], set()
    for key, (bucket, note) in list(d["NOTES"].items()) + list(d["NOTES_VA"].items()):
        if bucket != "wall-thinker":
            continue
        if key.startswith("0x"):
            vas = [key[2:].upper()]
        else:
            vas = by_name.get(key, [])
        if len(vas) != 1:
            sys.exit(f"note key {key}: {len(vas)} VAs in symbols.txt/symbols_pin.txt (need 1)")
        rows.append((vas[0], key, OWN.sub("", note), "wall-thinker"))
        seen.add(vas[0])
    n_wt = len(rows)
    for va in T7_WALLS:
        if va in seen:
            sys.exit(f"T7 wall 0x{va} is already a wall-thinker row")
        key, note = f"0x{va}", None
        if key in d["NOTES_VA"]:
            note = d["NOTES_VA"][key][1]
        elif by_va.get(va) in d["NOTES"]:
            key, note = by_va[va], d["NOTES"][by_va[va]][1]
        rows.append((va, key if note is not None else "-", OWN.sub("", note or ""), "T7 code wall"))
    return rows, n_wt


def find_marker(va):
    pat = re.compile(rf"//\s*FUNCTION:\s*USA\s+0x{va}\b", re.I)
    hits = []
    for p in sorted(SRC.rglob("*")):
        if p.suffix.lower() in (".cpp", ".c", ".h", ".inl") and p.is_file():
            if pat.search(p.read_text(encoding="utf-8", errors="replace")):
                hits.append(p)
    return hits, pat


def guard_spans(lines):
    out = []
    for i, l in enumerate(lines):
        if l.strip() == GUARD:
            d = 0
            for j in range(i, len(lines)):
                s = lines[j].strip()
                if s.startswith("#if"):
                    d += 1
                elif s.startswith("#endif"):
                    d -= 1
                    if d == 0:
                        out.append((i, j))
                        break
    return out


def flip_rep(lines, s, e):
    """(old, new) turning the guard at line s into `#if 1`; old = the guard line plus following lines until unique."""
    text = "\n".join(lines)
    k = s + 1
    while True:
        old = "\n".join(lines[s:k + 1])
        if text.count(old) == 1 or k >= e:
            break
        k += 1
    return (old, "#if 1" + old[len(lines[s]):]) if text.count(old) == 1 else None


def helper_spec(lines, own_line):
    """[(old, new)] flipping every helper guard (no FUNCTION marker in its block or 3 lines above)."""
    reps = []
    for s, e in guard_spans(lines):
        if s == own_line or any("FUNCTION:" in l for l in lines[max(0, s - 3):e + 1]):
            continue
        r = flip_rep(lines, s, e)
        if r:
            reps.append(r)
    return reps


def parse_probe(out, d, tag="base"):
    """probe_form stdout -> dict(rc, ours, retail, nd rows [(ours, retail)], hidden counts) or None on no `== <tag> rc`;
    sizes from the first line of d/<tag>.dis (probe_form cuts its printed copy at 100 chars)."""
    m = re.search(rf"^== {tag} rc (\d+) \| (.*) \| normdiff (\d+)$", out, re.M)
    if not m:
        return None
    r = {"rc": int(m.group(1)), "nd": [], "hid": {}}
    dis = d / f"{tag}.dis"
    head = dis.read_text(encoding="utf-8", errors="replace").split("\n", 1)[0] if dis.is_file() else ""
    sz = re.search(r"\((\d+) B[,)].*retail 0x[0-9A-Fa-f]+ \((\d+) B\)", head)
    r["ours"], r["retail"] = (int(sz.group(1)), int(sz.group(2))) if sz else (None, None)
    body = out[m.end():].splitlines()
    for ln in body:
        if ln.startswith("    hidden"):
            for c, n in re.findall(r"(\w+) (\d+)", ln.split(":", 1)[1]):
                r["hid"][c] = int(n)
            break
        if ln.startswith("    ") and "||" in ln:  # `<off> <ours>  ||  <retail>`; off and ours empty past ours' end
            i = ln.index("||")
            a, b = ln[:i], ln[i + 2:]
            a = a.strip().split(None, 1)
            r["nd"].append((a[1].strip() if len(a) > 1 else "", b.strip()))
    if len(r["nd"]) != int(m.group(3)):
        sys.exit(f"parse: normdiff {m.group(3)} but {len(r['nd'])} rows read")
    return r


_ADDR = {}
DIS_O = re.compile(r"^\s*([0-9A-F]{4}) ([0-9a-f]+)\s+(\S.*?)\s*$")
DIS_T = re.compile(r"^\s*([0-9A-F]{8}) ([0-9a-f]+)\s+(\S.*?)\s*$")


def addr_names():  # retail VA (int) -> symbol name, every kind (func and data) of config/retail/symbols*.txt
    if not _ADDR:
        for p in (REPO / "config/retail/symbols.txt", REPO / "config/retail/symbols_pin.txt"):
            for ln in p.read_text(encoding="utf-8").splitlines():
                t = ln.split()
                if len(t) >= 4 and t[0].startswith("0x"):
                    _ADDR.setdefault(int(t[0], 16), t[3])
    return _ADDR


def call_lists(d, tag, sym):
    """(ours, retail) ordered call-target lists of d/<tag>.dis (RULE v2), or None when unreadable."""
    dis, obj = d / f"{tag}.dis", d / f"{tag}.obj"
    if not (dis.is_file() and obj.is_file()):
        return None
    try:
        rel = {off: name for off, name, _ in fn_bytes(obj, sym)[1]}
    except (StopIteration, KeyError, IndexError):
        return None
    names = addr_names()
    ours, ret = [], []
    for ln in dis.read_text(encoding="utf-8", errors="replace").splitlines()[1:]:
        if " | " not in ln:
            continue
        a, b = ln.split(" | ", 1)
        mo, mt = DIS_O.match(a), DIS_T.match(b)
        if mo and mnem(mo.group(3)) == "call":
            off, by, txt = int(mo.group(1), 16), mo.group(2), mo.group(3).split(";")[0].strip()
            hit = next((rel[o] for o in (off + 1, off + 2) if o in rel), None) if by[:2] in ("e8", "ff") else None
            ours.append(hit if hit else "ind " + REG.sub("R", txt[5:]))
        if mt and mnem(mt.group(3)) == "call":
            op = mt.group(3)[5:].strip()
            m = re.fullmatch(r"0x([0-9a-f]+)", op) or re.fullmatch(r"dword ptr \[0x([0-9a-f]+)\]", op)
            ret.append(names.get(int(m.group(1), 16), "0x" + m.group(1)) if m else "ind " + REG.sub("R", op))
    return ours, ret


def mnem(t):
    return t.split()[0] if t.split() else ""


def kind(o, t, v=2):
    if SLOT.sub("[S]", o) == SLOT.sub("[S]", t):
        return "slot"
    if (mnem(o).startswith("f") and mnem(t).startswith("f")) if v == 2 else (
            mnem(o).startswith("f") or mnem(t).startswith("f")):  # v1 (c1): f* on either side
        return "x87"
    if o and t and REG.sub("R", o) == REG.sub("R", t):
        return "reg"
    if (mnem(o) == "call") != (mnem(t) == "call"):
        return "call"
    return "struct"


def classify(r, v=2):
    k = {x: 0 for x in ("slot", "x87", "reg", "call", "struct")}
    for o, t in r["nd"]:
        k[kind(o, t, v)] += 1
    h = r["hid"]
    S, X, R, C, B = k["slot"] + h.get("ebp", 0), k["x87"], k["reg"], k["call"], k["struct"] + h.get("target", 0)
    delta = abs(r["ours"] - r["retail"]) if r["ours"] is not None else 0
    nd, hn = len(r["nd"]), sum(h.get(c, 0) for c in ("imm", "disp", "ebp", "target", "reloc"))
    if r["rc"] == 0 and nd == 0 and hn == 0:
        cls = "equal draft"
    elif C >= 1 and delta >= 8 and (v == 1 or r.get("calls_eq") is False):
        cls = "inlining"
    elif nd == 0 and S + B == 0:
        cls = "unknown (reloc/imm)"
    else:
        cls = max([("x87 order", X), ("register choice", R), ("stack layout", S), ("schedule/block layout", B)],
                  key=lambda p: p[1])[0]  # max keeps the first of equal values: ties in X, R, S, B order
    dom = {"x87 order": X, "register choice": R, "stack layout": S, "schedule/block layout": B, "inlining": C}
    tot = S + X + R + C + B
    share = (dom[cls] / tot) if cls in dom and tot else None
    return cls, k, (S, X, R, C, B), share


def first_def(lines, mk):
    for l in lines[mk + 1:]:
        s = l.strip()
        if not s or s.startswith("//") or s.startswith("#"):
            continue
        return s
    return None


def probe(va, sym, scratch):
    hits, pat = find_marker(va)
    if not hits:
        return {"cls": "no draft"}
    src = next((h for h in hits if h.suffix.lower() in (".cpp", ".c")), hits[0])
    raw = src.read_bytes().decode("utf-8")
    lines = raw.replace("\r\n", "\n").split("\n")
    mk = next(i for i, l in enumerate(lines) if pat.search(l))
    at = first_def(lines, mk)
    res = {"unit": src.relative_to(REPO).as_posix(), "files": len(hits)}
    lf = "\n".join(lines)
    if at is None or lf.index(at) < sum(len(l) + 1 for l in lines[:mk]):
        res.update(cls="build failed", err=f"--at not the first occurrence after the marker ({at!r:.60})")
        return res
    if not sym:
        res.update(cls="build failed", err="no retail symbol for the VA")
        return res
    out = scratch / "probe" / va
    cmd = [PY, str(REPO / "tools/probe_form.py"), str(src), "--symbol", sym, "--va", f"0x{va}", "--at", at,
           "--out", str(out), "-n", "9999"]
    p = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
    res["helpers"] = 0
    own = next((k for k in range(mk + 1, len(lines)) if lines[k].strip() == GUARD), None)
    reps, spec = [], out / "flip.spec"
    above = next((k for k in range(mk - 1, max(-1, mk - 4), -1) if lines[k].strip() == GUARD), None)
    if "lies outside the --at function's block" in p.stderr and above is not None:
        # own guard above the marker (C0427 refuses it for --flip): flip it by a spec replacement, --flip 0
        own = above
        span = next((b for a, b in guard_spans(lines) if a == above), len(lines) - 1)
        reps = [r for r in [flip_rep(lines, above, span)] if r]
        cmd = cmd + ["--flip", "0"]
        spec.write_text(repr({"base": reps}), encoding="utf-8")
        p = subprocess.run(cmd + ["--spec", str(spec)], capture_output=True, text=True, errors="replace")
        res["own_above"] = True
    if "COMPILE FAIL" in p.stdout:
        hs = helper_spec(lines, own)
        if hs:
            spec.write_text(repr({"base": reps + hs}), encoding="utf-8")
            p = subprocess.run(cmd + ["--spec", str(spec)], capture_output=True, text=True, errors="replace")
            res["helpers"] = len(hs)
    r = parse_probe(p.stdout, out)
    if r is None or r["rc"] > 1:
        m = re.search(r"COMPILE FAIL (\[[^\]]*\])", p.stdout)
        e = re.search(r"error (C\d+): ([^\n]*)", p.stdout)
        why = (m.group(1) + (f" {e.group(1)}: {e.group(2)[:90]}" if e else "") if m else
               (p.stdout.strip().splitlines() or p.stderr.strip().splitlines() or ["?"])[0])
        if r is not None:
            why = f"va_dis rc {r['rc']}"
        res.update(cls="build failed", err=f"probe exit {p.returncode}: {why[:120]}")
        return res
    cl = call_lists(out, "base", sym)
    r["calls_eq"] = None if cl is None else cl[0] == cl[1]
    r["ncalls"] = None if cl is None else (len(cl[0]), len(cl[1]))
    cls, k, sxrcb, share = classify(r)
    res.update(cls=cls, r=r, k=k, sxrcb=sxrcb, share=share, v1=classify(r, 1)[0])
    return res


def fn_bytes(obj, sym):
    """(raw bytes, sorted relocs (offset, symbol, type)) of sym in a COFF obj, cut as va_dis.py cmd_obj cuts it."""
    sys.path.insert(0, str(REPO / "tools"))
    import coff_info
    data = obj.read_bytes()
    c = coff_info.parse(data)
    s = next(x for x in c["symbols"].values() if x["name"] == sym and x["section"] > 0)
    sec = c["sections"][s["section"] - 1]
    end = min([x["value"] for x in c["symbols"].values()
               if x["section"] == s["section"] and x["value"] > s["value"] and x["class"] in (2, 3, 6)] + [sec["size"]])
    rel = sorted((r["offset"] - s["value"], c["symbols"][r["symbol"]]["name"], r["type"])
                 for r in sec["relocs"] if s["value"] <= r["offset"] < end)
    return data[sec["rawPtr"] + s["value"]:sec["rawPtr"] + end], rel


DECL = ("00029B3D", "?Render@WindyBits@@MBEXABUMatrix@@@Z", "src/Apps/Vince/scripts/Bayou/Hannah.cpp",
        "void WindyBits::Render(const Matrix& m) const")


def decl_order(scratch):
    va, sym, src, at = DECL
    out = scratch / "decl"
    spec = REPO / "docs/evidence/gen8/wall_classes_8.4_declorder.spec"
    p = subprocess.run([PY, str(REPO / "tools/probe_form.py"), str(REPO / src), "--symbol", sym, "--va", f"0x{va}",
                        "--at", at, "--out", str(out), "--spec", str(spec), "-n", "9999"],
                       capture_output=True, text=True, errors="replace")
    L = [f"0x{va} WindyBits::Render; spec docs/evidence/gen8/wall_classes_8.4_declorder.spec (tags base, decl_top, "
         f"decl_rev, decl_rev_err); probe_form exit {p.returncode}.",
         "bytes-equal-to-base: the function's raw COFF bytes (cut at the next symbol, as va_dis obj) and its relocation "
         "list (offset, symbol, type), read with tools/coff_info.parse from <tag>.obj vs base.obj.", ""]
    base = fn_bytes(out / "base.obj", sym) if (out / "base.obj").is_file() and parse_probe(p.stdout, out) else None
    for tag in ("base", "decl_top", "decl_rev", "decl_rev_err"):
        if re.search(rf"^== {tag} COMPILE FAIL", p.stdout, re.M):
            code = re.search(rf"^== {tag} COMPILE FAIL (\[[^\]]*\])", p.stdout, re.M)
            L.append(f"- {tag}: compile failed {code.group(1) if code else ''} (control failed: "
                     f"{'y' if tag == 'decl_rev_err' else 'n/a'})")
            continue
        r = parse_probe(p.stdout, out, tag)
        if r is None:
            L.append(f"- {tag}: no result (probe exit {p.returncode})")
            continue
        cl = call_lists(out, tag, sym)
        r["calls_eq"] = None if cl is None else cl[0] == cl[1]
        cls, k, (S, X, R, C, B), _ = classify(r)
        eq = "-"
        if base is not None:
            eq = "y" if fn_bytes(out / f"{tag}.obj", sym) == base else "n"
        L.append(f"- {tag}: rc {r['rc']}, normdiff {len(r['nd'])}, hidden "
                 + "/".join(str(r["hid"].get(x, 0)) for x in ("imm", "disp", "ebp", "target", "reloc"))
                 + f", S/X/R/C/B {S}/{X}/{R}/{C}/{B}, size {r['ours']}/{r['retail']}, bytes-equal-to-base {eq}"
                 + (" (control COMPILED: the edited copy is not proven)" if tag == "decl_rev_err" else ""))
    print("decl-order: " + " ; ".join(L[3:]))
    return L


def main(argv):
    scratch = REPO / (argv[argv.index("--scratch") + 1] if "--scratch" in argv else ".run/8.4/t10/c1")
    if not scratch.resolve().is_relative_to(REPO / ".run"):
        sys.exit("--scratch must lie under .run/")
    scratch.mkdir(parents=True, exist_ok=True)
    by_va, by_name = syms()
    causes75 = load_causes75()
    rows, n_wt = rows_list(by_va, by_name)
    t12, todo = [], []
    for va, key, note, src in rows:
        pr = prior_of(note, va, causes75)
        (t12 if pr == "rule wall" else todo).append((va, key, note, src, pr))
    out, tsv = [], ["va\tkey\tclass\thas_cause\tv1_class"]
    for i, (va, key, note, src, pr) in enumerate(todo, 1):
        res = probe(va, by_va.get(va), scratch)
        out.append((va, key, note, src, pr, res))
        tsv.append(f"{va}\t{key}\t{res['cls']}\t{'y' if 'cause:' in note else 'n'}\t{res.get('v1', res['cls'])}")
        print(f"PROGRESS: rows {i}/{len(todo)}  {va} {res['cls']} {res.get('err', '')}"[:160], flush=True)
    (scratch / "rows.tsv").write_text("\n".join(tsv) + "\n", encoding="utf-8")

    def evc(note):
        return "y" if re.search(r"\b8\.[234] T\d+", note) else "n"
    L = ["# Wall classes by probe (8.4 T10)", "",
         f"Source: config/pool_notes.toml, every `[\"wall-thinker\", ...]` entry ({n_wt}) + T7's 8 code walls "
         f"= {len(rows)} rows; generated by `PY docs/evidence/gen8/wall_classes_8.4.py` (do not hand-edit).",
         "Prior: the note's last `cause:` clause, else its class in docs/evidence/gen7/wall_causes_7.5.md, else "
         "unknown. Prior `rule wall` rows: T12 list (not probed).",
         "Method: per other row with a `// FUNCTION: USA 0x<VA>` draft in src/, one `tools/probe_form.py` run of the "
         "guarded draft (own guard, -n 9999); on a compile failure once more with every helper guard flipped through "
         "a spec replacement (C0053, C0427). The draft's code is not edited. No marker -> `no draft` (prior only). "
         "delta reads B as the function sizes probe_form prints (`ours (<n> B)`, `retail (<n> B)`).",
         "evidence-changed: the note carries an 8.2/8.3/8.4 stage tag.", "", "RULE v1 (c1):", "", "> " + RULE_V1, "",
         "RULE v2 (c2, verbatim; classes below):", "", "> " + RULE, "",
         "Row: VA symbol | B ours/retail | rc | normdiff | kinds slot/x87/reg/call/struct | hidden "
         "imm/disp/ebp/target/reloc | calls equal y/n (? unreadable) | class | prior | agree | evidence-changed", "",
         "## Rows", ""]
    counts, agree = {}, 0
    for va, key, note, src, pr, res in out:
        c = res["cls"]
        counts[c] = counts.get(c, 0) + 1
        ag = "y" if c == pr else "n"
        agree += ag == "y"
        name = short(by_va.get(va))
        if "r" in res:
            r, k, h = res["r"], res["k"], res["r"]["hid"]
            L.append(f"- 0x{va} {name} | {r['ours']}/{r['retail']} | rc {r['rc']} | nd {len(r['nd'])} | "
                     f"{k['slot']}/{k['x87']}/{k['reg']}/{k['call']}/{k['struct']} | "
                     + "/".join(str(h.get(x, 0)) for x in ("imm", "disp", "ebp", "target", "reloc"))
                     + f" | calls equal {({True: 'y', False: 'n'}).get(r.get('calls_eq'), '?')}"
                     + f" | {c} | {pr} | {ag} | {evc(note)}" + (f" (helper guards {res['helpers']})"
                                                                 if res.get("helpers") else "")
                     + (" (own guard above the marker, flipped by spec)" if res.get("own_above") else ""))
        else:
            L.append(f"- 0x{va} {name} | - | - | - | - | - | - | {c}{': ' + res['err'] if res.get('err') else ''} | "
                     f"{pr} | {ag} | {evc(note)}")
    L += ["", "## Counts", "", "Class: " + ", ".join(f"{c} {n}" for c, n in sorted(counts.items(), key=lambda p: -p[1]))
          + f" = {len(out)}; T12 rule walls {len(t12)}; total {len(out) + len(t12)}.",
          f"Agreement with prior: {agree}/{len(out)} (no draft rows count as their prior class only when equal).", "",
          "Top dominant-kind share per class (dominant kind count / S+X+R+C+B; * = evidence-changed):", ""]
    for c in sorted({res["cls"] for *_, res in out if res.get("share") is not None}):
        top = sorted([(res["share"], va, note) for va, _, note, _, _, res in out
                      if res["cls"] == c and res.get("share") is not None], key=lambda p: (-p[0], p[1]))[:3]
        L.append(f"- {c}: " + ", ".join(f"0x{va} {s:.2f}{'*' if evc(n) == 'y' else ''}" for s, va, n in top))
    L += ["", "## T12 rule-wall list (not probed)", "", ", ".join(f"0x{va}" for va, *_ in t12), "",
          "## Decl-order probe (D8)", ""] + decl_order(scratch) + [""]
    # The hand-written tail (expert notes from the clean decl swap on, thinker answers verbatim) is kept on a re-run.
    keep = "## Decl-order swap (expert, 8.4 T10)"
    old = OUT_MD.read_text(encoding="utf-8") if OUT_MD.is_file() else ""
    tail = old[old.index(keep):] if keep in old else "## Thinker round\n"
    OUT_MD.write_text("\n".join(L) + "\n" + tail, encoding="utf-8", newline="\n")  # 9.1 T10: LF on Windows (was no newline=)
    print(f"rows {len(rows)} (wall-thinker {n_wt} + T7 {len(T7_WALLS)}); probed+no-draft {len(out)}; T12 {len(t12)}; "
          + ", ".join(f"{c} {n}" for c, n in sorted(counts.items())) + f"; agree {agree}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
