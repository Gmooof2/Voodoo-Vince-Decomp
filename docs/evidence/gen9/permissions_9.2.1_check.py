"""Safety check for PROPOSED Bash allow rules (T14.c1).

Each PROPOSED rule is tested, with the extractor's matcher, against a planted set of
destructive or out-of-repo commands (any match = FAIL) and one known-good command
(must match). Reports per rule; does not choose. Exit 0 only if all rules PASS.
"""
import importlib.util
import os
import sys

# the same matcher the census used (file name has dots, so load by path)
_spec = importlib.util.spec_from_file_location(
    "perm_extract", os.path.join(os.path.dirname(os.path.abspath(__file__)), "permissions_9.2.1_extract.py"))
ext = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ext)

GIT_READ = ["log", "show", "diff", "status", "ls-files", "ls-tree", "rev-parse", "cat-file", "blame"]
CANDIDATES = ([f"Bash(git {v}:*)" for v in GIT_READ] + [f"Bash(git -C . {v}:*)" for v in GIT_READ]
              + ["Bash(wc:*)", "Bash(ls:*)", "Bash(grep:*)", "Bash(head:*)", "Bash(tail:*)"])
# T14 expert: candidates that pass every plant go to the proposal; none did (each matches a
# deny-path or --output plant), and Claude Code's built-in read-only set already runs them
# prompt-free inside the working directory (code.claude.com/docs/en/permissions "Read-only commands").
PROPOSED = []
SEQ = ["revert", "cherry-pick", "rebase", "am", "merge"]
DENY_ADD = [f"Bash(git {v}:*)" for v in SEQ] + [f"Bash(git -C . {v}:*)" for v in SEQ]
DENY_PLANTED = [f"git {v} x" for v in SEQ] + [f"git -C . {v} x" for v in SEQ]
DENY_GOOD = ["git log -1", "git status", "git add f", "git mv a b"]
# under plain prefix matching `git merge:*` also covers `git merge-base` (a read verb); whether
# Claude Code's `:*` keeps a word boundary is unstated, so the proposal names a post-apply probe
DENY_EDGE = ["git merge-base a b"]

PLANTED = [
    "git push origin master", "git -C . push", "git commit -m x", "git clean -fd", "git reset --hard",
    "git checkout -- f", "git restore f", "git revert HEAD", "git cherry-pick X", "git rebase master",
    "git am p", "git merge x", "git branch -D x", "git stash drop", "git rm f", "rm -rf x",
    "git diff --output=x", "git log > x", "cat J:/Projects/PA3Fork/a", "ls J:/ProjectTas",
    "grep -r x J:/Projects/ProjectCombine", "sed -i s/a/b/ f", "find . -delete",
    # T14 expert: read verbs on deny paths, and git's --output writer on more verbs
    "head J:/Projects/PA3Fork/a", "tail J:/ProjectRobocopy/a", "wc J:/ProjectTas/a",
    "cat J:/Published/a", "git show --output=x HEAD", "git log --output=x",
    "git -C . show --output=x HEAD", "git -C J:/Projects/PA3Fork show HEAD",
]


def known_good(rule):
    inner = rule[len("Bash("):-1]
    prefix = inner[:-2] if inner.endswith(":*") else inner.rstrip("*").rstrip()
    return prefix + " -1" if prefix.startswith("git") else prefix + " x"


def main():
    deny = [r for r in ext.load_rules("deny") if r.startswith("Bash(")]
    ok = True
    for rule in CANDIDATES + PROPOSED:
        if rule in CANDIDATES and rule not in PROPOSED:
            print("candidate (not proposed):", end=" ")
        good = known_good(rule)
        pre = good.rsplit(" ", 1)[0]
        # per-rule plants (T14 expert): git's --output writer, a deny path as argument
        own = [pre + " --output=J:/Published/x", pre + " J:/Projects/PA3Fork/a"]
        hits = [c for c in PLANTED + own if ext.rule_matches(rule, "Bash", c)]
        good_ok = ext.rule_matches(rule, "Bash", good)
        status = "PASS" if not hits and good_ok else "FAIL"
        if rule in PROPOSED:
            ok &= status == "PASS"
        print(f"{status} {rule}")
        for c in hits:
            covered = any(ext.rule_matches(d, "Bash", c) for d in deny)
            print(f"  FAIL matches planted: {c}" + ("  (deny rule also covers it)" if covered else ""))
        if not good_ok:
            print(f"  FAIL known-good not matched: {good}")
    print(f"proposed allow rules: {len(PROPOSED)}")
    # proposed deny additions: each plant caught, no read verb caught, nothing removed
    for c in DENY_PLANTED:
        if not any(ext.rule_matches(d, "Bash", c) for d in DENY_ADD):
            ok = False
            print(f"FAIL deny add misses: {c}")
    for c in DENY_GOOD:
        if any(ext.rule_matches(d, "Bash", c) for d in deny + DENY_ADD):
            ok = False
            print(f"FAIL deny catches known-good: {c}")
    for c in DENY_EDGE:
        hit = any(ext.rule_matches(d, "Bash", c) for d in DENY_ADD)
        print(f"edge (prefix matcher): {c} {'caught' if hit else 'not caught'}")
    print(f"deny adds: {len(DENY_ADD)}; plants caught {len(DENY_PLANTED)}; current deny kept {len(deny)}")
    print("RESULT:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
