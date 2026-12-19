"""Controls for tools/probe_form.py (7.5 T5.c1): the `hidden` view, the wider jump list, flip's foreign-guard refusal.

CLI: probe_form_controls.py [--tool PATH]   (default tools/probe_form.py, loaded by importlib from PATH)
One control per change: each hidden class (imm, disp, ebp, target, reloc), each newly listed jump spelling, flip
refusing a guard outside the target function's block, normdiff unchanged on a mask-only row; plus one live control:
probe_form main on Critter::CanJorgeCollideWithMe (0x000ED7EA), whose hidden output must show the branch-target
difference at +0x55 (C0400); and (9.2.1 T7) an `--opt` value Git Bash rewrote into a path is refused
rc 2. Synthetic rows use invented bytes and VAs (D46); the live control prints no
disassembly. Prints each control PASS/FAIL and `probe_form controls: P passed, F failed of K`; exit 0 only when all
pass.
"""
import argparse
import contextlib
import importlib.util
import io
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
RVA = 0x00123400  # invented
NEW_JUMPS = ["jo", "jno", "js", "jns", "jcxz", "jecxz", "loop", "loope", "loopne", "jz", "jnz", "jc", "jnc"]


def row(off, ours, va, retail, first=False, reloc=""):
    lt = f"{off:04X} {'90':<16} {ours}" + (f" ;-> {reloc}" if reloc else "")
    return f"{'>>' if first else '  '} {lt:<64.64} | {va:08X} {'90':<16} {retail}"


def dis(*rows):
    return "\n".join([f"== ours x.obj ?f@@YAXXZ (64 B, 1 relocs) | retail 0x{RVA:X} (64 B)", *rows,
                      "first difference: line 1, ours +0x0"]) + "\n"


def tags(pf, text):
    return [h[3] for h in pf.hidden(text)]


def c_imm(pf):
    t = dis(row(0, "mov eax, 0x1234", RVA, "mov eax, 0x5678"))
    return tags(pf, t) == ["imm"] and pf.normdiff(t) == []


def c_disp(pf):
    t = dis(row(0, "mov eax, dword ptr [0x10]", RVA, "mov eax, dword ptr [0x20]"))
    return tags(pf, t) == ["disp"]


def c_ebp(pf):
    t = dis(row(0, "mov eax, dword ptr [ebp - 0x10]", RVA, "mov eax, dword ptr [ebp - 0x14]"))
    return tags(pf, t) == ["ebp"]


def c_target(pf):
    hid = dis(row(0, "jne 0x20", RVA, f"jne 0x{RVA + 0x24:x}"))
    same = dis(row(0, "jne 0x20", RVA, f"jne 0x{RVA + 0x20:x}"))  # same relative target: not hidden
    return tags(pf, hid) == ["target"] and tags(pf, same) == []


def c_reloc(pf):
    hid = dis(row(0, "call 0", RVA, "call 0", first=True, reloc="g"))
    masked = dis(row(0, "mov eax, dword ptr [0]", RVA, "mov eax, dword ptr [0x3a1000]", reloc="g"))  # va_dis's
    return tags(pf, hid) == ["reloc"] and tags(pf, masked) == []


def c_jump(spelling):
    def c(pf):
        t = dis(row(0, f"{spelling} 0x20", RVA, f"{spelling} 0x{RVA + 0x30:x}"))
        return pf.normdiff(t) == [] and tags(pf, t) == ["target"]
    return c


def _flip_refuses(pf, text, at, line):
    err = io.StringIO()
    try:
        with contextlib.redirect_stderr(err):
            pf.flip(text, at, 1)
    except SystemExit as e:
        return e.code == 2 and f"line {line}" in err.getvalue()
    return False


def c_flip(pf):
    g = "#ifdef NON_MATCHING"
    before_marker = f"// FUNCTION: USA 0x1\nvoid A()\n{{\n{g}\n    x();\n#endif\n}}\n\n// FUNCTION: USA 0x2\nvoid B()\n{{\n}}\n"
    closed_block = f"// FUNCTION: USA 0x1\n{g}\nstatic void h() {{\n}}\nvoid B()\n{{\n}}\n"
    inside = f"// FUNCTION: USA 0x1\n{g}\nvoid B()\n{{\n}}\n#endif\n"
    try:
        flipped = pf.flip(inside, "void B(", 1).startswith("// FUNCTION: USA 0x1\n#if 1\n")
    except SystemExit:
        flipped = False
    return (_flip_refuses(pf, before_marker, "void B(", 4) and _flip_refuses(pf, closed_block, "void B(", 2)
            and flipped)


def c_mask_only(pf):
    t = dis(row(0, "push ebx", RVA, "push ebx"),
            row(1, "mov ecx, 0xabcd", RVA + 1, "mov ecx, 0x1111"),
            row(6, "push esi", RVA + 6, "push edi"))
    return (pf.normdiff(t) == ["0006  push esi  ||  push edi"]
            and [(h[0], h[3]) for h in pf.hidden(t)] == [("0001", "imm")])


def c_live(pf):
    sym = None
    for f in ("symbols.txt", "symbols_pin.txt"):
        for ln in (REPO / "config/retail" / f).read_text(encoding="utf-8").splitlines():
            w = ln.split()
            if len(w) >= 4 and not ln.startswith("#") and int(w[0], 16) == 0x000ED7EA:
                sym = sym or w[3]
    if sym is None:
        print("    live: no symbol for 0x000ED7EA in config/retail/symbols*.txt")
        return False
    out = io.StringIO()
    try:
        with contextlib.redirect_stdout(out):
            rc = pf.main(["src/Apps/Vince/core/Critter.cpp", "--symbol", sym, "--va", "0x000ED7EA",
                          "--at", "bool Critter::CanJorgeCollideWithMe(",
                          "--out", str(__import__("byte_compare")._phase_run_dir() / "probe_form_controls")])  # was a fixed 7.5 T5.c1 scratch path (7.5 T25)
    except SystemExit as e:
        rc = e.code
    lines = out.getvalue().splitlines()
    summary = [ln for ln in lines if ln.strip().startswith("hidden ")]
    # C0400's +0x55 is the jne's displacement byte; the 2-byte short jne itself starts at +0x54
    hit = [ln for ln in lines if ln.strip()[:5] in ("0054 ", "0055 ") and ln.rstrip().endswith("[target]")]
    print(f"    live: main rc {rc}, hidden summary {'present' if summary else 'absent'}, +0x55 target row "
          f"{'present' if hit else 'absent'}")
    return rc == 0 and bool(summary) and bool(hit)


def c_opt_rewritten(pf):
    """9.2.1 T7: an --opt value Git Bash rewrote into a path (no leading / or -) is refused rc 2, nothing compiled."""
    err = io.StringIO()
    try:
        with contextlib.redirect_stderr(err), contextlib.redirect_stdout(io.StringIO()):
            rc = pf.main(["src/Apps/Vince/core/Critter.cpp", "--symbol", "x", "--va", "0x000ED7EA",
                          "--at", "bool Critter::CanJorgeCollideWithMe(", "--opt", "C:/Program Files/Git/O1 /Oy",
                          "--out", str(__import__("byte_compare")._phase_run_dir() / "probe_form_controls")])
    except SystemExit as e:
        rc = e.code
    hit = "MSYS_NO_PATHCONV=1" in err.getvalue()
    print(f"    opt: rc {rc}, MSYS_NO_PATHCONV line {'present' if hit else 'absent'}")
    return rc == 2 and hit


def main(argv):
    ap = argparse.ArgumentParser(prog="probe_form_controls.py", description=__doc__.split("\n\n")[0])
    ap.add_argument("--tool", default=str(REPO / "tools/probe_form.py"))
    a = ap.parse_args(argv)
    sys.path.insert(0, str(REPO / "tools"))
    spec = importlib.util.spec_from_file_location("probe_form_under_test", a.tool)
    pf = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(pf)
    controls = [("hidden imm", c_imm), ("hidden disp", c_disp), ("hidden ebp", c_ebp),
                ("hidden target (function-relative)", c_target), ("hidden reloc (>> row only)", c_reloc)]
    controls += [(f"jump {j}", c_jump(j)) for j in NEW_JUMPS]
    controls += [("flip refuses foreign guard", c_flip), ("normdiff unchanged on mask-only row", c_mask_only),
                 ("live CanJorgeCollideWithMe +0x55 target", c_live),
                 ("--opt rewritten by Git Bash refused", c_opt_rewritten)]
    passed = 0
    for name, fn in controls:
        try:
            ok = bool(fn(pf))
        except Exception as e:  # a missing function on an old tool is a FAIL, not a crash
            print(f"    {name}: {type(e).__name__}: {e}")
            ok = False
        passed += ok
        print(f"{'PASS' if ok else 'FAIL'} {name}")
    print(f"probe_form controls: {passed} passed, {len(controls) - passed} failed of {len(controls)}")
    return 0 if passed == len(controls) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
