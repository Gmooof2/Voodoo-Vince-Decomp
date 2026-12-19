import json, re, sys, pathlib, collections
d = pathlib.Path(sys.argv[1])
calls = {}
def add(task, src, cid, eff, inp, out, rsn, sec):
    k = (cid, eff, inp, out, sec)
    if k in calls: calls[k][1].append(src); return
    calls[k] = [(task, eff, inp, out, rsn, sec), [src]]
for f in sorted(d.glob("*.md")):
    t = f.read_text(encoding="utf-8")
    m = re.search(r"effort (\w+) · seconds ([\d.]+) · tokens: input (\d+), cached_input \d+, output (\d+), reasoning_output (\d+)", t)
    if not m: print("NO USAGE", f.name); continue
    task = "T2" if f.name.startswith("smoke") else "T4.1" if "T4.1" in f.name else "T3.1"
    add(task, f.name, f.stem.split("-")[-1], m[1], int(m[3]), int(m[4]), int(m[5]), float(m[2]))
for line in (d/"tuning_9.2.1.jsonl").read_text(encoding="utf-8").splitlines():
    r = json.loads(line); add("T3.1", "tuning", r["id"], r["effort"], r["input_tokens"], r["output_tokens"], r["reasoning_output_tokens"], r["seconds"])
for line in (d/"effort_9.2.1.jsonl").read_text(encoding="utf-8").splitlines():
    r = json.loads(line); add("T13", "effort", r["id"], r["level"], r["input_tokens"], r["output_tokens"], r["reasoning_output_tokens"], r["seconds"])
agg = collections.defaultdict(lambda: [0,0,0,0,0.0])
for (task, eff, i, o, r, s), srcs in calls.values():
    for key in (("task", task), ("effort", eff), ("task+effort", task+" "+eff), ("all", "")):
        a = agg[key]; a[0]+=1; a[1]+=i; a[2]+=o; a[3]+=r; a[4]+=s
dups = sum(1 for v in calls.values() if len(v[1]) > 1)
print("dedup-merged:", dups)
for k in sorted(agg): print(k[0], k[1], "calls", agg[k][0], "in", agg[k][1], "out", agg[k][2], "reasoning", agg[k][3], "sec", round(agg[k][4],1))
