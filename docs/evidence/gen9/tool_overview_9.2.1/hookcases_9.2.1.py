"""T6.c7 scratch: run githooks/* directly in the scratch clone against planted index/HEAD states.
Never runs git commit or git push. Prints one line per case: id | rc | refusal/last line (private values scrubbed).
argv[1] = clone dir; argv[2] = optional comma list of case prefixes to run (default all)."""
import hashlib, json, os, shutil, subprocess, sys, zlib
from pathlib import Path

C = Path(sys.argv[1]).resolve()
ONLY = sys.argv[2].split(",") if len(sys.argv) > 2 else None
PY = sys.executable  # 9.2.2 T12: was the developer's own python path (user-path audit, public cut 17)
SH = shutil.which("sh")
GITEXE = shutil.which("git")
LP = json.loads((C / "config/local_paths.json").read_text(encoding="utf-8"))
SECRETS = sorted({str(v) for v in LP.values() if isinstance(v, str) and len(v) > 3}
                 | {Path(str(v)).name for v in LP.values() if isinstance(v, str) and len(Path(str(v)).name) > 3},
                 key=len, reverse=True)
MSG = C / ".git" / "COMMIT_EDITMSG"
Z = "0" * 40


def scrub(s):
    for v in SECRETS:
        s = s.replace(v, "<VAL>").replace(v.replace("\\", "/"), "<VAL>")
    return s


def git(*a, inp=None, ok=True):
    p = subprocess.run(["git", *a], cwd=C, input=inp, capture_output=True)
    if ok and p.returncode:
        sys.exit(f"setup git {a[0]} rc {p.returncode}: {p.stderr.decode()[-300:]}")
    return p.stdout.decode("utf-8", "replace").strip()


def blob(b):
    return git("hash-object", "-w", "--stdin", inp=b)


def stage(path, b, mode="100644"):
    git("update-index", "--add", "--cacheinfo", f"{mode},{blob(b)},{path}")


def head_bytes(path):
    return subprocess.run(["git", "show", f"HEAD:{path}"], cwd=C, capture_output=True, check=True).stdout


def corrupt_obj(tag=b"pad"):
    """A loose blob whose zlib stream is truncated: cat-file -e passes, a full read fails rc 128 (objprobe.py)."""
    body = b"x" * 5000
    raw = b"blob %d\x00" % len(body) + body
    sha = hashlib.sha1(raw + tag).hexdigest()  # any unused id
    d = C / ".git" / "objects" / sha[:2]
    d.mkdir(exist_ok=True)
    (d / sha[2:]).write_bytes(zlib.compress(raw)[:-30])
    return sha


def reset():
    git("read-tree", "HEAD")


def run(hook, args=(), stdin=b"", env_extra=None, path=None, label=""):
    env = dict(os.environ, PY=PY)
    env.pop("PA_PROJECT_ROOT", None)
    if env_extra:
        env.update(env_extra)
    if path is not None:
        env["PATH"] = path
    p = subprocess.run([SH, f"githooks/{hook}", *args], cwd=C, input=stdin, env=env, capture_output=True)
    out = scrub((p.stdout + p.stderr).decode("utf-8", "replace")).replace("\r", "")
    lines = [l for l in out.splitlines() if l.strip()]
    key = [l for l in lines if l.startswith(f"{hook}:") or l.startswith("FAIL")]
    return p.returncode, (" / ".join(key[-3:]) if key else (lines[-1] if lines else "<no output>"))


def msg(s):
    MSG.write_bytes(s.encode() + b"\n")
    return [MSG.as_posix()]


class Swap:
    """Temporarily replace a worktree file in the clone; restores the saved bytes."""
    def __init__(self, rel, new):
        self.p, self.new = C / rel, new

    def __enter__(self):
        self.old = self.p.read_bytes()
        self.p.write_bytes(self.new)

    def __exit__(self, *e):
        self.p.write_bytes(self.old)


def lp_with(**kw):
    d = dict(LP)
    d.update(kw)
    return json.dumps(d, indent=2).encode()


def removal(path, drop=1, add=None):
    """HEAD's path minus its first `drop` non-# lines (+ add); returns new bytes."""
    ls = head_bytes(path).splitlines(keepends=True)
    out, n = [], 0
    for l in ls:
        if n < drop and not l.startswith(b"#") and l.strip():
            n += 1
            continue
        out.append(l)
    if add:
        out.append(add)
    return b"".join(out)


def fp_with(changes):
    out = []
    for l in head_bytes("config/verifier.sha256").splitlines(keepends=True):
        p = l.rstrip(b"\n").partition(b"  ")[2].decode()
        out.append(changes[p].encode() + b"  " + p.encode() + b"\n" if p in changes else l)
    return b"".join(out)


def sha(b):
    return hashlib.sha256(b).hexdigest()


CASES = []


def case(cid, want):
    def deco(f):
        CASES.append((cid, want, f))
        return f
    return deco


ADDR = str(LP.get("xbox_ip") or "")
NOPY_PATH = os.pathsep.join({os.path.dirname(GITEXE), os.path.dirname(SH)})
PAJ = (C / ".claude/pa.json").read_bytes()
PAJ_BAD = PAJ.replace(PY.encode(), b"C:/nonexistent/python.exe")


# ---- commit-msg ----
@case("CM-good-nohit", "0")
def _():
    reset(); return run("commit-msg", msg("router: nothing locked staged"))

@case("CM-good-unlisted-staged", "0")
def _():
    reset(); stage("docs/ops/INDEX.md", head_bytes("docs/ops/INDEX.md") + b"\n- planted line\n")
    return run("commit-msg", msg("router: docs only"))

@case("CM-nopy", "1")
def _():
    reset()
    with Swap(".claude/pa.json", PAJ_BAD):
        return run("commit-msg", msg("router: x"), env_extra={"PY": "C:/nonexistent/py.exe"}, path=NOPY_PATH)

@case("CM-audit-msg-hit", "1")
def _():
    reset(); return run("commit-msg", msg(f"router: box at {ADDR}"))

@case("CM-notchecked", "1")
def _():
    reset()
    with Swap("config/local_paths.json", lp_with(xbox_ip=None)):
        return run("commit-msg", msg("router: x"))

@case("CM-lock-unreadable", "1")
def _():
    reset()
    with Swap("tools/verifier_lock.py", b"raise SystemExit('planted')\n"):
        return run("commit-msg", msg("router: x"))

@case("CM-lock-empty", "1")
def _():
    reset()
    stub = b"class _P:\n    def as_posix(self):\n        return ''\nFP = _P()\nLISTED = ()\n"
    with Swap("tools/verifier_lock.py", stub):
        return run("commit-msg", msg("router: x"))

@case("CM-staged-unlistable", "1")
def _():
    reset()
    bad = C / ".git" / "planted_index"
    bad.write_bytes(b"not an index")
    try:
        return run("commit-msg", msg("router: x"), env_extra={"GIT_INDEX_FILE": bad.as_posix()})
    finally:
        bad.unlink()

@case("CM-noprefix-listed", "1")
def _():
    reset(); stage("tools/gate.py", head_bytes("tools/gate.py") + b"# planted\n")
    return run("commit-msg", msg("router: edit gate"))

@case("CM-noprefix-partner", "1")
def _():
    reset(); stage("tools/gate.py", head_bytes("tools/gate.py") + b"# planted\n")
    return run("commit-msg", msg("partner: edit gate"))

@case("CM-plan-lookup-fail", "1")
def _():
    reset(); stage("tools/gate.py", head_bytes("tools/gate.py") + b"# planted\n")
    return run("commit-msg", msg("T999: edit gate"))

@case("CM-review-yes-listed", "0")
def _():
    reset(); stage("tools/gate.py", head_bytes("tools/gate.py") + b"# planted\n")
    return run("commit-msg", msg("T9.1.c1: edit gate"))

@case("CM-nonreview-listed-noproof", "1")
def _():
    reset(); stage("tools/gate.py", head_bytes("tools/gate.py") + b"# planted\n")
    return run("commit-msg", msg("T6.c7: edit gate"))

@case("CM-nonreview-recutproof-stub-admits", "0")
def _():
    reset(); stage("config/delink_cut.sha256", head_bytes("config/delink_cut.sha256") + b"\n")
    with Swap("tools/recut_proof.py", b"import sys\nsys.exit(0)\n"):
        return run("commit-msg", msg("T6.c7: recut pair"))

@case("CM-nonreview-recutproof-real-refuses", "1")
def _():
    reset(); stage("config/delink_cut.sha256", head_bytes("config/delink_cut.sha256") + b"\n")
    return run("commit-msg", msg("T6.c7: recut pair"))

@case("CM-nonreview-releaselist", "1")
def _():
    reset(); stage("tools/progress.py", head_bytes("tools/progress.py") + b"# planted\n")
    return run("commit-msg", msg("T6.c7: edit progress"))

@case("CM-review-yes-releaselist", "0")
def _():
    reset(); stage("tools/progress.py", head_bytes("tools/progress.py") + b"# planted\n")
    return run("commit-msg", msg("T9.1: edit progress"))

@case("CM-plan-answer-unreadable", "1")
def _():
    reset(); stage("tools/gate.py", head_bytes("tools/gate.py") + b"# planted\n")
    stub = b"import json\nprint(json.dumps({'id': 'T6', 'review': None}))\n"
    with Swap("tools/plan_edit.py", stub):
        return run("commit-msg", msg("T6: edit gate"))

class Public:
    """config/PUBLIC_TREE planted; pa.json moved aside when hide_pa."""
    def __init__(self, hide_pa):
        self.h = hide_pa

    def __enter__(self):
        (C / "config/PUBLIC_TREE").write_bytes(b"planted\n")
        if self.h:
            (C / ".claude/pa.json").rename(C / ".claude/pa.json.aside")

    def __exit__(self, *e):
        (C / "config/PUBLIC_TREE").unlink()
        if self.h:
            (C / ".claude/pa.json.aside").rename(C / ".claude/pa.json")

@case("CM-public-tree-passes", "0")
def _():
    reset(); stage("tools/gate.py", head_bytes("tools/gate.py") + b"# planted\n")
    with Public(True):
        return run("commit-msg", msg("router: edit gate"))

@case("CM-public-marker-with-pa-json-checked", "1")
def _():
    reset(); stage("tools/gate.py", head_bytes("tools/gate.py") + b"# planted\n")
    with Public(False):
        return run("commit-msg", msg("router: edit gate"))

@case("PP-public-tree-no-key", "0")
def _():
    git("config", "--unset", "vv.privateRemote", ok=False)
    with Public(True):
        return run("pre-push", ["origin", "any-url"], stdin=f"(delete) {Z} refs/heads/old {Z}\n".encode())

P = "config/provenance_accepted.txt"
FPN = "config/verifier.sha256"

@case("CM-removal-only-admit", "0")
def _():
    reset(); nb = removal(P); stage(P, nb); stage(FPN, fp_with({P: sha(nb)}))
    return run("commit-msg", msg("router: drop one accept line"))

@case("CM-removal-two-lists-admit", "0")
def _():
    reset(); a = removal(P); b2 = removal("config/audit_private_accepted.txt")
    if b2 == head_bytes("config/audit_private_accepted.txt"):
        return 99, "setup: audit_private_accepted.txt has no non-# line"
    stage(P, a); stage("config/audit_private_accepted.txt", b2)
    stage(FPN, fp_with({P: sha(a), "config/audit_private_accepted.txt": sha(b2)}))
    return run("commit-msg", msg("router: drop lines"))

@case("CM-removal-plus-add", "1")
def _():
    reset(); nb = removal(P, add=b"x\ty\tz\n"); stage(P, nb); stage(FPN, fp_with({P: sha(nb)}))
    return run("commit-msg", msg("router: swap an accept line"))

@case("CM-pure-add", "1")
def _():
    reset(); nb = head_bytes(P) + b"x\ty\tz\n"; stage(P, nb); stage(FPN, fp_with({P: sha(nb)}))
    return run("commit-msg", msg("router: add an accept line"))

@case("CM-removal-stale-lock", "1")
def _():
    reset(); nb = removal(P); stage(P, nb)
    return run("commit-msg", msg("router: drop line, lock not rebound"))

@case("CM-removal-pin_accepted", "1")
def _():
    reset(); n = "config/pin_accepted.txt"; nb = removal(n); stage(n, nb); stage(FPN, fp_with({n: sha(nb)}))
    return run("commit-msg", msg("router: drop a pin accept"))

@case("CM-removal-tool", "1")
def _():
    reset(); n = "tools/gate.py"; nb = removal(n); stage(n, nb); stage(FPN, fp_with({n: sha(nb)}))
    return run("commit-msg", msg("router: drop a gate line"))

@case("CM-removal-crlf-blob", "1")
def _():
    reset(); nb = removal(P).replace(b"\n", b"\r\n"); stage(P, nb); stage(FPN, fp_with({P: sha(nb)}))
    return run("commit-msg", msg("router: crlf removal"))

@case("CM-removal-gitread-fails", "1")
def _():
    reset(); git("update-index", "--add", "--cacheinfo", f"100644,{corrupt_obj()},{P}")
    return run("commit-msg", msg("router: corrupt staged list"))

def with_head_release(oid, f):
    """HEAD swapped (update-ref only) for a commit whose export/release_list.txt is blob oid; restored after."""
    orig = git("rev-parse", "HEAD")
    ex = git("ls-tree", "HEAD:export").splitlines()
    ex = [l if not l.endswith("\trelease_list.txt") else f"100644 blob {oid}\trelease_list.txt" for l in ex]
    t_ex = git("mktree", "--missing", inp=("\n".join(ex) + "\n").encode())
    root = git("ls-tree", "HEAD").splitlines()
    root = [l if not l.endswith("\texport") else f"040000 tree {t_ex}\texport" for l in root]
    t = git("mktree", "--missing", inp=("\n".join(root) + "\n").encode())
    c = git("-c", "user.name=x", "-c", "user.email=x@x", "commit-tree", t, "-p", orig, "-m", "planted head",
            inp=b"")
    ref = git("symbolic-ref", "HEAD")
    git("update-ref", ref, c)
    try:
        reset()
        return f()
    finally:
        git("update-ref", ref, orig)
        reset()

def stage_progress():
    stage("tools/progress.py", head_bytes("tools/progress.py") + b"# planted\n")

@case("CM-releaselist-missing-object-R1508", "0")
def _():
    def f():
        stage_progress(); return run("commit-msg", msg("T6.c7: edit progress"))
    return with_head_release("1" * 40, f)

@case("CM-releaselist-corrupt-object", "1")
def _():
    def f():
        stage_progress(); return run("commit-msg", msg("T6.c7: edit progress"))
    return with_head_release(corrupt_obj(), f)

# ---- pre-commit ----
@case("PC-good-docs", "0")
def _():
    reset(); stage("docs/ops/INDEX.md", head_bytes("docs/ops/INDEX.md") + b"\n- planted line\n")
    return run("pre-commit")

@case("PC-audit-hit", "1")
def _():
    reset(); stage("docs/planted.md", f"box {ADDR}\n".encode()); return run("pre-commit")

@case("PC-nopy", "1")
def _():
    reset()
    with Swap(".claude/pa.json", PAJ_BAD):
        return run("pre-commit", env_extra={"PY": "C:/nonexistent/py.exe"}, path=NOPY_PATH)

@case("PC-notchecked", "1")
def _():
    reset()
    with Swap("config/local_paths.json", lp_with(xbox_ip=None)):
        return run("pre-commit")

# ---- pre-push ----
def commit_with(files, parent=True, msgtxt="planted"):
    reset()
    for p_, b_ in files.items():
        stage(p_, b_)
    t = git("write-tree")
    reset()
    a = ["-p", git("rev-parse", "HEAD")] if parent else []
    return git("-c", "user.name=x", "-c", "user.email=x@x", "commit-tree", t, *a, "-m", msgtxt, inp=b"")

KEY = "planted-remote-url"

def push(lines, url=KEY, **kw):
    return run("pre-push", ["origin", url], stdin=("\n".join(lines) + "\n").encode(), **kw)

def with_key(f):
    git("config", "vv.privateRemote", KEY)
    try:
        return f()
    finally:
        git("config", "--unset", "vv.privateRemote", ok=False)

@case("PP-key-unset", "1")
def _():
    git("config", "--unset", "vv.privateRemote", ok=False)
    h = git("rev-parse", "HEAD"); return push([f"refs/heads/master {h} refs/heads/master {h}"])

@case("PP-key-other-url", "1")
def _():
    h = git("rev-parse", "HEAD")
    return with_key(lambda: push([f"refs/heads/master {h} refs/heads/master {h}"], url="another-url"))

@case("PP-good-deletion", "0")
def _():
    return with_key(lambda: push([f"(delete) {Z} refs/heads/old {git('rev-parse', 'HEAD')}"]))

@case("PP-good-range", "0")
def _():
    c = commit_with({"docs/planted.md": b"clean planted note\n"})
    return with_key(lambda: push([f"refs/heads/master {c} refs/heads/master {git('rev-parse', 'HEAD')}"]))

@case("PP-audit-hit", "1")
def _():
    c = commit_with({"docs/planted.md": f"box {ADDR}\n".encode()})
    return with_key(lambda: push([f"refs/heads/master {c} refs/heads/master {git('rev-parse', 'HEAD')}"]))

@case("PP-good-new-ref-orphan", "0")
def _():
    reset()
    t = git("mktree", inp=f"100644 blob {blob(b'orphan note' + bytes([10]))}\tnote.md\n".encode())
    c = git("-c", "user.name=x", "-c", "user.email=x@x", "commit-tree", t, "-m", "orphan", inp=b"")
    return with_key(lambda: push([f"refs/heads/o {c} refs/heads/o {Z}"]))

@case("PP-good-rsha-absent-orphan", "0")
def _():
    reset()
    t = git("mktree", inp=f"100644 blob {blob(b'orphan note' + bytes([10]))}\tnote.md\n".encode())
    c = git("-c", "user.name=x", "-c", "user.email=x@x", "commit-tree", t, "-m", "orphan", inp=b"")
    return with_key(lambda: push([f"refs/heads/o {c} refs/heads/o {'ab' * 20}"]))

@case("PP-fakediff-fail", "1")
def _():
    n = "src/Apps/Vince/core/Activator.cpp"
    b_ = b"".join(l for l in head_bytes(n).splitlines(keepends=True) if b"// !FAKE:" not in l)
    c = commit_with({n: b_})
    return with_key(lambda: push([f"refs/heads/master {c} refs/heads/master {git('rev-parse', 'HEAD')}"]))

@case("PP-good-src-change", "0")
def _():
    n = "src/Apps/Vince/core/Activator.cpp"
    c = commit_with({n: head_bytes(n) + b"\n"})
    return with_key(lambda: push([f"refs/heads/master {c} refs/heads/master {git('rev-parse', 'HEAD')}"]))

@case("PP-nopy", "1")
def _():
    h = git("rev-parse", "HEAD")
    with Swap(".claude/pa.json", PAJ_BAD):
        return with_key(lambda: push([f"refs/heads/master {h} refs/heads/master {h}"],
                                     env_extra={"PY": "C:/nonexistent/py.exe"}, path=NOPY_PATH))

@case("PP-notchecked", "1")
def _():
    c = commit_with({"docs/planted.md": b"clean planted note\n"})
    with Swap("config/local_paths.json", lp_with(xbox_ip=None)):
        return with_key(lambda: push([f"refs/heads/master {c} refs/heads/master {git('rev-parse', 'HEAD')}"]))


sel = [c for c in CASES if not ONLY or any(c[0].startswith(o) for o in ONLY)]
bad = 0
for i, (cid, want, f) in enumerate(sel, 1):
    rc, line = f()
    flag = "ok" if str(rc) == want or (want == "1" and rc not in (0,)) else "UNEXPECTED"
    bad += flag != "ok"
    print(f"{cid} | want {want} | rc {rc} | {flag} | {line[:400]}", flush=True)
    print(f"PROGRESS: cases {i}/{len(sel)}", flush=True)
reset()
print(f"hookcases: {len(sel) - bad} as expected, {bad} unexpected of {len(sel)}")
sys.exit(1 if bad else 0)
