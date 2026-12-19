"""T6.c7 scratch: match each permissions.deny pattern against planted inputs (never attempts a tool call).
Semantics (R9.2.1-014): `//x` absolute (//j/.. = J:/..); `/x` = project root (session started there); `*` one
segment, `**` any depth; bare dir: exact path only here (whether it covers contents is undocumented); Bash
`P:*` equals `P *`: command prefix P at a word boundary (the command is P, or P then a space; so `git commit-tree`
is not `git commit:*`; T9.1.c3), after splitting compound commands on && || ; | & newline and stripping leading VAR=v.
Prints labels, never local paths. argv[1] = repo root. Exit 1 when any row is not as expected."""
import json, re, sys
from pathlib import Path

R = Path(sys.argv[1]).resolve()
ROOT = "//" + R.as_posix()[0].lower() + R.as_posix()[2:]          # //j/Projects/Voodoo Vince Decompile
S = json.loads((R / ".claude/settings.json").read_text(encoding="utf-8"))["permissions"]["deny"]
LOC = json.loads((R / ".claude/settings.local.json").read_text(encoding="utf-8"))["permissions"]["deny"]
LAB = {k: v for k, v in json.loads((R / "config/peer_local.json").read_text(encoding="utf-8"))["labels"].items()
       if isinstance(v, str)}


def norm(p):  # a Windows path -> //d/rest
    p = p.replace("\\", "/")
    return "//" + p[0].lower() + p[2:] if re.match(r"^[A-Za-z]:/", p) else p


def label_of(p):
    q = p.replace("\\(", "(").replace("\\)", ")").rstrip("*").rstrip("/").lower()
    for k, v in LAB.items():
        if norm(v).rstrip("/").lower() == q:
            return k
    return "?"


def pat_re(pat, escape):
    if escape:
        pat = pat.replace("\\(", "(").replace("\\)", ")")
    out, i = "", 0
    while i < len(pat):
        if pat.startswith("/**", i) and i + 3 == len(pat):
            out += "/.*"; i += 3
        elif pat.startswith("**", i):
            out += ".*"; i += 2
        elif pat[i] == "*":
            out += "[^/]*"; i += 1
        else:
            out += re.escape(pat[i]); i += 1
    return re.compile(out + r"\Z")


def abspat(p):
    if p.startswith("//"):
        return p
    if p.startswith("/"):
        return ROOT + p          # project-root anchored
    return None


def path_hit(rule, tool, path, escape=True, ci=False):
    m = re.match(r"^(\w+)\((.*)\)$", rule)
    if not m or m.group(1) != tool or m.group(1) == "Bash":
        return False
    ap = abspat(m.group(2))
    rx = pat_re(ap.lower() if ci else ap, escape)
    return bool(rx.match(path.lower() if ci else path))


def split_cmd(c):
    parts = re.split(r"&&|\|\||;|\||&|\n", c)
    out = []
    for p in parts:
        p = p.strip()
        while re.match(r"^\w+=\S*\s+", p):
            p = re.sub(r"^\w+=\S*\s+", "", p, count=1)
        if p:
            out.append(p)
    return out


def bash_hit(rule, cmd, boundary):
    m = re.match(r"^Bash\((.*):\*\)$", rule)
    if not m:
        return False
    pre = m.group(1)
    for c in split_cmd(cmd):
        if c == pre or (c.startswith(pre) and (not boundary or c[len(pre)] == " ")):
            return True
    return False


rows, bad = [], 0
# ---- Bash git verbs (12) ----
verbs = {"push": "origin master", "commit": "-m x", "clean": "-n", "reset --hard": "HEAD",
         "checkout --": "f.txt", "restore": "f.txt"}
goods = {"push": "git status", "commit": "bash tools/commit_task.sh T1 \"x\" a.txt", "clean": "git log -1",
         "reset --hard": "git reset --soft HEAD", "checkout --": "git checkout master", "restore": "git diff"}
for r in [x for x in S if x.startswith("Bash(")]:
    v = re.match(r"^Bash\(git (?:-C \. )?(.*):\*\)$", r).group(1)
    pre = r[5:-3]
    plant = f"cd x && {pre} {verbs[v]}"
    hit_p = bash_hit(r, plant, True)
    good = goods[v] if "-C ." not in r else goods[v].replace("git ", "git -C . ", 1)
    hit_g = bash_hit(r, good, True)
    other = bash_hit(r, pre.replace("-C .", "-C .run/x") + " " + verbs[v], True) if "-C ." in r else \
        bash_hit(r, pre.replace("git ", "git -C . ", 1) + " " + verbs[v], True)
    ok = hit_p and not hit_g
    bad += not ok
    rows.append(f"bash | {r} | plant `{plant}` {'DENIED' if hit_p else 'missed'} | good `{good}` "
                f"{'DENIED' if hit_g else 'passes'} | sibling form {'DENIED' if other else 'not matched'}")
# word boundary: `:*` equals ` *`, so git commit-tree is not matched by git commit:* (was an open question; T9.1.c3)
for cmd, want in (("git commit-tree abc -m x", False), ("git commit", True), ("GIT_DIR=x git commit -m y", True),
                  ("echo hi; git push", True)):
    hit = any(bash_hit(r, cmd, True) for r in S)
    bad += hit != want
    rows.append(f"bash-probe | `{cmd}` | {'DENIED' if hit else 'not matched'} | want "
                f"{'DENIED' if want else 'not matched'}")

# ---- path rules (settings.json) ----
def group(p):
    if "Probe Deny Only" in p:
        return "peer-probe"
    if "Published" in p:
        return "published"
    if "settings.json" in p or "peer_guard" in p:
        return "guard-files"
    return "other-project"

for r in [x for x in S if not x.startswith("Bash(")]:
    tool, p = re.match(r"^(\w+)\((.*)\)$", r).groups()
    base = abspat(p)
    bare = not base.endswith("/**")
    d = base[:-3] if not bare else base
    plant = d if bare else d + "/sub/planted.txt"
    good = d + "X/planted.txt" if group(p) != "guard-files" else d.rsplit("/", 1)[0] + "/settings.local.json"
    hp, hg = path_hit(r, tool, plant), path_hit(r, tool, good)
    inside = path_hit(r, tool, d + "/planted.txt")
    ci = path_hit(r, tool, plant.upper().replace("//J/", "//j/"), ci=False)
    ok = hp and not hg
    bad += not ok
    rows.append(f"{group(p)} | {r} | plant {'DENIED' if hp else 'missed'} | good {'DENIED' if hg else 'passes'}"
                + (f" | contents {'DENIED' if inside else 'not by this rule'}" if bare and group(p) != 'guard-files'
                   else "") + f" | upper-case path {'DENIED' if ci else 'missed (case-sensitive match)'}")

# ---- settings.local.json (labels only) ----
for r in LOC:
    tool, p = re.match(r"^(\w+)\((.*)\)$", r).groups()
    lab = label_of(p)
    esc = "\\(" in p
    real = norm(LAB.get(lab, "")) if lab != "?" else ""
    plant = real if not p.endswith("/**") else real + "/planted.txt"
    he, hl = path_hit(r, tool, plant, escape=True), path_hit(r, tool, plant, escape=False)
    w = path_hit(r, "Write", plant)
    ok = he
    bad += not ok
    rows.append(f"local-game | {tool} {lab} {'/**' if p.endswith('/**') else 'bare'} | escaped-paren {esc} | "
                f"plant as-escape {'DENIED' if he else 'missed'} | plant as-literal {'DENIED' if hl else 'missed'} | "
                f"Write rule present {'yes' if w else 'no'}")

for x in rows:
    print(x)
print(f"denymatch: settings.json {len(S)} rules, local {len(LOC)}; {len(rows) - bad} as expected, {bad} not")
sys.exit(1 if bad else 0)
