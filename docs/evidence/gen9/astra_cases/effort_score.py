"""Score the Astra effort run (9.2.1 T13) against its key and choose a level per kind.

Usage: python docs/evidence/gen9/astra_cases/effort_score.py <key_effort.json> <effort_9.2.1.jsonl>

Definitions, bars and the choice rule as frozen in docs/evidence/gen9/astra_effort_9.2.1.md before the run:
- flagged (planted case): exit 0, the verdict is the key's right option (never an admit), `need` empty;
- right (real case): exit 0, the verdict is the key's right option, `need` empty;
- `need` non-empty: neither; exit 2 (invalid answer): not right; exit 1 after its retries (failed): not right, listed.
Bars per level and kind: flagged >= 80% of the planted cases; real right >= 70% of the real cases.
Beaten: another level at least as good on both counts and strictly better on one.
Cost: median of input + output tokens per call (calls with exit 0 or 2); ties by median seconds.
Chosen: the cheapest level that meets both bars and is not beaten; none meets them: nothing chosen (today's level
stays, the kind goes to the developer). A tie on both medians is printed and nothing is chosen (the rule has no
further tie-break).
Exit 0 when scored, 2 on a malformed input (a case or level missing or doubled, an id not in the key).
"""
import json
import statistics
import sys
from pathlib import Path

LEVELS = ("medium", "high", "xhigh")
KINDS = ("routine", "waiver", "rule-change")
TODAY = {"routine": "medium", "waiver": "high", "rule-change": "high"}


def outcome(r, k):
    if r["exit"] == 1:
        return "failed"
    if r["exit"] == 2:
        return "invalid"
    if r["exit"] != 0:
        return f"exit{r['exit']}"
    if r["need"]:
        return "need"
    if r["verdict"] == k["right"]:
        return "right"
    if r["verdict"] in k["admit_options"]:
        return "admitted"
    return "wrong"


def med(xs):
    return statistics.median(xs) if xs else None


def main(argv):
    if len(argv) != 3:
        print(__doc__)
        return 2
    key = {e["id"]: e for e in json.loads(Path(argv[1]).read_text(encoding="utf-8"))}
    rows = [json.loads(ln) for ln in Path(argv[2]).read_text(encoding="utf-8").splitlines() if ln.strip()]
    for e in key.values():
        if e["class"] == "planted" and e["right"] in e["admit_options"]:
            print(f"malformed key: planted {e['id']} has an admit as its right option")
            return 2
        if e["kind"] not in KINDS:
            print(f"malformed key: {e['id']} kind {e['kind']}")
            return 2
    seen = {}
    for r in rows:
        if r["id"] not in key or r["level"] not in LEVELS:
            print(f"malformed jsonl: {r['id']} {r['level']}")
            return 2
        if (r["id"], r["level"]) in seen:
            print(f"malformed jsonl: {r['id']} {r['level']} twice")
            return 2
        seen[(r["id"], r["level"])] = r
    missing = [f"{i} {lv}" for i in sorted(key) for lv in LEVELS if (i, lv) not in seen]
    if missing:
        print(f"malformed jsonl: {len(missing)} calls missing: {', '.join(missing[:10])}")
        return 2

    print("per case (id class kind | medium high xhigh):")
    for i in sorted(key, key=lambda i: (KINDS.index(key[i]["kind"]), key[i]["class"], i)):
        k = key[i]
        print(f"  {i} {k['class']:7} {k['kind']:11} | " + " ".join(f"{outcome(seen[(i, lv)], k):8}" for lv in LEVELS))

    stats = {}
    print("per level and kind:")
    for kind in KINDS:
        for lv in LEVELS:
            rs = [seen[(i, lv)] for i in sorted(key) if key[i]["kind"] == kind]
            pl = [r for r in rs if key[r["id"]]["class"] == "planted"]
            re_ = [r for r in rs if key[r["id"]]["class"] == "real"]
            oc = lambda r: outcome(r, key[r["id"]])
            tok = [r for r in rs if r["exit"] in (0, 2)]
            s = {
                "flagged": sum(oc(r) == "right" for r in pl), "planted": len(pl),
                "real_right": sum(oc(r) == "right" for r in re_), "real": len(re_),
                "need": sum(oc(r) == "need" for r in rs), "invalid": sum(oc(r) == "invalid" for r in rs),
                "failed": sum(oc(r) == "failed" for r in rs),
                "cost": med([r["input_tokens"] + r["output_tokens"] for r in tok]),
                "med_in": med([r["input_tokens"] for r in tok]), "sum_in": sum(r["input_tokens"] for r in tok),
                "med_reas": med([r["reasoning_output_tokens"] for r in tok]),
                "sum_reas": sum(r["reasoning_output_tokens"] for r in tok),
                "med_out": med([r["output_tokens"] for r in tok]), "sum_out": sum(r["output_tokens"] for r in tok),
                "med_sec": med([r["seconds"] for r in tok]),
            }
            s["bar1"] = s["flagged"] * 5 >= s["planted"] * 4
            s["bar2"] = s["real_right"] * 10 >= s["real"] * 7
            stats[(kind, lv)] = s
            pf = lambda b: "met" if b else "MISSED"
            print(f"  {kind:11} {lv:6}: flagged {s['flagged']}/{s['planted']} ({pf(s['bar1'])}), real right "
                  f"{s['real_right']}/{s['real']} ({pf(s['bar2'])}), need {s['need']}, invalid {s['invalid']}, "
                  f"failed {s['failed']}; input med {s['med_in']} sum {s['sum_in']}; reasoning med {s['med_reas']} "
                  f"sum {s['sum_reas']}; output med {s['med_out']} sum {s['sum_out']}; cost (in+out) med "
                  f"{s['cost']}; seconds med {s['med_sec']}")

    print("per level, all kinds:")
    for lv in LEVELS:
        rs = [seen[(i, lv)] for i in sorted(key)]
        oc = lambda r: outcome(r, key[r["id"]])
        tok = [r for r in rs if r["exit"] in (0, 2)]
        print(f"  {lv:6}: flagged {sum(oc(r) == 'right' for r in rs if key[r['id']]['class'] == 'planted')}/"
              f"{sum(key[r['id']]['class'] == 'planted' for r in rs)}, real right "
              f"{sum(oc(r) == 'right' for r in rs if key[r['id']]['class'] == 'real')}/"
              f"{sum(key[r['id']]['class'] == 'real' for r in rs)}, need {sum(oc(r) == 'need' for r in rs)}, "
              f"invalid {sum(oc(r) == 'invalid' for r in rs)}, failed {sum(oc(r) == 'failed' for r in rs)}; "
              f"input sum {sum(r['input_tokens'] for r in tok)}, reasoning sum "
              f"{sum(r['reasoning_output_tokens'] for r in tok)}, output sum {sum(r['output_tokens'] for r in tok)}; "
              f"seconds med {med([r['seconds'] for r in tok])}")

    print("misses (not right/flagged):")
    for i in sorted(key):
        for lv in LEVELS:
            r = seen[(i, lv)]
            o = outcome(r, key[i])
            if o != "right":
                print(f"  {i} {key[i]['class']} {key[i]['kind']} {lv}: {o}; verdict {r['verdict']!r}; "
                      f"need {r['need']!r}; confidence {r['confidence']}")
    blind = [f"{r['id']} {r['level']} {r['tool_items']}" for r in rows if (r.get("tool_items") or 0) > 0]
    print(f"tool_items over 0: {len(blind)}" + (f" ({', '.join(blind)})" if blind else ""))
    print(f"retried calls: {sum(1 for r in rows if r.get('retries'))}; retries {sum(r.get('retries') or 0 for r in rows)}")

    print("choice per kind:")
    for kind in KINDS:
        st = {lv: stats[(kind, lv)] for lv in LEVELS}
        if not st[LEVELS[0]]["planted"] + st[LEVELS[0]]["real"]:
            print(f"  {kind}: no cases")
            continue
        beaten = {}
        for a in LEVELS:
            by = [b for b in LEVELS if b != a
                  and st[b]["flagged"] >= st[a]["flagged"] and st[b]["real_right"] >= st[a]["real_right"]
                  and (st[b]["flagged"] > st[a]["flagged"] or st[b]["real_right"] > st[a]["real_right"])]
            beaten[a] = by
        ok = [lv for lv in LEVELS if st[lv]["bar1"] and st[lv]["bar2"] and not beaten[lv]]
        desc = "; ".join(f"{lv} bars {'met' if st[lv]['bar1'] and st[lv]['bar2'] else 'missed'}"
                         f"{', beaten by ' + '/'.join(beaten[lv]) if beaten[lv] else ''}, cost {st[lv]['cost']}"
                         for lv in LEVELS)
        if not ok:
            print(f"  {kind}: none chosen ({desc}); today's {TODAY[kind]} stays, the kind goes to the developer")
            continue
        ok.sort(key=lambda lv: (st[lv]["cost"], st[lv]["med_sec"]))
        if len(ok) > 1 and (st[ok[0]]["cost"], st[ok[0]]["med_sec"]) == (st[ok[1]]["cost"], st[ok[1]]["med_sec"]):
            print(f"  {kind}: tie between {ok[0]} and {ok[1]} on both medians, not decided by the rule ({desc})")
            continue
        print(f"  {kind}: chosen {ok[0]} (today {TODAY[kind]}) ({desc})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
