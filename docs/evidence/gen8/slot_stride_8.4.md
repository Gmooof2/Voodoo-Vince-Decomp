# Slot stride check (8.4 T2): six vector<LevelLoader::Slot> pins, 0x8C or 0xA4

Read-only (nothing in config/ or src/ changed). VAs, sizes, constants and counts only (D46).
Rules: D151 cl.6 (blind reading), C0178, C0517, D129 (fold-alias), R1365 (silent residue).
Blind reader: T2.b1 (brief phase-ends/phase-8.4/logs/T2.blind.md; notes logs/T2.b1.md, 77eb20bbb), briefed with VAs
and sizes only. Expert reading: va_dis `dis`/`sym` plus a scratch whole-XBE rel32 scan (deleted).

## Facts
- Proto: Slot and TrolleyScreen::MapInfo are both 0x8C; proto folds size (0x005157D1), capacity (0x005157FC) and
  _Buy (0x0051697D) of the two; _Xlen 0x0049D2ED folds 67 vector instances; Slot's _Tidy 0x00408DA3 and both
  _Destroy_range 0x00408D89, 0x00408D40 are single publics.
- Retail: Slot is 0xA4 (Slot _Buy 0x001030F8 imul 0xA4; _Destroy_range 0x00019ACF `add esi,0xa4`); MapInfo stays
  0x8C (its _Buy 0x0012DFEB, _Insert_n 0x0012E691).
- Retail has separate, unnamed Slot size and capacity bodies: 0x001005BE ([ecx+8], idiv 0xA4) and 0x00100618
  ([ecx+0xC], idiv 0xA4), 0x18 B each; callers in unnamed LevelLoader code 0x00105679.. and 0x0013B5F2, 0x0013B696.

## Per row (expert = blind reader on all six)
| VA | pinned as | stride | callers | verdict |
|---|---|---|---|---|
| 0x00019B32 | Slot _Tidy | none (calls 0x00019B18) | ??1LevelLoader 0x00019B5F +0x24 (proto 0x00408DD0 +0x24), 0x00105DEE (??0LevelLoader area / proto LoadGlobalData, medium) | Slot confirmed |
| 0x0012CDC8 | Slot size (and MapInfo alias :2711) | idiv 0x8C | 15 sites, all MapInfo/TrolleyScreen (_Insert_n 0x0012E691 x5, insert, push_back, AddLocation, Update x6), offset-equal to proto calls of 0x005157D1 | MapInfo: vector<TrolleyScreen::MapInfo>::size |
| 0x0012CDE0 | Slot capacity (and MapInfo alias :4989) | idiv 0x8C | 0x0012E691 +0x2B, push_back 0x0012EFDE +0x10 | MapInfo: vector<TrolleyScreen::MapInfo>::capacity |
| 0x00139A45 | Slot _Xlen (one of 67 fold aliases) | none (throws length_error) | 82 sites, many instances; Slot _Buy 0x0010311D among them | fold: no single instance; Slot is a true member (its _Buy calls it); alias stands under D129 |
| 0x00019B18 | Slot _Destroy_range (3 args) | none (calls 0x00019ACF) | Slot _Tidy 0x00019B41; Slot _Insert_n 0x00105679 x3 (proto 0x004F0075 same offsets) | Slot confirmed |
| 0x00019ACF | Slot _Destroy_range (_Nonscalar tag) | add 0xA4 | 0x00019B28 only; calls ??1Slot 0x00019565 (proto 0x004087D6) | Slot confirmed |

Differences between the readings: none in verdict. _Xlen: the reader says "cannot establish a single instance";
the expert adds that Slot's retail _Buy calls the body, so the Slot alias names a real member of the fold.

## Why the two rows are wrong
symbols_pin.txt holds both proto fold aliases at 0x0012CDC8 (:2711 MapInfo, :2712 Slot) and 0x0012CDE0 (:4989
MapInfo, :4990 Slot), D129's one line per public. The last line at a fold VA names the cut (C0008), so the cut and
src carry Slot. The fold split in retail when Slot grew (C0517): Slot's copies are 0x001005BE / 0x00100618.

## Silent residue (R1365)
- size/capacity: the gate matched them as Slot because our SignTrolley Slot is declared 0x8C (SignTrolley.cpp:1564-1567);
  a consistent wrong name, never caught by D123. Evidence for the fix: stride + all 17 callers, two readers.
- _Xlen: which of 67 aliases names the cut is arbitrary; any is true (the body is type-free); not checkable by the gate.
- Slot's declared size: Onion.cpp:1551 asserts 0x8C (proto); retail is 0xA4. No matched row depends on it today
  (_Tidy and ??1Slot carry no stride); a later Slot row drafted on it (_Buy 0x001030F8, size 0x001005BE) fails the gate,
  so this one is caught, not silent.
