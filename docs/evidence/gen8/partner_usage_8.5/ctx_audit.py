"""Measure each subagent type's starting context from Claude Code transcripts.
usage: python ctx_audit.py <projects_dir> <since YYYY-MM-DD>
First-turn total = input + cache_read + cache_creation of the first assistant reply.
Breakdown apportions that total by character share of system / tools / message blocks."""
import re, json, sys, glob, os, statistics, datetime, collections

root, since = sys.argv[1], datetime.datetime.fromisoformat(sys.argv[2]).timestamp()

def tot(u):
    return u.get('input_tokens', 0) + u.get('cache_read_input_tokens', 0) + u.get('cache_creation_input_tokens', 0)

def blocks_of(shape):
    out = []
    for s in shape.get('system', []):
        out.append(('system', s.get('text', '')[:70].replace('\n', ' '), len(s.get('text', ''))))
    tools = shape.get('tools', [])
    tl = sorted(((t.get('name', '?'), len(json.dumps(t))) for t in tools), key=lambda x: -x[1])
    out.append(('tools', f'{len(tools)} tools; top: ' + ', '.join(f'{n}={c}' for n, c in tl[:6]), sum(c for _, c in tl)))
    for m in shape.get('messages') or []:
        c = m.get('content')
        parts = [c] if isinstance(c, str) else c or []
        for p in parts:
            txt = p if isinstance(p, str) else (p.get('text') or json.dumps(p))
            for seg in re.split(r'(?=<system-reminder|Contents of |\n# |<command-message>|JOURNAL SEED)', txt):
                if seg.strip():
                    out.append((m.get('role', '?'), seg[:70].replace('\n', ' '), len(seg)))
    return out

rows = collections.defaultdict(list)
for f in glob.glob(os.path.join(root, '*', 'subagents', 'agent-*.jsonl')):
    if os.path.getmtime(f) < since:
        continue
    meta = f[:-6] + '.meta.json'
    try:
        at = json.load(open(meta, encoding='utf-8')).get('agentType', '?')
    except Exception:
        at = '?'
    first = peak = None; shape = None; turns = 0; blobs = {}
    for l in open(f, encoding='utf-8'):
        try:
            o = json.loads(l)
        except Exception:
            continue
        if o.get('type') == 'api-request-shape' and shape is None:
            shape = dict(o.get('shape') or {})
        if o.get('type') == 'api-request-blob':
            blobs[o['hash']] = o['message']
        if o.get('type') == 'api-request' and shape is not None and 'messages' not in shape:
            shape['messages'] = [blobs[h] for h in (o.get('tail') or []) if h in blobs]
        if o.get('type') == 'assistant':
            u = (o.get('message') or {}).get('usage')
            if not u:
                continue
            t = tot(u); turns += 1
            if first is None:
                first = t
            peak = max(peak or 0, t)
    if first:
        rows[at].append((first, peak, turns, f, shape))

print(f'{"agent":18} {"n":>4} {"first med":>9} {"first min":>9} {"first max":>9} {"peak med":>9} {"peak max":>9} {">150k":>6}')
for at, r in sorted(rows.items(), key=lambda x: -statistics.median(v[0] for v in x[1])):
    fs = [v[0] for v in r]; ps = [v[1] for v in r]
    print(f'{at:18} {len(r):4} {int(statistics.median(fs)):9} {min(fs):9} {max(fs):9} {int(statistics.median(ps)):9} {max(ps):9} {sum(p > 150000 for p in ps):6}')

print('\n=== first-turn breakdown, median-start transcript per type (tokens apportioned by chars) ===')
for at, r in rows.items():
    r2 = [v for v in r if v[4]]
    if not r2:
        continue
    r2.sort(key=lambda v: v[0]); first, peak, turns, f, shape = r2[len(r2) // 2]
    bl = blocks_of(shape); tc = sum(b[2] for b in bl) or 1
    print(f'\n## {at}  first={first} peak={peak} turns={turns}  ({os.path.basename(f)})  chars/token={tc/first:.2f}')
    for kind, label, c in sorted(bl, key=lambda b: -b[2])[:12]:
        print(f'  {int(first * c / tc):7}  {kind:9} {label}')
