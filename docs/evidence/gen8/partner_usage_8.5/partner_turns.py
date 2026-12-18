"""Classify the partner's (pa-claude) API requests by what triggered the turn. usage: partner_turns.py <projects_dir> <since>"""
import json, glob, os, re, sys, datetime, collections
root, since = sys.argv[1], datetime.datetime.fromisoformat(sys.argv[2]).timestamp()
CATS = [('keep-warm "."', r'^\.\s*$'), ('filing turn', r'^‹pa› file:'), ('journal seed (fresh start)', r'^JOURNAL SEED'),
 ('review stop', r'stopped for your review|‹pa› T\d+ (needs|stopped)|REVIEW\.md'), ('question/block stop', r'‹pa› .*(question|blocked|block)'),
 ('picker answer', r'^Answer:'), ('plan decision', r'^Plan decision:'), ('tool reply (applied/refused/released)', r'^(applied|refused|queued|released|steered):'),
 ('agent hand-back/notice', r'Hand-back from|<task-notification>|\[Subagent hand-back\]|agent-message'),
 ('plan-end/close/plan-needed', r'‹pa› .*(every task is done|plan is needed|phase .* closed|close)'), ('other mod notice', r'^‹pa›'), ('developer message', r'.')]
def cat(t):
    t = re.sub(r'^.*?(The coordinator sent a message while you were working:|Another Claude session sent a message while you were working:)\s*', '', t, flags=re.S).strip()
    t2 = re.sub(r'^(‹pa› (the queue is held|running now|to-do|the feed)[^\n]*\n(.*?\n)*?\n)+', '', t + '\n', flags=0).strip() or t
    for name, rx in CATS:
        if re.search(rx, t2 if name != 'agent hand-back/notice' else t, re.S): return name
reqs = collections.Counter(); turns = collections.Counter(); ctx = collections.defaultdict(int); n_files = 0
for f in glob.glob(os.path.join(root, '*', 'subagents', 'agent-*.jsonl')):
    if os.path.getmtime(f) < since or 'pa-claude' not in open(f[:-6] + '.meta.json', encoding='utf-8').read(): continue
    n_files += 1; cur = 'journal seed (fresh start)'; seen = set()
    for l in open(f, encoding='utf-8'):
        try: o = json.loads(l)
        except Exception: continue
        txt = None
        if o.get('type') == 'attachment' and o['attachment'].get('type') == 'queued_command': txt = o['attachment'].get('prompt')
        elif o.get('type') == 'user':
            c = o['message'].get('content')
            if isinstance(c, str): txt = c
            elif c and isinstance(c, list) and c[0].get('type') == 'text' and not o.get('isMeta'): txt = c[0]['text']
        if isinstance(txt, str) and txt.strip() and not txt.startswith('<system-reminder>') and not txt.startswith('Base directory') and not txt.startswith('<command-'):
            cur = cat(txt); turns[cur] += 1
        if o.get('type') == 'assistant':
            m = o.get('message') or {}; u = m.get('usage')
            if u and m.get('id') and m['id'] not in seen:
                seen.add(m['id']); reqs[cur] += 1
                ctx[cur] += u.get('input_tokens', 0) + u.get('cache_read_input_tokens', 0) + u.get('cache_creation_input_tokens', 0)
T = sum(reqs.values()); C = sum(ctx.values())
print(f'partner transcripts: {n_files}; requests: {T}; context tokens processed: {C/1e6:.1f}M (since {sys.argv[2]})')
print(f'{"trigger":40}{"turns":>7}{"requests":>9}{"req/turn":>9}{"share of ctx":>13}')
for k, v in reqs.most_common():
    print(f'{k:40}{turns[k]:7}{v:9}{v/max(turns[k],1):9.1f}{ctx[k]/C:13.0%}')
