"""Write a unit's src file holding SwampScript creationFunc rows (C0126 form, generated per C0135).

Usage: PY tools/gen_creationfunc.py <obj basename> <VA>... [--out DIR]
  <obj basename>  unit object, e.g. switchCrypt.obj (matched case-insensitively against units.toml names)
  <VA>            creationFunc row VAs (hex) of that unit, from pool_buckets.md / next_candidates.md
  --out DIR       write <name>.cpp into DIR instead of the unit's src path (default: src/<path from objname>)
       PY tools/gen_creationfunc.py --self-test
  --self-test     regenerate Spring.cpp as generated at 963b13ce9 into .run/<phase>/ scratch; require it byte-equal to
                  that blob minus its `// UNIT:` line, `// NAMES:` as line 1, the src-rooted include as line 2; 4 negative controls; exit 0 pass, 1 fail.
Line 1 of the written file is `// NAMES: proto-pdb:default.pdb`; no `// UNIT:` line (dropped at 6.2 T5); line 2 is
`#include "include/decomp.h"` (src-rooted, 6.2 T12; was the relative ladder).

Per row: the class's PDB base chain to SwampScript as size shells (D78: names from the PDB, opaque tail
field_<off>), ctor access from the retail reloc name, creationFunc access from the mangled name, file literal from
the retail `??_C` pin, line and size from the pushes, PROTOTYPE line from proto_map. Asserts the pushed size equals
the PDB size and the ctor reloc exists; a row that fails an assert is not the script form (C0135). The written file
carries the unit's current opt; set opt from a control first (C0065, C0135). Needs llvm-objdump on PATH.
6.4 T8.c1: <obj basename> is an exact units.toml name first, else the backslash+name suffix (as gen_registerme). Ruled form:
no `// NAME: proto-pdb:default.pdb` tags (START_HERE.md:52-55). Node form `?creationFunc@X@@[CS]APAVSwampSceneNode@@XZ`
(`new(...) X;`, `X();` access from the `??0X@@?AE@XZ` reloc; chain root SwampSceneNode). Size-differs (C0436): push !=
PDB size shells X to the push (`// !FAKE:` tail, `// was 0x<pdb>`); push < PDB only while the base fits; push 0 refused.
A row whose literal is not a `??_C` pin or whose ctor is unnamed/inline is refused `needs pin: <target> (literal | ctor
| ??_7)` (rc 1, nothing written); was an AssertionError/AttributeError.
Origin: 3.3 T13 scratch gen_cf.py (69 creationFunc rows matched), promoted at 3.3 T18.
"""
import argparse, json, os, pathlib, re, shutil, subprocess, sys, tomllib

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import vv_inputs, xbe_info  # noqa: E402

B = chr(92)
NL = chr(10)
P = sys.executable
NAMES = "// NAMES: proto-pdb:default.pdb"  # file line 1 (CONVENTIONS §1, standard §1.2)
INCLUDE = '#include "include/decomp.h"'  # line 2, src-rooted through build's fixed /I src (6.2 T8, R750 1.3 and 6)
# Self-test unit: Spring.cpp as generated at 963b13ce9 (hand-edited since, so the blob, not src, is the expected form).
SELF_TEST = ("963b13ce9", "src/Apps/Vince/scripts/Crypt_city/Spring.cpp")


def _phase_run_dir():
    """.run/<phase> for the open plan's `# Phase <id>` heading (as tools/run.sh, byte_compare), else .run."""
    plan = ROOT / "phase-ends" / "current" / "PHASE_PLAN.md"
    if plan.is_file():
        for line in plan.read_text(encoding="utf-8").splitlines():
            m = re.match(r"# Phase (\S+)", line)
            if m:
                return ROOT / ".run" / m.group(1)
    return ROOT / ".run"


def self_test():
    """Regenerate SELF_TEST's unit via the CLI with --out; require the generated blob minus its UNIT line, NAMES as line 1."""
    rev, src = SELF_TEST
    blob = subprocess.run(["git", "-C", str(ROOT), "show", f"{rev}:{src}"], capture_output=True, check=True).stdout
    first, rest = blob.decode("latin-1").split(NL, 1)
    assert first.startswith("// UNIT: "), first
    obj = re.search(r"OBJ: \S*?([^" + B + B + r"\s]+\.obj)", first).group(1)
    vas = re.findall(r"// FUNCTION: USA 0x([0-9A-F]{8})", rest)
    ladder = rest.split(NL, 1)[0]
    assert re.fullmatch(r'#include "(\.\./)+include/decomp\.h"', ladder), ladder
    want = NAMES + NL + INCLUDE + NL + rest.split(NL, 1)[1]  # 6.2 T12: the blob's ladder include, src-rooted
    want = ruled(want)  # 6.4 T8.c1: the blob minus its `// NAME: proto-pdb:default.pdb` tags
    assert ruled(STD_BLOCK) in want, "self-test blob lacks the std block"
    want = want.replace(ruled(STD_BLOCK), SWAMPSTRING, 1)  # 6.4 T8.c4: the blob's std block as the header include
    scratch = _phase_run_dir() / "gen_creationfunc_selftest"
    shutil.rmtree(scratch, ignore_errors=True)
    try:
        r = subprocess.run([P, __file__, obj, *vas, "--out", str(scratch)], capture_output=True, text=True)
        out = scratch / os.path.basename(src)
        got = out.read_bytes().decode("latin-1") if r.returncode == 0 and out.is_file() else None
    finally:
        shutil.rmtree(scratch, ignore_errors=True)
    controls = [first + NL + rest, rest, want.replace("creationFunc", "creationFunX", 1),  # UNIT form, no NAMES, 1 edit
                NAMES + NL + rest]  # 6.2 T12: the relative-ladder include
    failed = sum(got != c for c in controls)
    print(f"controls: {failed} failed as expected of {len(controls)}")
    ok = got == want and failed == len(controls)
    print(f"self-test {'PASS' if ok else 'FAIL'}: {src}@{rev} rows {len(vas)} rc {r.returncode}")
    return 0 if ok else 1

# 6.4 T8.c4: SwampString from its header; was a local `namespace std {...}` + typedef (provenance members, D78)
STD_BLOCK = r"""namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string;
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;
"""
SWAMPSTRING = '#include "Libs/SwampShared/SwampString.h"' + NL
PRELUDE = SWAMPSTRING + r"""
class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3;              // NAME: proto-pdb:default.pdb
class SwampSceneNode;        // NAME: proto-pdb:default.pdb

class SwampScript { // NAME: proto-pdb:default.pdb
public:
    enum CollisionType { // NAME: proto-pdb:default.pdb
        HorizontalCollision = 0,
        VerticalCollision = 1
    };
    virtual ~SwampScript();                                        // vtable+0x00
    virtual bool TestActivate() const;                             // vtable+0x04
    virtual void Activate();                                       // vtable+0x08
    virtual void Deactivate();                                     // vtable+0x0C
    virtual void FrameTick();                                      // vtable+0x10
    virtual void TimerEvent(unsigned int);                         // vtable+0x14
    virtual void AnimationFinished();                              // vtable+0x18
    virtual void SecondaryAnimationFinished();                     // vtable+0x1C
    virtual void AnimationInterrupted();                           // vtable+0x20
    virtual void SecondaryAnimationInterrupted();                  // vtable+0x24
    virtual void AnimationTrigger(const SwampString&, float, float, unsigned int); // vtable+0x28
    virtual bool LosingControl(const SwampString&);                // vtable+0x2C
    virtual void GainingControl(SwampScript*);                     // vtable+0x30
    virtual void Message(SwampScript*, int, void*);                // vtable+0x34
    virtual void EnteringRegion(SwampSceneNode*);                  // vtable+0x38
    virtual void LeavingRegion(SwampSceneNode*);                   // vtable+0x3C
    virtual void SoundFinished(const SwampString&);                // vtable+0x40
    virtual void SoundStreamerFinished(const SwampString&);        // vtable+0x44
    virtual void MovieFinished(const SwampString&);                // vtable+0x48
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual void HitBy(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x50
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58
    virtual void SetNode(SwampSceneNode*);                         // vtable+0x5C
    virtual void InvalidateScript();                               // vtable+0x60

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);"""

KNOWN = {"SwampScript": 0x4C, "CritterMain": 0xBC, "SwampSceneNode": 0xA4}
# 6.4 T8.c1: node-form chains end here (PDB: SwampSceneNode size 0xa4, vfptr, ~SwampSceneNode INTRO vtable+0x0)
NODE_ROOT = """class SwampSceneNode {
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00

    char field_4[0xA4 - 0x4];          // 0x04 (not reached)
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);"""
TAG = re.compile(r"(?m)^// NAME: proto-pdb:default\.pdb\n|[ \t]*// NAME: proto-pdb:default\.pdb$")


def ruled(txt):
    """Ruled form (START_HERE.md:52-55, 6.4 T8.c1): no `// NAME: proto-pdb:default.pdb` tag; NAMES line 1 covers them."""
    return TAG.sub("", txt)


def refuse(msg):
    sys.exit("gen_creationfunc: REFUSED " + msg)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split(NL)[0], epilog=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("obj", nargs="?")
    ap.add_argument("vas", nargs="*")
    ap.add_argument("--out")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args()
    if a.self_test:
        sys.exit(self_test())
    if not a.obj or not a.vas:
        ap.error("obj and at least one VA are required")
    os.chdir(ROOT)
    units = tomllib.loads((ROOT / "config/retail/units.toml").read_text())["unit"]
    hits = [q for q in units if q["name"].lower() == a.obj.lower()]  # 6.4 T8.c1: exact name first (gen_registerme)
    if not hits:
        hits = [q for q in units if q["name"].lower().endswith(B + a.obj.lower())]
    if len(hits) != 1:
        sys.exit(f"gen_creationfunc: {len(hits)} units match {a.obj}")
    unit = hits[0]
    cuts = sorted((ROOT / "derived/delink").glob("retail-*"))
    if len(cuts) != 1:
        sys.exit(f"gen_creationfunc: expected one derived/delink/retail-* cut, found {len(cuts)}")
    syms = {}
    for f in ("config/retail/symbols.txt", "config/retail/symbols_pin.txt"):
        for line in (ROOT / f).read_text().splitlines():
            p = line.split()
            if len(p) >= 4 and p[0].startswith("0x"):
                syms.setdefault(p[3], int(p[0], 16))
                if p[1] == "func" and p[2] != "-":
                    syms.setdefault(("va", int(p[0], 16)), (p[3], int(p[2], 16)))
    vas = sorted(int(v, 16) for v in a.vas)
    proto = {}
    for l in open(ROOT / "derived/proto_map/retail-xbe/functions.jsonl"):
        d = json.loads(l)
        for t in d.get("targetVAs") or []:
            if int(t, 16) in vas and d.get("hits", 1) == 1:
                proto[int(t, 16)] = (d["protoVA"], d["class"])
    x = vv_inputs.input_path("retail_xbe").read_bytes()
    info = xbe_info.parse_xbe(x)

    def pdb(c):
        r = subprocess.run([P, "tools/pdb_types.py", "class", c], capture_output=True, text=True).stdout
        best = None
        for blk in re.split(r"(?m)^(?=\S)", r):
            m = re.match(r"(\S+) size 0x([0-9a-f]+)", blk)
            if not m or m.group(1) != c:
                continue
            sz = int(m.group(2), 16)
            b = re.search(r"base (\S+) at 0x0", blk)
            if best is None or sz > best[0]:
                best = (sz, b.group(1) if b else None)
        return best

    shells, order = {}, []

    def chain(c):
        while c not in KNOWN and c not in shells:
            sz, base = pdb(c)
            assert base, f"{c}: no base"
            shells[c] = (sz, base)
            chain(base)
            order.append(c)
            return

    def size_of(c):
        """Shell size: KNOWN, else the row's push (size-differs, C0436), else the PDB size."""
        return KNOWN[c] if c in KNOWN else (shells[c][4] if len(shells[c]) > 4 else shells[c][0])

    out_fn = []
    for va in vas:
        name, size = syms[("va", va)]
        if not unit["text_start"] <= va < unit.get("text_end", 0):  # 6.4 T8.c1: twin units share a basename
            refuse(f"0x{va:08X} is not in {unit['name']}")
        obj = cuts[0] / unit["name"].replace(B, "__")
        off = va - unit["text_start"]
        r = subprocess.run(["llvm-objdump", "-dr", "--no-show-raw-insn", "--x86-asm-syntax=intel",
                            "--start-address=0x%x" % off, "--stop-address=0x%x" % (off + size), str(obj)],
                           capture_output=True, text=True).stdout
        pushes = re.findall(r"push\s+0x([0-9a-f]+)", r)
        cls = re.match(r"\?creationFunc@(\w+)@@", name).group(1)
        tail = name[len("?creationFunc@" + cls + "@@"):]
        acc = {"C": "private", "K": "protected", "S": "public"}.get(tail[:1])
        node = tail[1:] == "APAVSwampSceneNode@@XZ"  # 6.4 T8.c1: node form; was script form only
        if not acc or not (node or tail[1:] == "APAVSwampScript@@PAVSwampSceneNode@@@Z"):
            refuse(f"0x{va:08X} {name}: not a script or node creationFunc")
        dirs = re.findall(r"DIR32\s+(\S+)", r)
        if not dirs:
            refuse(f"0x{va:08X} {cls}: no literal reloc")
        lit = dirs[0]
        if not lit.startswith("??_C@"):  # 6.4 T8.c1: was an AttributeError
            refuse(f"0x{va:08X} {cls} needs pin: {lit} literal")
        o = xbe_info.va_to_off(info if info is not None else x, syms[lit])
        s = x[o:x.index(b"\0", o)].decode("latin-1")
        line, nsz = int(pushes[0], 16), int(pushes[-1], 16)
        if nsz == 0:
            refuse(f"0x{va:08X} {cls}: pushed size 0")
        chain(cls)
        sz, base = shells[cls][:2]
        if nsz < sz and nsz < size_of(base):  # 6.4 T8.c1 (C0436): push != PDB shells to the push while the base fits
            refuse(f"0x{va:08X} {cls}: push 0x{nsz:X} < PDB 0x{sz:X} and < base {base} 0x{size_of(base):X}")
        cm = re.search(r"REL32\s+(\?\?0" + cls + r"@@(\w)AE@" + ("XZ" if node else r"PAVSwampSceneNode@@@Z") + ")", r)
        if not cm:  # 6.4 T8.c1: a pin need for T14; was assert (cls, "ctor reloc")
            vt = [d for d in dirs[1:] if not d.startswith("??")]
            fn = [t for t in re.findall(r"REL32\s+(\S+)", r) if not t.startswith("?")]
            if vt:
                refuse(f"0x{va:08X} {cls} needs pin: {vt[0]} (??_7)")
            if fn:
                refuse(f"0x{va:08X} {cls} needs pin: {fn[0]} (ctor)")
            refuse(f"0x{va:08X} {cls}: no ctor reloc and no unnamed ctor or vtable target")
        shells[cls] = (sz, base, acc, {"Q": "public", "A": "private", "I": "protected"}[cm.group(2)], nsz, node)
        pv = proto.get(va)
        ann = ([f"// FUNCTION: USA 0x{va:08X}"] + ([f"// PROTOTYPE: PREVIEW {pv[0]} {pv[1]}"] if pv else [])
               + ["// NAME: proto-pdb:default.pdb"])
        hdr = "header path" if s.endswith(".h") else "relative path"
        esc = s.replace(B, B + B)
        sig, new = ((f"SwampSceneNode* {cls}::creationFunc()", f'    return new("{esc}", {line}) {cls};') if node else
                    (f"SwampScript* {cls}::creationFunc(SwampSceneNode* node)", f'    return new("{esc}", {line}) {cls}(node);'))
        out_fn.append(NL.join(ann + [sig, "{",
            f"    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ ({hdr}), ours differs",
            new, "}"]))

    o = unit["objname"]
    path = re.sub(r"(?i)^d:[/" + B + B + r"]beep[/" + B + B + "]", "", o).replace(B, "/")
    path = re.sub(r"(?i)/xbox/officialrelease/", "/", path)
    path = "src/" + path[:-4] + ".cpp"
    txt = [NAMES,  # was the `// UNIT:` line, dropped at 6.2 T5 (units.toml holds obj and opt)
           INCLUDE]  # 6.2 T12 (R750 point 6): src-rooted; was the relative ladder "../" * depth
    txt.append(PRELUDE)
    if "SwampSceneNode" in [shells[c][1] for c in order]:  # 6.4 T8.c1: node-form chain root
        txt += ["", NODE_ROOT]
    txt.append("")
    txt.append("void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z")
    for c in order:
        sz, base = shells[c][:2]
        psz, esz = size_of(base), size_of(c)
        body = ["", f"class {c} : public {base} {{ // NAME: proto-pdb:default.pdb", "public:"]
        if len(shells[c]) > 4:
            ctor, cf = ((f"    {c}();", "    static SwampSceneNode* creationFunc();") if shells[c][5] else
                        (f"    {c}(SwampSceneNode* node);", "    static SwampScript* creationFunc(SwampSceneNode* node);"))
            if shells[c][3] != "public":
                body += [f"{shells[c][3]}:", ctor, "public:"]
            else:
                body.append(ctor)
            if shells[c][2] != "public":
                body += [f"{shells[c][2]}:", cf, "public:"]
            else:
                body.append(cf)
        if esz == sz:
            if sz > psz:
                body += ["", f"    char field_{psz:X}[0x{sz:X} - 0x{psz:X}];".ljust(39) + f"// 0x{psz:X} (not reached)"]
            body += ["};", f"DECOMP_SIZE_ASSERT({c}, 0x{sz:X});"]
        else:  # 6.4 T8.c1 size-differs (C0436): shell sized to the retail push, PDB size kept in the comment
            lo = sz if esz > sz else psz
            body += ["", f"    // !FAKE: opaque tail; size from the retail creationFunc push (0x{esz:X}); the PDB says 0x{sz:X}, not reached"]
            # 6.4 T8.c4: provenance fake-fields form `kind; instrument; reason`; was "retail creationFunc pushes size ..."
            if esz > sz and sz > psz:
                body.append(f"    char field_{psz:X}[0x{sz:X} - 0x{psz:X}];".ljust(39) + f"// 0x{psz:X} (not reached)")
            if esz > lo:
                body.append(f"    char field_{lo:X}[0x{esz:X} - 0x{lo:X}];".ljust(39) + f"// 0x{lo:X} (not reached)")
            body += ["};", f"DECOMP_SIZE_ASSERT({c}, 0x{esz:X}); // was 0x{sz:X} (prototype PDB size)"]
        txt += body
    for f in out_fn:
        txt += ["", f]
    TXT = NL.join(txt) + NL
    for p, q in (("public:" + NL + "private:" + NL, "private:" + NL), ("public:" + NL + "protected:" + NL, "protected:" + NL),
                 ("private:" + NL + "public:" + NL + "private:" + NL, "private:" + NL), ("public:" + NL + "};", "};"),
                 ("public:" + NL + NL + "    char", NL + "    char"), ("public:" + NL + NL + "    // !FAKE", NL + "    // !FAKE")):
        while p in TXT:
            TXT = TXT.replace(p, q)
    TXT = ruled(TXT)  # 6.4 T8.c1: no per-entity NAME tags; was tagged on every class and function
    out = os.path.join(a.out, os.path.basename(path)) if a.out else path
    os.makedirs(os.path.dirname(out), exist_ok=True)
    open(out, "w", newline=NL).write(TXT.rstrip(NL) + NL)
    print(out, len(out_fn), "rows:", " ".join(f"0x{v:08X}:{syms[('va', v)][0]}" for v in vas))


if __name__ == "__main__":
    main()
