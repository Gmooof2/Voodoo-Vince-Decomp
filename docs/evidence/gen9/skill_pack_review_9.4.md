# Third-party skill pack review (9.4, 2026-12-20)

Source: github.com/lemiur/Game-Decompilation-Skill-For-Claude @104a9bf (2026-11-21), read as data (D132) by
pa-thinker [effort deep]. Developer: "go as recommended"; routed to the Gen 10 inbox (one line, 20d9c9889).

Verdict: PA3 is equal or stricter on orchestration, naming, anti-invention and evidence (D78, D108, D117, D145). The
pack's levers target 32-bit MSVC with VC6 and VC8 as the named builds, nothing for cl 13.10, so every codegen claim is
a lead until it is reproduced on our rows. The pack is ahead on four points: the translation unit as the unit of
reproduction; a blind-spot checklist for the gate; byte-risk tiers for readability edits; not counting lever-carrying
functions as matched (covered here by A9).

Adopt (readability): byte-risk tiers (free / checked after recompile / evidence only), and never mix formatting with
code changes in one commit; a fake-lever-to-likely-source table as 10.7 leads (D116, D117); a red-relink tool naming
the symbol behind a changed section; advisory one-definition lint rows; a quirk comment needs a compiled simpler form
that failed; generic linter fixes are read-only leads.

Probe (matching): function order and presence in the unit as a lever (C0220; nothing counted from a scratch build,
D123, D127); a call-set and branch-count check before a wall is called register choice (M41); the EH unwind map as
local-object evidence; PDB-declared accessors with no body (developer ruling under D117). c2scope
(github.com/NoahBPeterson/c2scope): compare our c2.dll sha256 with its 13.10 pin only.

Not adopted: banking exacts from disposable experiments (D123); invented names "if recorded" and descriptive banners
(D78, D108, D145); id Software style defaults; binary-order rule R15 (C0220); the declaration-order lever (C0548);
the permute skill (C0666); its orchestration (PA3).

Partner check: the suspicion that the gate never checks per-function bytes is false; gate.py:853-870 compares each
matched function's object bytes against the retail XBE.
