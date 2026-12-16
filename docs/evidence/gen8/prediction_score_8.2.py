"""8.2 T11: score 7.5 T4's freed-rows prediction (docs/evidence/gen7/needs_7.5/prediction.json at d7adaaf1e)
against the needs list regenerated on the re-cut tree. Read-only; prints markdown for prediction_score_8.2.md.
Run after `PY tools/candidates.py --write`, `PY tools/pool_buckets.py`, `PY tools/naming_levers.py --needs --write`.
Usage: `PY docs/evidence/gen8/prediction_score_8.2.py` (from the repo root).
Held = a row in needs.md `## Rows`; freed = held at d7adaaf1e, not held now. Matched-when uses config/matched_set.toml
at PRE (the parent of the pin pass's first commit, 59382696e) and now."""
import json, re, subprocess, tomllib
from pathlib import Path

REPO = Path(__file__).resolve().parents[3]
PRED, PRE = "d7adaaf1e", "59382696e^"
ROW = re.compile(r"^- ([pn]) (0x[0-9A-F]{8}) (.*?) `([^`]*)` (\d+) \| (.*)$")


def show(rev, path):
    return subprocess.run(["git", "show", f"{rev}:{path}"], cwd=REPO, capture_output=True, text=True,
                          encoding="utf-8", check=True).stdout


def rows(text):
    out, on = {}, False
    for ln in text.splitlines():
        if ln.startswith("## "):
            on = ln == "## Rows"
        m = ROW.match(ln) if on else None
        if m:
            out[m[2]] = dict(lane=m[1], name=m[3], bucket=m[4], size=int(m[5]), needs=m[6].split("; "))
    if not out:
        raise SystemExit("no rows parsed")
    return out


def matched(text):
    return {f"0x{f['va']:08X}" for f in tomllib.loads(text).get("function", [])}


PINS = ("config/retail/symbols.txt", "config/retail/symbols_pin.txt", "config/pin_hand.txt")
VA = re.compile(r"^0x[0-9A-F]{8}$")


def named(get, paths=PINS):
    """VAs with a live (non-#) line in the pin files at one revision."""
    out = set()
    for path in paths:
        for ln in get(path).splitlines():
            t = ln.split(None, 1)
            if t and VA.match(t[0]):
                out.add(t[0])
    return out


def main():
    pred = json.loads(show(PRED, "docs/evidence/gen7/needs_7.5/prediction.json"))
    old = rows(show(PRED, "docs/matching/needs.md"))
    new = rows((REPO / "docs/matching/needs.md").read_text(encoding="utf-8"))
    m_pred, m_pre = matched(show(PRED, "config/matched_set.toml")), matched(show(PRE, "config/matched_set.toml"))
    m_now = matched((REPO / "config/matched_set.toml").read_text(encoding="utf-8"))
    now = lambda f: (REPO / f).read_text(encoding="utf-8")
    p_now = named(now)
    pin82 = named(now, PINS[1:]) - named(lambda f: show(PRE, f), PINS[1:])  # pin lines the pin pass added
    freed = sorted(set(old) - set(new))
    entered = sorted(set(new) - set(old))

    def fate(va):
        if va in new:
            return "still held (needs: " + "; ".join(new[va]["needs"]) + ")"
        if va in m_pre and va not in m_pred:
            return "freed: matched before the pin pass (7.5, before 59382696e)"
        if va in m_now and va not in m_pre:
            return "freed: matched in 8.2"
        return "freed: not held, not matched (needs cleared)"

    print(f"Held rows: {len(old)} at {PRED}, {len(new)} now; freed {len(freed)}, newly held {len(entered)}.\n")
    print("## Items\n")
    pred_with = set()
    for it in pred["items"] + [dict(pred["all"], label="all 12 items together")]:
        lab = it["label"] + (f" -> {it['va']}" if it.get("va") else "")
        car = it["carry"]
        fact = [va for va in car if va not in new]
        print(f"- {lab}: predicted carriers {len(car)}, alone {it['alone_rows']} rows {it['alone_bytes']} B, "
              f"with co-blockers ({it['co_blockers']}) {it['with_rows']} rows {it['with_bytes']} B; "
              f"in fact freed {len(fact)} of {len(car)} carriers"
              + (f" ({sum(old[v]['size'] for v in fact)} B)" if fact else ""))
        if it.get("va"):
            pred_with |= set(it["with"])
        for va in car:
            key_now = va in new and it.get("va") in new[va]["needs"]
            print(f"  - {va} {old[va]['name']}: {fate(va)}" + ("; item key still a need" if key_now else ""))
    print("\n## Rows freed that the prediction did not name\n")
    other = [va for va in freed if va not in pred_with]
    for va in other:
        o = old[va]
        print(f"- {va} {o['lane']} {o['name']} `{o['bucket']}` {o['size']} B | was: {'; '.join(o['needs'])} | {fate(va)}")
    print(f"\nTotal: {len(other)} rows, {sum(old[v]['size'] for v in other)} B.")
    print("\n## Held rows the pin pass named in full (still listed by their pool_notes need clauses)\n")
    print("Every need is a target VA with a live line in symbols.txt, symbols_pin.txt or pin_hand.txt now, and at "
          "least one (`+`) got its symbols_pin/pin_hand line in 8.2 (absent at 59382696e^).\n")
    tot = [va for va, n in sorted(new.items()) if all(VA.match(k) and k in p_now for k in n["needs"])]
    t82 = [va for va in tot if any(k in pin82 for k in new[va]["needs"])]
    for va in t82:
        n = new[va]
        fresh = [k + ("+" if k in pin82 else "") for k in n["needs"]]
        print(f"- {va} {n['lane']} {n['name']} `{n['bucket']}` {n['size']} B | {'; '.join(fresh)}")
    print(f"\nTotal: {len(t82)} rows, {sum(new[v]['size'] for v in t82)} B. All held rows whose every need has a "
          f"live line (any phase, symbols.txt's unverified proto-pdb lines included): {len(tot)}.")
    print("\n## Rows newly held\n")
    for va in entered:
        n = new[va]
        print(f"- {va} {n['lane']} {n['name']} `{n['bucket']}` {n['size']} B | {'; '.join(n['needs'])}")


if __name__ == "__main__":
    main()
