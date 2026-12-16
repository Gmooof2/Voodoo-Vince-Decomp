"""8.2 T1.c6 containment proof (C0495 form): each absorbed entry's body is contained in the one live cookbook entry
that holds its `## gen7/<id>: ` section. Tokens `cookbook/gen7/C<nnnn>` are normalised to `C<nnnn>` in both texts.
Source body: cookbook/gen7/<id>.md (after the demote) or cookbook/<id>.md (before), lines 4 on.
Usage: PY tidy_8.2_trim_proof.py [--root DIR] <id>...   (DIR holds cookbook/; default: the repo root)
Prints one line per miss and `misses: <n> of <m>`; exit 1 when any miss."""
import os, re, sys, glob

args = sys.argv[1:]
root = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
if args[:1] == ["--root"]:
    root, args = args[1], args[2:]
if not args:
    sys.exit("usage: tidy_8.2_trim_proof.py [--root DIR] <id>...")

def rd(p):
    with open(p, encoding="utf-8", newline="") as f: return f.read()
norm = lambda t: re.sub(r"cookbook/gen7/(C\d{4})", r"\1", t)

live = {p: norm(rd(p)) for p in glob.glob(os.path.join(root, "cookbook", "C[0-9][0-9][0-9][0-9].md"))}
miss = 0
for i in args:
    src = os.path.join(root, "cookbook", "gen7", i + ".md")
    if not os.path.exists(src): src = os.path.join(root, "cookbook", i + ".md")
    body = norm("\n".join(rd(src).split("\n")[3:]))
    holders = [p for p, t in live.items() if "\n## gen7/%s: " % i in t]
    if len(holders) != 1:
        miss += 1; print("MISS %s: %d entries hold its section" % (i, len(holders))); continue
    if body not in live[holders[0]]:
        miss += 1; print("MISS %s: body not contained in %s" % (i, os.path.basename(holders[0])))
print("misses: %d of %d" % (miss, len(args)))
sys.exit(1 if miss else 0)
