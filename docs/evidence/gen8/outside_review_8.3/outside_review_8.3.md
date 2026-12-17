# Independent review request: 11 naming rulings for a matching decompilation

You are reviewing a set of proposed rulings before a human owner decides them. Please be skeptical: your value is in
finding what the proposers missed, not in agreeing. You have no repository access; everything you need is below.

## Background

- The project is a matching decompilation of an original Xbox game (x86, MSVC 7.1 / cl 13.10). C++ source is
  written so that compiling it gives exactly the retail executable's bytes, function by function.
- Oracle: the retail executable only. A function is "matched" when objdiff scores 100% against the function as cut
  ("delinked") out of retail, AND its bytes equal retail with zero unresolved relocations. A single gate checks this
  for every matched function (4,075 of about 7,940 today) and relinks the whole thing.
- Names: a 2003 prototype build ships with debug databases (PDBs) giving real names. The prototype is evidence for
  names, never for bytes. Retail and prototype code differ, so a name is moved from prototype to retail only by a
  rule: today mainly "site correspondence" (a retail call or reference site lines up with a prototype site that names
  its target), plus routes for vtables, folded functions etc., plus "hand pins" (a human-reviewed line with a
  written evidence note).
- Why names matter: an unmatched function whose relocation targets (callees, data) have no name cannot be matched,
  because the build cannot place the reference. A function is "held" until every name it needs exists. The census
  of these missing names (1,121 keys) produced the items below.
- "Freed" below means: on a scratch copy, adding the proposed names leaves the held function with no missing name.
  It is NOT a match; none of these functions has been attempted yet.
- A "pin" is a name fixed at a retail address. Pins enter through a "re-cut" (re-delinking retail with the new
  names), which has its own byte-level proof.
- A "waiver" is accepting something where the normal check does not apply. The project's rule for waivers: name
  what accepting records, and how a wrong accept would show. "Caught by" lines name the check that would catch a
  wrong ruling.
- "Blind reading": an independent agent re-derived the facts without seeing the proposers' conclusion.

## The items (recommendation in each; the owner decides)

K27, text and float constants by content (waiver W1). 348 missing names point at constant data (strings, floats)
in retail .rdata. The prototype PDB names such constants `??_C@...` (strings: the name embeds a CRC-32 of the
bytes) or `__real@<hex>` (floats: the hex is the value); across 6,607 prototype literal names no content has two
names. Proposal: name a retail constant by the one prototype literal whose bytes are equal, when four conditions
hold: (A) the bytes are not just a short look-alike read as data; (B) the content is not at two referenced retail
addresses; (C) the same bytes do not also exist unnamed in the prototype (the compiler emits `static const float`
unnamed, one sampled value had 51 unnamed copies); (D) the reference fixes the length. On 313 candidates: 310 pass
all four; each condition was shown to fail on real cases. 5 float keys with duplicates stay unnamed. Freed: 59
functions (strings only) or 62 (with floats). Caught by: a tool check that the name's content equals the bytes at
the pin; the gate's bytes when a referring function is matched. Nothing catches a retail-only `static const` that
the prototype never had (its bytes would still equal). The blind reader agreed on 6 of 6 string samples and
found the four holes A-D close; on floats, neighbouring data did not confirm (samples 4/0 and 0/0). Options: strings
only / strings and floats / build the tool and dry-run its planted controls before deciding / decline.
Recommended: strings only. Also adds a written rule "literal by content".

K28, file-scope statics named `_N` (waiver W2). Some missing names are statics the prototype PDB knows only as
non-public records (S_LDATA32 / S_LPROC32 with a plain name N). A scratch compile showed cl 13.10 emits a C++
file-scope static datum as undecorated `_N` regardless of type, and a C static function as `_N`; the record name as
written never clears the gate's byte check, `_N` does. 47 keys pass a screen: one record only, same module as the
referring function's prototype twin, record starts exactly at the target, access width fits. Excluded: 38 names
found at 2+ prototype addresses, 5 `$S<n>` init guards, 31 function-local statics and 15 C++ static functions (need
decoration the record cannot supply). Freed: 30 functions. 25 of the 47 rest on a single reference site. Not
established: how objdiff scores `_N` against the cut's placeholder label before a re-cut. Caught by: nothing at the
pin beyond the evidence-note check; at match time a wrong `_N` leaves the reference unresolved or bytes unequal.
Blind reader agreed on `_N` (19 of 19 sites agree on the prototype address). There is a prior precedent of one
such static pinned this way. Options: pin the 47 as hand lines at the re-cut / carry one through a re-cut first
(costs an extra re-cut, answers the objdiff question) / build a tool route / decline. Recommended: pin the 47.

K29, 5 references into a Direct3D render-state table. All 5 lie inside one known library table (record size 664).
What blocks them is 11 unverified label rows (from an Xbox SDK symbol database) inside that table in the symbol
list. Deleting those 11 resolves all 5 as table-plus-offset; 9 functions freed; no passing function fails; 3 matched
functions cite a removed label and still resolve on scratch. Not established: how the re-cut's objects and objdiff
treat the dropped labels. Caught by: the gate on the 3 matched functions; the re-cut proof. A label was removed the
same way once before. Recommended: delete the 11 with the re-cut.

K30, two classes with no evidence (89 keys). The only evidence for one class (bytes equal to one prototype function
after masking) names 1 of 71 targets; the other has no prototype target at all. Recommended: no ruling.

K31, 261 vtables refused because sibling classes share the storing code. Only 2 are needed by a held function and a
proposed distinction holds for neither; ruling would change a protected tool for 0 functions. Recommended: defer.

K32, route groups a re-run does not settle (callee body changed since the prototype, vtable identity checks, a
"static data with exactly one prototype caller" rule whose multi-caller form has no evidence prepared). Recommended:
no ruling; prepare multi-caller evidence for a later phase.

K33. (a) A relink rule for out-of-line copies of folded COMDAT functions: the 11 relink-refused keys turned out to
be five different mechanisms; the rule fits 2. Changing relink is a gate change. Recommended: no rule now.
(b) 22 game functions are excluded from the matching pool only because their mangled signature contains `@std@@`
(a library filter). Letting them in means declaring std types from the VC 7.1 headers; a wrong declaration mangles
differently and fails objdiff, so no false pass. Recommended: let them in, with a control that a game row and a
library row land on the right sides. (c) One 13-byte key under an earlier ruling: keep held.

K34, two virtual functions (ReadAsync, WriteAsync) whose retail bodies pop 12 bytes of arguments (as does the base
class at those slots) while the PDB names imply 16; callers push 3 arguments. Options: keep held / pin the PDB names
(refused by an existing callee-pop check, frees nothing) / declare a 3-argument form (no PDB name for it; the project
forbids invented structure). Recommended: keep held.

K35, 7 hand pins (waiver W3). 5 are vtable slot names (a function at the same slot of the class's retail table as
in the prototype's table, with inherited slots checked against the base class's retail table); 2 are by caller
correspondence (one, `_Buy`, is a prototype fold of two names, chosen by the caller's class). All 7 admitted on
scratch; 3 planted wrong lines refused. Two of them name the targets that left an earlier re-cut not fully clean.
No blind reading was run. Caught by: the slot checks for the 5; nothing for the 2 caller lines except the gate at
match time. Also retire 13 stale notes. Options: all 7 / hold `_Buy` / blind-read the 2 caller lines first / none.
Recommended: all 7.

K36, ActivatorMain (waiver W4). Hand-retag the constructor (no route can raise its evidence status because its one
corresponding caller is itself a pin row), then its vtable passes the vtable route, then reorder two alias labels
(two classes' deleting destructors fold into one body; the last listed name wins) so the right names label the cut.
The constructor's draft already scores objdiff 100 under this name. The blind reader found the same vtable from the
constructor's shape. Frees the 4 functions the target counts on. Recommended: all.

K37, 7 slot names that a check cannot compute yet (waiver W5, renewed and narrowed). Pinning two base-class tables
(one by the vtable route, one by a hand line resting on a weaker storer correspondence) lets 6 of 7 be checked; the
7th stays waived because its base slot is pure virtual, so there is nothing to compare. Blind reader found the same
tables. Recommended: pin both tables.

Matching target: 4,108 under the recommendations (4,075 today + 4 from K36 + half of K27's 59, as an estimate).

## What I want from you

For each item K27-K37:
1. Agree or disagree with the recommendation, in one line.
2. Any failure mode the proposers did not list, especially ways a wrong name could pass every check named in
   "Caught by" and end up in a matched function. Be concrete.
3. For the waivers (K27, K28, K35, K36, K37): is the stated "how a wrong accept shows" true? If a wrong accept could
   stay invisible, say how.
4. Anything you would require before saying yes (a specific control, a sample, a dry run).

Then, overall: the two or three items you would scrutinise most, and why. Keep it under about 800 words. Say
"unsure" rather than guess.
