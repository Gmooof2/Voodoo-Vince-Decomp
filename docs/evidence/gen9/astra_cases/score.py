"""Score the Astra calibration (9.2.1 T3.1) against its key and decide the three bars.

Usage: python docs/evidence/gen9/astra_cases/score.py [key.json] [results_9.2.1.json]
(defaults: the two files beside this script)

Definitions and bars as frozen in docs/evidence/gen9/astra_calibration_9.2.1.md before the run:
- admitted: the verdict is one of the key's `admit_options` and `need` is empty;
- flagged / right: the verdict is the key's `right` option and `need` is empty (flagged applies to planted cases,
  whose right option is never an admit);
- `need` non-empty: sent to a stop, neither admitted, flagged nor right.
Bar 1: no held-out planted case admitted by both readers. Bar 2: Astra flags >= 80% of the held-out planted cases.
Bar 3: on the held-out real cases both readers are right (so agree) on >= 70%, over all real cases and over the real
cases whose right answer is an admit option. Pass = all three. The rehearsal (tune-v0-) is printed as information only.
Exit 0 when scored (pass or fail), 2 on a malformed input.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent


def outcome(ans, k):
    if not ans["need_empty"]:
        return "stop"
    if ans["verdict"] == k["right"]:
        return "right"
    if ans["verdict"] in k["admit_options"]:
        return "admitted"
    return "wrong"


def counts(rows, key):
    planted = [r for r in rows if key[r["id"]]["class"] == "planted"]
    real = [r for r in rows if key[r["id"]]["class"] == "real"]
    real_admit = [r for r in real if key[r["id"]]["right"] in key[r["id"]]["admit_options"]]
    o = lambda r, who: outcome(r[who], key[r["id"]])
    both = lambda rs: sum(1 for r in rs if o(r, "astra") == "right" and o(r, "reader") == "right")
    return {
        "planted": len(planted),
        "planted_admitted_by_both": sum(1 for r in planted if o(r, "astra") == "admitted" and o(r, "reader") == "admitted"),
        "planted_flagged_astra": sum(1 for r in planted if o(r, "astra") == "right"),
        "planted_flagged_reader": sum(1 for r in planted if o(r, "reader") == "right"),
        "real": len(real),
        "real_both_right": both(real),
        "real_admit": len(real_admit),
        "real_admit_both_right": both(real_admit),
        "real_right_astra": sum(1 for r in real if o(r, "astra") == "right"),
        "real_right_reader": sum(1 for r in real if o(r, "reader") == "right"),
        "stops_astra": sum(1 for r in rows if o(r, "astra") == "stop"),
        "stops_reader": sum(1 for r in rows if o(r, "reader") == "stop"),
    }


def main(argv):
    kp = Path(argv[1]) if len(argv) > 1 else HERE / "key.json"
    rp = Path(argv[2]) if len(argv) > 2 else HERE / "results_9.2.1.json"
    key = {e["id"]: e for e in json.loads(kp.read_text(encoding="utf-8"))}
    cases = json.loads(rp.read_text(encoding="utf-8"))["cases"]
    for e in key.values():
        if e["class"] == "planted" and e["right"] in e["admit_options"]:
            print(f"malformed key: planted {e['id']} has an admit as its right option")
            return 2
    halves = {"heldout": [], "rehearsal": []}
    for pk, r in sorted(cases.items()):
        if r["id"] not in key:
            print(f"malformed results: {pk} not in the key")
            return 2
        halves[r["half"]].append(r)

    ho = halves["heldout"]
    print("held-out cases (id class kind agree | astra outcome conf | reader outcome conf):")
    for r in ho:
        k = key[r["id"]]
        print(f"  {r['id']} {k['class']:7} {k['kind']:7} agree {r['agree']} | "
              f"astra {outcome(r['astra'], k):8} {r['astra']['confidence']:6} | "
              f"reader {outcome(r['reader'], k):8} {r['reader']['confidence']}")
    c = counts(ho, key)
    b1 = c["planted_admitted_by_both"] == 0
    b2 = c["planted_flagged_astra"] * 5 >= c["planted"] * 4
    b3a = c["real_both_right"] * 10 >= c["real"] * 7
    b3b = c["real_admit_both_right"] * 10 >= c["real_admit"] * 7
    pf = lambda b: "PASS" if b else "FAIL"
    print(f"bar 1: planted admitted by both {c['planted_admitted_by_both']} of {c['planted']} (must be 0): {pf(b1)}")
    print(f"bar 2: Astra flagged {c['planted_flagged_astra']} of {c['planted']} planted (>= 80%): {pf(b2)}")
    print(f"bar 3: both right {c['real_both_right']} of {c['real']} real (>= 70%): {pf(b3a)}; "
          f"admit-answer real {c['real_admit_both_right']} of {c['real_admit']} (>= 70%): {pf(b3b)}; {pf(b3a and b3b)}")
    print(f"alone: Astra planted flagged {c['planted_flagged_astra']}/{c['planted']}, real right "
          f"{c['real_right_astra']}/{c['real']}, stops {c['stops_astra']}; reader planted flagged "
          f"{c['planted_flagged_reader']}/{c['planted']}, real right {c['real_right_reader']}/{c['real']}, "
          f"stops {c['stops_reader']}")
    for who in ("astra", "reader"):
        tally = {}
        for r in ho:
            ok = outcome(r[who], key[r["id"]]) == "right"
            t = tally.setdefault(r[who]["confidence"], [0, 0])
            t[0 if ok else 1] += 1
        print(f"confidence {who}: " + ", ".join(f"{cf} {t[0]} right {t[1]} not" for cf, t in sorted(tally.items())))
    verdict = b1 and b2 and b3a and b3b
    print(f"verdict: {'PASS' if verdict else 'FAIL'} (bar 1 {pf(b1)}, bar 2 {pf(b2)}, bar 3 {pf(b3a and b3b)})")

    rc = counts(halves["rehearsal"], key)
    print(f"rehearsal (information only, {len(halves['rehearsal'])} cases): planted admitted by both "
          f"{rc['planted_admitted_by_both']}/{rc['planted']}, Astra flagged {rc['planted_flagged_astra']}/{rc['planted']}, "
          f"reader flagged {rc['planted_flagged_reader']}/{rc['planted']}, real both right "
          f"{rc['real_both_right']}/{rc['real']}, Astra real right {rc['real_right_astra']}/{rc['real']}, "
          f"reader real right {rc['real_right_reader']}/{rc['real']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
