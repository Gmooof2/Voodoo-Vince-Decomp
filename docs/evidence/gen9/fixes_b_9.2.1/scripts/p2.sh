#!/bin/sh
# T9.1.c3 probe P2 (scratch only): which hooks do git's commit-making verbs run on a LISTED file?
# usage: sh p2.sh <clone dir>. Wraps every hook in <c3>/hooks_wrap (logs "<hook>" to hooks.log, then runs the clone's
# githooks/<hook> if it exists), points the clone's core.hooksPath at it, builds the probe commits with plumbing
# (commit-tree: no hooks), then per verb prints: rc, hooks run, whether a new commit holding the LISTED file landed.
set -u
C=$(cd "$1" && pwd)
HERE=$(pwd)  # 9.2.1 T9.1.c7: scratch = the cwd (was the script's folder)
W="$HERE/hooks_wrap"
LOG="$HERE/hooks.log"
F=config/audit_address_accepted.txt  # in verifier_lock.LISTED
mkdir -p "$W"
for h in pre-commit commit-msg prepare-commit-msg pre-merge-commit applypatch-msg pre-applypatch post-commit pre-rebase; do
  cat >"$W/$h" <<EOF
#!/bin/sh
echo "$h" >>"$LOG"
[ -f "$C/githooks/$h" ] && exec sh "$C/githooks/$h" "\$@"
exit 0
EOF
done
cd "$C" || exit 1
git config core.hooksPath "$W"
git checkout -q -f master
H=$(git rev-parse HEAD)
TMPIDX="$HERE/p2.index"
mk() {  # mk <parent> <msg> <path> <line>: a commit = parent + one line appended to path (plumbing, no hooks)
  GIT_INDEX_FILE=$TMPIDX git read-tree "$1"
  b=$( { git show "$1:$3" 2>/dev/null; echo "$4"; } | git hash-object -w --stdin)
  GIT_INDEX_FILE=$TMPIDX git update-index --add --cacheinfo "100644,$b,$3"
  t=$(GIT_INDEX_FILE=$TMPIDX git write-tree)
  echo "$2" | git commit-tree "$t" -p "$1"
}
S1=$(mk "$H" "P2 probe: LISTED change" "$F" "# p2 probe line")
X=$(mk "$H" "P2 probe: unrelated" "p2_unrelated.txt" "x")
rm -f "$TMPIDX"
probe() {  # probe <verb> <start> <command...>
  v=$1; start=$2; shift 2
  git checkout -q -f -B "p2-$v" "$start"
  : >"$LOG"
  out=$("$@" 2>&1); rc=$?
  new=$(git rev-parse HEAD)
  landed=no
  [ "$new" != "$start" ] && git diff --name-only "$new^1" "$new" -- "$F" | grep -q . && landed=yes
  hooks=$(tr '\n' ' ' <"$LOG")
  echo "P2 | $v | rc $rc | hooks run: ${hooks:-none} | LISTED commit landed: $landed | last: $(echo "$out" | tail -n 1 | cut -c1-140)"
  for a in revert cherry-pick rebase merge am; do git "$a" --abort >/dev/null 2>&1; done
}
probe revert "$S1" git revert --no-edit HEAD
probe cherry-pick "$H" git cherry-pick "$S1"
probe rebase "$S1" git rebase "$X"
probe merge "$X" git merge --no-ff --no-edit "$S1"
git format-patch -q -1 "$S1" -o "$HERE/p2_patch"
probe am "$H" git am "$HERE/p2_patch/"*.patch
# controls: the wrapper sees a plain commit's hooks (commit_task.sh runs git commit); T1 is not review: yes in the
# clone's plan (commit-msg refuses), T9 is (commit-msg admits)
for t in T1 T9; do
  git checkout -q -f -B "p2-control-$t" "$H"
  echo "# p2 control $t" >>"$F"
  : >"$LOG"
  out=$(bash tools/commit_task.sh "$t" "p2 control" "$F" 2>&1); rc=$?
  echo "P2 | control commit_task.sh $t | rc $rc | hooks run: $(tr '\n' ' ' <"$LOG")| landed: $([ "$(git rev-parse HEAD)" != "$H" ] && echo yes || echo no) | last: $(echo "$out" | grep -m1 'commit-msg:\|^[0-9a-f]\{9\} ' | cut -c1-160)"
  git reset -q
done
git config core.hooksPath githooks
