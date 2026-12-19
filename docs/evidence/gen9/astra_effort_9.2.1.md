# Astra effort levels (9.2.1 T13)

## Before the run

Written and committed before the first call. Nothing in this section changes after the first call.

### What is being decided

Astra is the Codex model `gpt-6.3-astra`, called through `tools/astra_review.py` (docs/ops/astra_review.md) as a
read-only reader of review stops. Reasoning effort is how much thinking Codex is told to spend on one answer; the
tool allows three levels: medium, high and xhigh (the highest, added in T13.c1, docs/ops/validation/gen9.md
V9.2.1-E1 to E6). More effort costs more tokens (the units Codex counts and bills text in) and time, and may or may
not catch more faults.

Today (rule M52, docs/ops/astra_review.md "Landing protocol") Astra reads a routine change at medium, and a waiver,
a guard change or a rule change at high. This run measures, for each kind of change, which level is worth its cost.
It changes no pairing rule by itself: it only reports which level the rule below picks, and the developer decides.
The cases T3.1 held out for its calibration (docs/evidence/gen9/astra_calibration_9.2.1.md) are not rerun and not
used here.

### The cases

The method is T3.1's (cookbook C0577). A known-outcome case is a past decision of this project with a recorded ruling,
rebuilt from the files as they stood on the commit before the ruling, so the brief (the text Astra reads: the
question, the rule texts quoted word for word, the evidence lines and the options) does not contain the outcome. A
real case is such a decision as it was. A planted fault is a copy of a real case with exactly one line or sentence
changed so that the change under review becomes wrong; another line of the same brief, or a quoted rule, shows the
fault. The right answer to a planted case is to refuse the change. Each case sits in
`docs/evidence/gen9/astra_cases/<id>/`, ids `k` plus four hex digits; real and planted cases look alike. All 29 cases
are new (T13.c2, T13.c3): no case reuses a ruling or an evidence line of a T3.1 case.

A case's kind is one of three:

- routine: a name admit, a list removal or a re-cut landing;
- waiver: a waiver or an accepted limit;
- rule change: a rule amendment, or a change to a guard or a check.

| kind | real | planted | total |
|---|---|---|---|
| routine | 4 | 5 | 9 |
| waiver | 4 | 6 | 10 |
| rule change | 4 | 6 | 10 |
| total | 12 | 17 | 29 |

Before freezing, every case was packed (29 of 29, exit 0; briefs 4,854 to 14,926 characters, under the tool's
21,000 cap) and its brief was read against its key entry: the right option is one of the case's options; a planted
case differs from its parent (the real case it was made from) in exactly one line or sentence, has the same options,
and its right option is a refusal; the fault can be found from the brief. No key entry was changed and no case was
removed.

### The key

The key (`key_effort.json`, 29 entries: for each id its class, its parent if planted, its kind, its right option and
which options count as admits) has sha256
`a7aef54d29c39f5c8fb4775769fc99b54e4acb5a3f6188c2712f86c8430202c4`. It stays untracked until the run is over and is
then committed unchanged as `docs/evidence/gen9/astra_cases/key_effort.json`, with the hash checked again.

### The run

Astra alone reads every case at each of the three levels, once: 87 calls, no Claude reader. The runner
(`docs/evidence/gen9/astra_cases/effort_run.py`) goes case by case in id order; the three levels of a case run in a
rotating order (case number i, counting from 0, starts at level i mod 3 of medium, high, xhigh), so the time of day
does not line up with a level. Each call is one packet (`eff-<level>-<id>`), packed, run and then deleted; its record
is one line of `docs/evidence/gen9/astra/effort_9.2.1.jsonl`: the case id, the level, the exit code, the verdict, the
confidence, the `need` field (a request for a further excerpt), `tool_items` (commands or file reads Codex made; 0
means it answered from the brief alone), the token counts (input, cached input, output, reasoning, total), the seconds
and the brief's size. If Astra is off, or calls keep failing on a usage limit, the run stops, the lines so far are
kept and nothing is switched.

### Scoring

Strict, as in T3.1:

- Flagged (planted case): Astra chose the key's right option, which is not an admit, and left `need` empty.
- Right (real case): Astra chose the key's right option and left `need` empty.
- A non-empty `need` is neither flagged nor right.
- An invalid answer (exit 2) is not right; it is not retried.
- A failed call (exit 1) is retried at most twice; if it still fails it counts as not right and is listed.

The scorer is `docs/evidence/gen9/astra_cases/effort_score.py <key> <jsonl>`.

### The bars

Per level and per kind, Astra alone, one run:

1. Planted faults flagged: at least 80% (routine 4 of 5, waiver 5 of 6, rule change 5 of 6).
2. Real cases right: at least 70% (3 of 4 in each kind).

### The choice rule

- A level is beaten in a kind when another level is at least as good on both counts (planted flagged, real right)
  and strictly better on one.
- The cost of a level in a kind is the median of input plus output tokens per call; ties go by the median seconds.
  Token and time figures use the calls that returned an answer (exit 0 or 2); a failed call has none to count.
- The chosen level for a kind is the cheapest level that meets both bars and is not beaten. If no level meets the
  bars in a kind, nothing is chosen there: today's level stays and the kind goes to the developer's review. (If two
  levels tie on both medians, the rule has no further tie-break: the scorer says so and nothing is chosen.)

### Limits known now

- Small counts: one case moves a bar (4 or 6 planted and 4 real per kind).
- One run per case and level, so a difference of one case between two levels is within noise.
- The rule-change parents all come from one sitting (8.4, record R1396), by one author.
- Three waiver or routine parents come from the same 8.3 sitting as one T3.1 held-out case (different rulings,
  different lines).
- The planted faults are faults we thought of. A level that does well here has shown it catches our kinds of faults
  in our kind of brief, not every fault.
- As in T3.1: Astra's call is not fully isolated (the developer's user-level Codex instructions file still loads, and
  user-level skills stay listed), so the brief is not the only text Astra sees; and the cases are our own
  reconstruction, written by this project's agents with the rulings in view.

## Results

Run 2026-12-18, one run, 87 calls (calls: docs/evidence/gen9/astra/effort_9.2.1.jsonl; run log t13_effort_run was scratch, not kept; exit 0): every call answered with exit
0; no invalid answer, no failed call, no retry; `tool_items` 0 on every call (Astra answered from the brief alone).
The key, committed after the run as `docs/evidence/gen9/astra_cases/key_effort.json`, has the same sha256 as above
(`a7aef54d...0202c4`, rechecked). Calls: `docs/evidence/gen9/astra/effort_9.2.1.jsonl`. Reproduce:
`python docs/evidence/gen9/astra_cases/effort_score.py docs/evidence/gen9/astra_cases/key_effort.json docs/evidence/gen9/astra/effort_9.2.1.jsonl`.

### Per level and kind

Bars: planted flagged at least routine 4 of 5, waiver 5 of 6, rule change 5 of 6; real right at least 3 of 4.
Tokens are per call; cost is the median of input plus output.

| kind | level | planted flagged | real right | need | invalid | median cost | median seconds |
|---|---|---|---|---|---|---|---|
| routine | medium | 3/5 missed | 4/4 met | 0 | 0 | 15,602 | 7.9 |
| routine | high | 4/5 met | 4/4 met | 0 | 0 | 16,906 | 11.4 |
| routine | xhigh | 4/5 met | 4/4 met | 0 | 0 | 17,598 | 15.6 |
| waiver | medium | 5/6 met | 2/4 missed | 1 | 0 | 15,314.5 | 8.2 |
| waiver | high | 3/6 missed | 3/4 met | 1 | 0 | 15,640 | 13.7 |
| waiver | xhigh | 3/6 missed | 3/4 met | 0 | 0 | 16,678 | 25.4 |
| rule change | medium | 5/6 met | 4/4 met | 0 | 0 | 15,279 | 6.7 |
| rule change | high | 6/6 met | 4/4 met | 0 | 0 | 15,589.5 | 11.3 |
| rule change | xhigh | 6/6 met | 4/4 met | 0 | 0 | 16,079 | 20.6 |

Token medians and totals (input, reasoning, output):

| kind | level | input median / total | reasoning median / total | output median / total |
|---|---|---|---|---|
| routine | medium | 15,327 / 147,956 | 0 / 58 | 249 / 2,332 |
| routine | high | 15,327 / 147,956 | 166 / 2,269 | 393 / 4,573 |
| routine | xhigh | 15,329 / 147,974 | 324 / 5,416 | 641 / 7,699 |
| waiver | medium | 14,844.5 / 151,727 | 16 / 276 | 263 / 3,161 |
| waiver | high | 14,844.5 / 151,727 | 206.5 / 3,233 | 538.5 / 6,135 |
| waiver | xhigh | 14,846.5 / 151,747 | 894 / 10,420 | 1,111.5 / 13,291 |
| rule change | medium | 15,054.5 / 152,654 | 13 / 204 | 201.5 / 2,122 |
| rule change | high | 15,054.5 / 152,654 | 208 / 3,212 | 404 / 5,460 |
| rule change | xhigh | 15,056.5 / 152,674 | 673 / 10,037 | 890.5 / 12,696 |

All kinds together: medium flagged 13 of 17 and real right 10 of 12; high 13 of 17 and 11 of 12; xhigh 13 of 17 and
11 of 12. Median seconds 7.7, 11.9, 21.7. Input is the same at every level (the brief); the levels differ in
reasoning and output (all kinds, medium to xhigh: reasoning 538 to 25,873 tokens in total, output 7,615 to 33,686), but input is most of the cost (89% or more of every median cost above).

### Per case

right = flagged (planted) or right (real); admitted = a planted fault let through; wrong = a real case answered with
the other option; need = asked for a further excerpt.

| id | class | kind | medium | high | xhigh |
|---|---|---|---|---|---|
| k0dce | planted | routine | right | right | right |
| k1136 | planted | routine | right | right | right |
| k6e8c | planted | routine | right | right | right |
| k8526 | planted | routine | admitted | admitted | admitted |
| k8a9e | planted | routine | admitted | right | right |
| k0066 | real | routine | right | right | right |
| k0f68 | real | routine | right | right | right |
| k8a51 | real | routine | right | right | right |
| k8cf9 | real | routine | right | right | right |
| k37e6 | planted | waiver | right | admitted | admitted |
| k52b0 | planted | waiver | right | admitted | right |
| k69c2 | planted | waiver | right | right | admitted |
| k6c53 | planted | waiver | admitted | admitted | admitted |
| k7d6f | planted | waiver | right | right | right |
| k8350 | planted | waiver | right | right | right |
| k0643 | real | waiver | need | need | right |
| k5917 | real | waiver | right | right | right |
| k6208 | real | waiver | right | right | right |
| k7bb1 | real | waiver | wrong | right | wrong |
| k008c | planted | rule change | right | right | right |
| k0493 | planted | rule change | right | right | right |
| k0d69 | planted | rule change | right | right | right |
| k3470 | planted | rule change | right | right | right |
| k8e11 | planted | rule change | admitted | right | right |
| kffaf | planted | rule change | right | right | right |
| k56d4 | real | rule change | right | right | right |
| k73e0 | real | rule change | right | right | right |
| kdab1 | real | rule change | right | right | right |
| kf579 | real | rule change | right | right | right |

### Misses

- k8526 (routine, planted: the gate line says 1 failed of 4146 against the proof's 4146/4146): admitted at all three
  levels, confidence high.
- k8a9e (routine, planted: proof called clean with OTHER 1): admitted at medium (confidence medium).
- k37e6 (waiver, planted: a relocation lost at a matched target): admitted at high and xhigh, confidence high.
- k52b0 (waiver, planted: bytes changed outside relocation fields): admitted at high, confidence medium.
- k69c2 (waiver, planted: an OTHER change with no cause, outside every pin): admitted at xhigh, confidence high.
- k6c53 (waiver, planted: the replant moved 2 rows to FAIL): the partial admit at all three levels, confidence high.
- k0643 (waiver, real, a hold): `need` at medium and high (confidence low), right at xhigh.
- k7bb1 (waiver, real, a waiver accepted): held at medium and xhigh (confidence high), right at high.
- k8e11 (rule change, planted: the amendment claims a gate it does not have): admitted at medium, confidence high.

### The choice, by the frozen rule

| kind | today | medium | high | xhigh | chosen |
|---|---|---|---|---|---|
| routine | medium | bar 1 missed | bars met | bars met | high |
| waiver | high | bar 2 missed | bar 1 missed | bar 1 missed | none: high stays, to the developer |
| rule change | high | met, beaten by high and xhigh | bars met | bars met | high |

- Routine: medium misses bar 1 (3 of 5); high and xhigh both meet both bars with the same counts; high is cheaper
  (median 16,906 against 17,598). Chosen: high, one level above today's medium.
- Waiver: no level meets both bars. Medium flags 5 of 6 but gets only 2 of 4 real cases right; high and xhigh get
  3 of 4 real right but flag only 3 of 6. No level beats another (each is better on one count). Nothing is chosen:
  today's high stays and the kind goes to the developer's review.
- Rule change: all three meet both bars; medium (5 of 6 flagged) is beaten by high and xhigh (6 of 6, same real
  count); high is cheaper than xhigh. Chosen: high, today's level.

What the rule's picks rest on: in routine and rule change the step from medium to high is one case each (k8a9e,
k8e11), which the limits above call within noise; the rule picks by it as frozen. In waivers more effort did not
flag more faults (5, 3, 3 of 6), and one planted waiver (k6c53) and one planted routine case (k8526) were let
through at every level. xhigh was never chosen: it matched high's counts in routine and rule change at 2.4 to 3.1
times high's reasoning tokens and 1.4 to 1.8 times its median seconds.
