import json, sys, os, re, glob
pats = sys.argv[2:]; root = sys.argv[1]
W = re.compile(r"open\([^)]*['\"][wa]|write_text|Set-Content|Out-File|Add-Content|>>? *[\"']?[\w./-]|\bcp |\bmv |Copy-Item|Move-Item|sed -i")
for f in glob.glob(root + '/**/*.jsonl', recursive=True):
    try: txt = open(f, encoding='utf-8', errors='replace')
    except Exception: continue
    for line in txt:
        if not any(p in line for p in pats): continue
        try: o = json.loads(line)
        except Exception: continue
        c = (o.get('message') or {}).get('content')
        if not isinstance(c, list): continue
        for b in c:
            if b.get('type') != 'tool_use': continue
            n = b.get('name'); inp = b.get('input') or {}
            if n in ('Read','Grep','Glob','SubagentHandback','Agent','SendMessage'): continue
            s = json.dumps(inp)
            hit = [p for p in pats if p in s]
            if not hit: continue
            if n in ('Write','Edit'):
                fp = inp.get('file_path','')
                if not any(p in fp for p in pats): continue
                print(o.get('timestamp'), n, fp[-70:]); continue
            cmd = inp.get('command','')
            for p in hit:
                for m in re.finditer(re.escape(p), cmd):
                    seg = cmd[max(0,m.start()-160):m.end()+60]
                    if W.search(seg): print(o.get('timestamp'), n, p, '|', seg.replace('\n','\\n')[:260]); break
