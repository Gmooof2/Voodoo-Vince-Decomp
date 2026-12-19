"""Split the Astra calibration key into a tuning half and a held-out half (9.2.1 T3.1).

Usage: python docs/evidence/gen9/astra_cases/split.py <key.json>

The rule was fixed before any case existed (docs/evidence/gen9/astra_calibration_9.2.1.md, "Before the run"):
a group is a real case plus the planted cases whose `parent` it is; the stratum is the real case's `kind`;
within a stratum groups are ordered by the sha256 hex of the real case's id, ascending; 0-based even positions
go to held-out, odd to tuning. A half with fewer than 6 real or 6 planted cases stops the split (exit 2):
cases are added, the rule is never changed. rehearsal.txt holds, from the tuning half, the first 3 real and the
first 3 planted ids by the sha256 hex of their own id, written in plain id order with no class.

Writes key.tuning.json, key.heldout.json and rehearsal.txt beside the key (LF). Prints the ids of each half
(id order, no class) and the counts by class and kind; never which id is planted.
"""
import hashlib
import json
import sys
from pathlib import Path

MIN_PER_CLASS = 6
KINDS = ("routine", "high")


def h(s):
    return hashlib.sha256(s.encode("utf-8")).hexdigest()


def main(argv):
    if len(argv) != 2:
        print(__doc__.strip().splitlines()[2])
        return 2
    key_path = Path(argv[1])
    if not key_path.is_file():
        print(f"no key at {key_path}: merge the key parts first (T3.1.c4)")
        return 2
    rows = json.loads(key_path.read_text(encoding="utf-8"))
    by_id = {r["id"]: r for r in rows}
    if len(by_id) != len(rows):
        print("duplicate ids in the key")
        return 2
    for r in rows:
        if r["class"] not in ("real", "planted") or r["kind"] not in KINDS:
            print(f"{r['id']}: class or kind outside the rule")
            return 2
        if r["class"] == "planted" and by_id.get(r["parent"], {}).get("class") != "real":
            print(f"{r['id']}: parent {r['parent']} is not a real case in the key")
            return 2

    halves = {"heldout": [], "tuning": []}
    for kind in KINDS:
        reals = sorted((r for r in rows if r["class"] == "real" and r["kind"] == kind), key=lambda r: h(r["id"]))
        for pos, real in enumerate(reals):
            group = [real] + [r for r in rows if r["class"] == "planted" and r["parent"] == real["id"]]
            halves["heldout" if pos % 2 == 0 else "tuning"].extend(group)

    short = []
    for name, half in halves.items():
        for cls in ("real", "planted"):
            n = sum(1 for r in half if r["class"] == cls)
            if n < MIN_PER_CLASS:
                short.append(f"{name}: {cls} {n} < {MIN_PER_CLASS}")
    if short:
        print("split stopped, add cases (the rule is never changed): " + "; ".join(short))
        return 2

    out = key_path.parent
    for name, half in halves.items():
        half.sort(key=lambda r: r["id"])
        (out / f"key.{name}.json").write_bytes((json.dumps(half, indent=1, ensure_ascii=False) + "\n").encode("utf-8"))
    tuning = halves["tuning"]
    pick = []
    for cls in ("real", "planted"):
        pick += [r["id"] for r in sorted((r for r in tuning if r["class"] == cls), key=lambda r: h(r["id"]))[:3]]
    (out / "rehearsal.txt").write_bytes(("\n".join(sorted(pick)) + "\n").encode("utf-8"))

    for name in ("heldout", "tuning"):
        half = halves[name]
        print(f"{name} ids ({len(half)}): {' '.join(r['id'] for r in half)}")
        kinds = ", ".join(f"{k} {sum(1 for r in half if r['kind'] == k)}" for k in KINDS)
        classes = ", ".join(f"{c} {sum(1 for r in half if r['class'] == c)}" for c in ("real", "planted"))
        print(f"{name} counts: {classes}; {kinds}")
        for c in ("real", "planted"):
            print(f"{name} {c} by kind: " + ", ".join(
                f"{k} {sum(1 for r in half if r['class'] == c and r['kind'] == k)}" for k in KINDS))
    print(f"rehearsal ({len(pick)}): {' '.join(sorted(pick))}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
