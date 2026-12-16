"""8.1 T1: the sizes in cleanup_8.1.md. Read-only. `PY docs/evidence/gen8/cleanup_8.1_measure.py [--relink]`."""
import collections
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]


def git(*a):
    return subprocess.run(["git", *a], cwd=ROOT, capture_output=True, text=True, encoding="utf-8",
                          errors="replace", check=True).stdout


def fsize(rel):
    p = ROOT / rel
    disk = p.stat().st_size
    blob = int(git("cat-file", "-s", f"HEAD:{rel}").strip())
    data = git("show", f"HEAD:{rel}")
    lines = data.count("\n")
    return f"{rel}: {lines} lines, {blob} bytes committed (LF), {disk} bytes on disk, {len(data)} chars"


def rows(rel):
    out = []
    for ln in git("show", f"HEAD:{rel}").splitlines():
        if not ln.strip() or ln.lstrip().startswith("<!--"):
            continue
        out.append([c.strip() for c in ln.split(" | ")])
    return out


def status_of(r):
    for c in r[2:]:
        if c in ("active", "rewritten", "sunset", "candidate") or c.startswith("superseded-by:"):
            return "superseded-by" if c.startswith("superseded") else c
    return "?"


print("## files")
for rel in ("rules/INDEX.md", "cookbook/INDEX.md", "docs/ops/validation.md", "docs/ops/tools.md",
            "docs/evidence/naming_levers.md", "CLAUDE.md", "HOW_WE_WORK.md",
            ".claude/skills/project-architect/SKILL.md"):
    print(fsize(rel))

print("## rules")
txt = git("show", "HEAD:rules/INDEX.md")
print("blank lines:", sum(1 for l in txt.splitlines() if not l.strip()))
live = rows("rules/INDEX.md")
link = [r for r in live if re.fullmatch(r"gen\d+", r[0])]
live = [r for r in live if r not in link]
print("rule rows:", len(live), "gen link lines:", len(link))
c = collections.Counter(status_of(r) for r in live)
print("by status:", ", ".join(f"{k} {v}" for k, v in sorted(c.items())))
print("demoted-marked live lines:", sorted(r[0] for r in live if any(x.startswith("demoted:") for x in r)))
live_ids = collections.Counter(r[0] for r in live)
print("ids twice in live index:", sorted(k for k, v in live_ids.items() if v > 1))
gens = sorted(p.parent.name for p in (ROOT / "rules").glob("gen*/INDEX.md"))
for g in gens:
    gr = [r for r in rows(f"rules/{g}/INDEX.md") if not re.fullmatch(r"gen\d+", r[0])]
    both = sorted(set(r[0] for r in gr) & set(live_ids))
    print(f"rules/{g}: {len(gr)} rows; ids also in live index: {both}")
print("top-level rule files:", len([p for p in (ROOT / "rules").glob("*.md") if p.name != "INDEX.md"]))

print("## cookbook")
live = rows("cookbook/INDEX.md")
link = [r for r in live if re.fullmatch(r"gen\d+", r[0])]
live = [r for r in live if r not in link]
live_ids = collections.Counter(r[0] for r in live)
print("entries:", len(live), "gen link lines:", len(link),
      "ids twice in live index:", sorted(k for k, v in live_ids.items() if v > 1))
tot = 0
reused = set()
arch_ids = collections.Counter()
for p in sorted((ROOT / "cookbook").glob("gen*/INDEX.md")):
    g = p.parent.name
    gr = [r for r in rows(f"cookbook/{g}/INDEX.md") if not re.fullmatch(r"gen\d+", r[0])]
    both = set(r[0] for r in gr) & set(live_ids)
    reused |= both
    arch_ids.update(r[0] for r in gr)
    tot += len(gr)
    print(f"cookbook/{g}: {len(gr)} rows; ids also in live index: {len(both)}")
print("archived rows total:", tot, "distinct archived ids:", len(arch_ids),
      "ids in two archives:", sorted(k for k, v in arch_ids.items() if v > 1))
print("reused ids (live and an archive):", len(reused))
print("reused list:", " ".join(sorted(reused)))
files = sorted(p.stem for p in (ROOT / "cookbook").glob("C[0-9][0-9][0-9][0-9].md"))
# a stub (one line "C<nnnn> is archived, not live: ...") only reserves an id for cookbook_add.sh (8.1 T3)
stubs = sorted(i for i in files if re.match(i + r" is archived, not live: ",
                                            (ROOT / "cookbook" / (i + ".md")).read_text(encoding="utf-8")))
entries = [i for i in files if i not in stubs]
print("top-level entry files:", len(entries), "highest:", entries[-1])
print("top-level stub files (id reservations):", len(stubs), "stubs with an index row:",
      sorted(set(stubs) & set(live_ids)))
print("index rows with no top-level file:", sorted(set(live_ids) - set(entries) - set(stubs)))
print("top-level files with no index row:", sorted(set(entries) - set(live_ids)))

print("## eol (git ls-files --eol)")
c = collections.Counter()
for ln in git("ls-files", "--eol").splitlines():
    parts = ln.split()
    c[(parts[0], parts[1])] += 1
for k, v in sorted(c.items(), key=lambda kv: -kv[1]):
    print(f"{k[0]} {k[1]}: {v}")
print("total tracked:", sum(c.values()))
print("core.autocrlf global:", subprocess.run(["git", "config", "--get", "core.autocrlf"], cwd=ROOT,
      capture_output=True, text=True).stdout.strip(), "| local:",
      subprocess.run(["git", "config", "--local", "--get", "core.autocrlf"], cwd=ROOT,
                     capture_output=True, text=True).stdout.strip() or "none")

if "--relink" in sys.argv:
    print("## derived/relink")

    def du(d):
        n = 0
        for dp, _dn, fn in os.walk(d):
            for f in fn:
                try:
                    n += os.path.getsize(os.path.join(dp, f))
                except OSError:
                    pass
        return n

    rl = ROOT / "derived" / "relink"
    for root in sorted(p for p in rl.iterdir() if p.is_dir()):
        link_dir = root / "link"
        kinds = collections.defaultdict(lambda: [0, 0])
        if link_dir.is_dir():
            for d in sorted(link_dir.iterdir()):
                if not d.is_dir():
                    continue
                n = d.name
                k = ("all=pre_*" if n.startswith("all=pre_") else "all=gate" if n == "all=gate" else
                     "all=gate-* / all=gate.*" if n.startswith(("all=gate-", "all=gate.")) else
                     "all" if n == "all" else "other")
                kinds[k][0] += 1
                kinds[k][1] += du(d)
        total = du(root)
        print(f"{root.name}: {total} bytes ({total / 2**30:.2f} GiB)")
        for k, (cnt, b) in sorted(kinds.items()):
            print(f"  link/{k}: {cnt} folders, {b} bytes ({b / 2**30:.2f} GiB)")
    t = du(rl)
    print(f"derived/relink total: {t} bytes ({t / 2**30:.2f} GiB)")
