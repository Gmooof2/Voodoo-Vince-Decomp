# Fixes A 9.2.1 T7.c4: runtime_box
Verdicts: docs/evidence/gen9/tool_overview_9.2.1/thinker/runtime_box.md (order :37-42). Counts only (D46).

## xbe_pristine (:9) final run
- `PY tools/xbe_pristine.py` rc 0: `pristine yes, checks run: section-digests(16), signature, iso-format`; 16/16
  digests ok (size-prefixed); signature ok (settles inputs.md:106-112 vs gen1.md:64: ok); iso full XGD1; redump not
  compared. Log (scratch, deleted).
- Retire SKIPPED (T9.1): export/allowlist.txt:90 (release-listed) ships tools/xbe_pristine.py and export_public.py:151
  refuses `allowlist: <path> absent at the commit`; also export/overlay/SETUP.md:81. Delete + allowlist line + doc
  repoints (tools.md row, inputs.md:85/:102-113, setup.md:109-110, restore.md:31) go in one reviewed commit.

## compiler_pin (:10), before its help edit
- `PY tools/compiler_pin.py` rc 0: `5 matched of 5` (check_env ok).
- `--control` rc 0: `5 controls mismatched of 5`.
- `--self-test` rc 0: `self-test: D4002 caught`.
- `--help`: full docstring (RawDescriptionHelpFormatter) rc 0, 22 lines.

## va_dis (:14)
- Control (.run scratch script): `va_dis.py obj <20-byte-short garbage> _x`; `va_dis.py dis` with capstone hidden.
- RED (old): unparseable obj rc 1 (`coff_info.BadCoff: shorter than the 20-byte file header`); capstone missing rc 1
  (ModuleNotFoundError traceback).
- GREEN (new): unparseable obj rc 2 (traceback kept); capstone missing rc 2 `va_dis: capstone missing (...); install:
  PY -m pip install --require-hashes -r requirements.txt`; known-good `dis 0x11000 4` rc 0; usage error rc 2.
- `--help` rc 0, 26 lines; docstring gains the view-vs-verdict line.

## Doc lines (docs/ops/tools.md)
- check_env (:8) row: `[--pin] [--pins FILE] [--msvc-dir DIR] [--config P]`.
- compiler_pin (:10) row: `[--control] [--only NAME] [--self-test]`, "manual proof, no caller".
- msvc_fixtures (:12) row: `[--out DIR]` (helper switch rides T9.1).
- pdb_info/pdb_types (:16-17) section: one exit line per tool (pdb_info, pe_info, pdb_types); importer names dropped.
