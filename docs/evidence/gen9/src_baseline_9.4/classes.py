"""Item 2: class-copy truth check (read-only). Usage: PY classes.py

Finds every class/struct definition in src/ at namespace or class scope (a scope tracker over lex.py's code text;
local classes inside function bodies are skipped), names it with its enclosing namespaces/classes (std::X, A::B),
and for every name defined in more than one file compares each copy against the prototype PDB
(`PY tools/pdb_types.py class <name>`, outputs cached in pdb/, PDB-derived: scratch only, D46) and against the other
copies. Writes out/class_copies.csv (one row per copy), out/class_contradictions.csv, out/class_names.csv,
out/class_summary.json.

Per copy: bases = direct base names (access/virtual stripped); members = data members at the class's own scope with
the copy's `// 0x<off>` trailing offset where written; size = DECOMP_SIZE_ASSERT(<name>, n) in the same file, and the
end offset of the last member when its size is computable (primitive, pointer, or array of those with a literal size).
Classes (first that applies):
  template      the head starts with `template` (not compared)
  not_in_pdb    pdb_types finds no record for the name
  contradicts   direct base list differs from the PDB's; or a named member at an offset the PDB does not give that
                name (own or inherited, absolute offset); or a named member the PDB class and its bases lack;
                or a size assert != PDB size; or a computable end offset > PDB size
  agrees        bases equal, nothing contradicts, every PDB direct data member present by name
  partial       bases equal, nothing contradicts, some PDB direct data member omitted
"""
import csv
import json
import re
import subprocess
import sys
from collections import defaultdict, Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import common  # noqa: E402
from lex import lex  # noqa: E402

PY = sys.executable
PDB_DIR = common.BASE / "pdb"  # was HERE / "pdb"
R_HEAD = re.compile(r"^(template\s*<.*>\s*)?(?:typedef\s+)?(class|struct|union)\s+(?:__declspec\([^)]*\)\s*)?"
                    r"([A-Za-z_][\w]*(?:::[A-Za-z_]\w*)*(?:\s*<.*>)?)\s*(?::(?!:)\s*(.*))?$", re.S)
R_NS = re.compile(r"^namespace\s*(\w*)$")
R_LINK = re.compile(r'^extern\s*""$')
R_ACCESS = re.compile(r"^\s*(?:(?:public|private|protected)\s*:\s*)+")
R_OFF = re.compile(r"^\s*0x([0-9A-Fa-f]+)\b")
R_PROTO = re.compile(r"\bproto\s+0x([0-9A-Fa-f]+)")
R_ASSERT = re.compile(r"DECOMP_SIZE_ASSERT\s*\(\s*(?:struct\s+|class\s+)?([\w:]+(?:<[^)]*>)?)\s*,\s*([^)]+)\)")
R_PLACE = re.compile(r"^(?:field_([0-9A-Fa-f]+)|_?pad\w*|unknown\w*|_unk\w*|_?reserved\w*)$")
PRIM = {"char": 1, "bool": 1, "unsigned char": 1, "signed char": 1, "BYTE": 1, "short": 2, "unsigned short": 2,
        "wchar_t": 2, "WORD": 2, "int": 4, "unsigned int": 4, "unsigned": 4, "long": 4, "unsigned long": 4,
        "float": 4, "DWORD": 4, "UINT": 4, "BOOL": 4, "double": 8, "__int64": 8, "unsigned __int64": 8}


def _split_top(s, sep=","):
    out, d, cur = [], 0, []
    for ch in s:
        if ch in "<([":
            d += 1
        elif ch in ">)]":
            d -= 1
        if ch == sep and d == 0:
            out.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    out.append("".join(cur))
    return out


def _norm(t):
    t = re.sub(r"\s+", "", t).lstrip(":")
    return t[5:] if t.startswith("std::") else t


def _eval(expr):
    e = expr.strip()
    if not re.fullmatch(r"[0-9A-Fa-fx+\-*/() ]+", e):
        return None
    try:
        v = eval(e.replace("/", "//"), {"__builtins__": {}}, {})  # literal arithmetic only (checked above)
    except Exception:
        return None
    return v if isinstance(v, int) else None


def _member(stmt):
    """-> (name, type_text, dims) or None for a data-member declaration statement."""
    s = R_ACCESS.sub("", stmt).strip()
    if not s or re.match(r"^(typedef|friend|using|enum|static|template|virtual|explicit|operator)\b", s):
        return None
    if re.fullmatch(r"(?:class|struct|union)\s+[\w:]+", s):  # nested forward declaration
        return None
    if "operator" in s:
        return None
    parts = _split_top(s.split("=")[0])
    s = parts[0].strip()
    extra = [re.sub(r"[\s*&]|\[.*", "", x.split("=")[0]) for x in parts[1:]]
    extra = [x for x in extra if re.fullmatch(r"[A-Za-z_]\w*", x)]
    fnp = re.match(r"^[^()]*\(\s*[\w:]*\*\s*(\w+)\s*\)\s*\(", s)
    if "(" in s and not fnp:
        return None
    if fnp:
        return fnp.group(1), "fnptr", [], []
    s = re.sub(r":\s*\d+\s*$", "", s).strip()  # bitfield
    m = re.match(r"^(.*?)([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)$", s, re.S)
    if not m or not m.group(1).strip():
        return None
    typ = m.group(1).strip()
    if typ in ("return", "delete", "goto", "case") or typ.endswith("::"):
        return None
    dims = re.findall(r"\[([^\]]*)\]", m.group(3))
    return m.group(2), typ, dims, extra


def _msize(typ, dims):
    t = re.sub(r"\b(const|volatile|mutable)\b", "", typ).strip()
    if t.endswith("*") or t == "fnptr":
        base = 4
    else:
        base = PRIM.get(re.sub(r"\s+", " ", t))
    if base is None:
        return None
    n = 1
    for d in dims:
        v = _eval(d)
        if v is None:
            return None
        n *= v
    return base * n


def parse_file(path):
    lines = lex(path)
    r = common.rel(path)
    defs = []
    stack = []
    stmt, stmt_line, stmt_lines = [], None, []
    for idx, L in enumerate(lines):
        if L.pp:
            continue
        for ch in L.code:
            if ch == "{":
                raw_t = "".join(stmt)
                lead = len(raw_t) - len(raw_t.lstrip())
                acc = R_ACCESS.match(raw_t[lead:])
                st = lead + (acc.end() if acc else 0)
                while st < len(raw_t) and raw_t[st].isspace():
                    st += 1
                if st < len(stmt_lines):
                    stmt_line = stmt_lines[st]
                text = R_ACCESS.sub("", raw_t.strip()).strip()
                ent = {"kind": "other"}
                m = R_HEAD.match(text)
                if R_NS.match(text):
                    ent = {"kind": "ns", "name": R_NS.match(text).group(1)}
                elif R_LINK.match(text):
                    ent = {"kind": "link"}
                elif m:
                    ctx_ok = all(e["kind"] in ("ns", "link", "class") for e in stack)
                    qual = [e["name"] for e in stack if e["kind"] in ("ns", "class") and e.get("name")]
                    name = re.sub(r"\s+", "", m.group(3))
                    sl = stmt_line if stmt_line is not None else idx
                    ent = {"kind": "class", "name": name, "ok": ctx_ok, "file": r, "line": sl + 1,
                           "qname": "::".join(qual + [name]), "kw": m.group(2),
                           "template": bool(m.group(1)) or any(e.get("template") for e in stack),
                           "col0": not lines[sl].raw[:1].isspace(),
                           "bases": [_norm(re.sub(r"^\s*(?:(?:public|private|protected|virtual)\s+)*", "", b))
                                     for b in _split_top(m.group(4))] if m.group(4) else [],
                           "members": []}
                    if ctx_ok:
                        defs.append(ent)
                elif text.startswith("enum") or re.match(r"^typedef\s+enum", text):
                    ent = {"kind": "enum"}
                stack.append(ent)
                stmt, stmt_line, stmt_lines = [], None, []
            elif ch == "}":
                if stack:
                    e = stack.pop()
                    if e["kind"] == "class":
                        e["close"] = idx + 1
                stmt, stmt_line, stmt_lines = [], None, []
            elif ch == ";":
                text = "".join(stmt).strip()
                if stack and stack[-1]["kind"] == "class" and stack[-1].get("ok"):
                    mm = _member(text)
                    if mm:
                        ct = L.ctext if L.has_lc else ""
                        mo = R_OFF.match(ct)
                        pr = R_PROTO.search(ct)
                        stack[-1]["members"].append({"name": mm[0], "type": mm[1], "dims": mm[2], "line": idx + 1,
                                                     "off": int(mo.group(1), 16) if mo else None,
                                                     "proto": int(pr.group(1), 16) if pr else None})
                        for xn in mm[3]:
                            stack[-1]["members"].append({"name": xn, "type": mm[1], "dims": [], "line": idx + 1,
                                                         "off": None, "proto": None})
                stmt, stmt_line, stmt_lines = [], None, []
            else:
                if stmt_line is None and not ch.isspace():
                    stmt_line = idx
                stmt.append(ch)
                stmt_lines.append(idx)
        stmt.append(" ")
        stmt_lines.append(idx)
    asserts = []
    for L in lines:
        if L.pp:
            continue
        for m in R_ASSERT.finditer(L.code):
            asserts.append((L.no, _norm(m.group(1)), _eval(m.group(2))))
    for d in defs:
        cands = [a for a in asserts if a[1] in (_norm(d["qname"]), _norm(d["name"])) and a[0] >= d["line"]]
        d["assert"] = cands[0][2] if cands else None
        d["assert_line"] = cands[0][0] if cands else None
    return defs


# ---- PDB side ----
_pdb_cache = {}


def pdb_class(name):
    """-> list of records {size, bases:[(name, off)], members:[(name, off)]} for the full records named `name`."""
    if name in _pdb_cache:
        return _pdb_cache[name]
    PDB_DIR.mkdir(parents=True, exist_ok=True)
    fn = PDB_DIR / (re.sub(r"[^\w.-]", "_", name)[:150] + ".txt")
    if fn.is_file():
        txt = fn.read_text(encoding="utf-8")
    else:
        p = subprocess.run([PY, str(common.REPO / "tools" / "pdb_types.py"), "class", name],
                           capture_output=True, text=True, cwd=common.REPO)
        if p.returncode not in (0, 1):
            sys.exit(f"pdb_types class {name!r}: rc {p.returncode}: {p.stderr.strip()[:300]}")
        txt = p.stdout if p.returncode == 0 else ""
        fn.write_text(txt, encoding="utf-8")
    recs = []
    for line in txt.splitlines():
        m = re.match(r"^(\S.*) size 0x([0-9a-fA-F]+) ti ", line)
        if m:
            recs.append({"size": int(m.group(2), 16), "bases": [], "members": []})
            continue
        if not recs:
            continue
        m = re.match(r"^  (?:base|vbase) (.+?) at 0x([0-9a-fA-F]+)", line)
        if m:
            recs[-1]["bases"].append((_norm(m.group(1)), int(m.group(2), 16)))
            continue
        m = re.match(r"^  (?:virtual base|ivbase|vbase) (.+)$", line)
        if m:
            recs[-1]["bases"].append((_norm(m.group(1)), None))
            continue
        m = re.match(r"^  member 0x([0-9a-fA-F]+) (\w+):", line)
        if m:
            recs[-1]["members"].append((m.group(2), int(m.group(1), 16)))
    _pdb_cache[name] = recs
    return recs


def pick(recs):
    """The record a base name resolves to: the first with bases or members, else the first."""
    for r in recs:
        if r["bases"] or r["members"]:
            return r
    return recs[0] if recs else None


def flat(name, base_off=0, depth=0, rec=None):
    """-> ({member name: set(abs offsets)}, {ancestor name: set(abs offsets)}) over `rec` (default: pick(name's
    records)) and its bases, recursively."""
    mem, anc = defaultdict(set), defaultdict(set)
    rec = rec or pick(pdb_class(name))
    if rec is None or depth > 12:
        return mem, anc
    for n, o in rec["members"]:
        mem[n].add(base_off + o)
    for b, o in rec["bases"]:
        bo = base_off + (o or 0)
        anc[b].add(bo)
        m2, a2 = flat(b, bo, depth + 1)
        for k, v in m2.items():
            mem[k] |= v
        for k, v in a2.items():
            anc[k] |= v
    return mem, anc


def classify(d):
    """-> (class, [reasons], notes dict)"""
    if d["template"]:
        return "template", [], {}
    recs = pdb_class(d["qname"]) or (pdb_class(d["name"]) if d["qname"] != d["name"] else [])
    lookup = d["qname"] if pdb_class(d["qname"]) else d["name"]
    if not recs:
        return "not_in_pdb", [], {}
    best = None
    for ri, rec in enumerate(recs):
        reasons, notes = [], {"pdb_size": rec["size"], "pdb_bases": [b for b, _ in rec["bases"]], "records": len(recs)}
        pb = [b for b, _ in rec["bases"]]
        mem, anc = flat(lookup, rec=rec)
        if [_norm(b) for b in d["bases"]] != pb:
            sub = "foreign"
            if d["bases"] and not pb:
                sub = "extra-base"
            elif pb and not d["bases"]:
                sub = "missing-base"
            elif d["bases"] and all(b in anc and 0 in anc[b] for b in d["bases"]) and len(d["bases"]) == 1:
                sub = "collapsed-to-ancestor-at-0"
            if sub == "missing-base" and not d["members"]:
                sub = "missing-base-methods-only"
            reasons.append(f"bases {d['bases']} vs PDB {pb} ({sub})")
            notes["base_sub"] = sub
        own = {n for n, _ in rec["members"]}
        named = set()
        for m in d["members"]:
            pm = R_PLACE.match(m["name"])
            if pm:
                if pm.group(1) and m["off"] is not None and int(pm.group(1), 16) != m["off"]:
                    notes.setdefault("placeholder_selfmismatch", []).append(f"{m['name']}@0x{m['off']:X} L{m['line']}")
                continue
            named.add(m["name"])
            if m["name"] not in mem:
                reasons.append(f"member {m['name']} (L{m['line']}) not in PDB class or bases")
                continue
            if m["off"] is not None and m["off"] not in mem[m["name"]]:
                doc = m["proto"] is not None and m["proto"] in mem[m["name"]]
                reasons.append(f"member {m['name']} (L{m['line']}) at 0x{m['off']:X} vs PDB "
                               f"{'/'.join('0x%X' % o for o in sorted(mem[m['name']]))}"
                               + (" [documented: proto note]" if doc else ""))
                if doc:
                    notes["documented_offsets"] = notes.get("documented_offsets", 0) + 1
                if len(mem[m["name"]]) == 1:
                    notes.setdefault("deltas", []).append(m["off"] - next(iter(mem[m["name"]])))
        if d["assert"] is not None and d["assert"] != rec["size"]:
            reasons.append(f"DECOMP_SIZE_ASSERT 0x{d['assert']:X} vs PDB 0x{rec['size']:X}")
            notes["size_delta"] = d["assert"] - rec["size"]
        last = [m for m in d["members"] if m["off"] is not None]
        if last:
            lm = max(last, key=lambda m: m["off"])
            sz = _msize(lm["type"], lm["dims"])
            if sz is not None:
                end = lm["off"] + sz
                notes["end"] = end
                if end > rec["size"]:
                    reasons.append(f"end offset 0x{end:X} ({lm['name']}) > PDB size 0x{rec['size']:X}")
        notes["omitted"] = len(own - named)
        cls = "contradicts" if reasons else ("agrees" if not (own - named) else "partial")
        if best is None or (cls != "contradicts", -len(reasons)) > (best[0] != "contradicts", -len(best[1])):
            best = (cls, reasons, notes)
        if cls != "contradicts":
            break
    return best


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    root = Path(argv[argv.index("--root") + 1]) if "--root" in argv else common.SRC
    out = Path(argv[argv.index("--out") + 1]) if "--out" in argv else common.OUT
    out.mkdir(parents=True, exist_ok=True)
    defs = []
    for p in common.src_files(root):
        defs += parse_file(p)
    files_by = defaultdict(set)
    for d in defs:
        files_by[d["qname"]].add(d["file"])
    multi = {n for n, fs in files_by.items() if len(fs) > 1}
    rows, contra = [], []
    cnt = Counter()
    by_name = defaultdict(list)
    for d in sorted(defs, key=lambda d: (d["qname"], d["file"], d["line"])):
        if d["qname"] not in multi:
            continue
        cls, reasons, notes = classify(d)
        d["cls"], d["reasons"], d["notes"] = cls, reasons, notes
        cnt[cls] += 1
        by_name[d["qname"]].append(d)
        rows.append([d["qname"], d["file"], d["line"], int(d["col0"]), cls, len(d["members"]),
                     "|".join(d["bases"]), "" if d["assert"] is None else hex(d["assert"]),
                     "" if "pdb_size" not in notes else hex(notes["pdb_size"]), "|".join(notes.get("pdb_bases", [])),
                     notes.get("omitted", ""), notes.get("base_sub", ""), notes.get("documented_offsets", 0),
                     ";".join(notes.get("placeholder_selfmismatch", [])),
                     ",".join(("+" if x >= 0 else "-") + hex(abs(x)) for x in notes.get("deltas", [])),
                     "" if "size_delta" not in notes else hex(notes["size_delta"]), " ;; ".join(reasons)])
        if cls == "contradicts":
            contra.append(d)
    # copy-vs-copy
    nrows, xdis = [], Counter()
    for n, ds in sorted(by_name.items()):
        bl = {tuple(d["bases"]) for d in ds if not d["template"]}
        sz = {d["assert"] for d in ds if d["assert"] is not None}
        offs = defaultdict(set)
        for d in ds:
            for m in d["members"]:
                if m["off"] is not None and not R_PLACE.match(m["name"]):
                    offs[m["name"]].add(m["off"])
        moff = sorted(k for k, v in offs.items() if len(v) > 1)
        c = Counter(d["cls"] for d in ds)
        dis = []
        if len(bl) > 1:
            dis.append("bases")
            xdis["bases"] += 1
        if len(sz) > 1:
            dis.append("size")
            xdis["size"] += 1
        if moff:
            dis.append("member_offset")
            xdis["member_offset"] += 1
        if dis:
            xdis["any"] += 1
        nrows.append([n, len(ds), len({d["file"] for d in ds}), c["agrees"], c["partial"], c["contradicts"],
                      c["not_in_pdb"], c["template"], "|".join(dis), " / ".join("|".join(b) or "-" for b in sorted(bl)),
                      " / ".join(hex(s) for s in sorted(sz)), ",".join(moff)])
    O = out
    hdr = ["name", "file", "line", "col0", "class", "n_members", "bases", "size_assert", "pdb_size", "pdb_bases",
           "pdb_members_omitted", "base_sub", "documented_offsets", "placeholder_selfmismatch", "offset_deltas",
           "size_delta", "reasons"]
    with open(O / "class_copies.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(hdr)
        w.writerows(rows)
    with open(O / "class_names.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["name", "copies", "files", "agrees", "partial", "contradicts", "not_in_pdb", "template",
                    "copies_disagree_on", "base_lists", "size_asserts", "members_with_2+_offsets"])
        w.writerows(nrows)
    rs = Counter()
    for d in contra:
        kinds = set()
        for x in d["reasons"]:
            if x.startswith("bases"):
                kinds.add("bases:" + d["notes"].get("base_sub", "?"))
            elif "not in PDB" in x:
                kinds.add("unknown_member")
            elif "[documented" in x:
                kinds.add("offset_documented")
            elif " at 0x" in x:
                kinds.add("offset")
            elif x.startswith("DECOMP"):
                kinds.add("size_assert")
            elif x.startswith("end offset"):
                kinds.add("oversize_end")
        for k in kinds:
            rs[k] += 1
        d["kinds"] = sorted(kinds)
    # an undocumented offset mismatch whose (name, member, offset) carries a proto note in another copy
    docd = set()
    for ds in by_name.values():
        for d in ds:
            for m in d["members"]:
                if m["proto"] is not None and m["off"] is not None:
                    docd.add((d["qname"], m["name"], m["off"]))
    W = {"unknown_member": 5, "bases:foreign": 4, "bases:extra-base": 4, "size_assert": 3, "oversize_end": 2,
         "bases:collapsed-to-ancestor-at-0": 1, "bases:missing-base": 1}
    und = Counter()
    for d in contra:
        n_und, n_else = 0, 0
        for m in d["members"]:
            pm = R_PLACE.match(m["name"])
            for x in d["reasons"]:
                if x.startswith(f"member {m['name']} (L{m['line']}) at ") and "[documented" not in x:
                    if (d["qname"], m["name"], m["off"]) in docd:
                        n_else += 1
                    else:
                        n_und += 1
        d["und_offsets"], d["else_offsets"] = n_und, n_else
        und["offset_mismatches_undocumented_anywhere"] += n_und
        und["offset_mismatches_documented_in_another_copy"] += n_else
        und["copies_with_offset_undocumented_anywhere"] += 1 if n_und else 0
        d["score"] = sum(W.get(k, 0) for k in d["kinds"]) + 2 * n_und + n_else
    und["offset_mismatches_documented_in_this_copy"] = sum(d["notes"].get("documented_offsets", 0) for d in contra)
    contra.sort(key=lambda d: (-d["score"], d["file"], d["line"]))
    with open(O / "class_contradictions.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["score", "where", "name", "kinds", "offsets_undocumented_anywhere", "offsets_documented_elsewhere",
                    "reasons"])
        for d in contra:
            w.writerow([d["score"], f"{d['file']}:{d['line']}", d["qname"], "|".join(d["kinds"]), d["und_offsets"],
                        d["else_offsets"], " ;; ".join(d["reasons"])])
    allc = Counter()
    single = [d for d in defs if d["qname"] not in multi]
    summ = {"definitions_total": len(defs), "definitions_col0": sum(1 for d in defs if d["col0"]),
            "distinct_names": len(files_by), "names_in_gt1_files": len(multi),
            "copies_of_multi_names": sum(cnt.values()), "copy_classes": dict(sorted(cnt.items())),
            "contradiction_kinds_copies": dict(sorted(rs.items())), "names_copies_disagree": dict(sorted(xdis.items())),
            "offset_documentation": dict(und),
            "contradicting_copies_strict": len(contra),
            "contradicting_copies_excl_methods_only_missing_base": sum(1 for d in contra if d["kinds"] != ["bases:missing-base-methods-only"]),
            "single_file_definitions": len(single), "pdb_names_queried": len(_pdb_cache),
            "offset_delta_hist": dict(Counter(("+" if x >= 0 else "-") + hex(abs(x)) for d in contra
                                              for x in d["notes"].get("deltas", [])).most_common()),
            "size_delta_hist": dict(Counter(hex(d["notes"]["size_delta"]) for d in contra
                                            if "size_delta" in d["notes"]).most_common()),
            "placeholder_selfmismatch_copies": sum(1 for d in defs if d.get("notes", {}).get("placeholder_selfmismatch"))}
    (O / "class_summary.json").write_text(json.dumps(summ, indent=1), encoding="utf-8")
    print(json.dumps(summ))
    return 0


if __name__ == "__main__":
    sys.exit(main())
