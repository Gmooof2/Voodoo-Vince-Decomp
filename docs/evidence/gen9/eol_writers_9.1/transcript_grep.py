import json, sys, glob, os
pat = sys.argv[1]; files = sys.argv[2:]
for f in files:
    for line in open(f, encoding='utf-8', errors='replace'):
        if pat not in line: continue
        try: o = json.loads(line)
        except Exception: continue
        m = o.get('message') or {}
        c = m.get('content')
        if not isinstance(c, list): continue
        for b in c:
            if b.get('type') == 'tool_use':
                s = json.dumps(b.get('input'))
                if pat in s:
                    print(os.path.basename(f)[:20], o.get('timestamp'), b.get('name'), s[:300])
