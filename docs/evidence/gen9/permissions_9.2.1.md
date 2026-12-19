# Permissions proposal 9.2.1 (T14) — one edit of .claude/settings.json for the developer

Agents may not edit `.claude/settings.json` (deny rules :58-69). The developer applies this file's
JSON block in one edit (replace the whole file), then Claude runs the post-apply checks below.

## What changes and why
1. Hook timeout 10 -> 60 for the PreToolUse peer_guard_shim, onFailure block kept (T9.1 review item 6, R1519 (2);
   the canary does not pin 10).
2. Deny the sequencer verbs `git revert`, `cherry-pick`, `rebase`, `am`, `merge`, plain and `git -C .` forms
   (T9.1 review item 8; the developer approved the review as recommended, f334e3342). T9.1's scratch-clone
   probe: revert, cherry-pick, rebase, am run neither pre-commit nor commit-msg; merge runs commit-msg only
   (tasks/T9.1.md:38). Agents then cannot use these verbs; they ask the developer.
3. Write twins for the 12 Edit-only deny rules (P3, R1520/R1526). The docs already say "`Edit` rules apply to all
   built-in tools that edit files" (code.claude.com/docs/en/permissions, "What Read and Edit rules cover"), so the
   twins change nothing today; they keep the rule readable as written and survive a future split of the tools.
4. No allow rule is added. See "Allow rules" below.
No deny rule is removed or narrowed: 46 current rules kept, 22 added (68).

## Allow rules: none proposed
- Census (R9.2.1-016; extractor `docs/evidence/gen9/permissions_9.2.1_extract.py`): 3310 Bash commands in 2053
  subagent transcripts of 9.1 and 9.2.1 matched no allow rule by whole-string prefix. 9.1 matching tasks
  (T3-T6) 649, 9.1 tooling 469, 9.2.1 2192. Shapes, share of each column (matching / 9.1 tooling / 9.2.1):
  leading `cd "<repo>" &&` 98.6 / 98.3 / 97.7 %; pipes 74.6 / 74.8 / 69.0 %; read-only unix (grep, sed -n, cat,
  ls, wc, head, tail) 49.6 / 45.6 / 45.8 %; python scripts outside the `PY tools/` form (mostly the
  `PY=<python>; $PY ...` variable form) 22.8 / 13.0 / 15.6 %; redirects 11.7 / 15.6 / 18.0 %; git read verbs
  4.8 / 9.6 / 9.8 %; PY heredocs 2.8 / 3.2 / 5.0 %; PY -c 2.2 / 1.7 / 1.9 %; writes outside the repo
  0.3 / 3.8 / 2.7 % (some are `.run/` false positives); other git 0.5 / 0.6 / 0.4 %.
- Recur in matching more than in tooling: the leading cd (all phases), pipes, read-only unix, and the python
  variable form (22.8 % against 13.0 %). Tooling-heavier: git read verbs, redirects, writes outside the repo.
- Limits: the census matcher does not split compound commands; Claude Code does (each part must be allowed), so
  3310 overcounts the boxes actually shown. The "denied" flag in commands.tsv is noisy and is not used here.
- Why no rule: Claude Code already runs `ls cat echo pwd head tail grep find wc which diff stat du cd` and
  "read-only forms of git" without a prompt on paths inside the working directory (docs, "Read-only commands").
  A rule like `Bash(grep:*)` adds only what is outside the working directory, and `Bash(git log:*)` /
  `git diff` / `git show` also cover git's `--output=<file>` writer. Every candidate matched a planted case:
  `PY docs/evidence/gen9/permissions_9.2.1_check.py` lists 23 candidates (9 git read verbs, their 9 `git -C .`
  forms, wc ls grep head tail), each FAIL on a deny-path or `--output` plant, and exits 0 with 0 proposed.
- The boxes come from the command forms, not missing rules: a leading `cd` before git "prompts when the cd
  changes into a different directory" (docs), and `PY=<python>; $PY`, heredocs and `-c` cannot match
  `Bash(<python> tools/*)`. The fix is the agent brief line now in docs/ops/INDEX.md "Permissions".

## P1 (PowerShell tool and the denied git verbs)
No agent definition in `.claude/agents/` lists a PowerShell tool (tools lines of all 10 files, 2026-12-18):
unreachable for agents. The main session's own toolset is not set by `.claude/agents`; P1 stays Claude's live
probe there (R1526), and these Bash deny rules do not cover a PowerShell tool.

## Planted cases (rule text, `permissions_9.2.1_check.py`)
- Each of the 10 new deny rules catches its plant (`git revert x` ... `git -C . merge x`): 10 of 10.
- No current or new deny rule catches `git log -1`, `git status`, `git add f`, `git mv a b`.
- Edge: under a plain prefix match `Bash(git merge:*)` also catches `git merge-base a b` (a read verb). The docs
  do not say whether `:*` keeps a word boundary. A refusal there is safe-side friction, not a hole.

## The edit: the whole new `.claude/settings.json`
```json
{
  "todoFeatureEnabled": false,
  "autoCompactEnabled": false,
  "awaySummaryEnabled": false,
  "promptSuggestionEnabled": false,
  "idleCompaction": false,
  "env": {
    "CLAUDE_CODE_GOAL_CHECKIN_MINUTES": "0",
    "CLAUDE_CODE_TOTAL_TOKENS_REMINDER": "off",
    "BASH_DEFAULT_TIMEOUT_MS": "600000",
    "BASH_MAX_TIMEOUT_MS": "3600000",
    "BASH_MAX_OUTPUT_LENGTH": "30000",
    "CLAUDE_CODE_MAX_SUBAGENT_SPAWN_DEPTH": "3"
  },
  "permissions": {
    "defaultMode": "auto",
    "allow": [
      "Bash(C:/Users/<you>/AppData/Local/Programs/Python/Python315/python.exe tools/*)",
      "Bash(bash tools/*)",
      "Bash(git add:*)",
      "Bash(git mv:*)"
    ],
    "deny": [
      "Bash(git push:*)",
      "Bash(git commit:*)",
      "Bash(git clean:*)",
      "Bash(git reset --hard:*)",
      "Bash(git checkout --:*)",
      "Bash(git restore:*)",
      "Bash(git revert:*)",
      "Bash(git cherry-pick:*)",
      "Bash(git rebase:*)",
      "Bash(git am:*)",
      "Bash(git merge:*)",
      "Bash(git -C . push:*)",
      "Bash(git -C . commit:*)",
      "Bash(git -C . clean:*)",
      "Bash(git -C . reset --hard:*)",
      "Bash(git -C . checkout --:*)",
      "Bash(git -C . restore:*)",
      "Bash(git -C . revert:*)",
      "Bash(git -C . cherry-pick:*)",
      "Bash(git -C . rebase:*)",
      "Bash(git -C . am:*)",
      "Bash(git -C . merge:*)",
      "Read(//j/Projects/ProjectCombine)",
      "Read(//j/Projects/ProjectCombine/**)",
      "Edit(//j/Projects/ProjectCombine)",
      "Edit(//j/Projects/ProjectCombine/**)",
      "Write(//j/Projects/ProjectCombine)",
      "Write(//j/Projects/ProjectCombine/**)",
      "Read(//j/ProjectRobocopy)",
      "Read(//j/ProjectRobocopy/**)",
      "Edit(//j/ProjectRobocopy)",
      "Edit(//j/ProjectRobocopy/**)",
      "Write(//j/ProjectRobocopy)",
      "Write(//j/ProjectRobocopy/**)",
      "Read(//j/ProjectTas)",
      "Read(//j/ProjectTas/**)",
      "Edit(//j/ProjectTas)",
      "Edit(//j/ProjectTas/**)",
      "Write(//j/ProjectTas)",
      "Write(//j/ProjectTas/**)",
      "Read(//j/Projects/PA3Fork)",
      "Read(//j/Projects/PA3Fork/**)",
      "Edit(//j/Projects/PA3Fork)",
      "Edit(//j/Projects/PA3Fork/**)",
      "Write(//j/Projects/PA3Fork)",
      "Write(//j/Projects/PA3Fork/**)",
      "Edit(//j/Published)",
      "Edit(//j/Published/**)",
      "Write(//j/Published)",
      "Write(//j/Published/**)",
      "Read(//j/Projects/Voodoo Vince Decompile/peer-probe/Probe Deny Only)",
      "Read(//j/Projects/Voodoo Vince Decompile/peer-probe/Probe Deny Only/**)",
      "Edit(//j/Projects/Voodoo Vince Decompile/peer-probe/Probe Deny Only)",
      "Edit(//j/Projects/Voodoo Vince Decompile/peer-probe/Probe Deny Only/**)",
      "Write(//j/Projects/Voodoo Vince Decompile/peer-probe/Probe Deny Only)",
      "Write(//j/Projects/Voodoo Vince Decompile/peer-probe/Probe Deny Only/**)",
      "Edit(//j/Projects/Voodoo Vince Decompile/.claude/settings.json)",
      "Edit(//j/Projects/Voodoo Vince Decompile/tools/peer_guard.py)",
      "Edit(//j/Projects/Voodoo Vince Decompile/tools/peer_guard_shim.py)",
      "Edit(/.claude/settings.json)",
      "Edit(/tools/peer_guard.py)",
      "Edit(/tools/peer_guard_shim.py)",
      "Write(//j/Projects/Voodoo Vince Decompile/.claude/settings.json)",
      "Write(//j/Projects/Voodoo Vince Decompile/tools/peer_guard.py)",
      "Write(//j/Projects/Voodoo Vince Decompile/tools/peer_guard_shim.py)",
      "Write(/.claude/settings.json)",
      "Write(/tools/peer_guard.py)",
      "Write(/tools/peer_guard_shim.py)"
    ]
  },
  "hooks": {
    "PreToolUse": [
      {
        "matcher": "Bash|PowerShell|Read|Grep|Glob|Edit|Write|MultiEdit|NotebookEdit|SendMessage",
        "hooks": [
          {
            "type": "command",
            "command": "\"C:/Users/<you>/AppData/Local/Programs/Python/Python315/python.exe\" -I -X utf8 \"${CLAUDE_PROJECT_DIR:-.}/tools/peer_guard_shim.py\" || exit 2",
            "timeout": 60,
            "onFailure": "block"
          }
        ]
      }
    ]
  },
  "model": "claude-opus-5-5[1m]",
  "effortLevel": "medium",
  "showThinkingSummaries": true,
  "precomputeCompactionEnabled": false,
  "autoContinueAtUsageLimit": true,
  "disableAgentView": true
}
```
Built from the file as read at T14 (93 lines, 3402 bytes, HEAD 47bee80f0). If settings.json changed since,
apply the three changes by hand instead: the 10 sequencer lines, the 12 Write lines, `"timeout": 60`.

Optional, same reason as item 3: `.claude/settings.local.json` (untracked, the developer's) holds 10 Edit-only deny
rules for the game folders; each gets a `Write(...)` twin with the same path.

## After applying (Claude, in a session started after the edit)
1. `PY tools/peer_canary.py --cases`, then `PY tools/public_walk.py guard-ctl`: both green.
2. Probe one new deny rule harmlessly: `git cherry-pick --abort` must be refused by the permission system.
3. Probe the edge: `git merge-base HEAD HEAD`. If refused and it gets in the way, swap the two merge rules for
   `Bash(git merge)` + `Bash(git merge *)` forms; otherwise leave them.
4. Record the result under docs/ops/INDEX.md "Permissions".
