"""Write REPORT.md from the out/ files (census.py, classes.py, drafts.py + drafts_b.py, samples.py, partitions.py,
reconcile.sh, reconcile_classes.py, matched_check.py must have run; each missing input stops with its command)."""
import csv
import json
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import common  # noqa: E402
import census  # noqa: E402

O = common.OUT
NEED = {"totals.json": "census.py", "class_summary.json": "classes.py", "drafts_results_final.csv": "drafts.py run; drafts_b.py",
        "sample150_free.tsv": "samples.py", "partitions.txt": "partitions.py > out/partitions.txt",
        "reconcile.txt": "bash reconcile.sh > out/reconcile.txt",
        "reconcile_classes.txt": "reconcile_classes.py > out/reconcile_classes.txt",
        "matched_check.txt": "matched_check.py > out/matched_check.txt"}
for f, cmd in NEED.items():
    if not (O / f).is_file():
        sys.exit(f"out/{f} missing: run PY {cmd}")

T = json.loads((O / "totals.json").read_text(encoding="utf-8"))
S = json.loads((O / "class_summary.json").read_text(encoding="utf-8"))
g = lambda k: T.get(k, 0)  # noqa: E731
head = subprocess.run(["git", "rev-parse", "--short=9", "HEAD"], capture_output=True, text=True,
                      cwd=common.REPO).stdout.strip()
L = []
w = L.append


def split(prefix):
    return f"{g(prefix)} (nm {g(prefix + '_nm')} / matched {g(prefix + '_matched')} / other {g(prefix + '_other')})"


w("# src baseline census (partner.src-baseline, 9.4; read-only)")
w("")
w(f"HEAD {head} (no src/ or config/matched_set.toml change since 004b757fc). Scripts and outputs: "
  f"`{common.HERE.relative_to(common.REPO).as_posix()}/` (scripts *.py, reconcile.sh); outputs "
  f"`{common.OUT.relative_to(common.REPO).as_posix()}/`. Nothing tracked edited, no commit.")  # was the 9.4 scratch path
w("Python: the card's PY. Every count below comes from the out/ files named; regexes are the constants in "
  "census.py / classes.py (quoted where it matters).")
w("")
w("## Definitions")
w("- Files: every .c/.cpp/.h under src/ (285; src/README.md excluded). Lines: 142,763." if g("lines") == 142763 else
  f"- Files: {g('files')}; lines {g('lines')}.")
w("- Comment line: a line with a `//` comment outside string literals and `/* */` (lex.py). own = the line is only the "
  "comment; trailing = code then comment. `/* */` lines are counted apart (blockcomment_lines "
  f"{g('blockcomment_lines')}, almost all in the 9 zlib/unzip files) and are in no other count.")
w("- loc split: **nm** = inside a NON_MATCHING draft region (if-branch of `#ifdef NON_MATCHING`, else-branch of "
  "`#ifndef NON_MATCHING`, nested `#if` followed; opener/closer lines count as inside); **matched** = in or directly "
  "above a matched function; **other** = the rest (file scope, class bodies, unmatched non-draft code).")
mc = (O / "matched_check.txt").read_text(encoding="utf-8").strip().splitlines()
w(f"- Matched set: config/matched_set.toml `[[function]]` va values (the source of truth matched_set.py checks; "
  f"--help). Join: `// FUNCTION: USA 0x<VA>` (CONVENTIONS §1). `{mc[0]}`; `{mc[1]}`; matched-VA FUNCTION lines "
  f"inside drafts: 0. matched_funcs = {g('matched_funcs')} annotation lines (two FOLDED pairs).")
w("- Attached = from the top of the contiguous own-line `//` run directly above the FUNCTION line (no blank line) "
  "through the `}` closing the first top-level `{` after it (or the `;` of a declaration). 4,278 extents, 51,254 "
  "lines (extent_check.py); nm wins where an extent holds draft lines (4 extents).")
w("- Own-line kinds (first match on the text after `//`): FUNCTION, PROTOTYPE, NAMES, NAME, HEADER, Partial, fake "
  "(`!FAKE:` anywhere), stands (`Stands in for:`), best, need, src (`src` locator), empty, else **free**. "
  "free = the earlier reports' K13 exclusion list. A free line is a **continuation** when it follows, with no blank "
  "or code line between, a fake/stands/best/need line or another continuation.")
w("")
w("## Item 1: pattern counts (out/totals.json, out/per_file.csv, out/comment_lines.csv)")
w("")
w("### 1a. Comment lines citing process data (any // comment line, own or trailing)")
w("Regexes on the comment text: task `\\bT\\d{1,2}(?:\\.\\d+)?(?:\\.[cb]\\d+)?\\b`; cookbook `\\bC\\d{4}\\b`; "
  "rule/record `\\b(?:D|M|K|CK|X|G|H)\\d{1,3}\\b`; research `\\bR\\d+(?:\\.\\d+)*-\\d{3}\\b|\\bR\\d{3,4}\\b`; "
  "review record `\\bV\\d+(?:\\.\\d+)+-[A-Za-z0-9]+\\b`; commit-hash-like `[0-9a-f]{7,40}` with a letter and a "
  "digit, not after `0x`, `.`, `@` or a word char; model `(?i)\\b(fable|opus|sonnet|claude|gpt|astra|gemini)\\b`; "
  "counts `\\d+ (probes|runs|attempts|att|trials|tries|reorderings|variants)` or `(probe|attempt|run|trial)[:=]? \\d+` "
  "(not a decimal); tool `\\b(match_one|objdiff)\\b`. Spot-checked token lists: spot.py.")
w("")
w("| pattern | lines | nm | matched | other |")
w("|---|---|---|---|---|")
for k, lab in [("any_id", "any process id (task|cookbook|rule|research|V-record)"), ("id_task", "task id"),
               ("id_cookbook", "cookbook C<nnnn>"), ("id_rule", "rule/record D/M/K/CK/X/G/H<n>"),
               ("id_research", "research R..."), ("id_record", "review V<phase>-.."), ("hash", "commit-hash-like"),
               ("model", "model name"), ("count", "probe/run/attempt count"), ("tool", "match_one/objdiff")]:
    w(f"| {lab} | {g('pat_' + k)} | {g('pat_' + k + '_nm')} | {g('pat_' + k + '_matched')} | {g('pat_' + k + '_other')} |")
w("")
w("Distinct tokens: rule ids D78 55, M17 46, D117 35, D116 33, D162 29, D157 13 (others <5); hashes 12 distinct "
  "(11c117c60, c66a8ef65, 88134f82b, ... all commit/ledger/xbe-sha prefixes after the float-literal fix); model names "
  "fable 12, opus 10, Opus 1 (18 lines).")
w("")
w("### 1b. Own-line comment kinds")
w("| kind | lines | nm | matched | other |")
w("|---|---|---|---|---|")
for k in ["FUNCTION", "PROTOTYPE", "NAME", "NAMES", "HEADER", "Partial", "fake", "stands", "best", "need", "src",
          "empty", "free"]:
    w(f"| {k} | {g('own_' + k)} | {g('own_' + k + '_nm')} | {g('own_' + k + '_matched')} | {g('own_' + k + '_other')} |")
w(f"| all own-line // | {g('own_comment')} | | | |")
w("")
w(f"free lines that continue a record line (fake/stands/best/need): {g('own_free_cont')} of {g('own_free')}. "
  f"Trailing // comments: {g('trail_comment')} (offset `// 0x..` {g('trail_offset')}, vtable {g('trail_vtable')}, "
  f"NAME {g('trail_NAME')}, !FAKE {g('trail_fake')}, other free {g('trail_trail_free')}: nm "
  f"{g('trail_trail_free_nm')} / matched {g('trail_trail_free_matched')} / other {g('trail_trail_free_other')}).")
w("")
w("### 1c. Markers")
w(f"- `!FAKE:` lines: {g('fake_own') + g('fake_trail')} = own-line {g('fake_own')} + trailing {g('fake_trail')}; "
  f"loc nm {g('fake_nm')} / matched {g('fake_matched')} / other {g('fake_other')}.")
w(f"- `no before/after recorded`: {split('no_before_after')}.")
w(f"- hand-form labels (`!FAKE` line matching `(?i)\\bhand[ -]form\\b|\\bhand[ -]inlined?\\b`): {split('fake_handform')}; "
  f"of them without a `// Stands in for:` next line: {g('fake_handform_no_stands')} (the rule binds new hand forms "
  "from 7.1 T1 only; this count does not separate older ones).")
w(f"- `// Stands in for:` own lines: {split('own_stands')}; not directly after a `!FAKE` line: "
  f"{g('stands_not_after_fake')}.")
w(f"- `#ifdef NON_MATCHING` {g('ifdef_nm')} (29 of them with a trailing comment); `#ifndef NON_MATCHING` "
  f"{g('ifndef_nm')}; `#else` whose frame is a NON_MATCHING frame {g('else_in_nm')}, `#elif` {g('elif_in_nm')}; "
  f"`#if 0` {g('if0')}.")
w(f"- `// best:` own lines {split('own_best')}; claiming objdiff 100 (`objdiff 100(.0)` or `match_one 100(.0)`) "
  f"{g('best_obj100')}; claiming bytes match (`bytes match|PASS`) {g('best_bytesok')}; either "
  f"{split('best_claim')}.")
w(f"- `NAME: proto-pdb`: own-line {g('name_pdb_own')}, trailing {g('name_pdb_trail')}; `// NAMES:` lines "
  f"{g('names_line')} in {g('names_file')} files.")
w(f"- Includes: quoted relative (`../` or `./`) {g('inc_relative')}; quoted from src root (contains `/`) "
  f"{g('inc_srcroot')}; quoted bare name {g('inc_bare')}; angle {g('inc_angle')} (of them `<string>` "
  f"{g('inc_string')}, `<map>` {g('inc_map')}, `<list>` {g('inc_list')}).")
w(f"- Placeholder declarations (code, not comments; a line counted once): `_pad*/pad<hex>/unknown*/_unk*` before `[`, "
  f"`;` or `:` {g('pad_decl')}; `field_<hex>` {g('field_decl')}.")
w(f"- `namespace std {{` openers: {g('ns_std')}.")
w(f"- static/inline helper definitions: {g('helper_def')} (column 0: {g('helper_def_col0')}); out/helpers.csv. Regex "
  "(on code with comments/strings removed): `^\\s*(?:template\\s*<[^<>]*>\\s*)?(?:static|inline|__inline|__forceinline)\\b"
  "(?:\\s+(?:static|inline|__inline))?\\s+[^;=(){}]*?([A-Za-z_~][\\w]*)\\s*\\(` and the first `{` or `;` after the "
  "balanced parameter list (looked up to 6 lines on) is `{`.")
hc = Counter()
for r in csv.DictReader(open(O / "helpers.csv", encoding="utf-8")):
    hc[r["loc"]] += 1
w(f"  By loc: nm {hc['nm']} / matched {hc['matched']} / other {hc['other']}.")
w(f"- Column-0 class/struct definitions (regex `^(?:typedef\\s+)?(class|struct)\\s+([A-Za-z_]\\w*)\\b` with `{{` before "
  f"`;`): {g('classdef_col0')}; distinct names {T['classdef_distinct_names']}; names in more than one file "
  f"{T['classdef_names_in_gt1_files']}. Files per name (count of names): {T['classdef_files_per_name_hist']}. Top: "
  + ", ".join(f"{n} {c}" for n, c in T["classdef_top"][:15]) + ". out/classdefs.csv.")
w("")
w("## Reconciliations")
w("Sum of per-file counts (per_file.csv) = census total (totals.json) = direct `grep -rhE` count over src .c/.cpp/.h "
  "(reconcile.sh):")
w("```")
w((O / "reconcile.txt").read_text(encoding="utf-8").rstrip())
w("```")
w("Class definitions, census regex vs classes.py scope tracker (reconcile_classes.py):")
w("```")
w((O / "reconcile_classes.txt").read_text(encoding="utf-8").rstrip())
w("```")
w("The 80 census-only rows are the same definitions, anchored by the tracker on their `template<...>` line 1-3 lines up.")
w("")
w("## Differences from the earlier reports (R9.4-007..021, was src_audit_Q01, Q03..Q16)")
w("Partitions rebuilt from each report's own glob (partitions.py, out/partitions.csv). Comparable ids: files, lines, "
  "K01 FUNCTION lines, K02 `#ifdef NON_MATCHING`, K04 `!FAKE:` lines, K05 comment lines with a process id (mine: "
  "any_id), K07 lines containing `field_<hex>`, K09 `namespace std {`, K13 own-line free text.")
w("```")
w((O / "partitions.txt").read_text(encoding="utf-8").rstrip())
w("```")
w("- Files and lines match every report that states them (Q15 gave no line total: 526). The 16 partitions cover all "
  "285 files; Q02 (core H..Pi, no report) is 16 files, 11,835 lines.")
w("- K01, K02, K07, K13 agree exactly wherever reported. Real differences:")
w("  - Q03 K09 0 vs mine 27: Q03 reports K10 27 and K11 480; the partition holds 2 `#define` lines (grep), so its "
  "K09..K11 values look shifted by one column. Q03 K05 123 vs 133.")
w("  - Q04 K04 2 vs mine 228: Q04 reports K03 228 and K04 2; my K04 is 228, so its K03/K04 values look shifted.")
w("  - K05 (process ids) differs by 1-10 in Q03, Q04, Q06, Q10, Q13, Q15 (mine higher): my id regex also takes "
  "rule/record ids M17, K16.. and research R518/R1169; the reports' K05 regex is not in their text.")
w("  - Q11 (no mapped totals): mine K01 502, K02 27, K04 269, K07 163, K09 26, K13 159; its unordered list holds "
  "502, 269, 163, 159, 27, 26, so the counts were right and only the mapping was missing. Its note `K09 0` is wrong (26).")
w("  - Q12 (only K13 mapped): its `likely` K01 291 and K02 29 are right; its unmapped 104/12, 32/9, 7/7 are K04 104, "
  "K07 32, K09 7; 81/14 is K05 (mine 82).")
w("  - Q01, Q05, Q07, Q08, Q09, Q14, Q16: no difference on any comparable id.")
w("")
w("## Item 2: class-copy truth check (out/class_copies.csv, class_contradictions.csv, class_names.csv, class_summary.json)")
w("Scope tracker over code text: every class/struct/union definition at namespace or class scope (local classes skipped), "
  "named with its namespaces/outer classes. Copies of names defined in more than one file are compared with "
  "`PY tools/pdb_types.py class <name>` (cached in pdb/, scratch only) and with each other. Base list = direct bases, "
  "access/virtual stripped, compared in order. Member offsets = the copy's trailing `// 0x<off>` on the declaration "
  "line, checked against the PDB absolute offset of that name in the class or any base (bases flattened). Size = "
  "DECOMP_SIZE_ASSERT in the same file, and last member offset + size where the size is computable (primitive, "
  "pointer, literal array). A PDB name with several full records is compared with each; the best fit is kept. "
  "A `proto 0x..` note beside an offset marks it documented. Fixtures (test_classes.py) cover each class and kind.")
w("")
w(f"- Definitions {S['definitions_total']} (column 0 {S['definitions_col0']}), distinct names {S['distinct_names']}, "
  f"names in >1 file {S['names_in_gt1_files']}, their copies {S['copies_of_multi_names']}; single-file definitions "
  f"{S['single_file_definitions']}; PDB names queried {S['pdb_names_queried']}.")
cc = S["copy_classes"]
w(f"- Copy classes: agrees {cc.get('agrees', 0)}; partial view {cc.get('partial', 0)}; contradicts "
  f"{cc.get('contradicts', 0)}; not in PDB {cc.get('not_in_pdb', 0)}; template (not compared: std/engine template "
  f"stubs and classes nested in them; the PDB names their instantiations, not the template) {cc.get('template', 0)}.")
w(f"- Contradicting copies {S['contradicting_copies_strict']} (in {len({r['name'] for r in csv.DictReader(open(O / 'class_contradictions.csv', encoding='utf-8'))})} names); "
  f"{S['contradicting_copies_excl_methods_only_missing_base']} without the copies whose only fault is a missing base "
  "on a copy with no data members (a method-only view). Copies per kind (a copy can have several): "
  + ", ".join(f"{k} {v}" for k, v in S["contradiction_kinds_copies"].items()) + ".")
w("  - bases:missing-base-methods-only: the copy declares no base and no data member (static/method declarations only).")
w("  - bases:collapsed-to-ancestor-at-0: the copy names an indirect ancestor at offset 0 as its direct base "
  "(VinceWalkIn.cpp:100 GatorNode : SwampSceneNode is one; the header copy SwampGatorNode.h:31 is a partial view).")
w("  - offset vs offset_documented: an offset the proto PDB does not give that member; documented = a `proto 0x..` "
  f"note on the line gives the PDB value. Offset mismatches: documented on the line "
  f"{S['offset_documentation']['offset_mismatches_documented_in_this_copy']}; undocumented here but the same member "
  f"and offset documented in another copy {S['offset_documentation']['offset_mismatches_documented_in_another_copy']}; "
  f"undocumented anywhere {S['offset_documentation']['offset_mismatches_undocumented_anywhere']} (in "
  f"{S['offset_documentation']['copies_with_offset_undocumented_anywhere']} copies). Offset deltas (copy - PDB): "
  f"{S['offset_delta_hist']}. The +0x10 / +0x14 / +0x30 groups follow the retail layout growth the proto notes "
  "describe (Critter, CarriedObject, Vince); the census cannot tell a retail offset from a wrong one: only matched "
  "code reaching that offset can (gate bytes).")
w(f"  - size_assert: DECOMP_SIZE_ASSERT != PDB size, deltas {S['size_delta_hist']}; oversize_end: last member ends "
  "past the PDB size.")
w("  - unknown_member: names the PDB class and its bases lack: Quaternion x/y/z (PDB: v Vector3, w) in Music.cpp:177 "
  "and DoorPulleyBucket.cpp:33; Vector2 x/y (PDB: u, v) in BasketCase.cpp:88; AABox min/max (PDB: low, high) in "
  "SwampWorld.cpp:946.")
w(f"- Copy vs copy: names whose copies disagree among themselves {S['names_copies_disagree']} (bases differ, size "
  "asserts differ, a member given two offsets); per name in class_names.csv.")
w("")
w("Worst 10 contradicting copies (class_contradictions.csv is ranked: unknown member 5, foreign/extra base 4, size "
  "assert 3, oversize end 2, undocumented offset 2 each, offset documented elsewhere 1 each, collapsed/missing base 1):")
rows = list(csv.DictReader(open(O / "class_contradictions.csv", encoding="utf-8")))
for r in rows[:10]:
    w(f"- {r['where']} {r['name']} [{r['kinds']}]: {r['reasons'][:230]}")
w("")
w("Full contradiction list: out/class_contradictions.csv (every copy with file:line and what disagrees).")
w("")
w("## Item 3: draft claims (out/drafts.csv, drafts_results_final.csv, drafts_logs/, drafts_ledger.jsonl)")
dl = list(csv.DictReader(open(O / "drafts.csv", encoding="utf-8")))
res = list(csv.DictReader(open(O / "drafts_results_final.csv", encoding="utf-8")))
nd = [r for r in dl if r["in_draft"] != "1"]
w(f"- `// best:` lines claiming objdiff 100 or bytes match: {len(dl)}; inside a draft {len(dl) - len(nd)}; outside "
  f"any draft {len(nd)} (best lines left beside compiled code; listed below, not scored).")
w("- Tool: `tools/match_one.py` (START_HERE §3; --help): builds one unit alone, runs the gate's objdiff and bytes "
  "layers, never writes derived/gate/last.json, takes no gate lock. Run as `--src SCRATCH/srccopy --ledger "
  "SCRATCH/out/drafts_ledger.jsonl --workdir srcbaseline --task T0.c1`. Mode A: the draft's own guard line replaced "
  "by `#if 1` (`#if 0` for `#ifndef`); mode B, only when A did not build or was refused: `#define NON_MATCHING` "
  "also prepended to the unit. Controls on one draft (drafts_control.py): guarded source -> rc 2 refused (symbol "
  "not defined), perturbed body -> objdiff 97.06, bytes FAIL; both as expected.")
w("- Outside SCRATCH, match_one itself wrote its workdir `.run/<phase>/match_one.srcbaseline` (+ `.lock`) and one "
  "kept-source copy per run in `.run/<phase>/match_one_src/<sha256>.cpp` (read by no tool); `drafts.py clean` removed "
  "the workdir, lock and exactly the kept copies this run added (listed in out/drafts_kept_new.txt).")


def met(r):
    if not r["objdiff_verdict"]:
        return None
    ok = True
    if r["claims_obj100"] == "1" and r["objdiff"] != "100.0":
        ok = False
    if r["claims_bytes"] == "1" and r["bytes_verdict"] != "PASS":
        ok = False
    return ok


cat = Counter()
lower = []
for r in res:
    if r["mode"] == "skip":
        cat["skipped"] += 1
    elif r["mode"] == "A+B none":
        cat["not scored: refused in A and B" + (" (no symbol at the VA)" if not r["symbol"] else "")] += 1
        lower.append(("noscore", r))
    else:
        m = met(r)
        md = r["mode"].split(":")[0] + (", folded VA" if ":" in r["mode"] else "")
        if m:
            cat[f"claim still met (mode {md})"] += 1
        else:
            cat[f"builds, scores lower (mode {md})"] += 1
            lower.append(("lower", r))
w(f"- Results over {len(res)} draft claim lines:")
for k, v in sorted(cat.items()):
    w(f"  - {k}: {v}")
drafts_key = Counter((r["file"], r["va"]) for r in res)
w(f"  ({len(drafts_key)} distinct (file, VA) drafts; {sum(1 for v in drafts_key.values() if v > 1)} drafts carry two claim lines.)")
nb = [r for r in res if r.get("build_A") == "fail"]
w("- Folded VAs (several symbols): drafts_c.py tried each symbol, keeping the first run not refused; objdiff "
  "reports `None` for a folded name (it pairs no symbol), so a folded draft can meet a bytes claim, never an "
  "objdiff-100 claim.")
w("- Mode B defines NON_MATCHING for the whole unit, which also drops its `#ifndef NON_MATCHING` blocks "
  "(declaration-only specializations); a mode-B score is a weaker test than mode A.")
w(f"- Mode A did not compile for {len(nb)} claim lines (a helper of the draft sits in another NON_MATCHING block); "
  f"mode B scored them: " + ", ".join(f"{r['va']} {r['objdiff']}/{r['bytes_verdict']}" for r in nb) + ".")
w("- Scoring lower or not scored (file:line va claim -> result):")
for kind, r in lower:
    claim = ("obj100" if r["claims_obj100"] == "1" else "") + ("+bytes" if r["claims_bytes"] == "1" else "")
    w(f"  - {r['file']}:{r['line']} {r['va']} {claim} -> mode {r['mode']} rc {r['rc']} objdiff {r['objdiff'] or '-'} "
      f"bytes {r['bytes_verdict'] or '-'} {r['bytes'][:60]}")
if (O / "drafts_lower_modeB.csv").is_file():
    lb = list(csv.DictReader(open(O / "drafts_lower_modeB.csv", encoding="utf-8")))
    w(f"- The {len(lb)} mode-A lower rows rerun in mode B (drafts_d.py; sibling drafts compiled too, information only): "
      + "; ".join(f"{r['va']} {r['A_objdiff']}/{r['A_bytes']} -> {r['B_objdiff']}/{r['B_bytes']}" for r in lb)
      + ". Several best lines state such a condition themselves (SwampBSP2node.cpp:247 `bytes match only while "
      "PointInTriangle (0x000DF5B7) is compiled above it`; inflate.c:225 `gate refuses: cut extent 0x367 != listed "
      "size 0x32F`).")
MV = common.matched_vas()
w(f"- Claim lines outside drafts (not scored; VA in the matched set: "
  f"{sum(1 for r in nd if r['va'] and int(r['va'], 16) in MV)} of {len(nd)}):")
for r in nd:
    inm = "matched" if r["va"] and int(r["va"], 16) in MV else "not matched"
    w(f"  - {r['file']}:{r['line']} {r['va']} ({inm}) `{r['best'][:110]}`")
w("- Not a match claim: match_one runs no pin_rows or relink; a draft at 100/PASS here can still be walled at the gate "
  "(most such best lines name that wall).")
w("")
w("## Item 4: samples for the thinker")
sp = (O / "samples_stdout.txt").read_text(encoding="utf-8") if (O / "samples_stdout.txt").is_file() else ""
w("- `out/sample150_free.tsv`: 150 own-line free-text comment lines (kind free: not FUNCTION/PROTOTYPE/NAME/NAMES/"
  "HEADER/Partial/!FAKE/Stands in for/best/need/src/empty), `random.Random(20261220).sample` over the 1,548-line "
  "population sorted by (file, line); columns where (file:line), loc, cont_of, full text.")
w("- `out/swamp_decal_to_world_free.tsv`: every own-line free-text comment line in "
  "src/Libs/Swamp/Xbox/Official_Release files Decal.cpp .. SwampWorld.cpp (36 capitalised files = Q10 + Q11 "
  "partitions; 32 of them hold such a line), by (file, line).")
w("```")
w(sp.rstrip())
w("```")
w("- The brief's 203: I find 333 free-text own-line lines in that file range (Q10 K13 174 + Q11 K13 159, both equal "
  "to mine). Q10 read 14 and Q11 read 120 (file order, SoundNode..SwampSoundResource), so about 199 were unread; the "
  "exact read set is not recoverable from the reports, so the file lists all 333.")
w("")
w("## Pointers: waivers (config/provenance_accepted.txt, counted by check tag)")
wc = Counter()
for line in (common.REPO / "config" / "provenance_accepted.txt").read_text(encoding="utf-8").splitlines():
    if not line.strip() or line.startswith("#"):
        continue
    first = line.split("\t")[0]
    wc["hedge (path-first form)" if first.startswith("src/") else first] += 1
w("- " + ", ".join(f"{k} {v}" for k, v in sorted(wc.items(), key=lambda kv: -kv[1])) + f"; total {sum(wc.values())}. "
  "`untagged` is a lint check name (free functions without a PDB name), not an entry without a tag: every entry "
  "carries a check tag.")
w("")
w("## Not done / limits")
w("- Template copies (977) are not compared with the PDB (the PDB holds instantiations, the source holds templates).")
w("- Member offsets are only checked where the copy writes `// 0x..`; members without one are checked by name only. "
  "Member types are not compared. Multi-declarator lines give the offset to the first name only.")
w("- `hand form` without `Stands in for:` is counted over all labels; the census cannot date a label to before or "
  "after 7.1 T1.")
w("- Item 3 scores each draft in its unit as the tree stands; it does not test the gate walls the best lines name.")
(common.BASE / "REPORT.md").write_text("\n".join(L) + "\n", encoding="utf-8")
print(f"REPORT.md: {len(L)} lines")
