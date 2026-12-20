#!/usr/bin/env bash
# Reconcile census totals (sum of per-file counts, out/totals.json) with direct grep counts over src/ (.c/.cpp/.h).
# Usage: bash reconcile.sh [--out-dir DIR]   (from any cwd; DIR as census.py's, default .run/<phase>/src_baseline of
# the open plan, outputs in DIR/out). Prints: pattern | grep count | census total | equal?
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
REPO="$(git -C "$HERE" rev-parse --show-toplevel)" || exit 2  # was "$HERE/../../.." in .run/9.4/src_baseline
PY="${PY:-python}"
cd "$REPO"
if [ "${1:-}" = "--out-dir" ] && [ -n "${2:-}" ]; then BASE="$2"; else
  # the open plan's phase id names the phase's temp folder (as tools/run.sh)
  PHASE="$(sed -n '1s/^#[[:space:]]*Phase[[:space:]][[:space:]]*\([A-Za-z0-9._-][A-Za-z0-9._-]*\).*/\1/p' \
    phase-ends/current/PHASE_PLAN.md 2>/dev/null | head -n 1)"
  case "$PHASE" in ""|.|..) echo "no open phase plan: pass --out-dir DIR" >&2; exit 2;; esac
  BASE="$REPO/.run/$PHASE/src_baseline"
fi
OUT="$BASE/out"
for f in totals.json per_file.csv; do
  [ -f "$OUT/$f" ] || { echo "$OUT/$f missing: rebuild it with PY $(git -C "$HERE" rev-parse --show-prefix)census.py (same --out-dir)" >&2; exit 2; }
done
g() { grep -rhE --include='*.c' --include='*.cpp' --include='*.h' "$1" src | wc -l; }
t() { "$PY" -c "import json,sys;d=json.load(open(sys.argv[1]));print(sum(d.get(k,0) for k in sys.argv[2:]))" "$OUT/totals.json" "$@"; }
# per-file sum check: totals.json == column sum of per_file.csv for each key used below
s() { "$PY" -c "import csv,sys;r=list(csv.DictReader(open(sys.argv[1])));print(sum(int(x[k]) for x in r for k in sys.argv[2:]))" "$OUT/per_file.csv" "$@"; }
row() { local name="$1" re="$2"; shift 2; local a b c; a=$(g "$re"); b=$(t "$@"); c=$(s "$@");
  printf '%-34s grep %6s  census %6s  per-file-sum %6s  %s\n' "$name" "$a" "$b" "$c" "$([ "$a" = "$b" ] && [ "$b" = "$c" ] && echo EQUAL || echo DIFF)"; }
row "// FUNCTION: own-line"      '^\s*//\s*FUNCTION:'                   own_FUNCTION
row "#ifdef NON_MATCHING"        '^\s*#\s*ifdef\s+NON_MATCHING\b'       ifdef_nm
row "#ifndef NON_MATCHING"       '^\s*#\s*ifndef\s+NON_MATCHING\b'      ifndef_nm
row "!FAKE: (own+trailing)"      '//.*!FAKE:'                            fake_own fake_trail
row "// best: own-line"          '^\s*//\s*best:'                        own_best
row "// Stands in for: own-line" '^\s*//\s*Stands in for:'               own_stands
row "namespace std {"            '^\s*namespace\s+std\s*\{'              ns_std
row "no before/after recorded"   '//.*no before/after recorded'          no_before_after
row "// NAMES: lines"            '^\s*//\s*NAMES:'                       names_line
row "model names in // comments" '//.*\b([Ff]able|[Oo]pus|[Ss]onnet|[Cc]laude|[Gg][Pp][Tt]|[Aa]stra|[Gg]emini)\b' pat_model
row "match_one|objdiff in //"    '//.*\b(match_one|objdiff)\b'           pat_tool
row "relative #include"          '^\s*#\s*include\s*"\.\.?/'             inc_relative
