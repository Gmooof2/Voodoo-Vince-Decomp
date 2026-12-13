# 7.4 T9.c2: slot-0 fold-alias pins of V7.4-S8's 28 fold targets and the 7.3 T19 fold items, planted in a clone
Script: `folds.py` (this folder), run in a scratch clone after `build.py --out .run/7.4/build`; the route is the CLI
`tools/pin_rows.py --build .run/7.4/build`, one subprocess per plant (each plant alone), then all admitted together.
Plant row: `0x<VA8> func <size> ??_G<C>@@UAEPAXI@Z proto-pdb-public+fold-alias+callee-bytes disasm-verified`.
Sources: validation.md:4779 (V7.4-S8 fold list), :4784 (V7.4-S9). Names, VAs and counts only (D46).

## Counts
- (class, fold VA) pairs 60: S8 57 (28 targets), S9 3 (KosmoEnter, MuseumUpperDeckRegionMain at 0x000223AC, BubbaTrapRegionMain).
- already-pinned (D152; the class's ??_G row is in symbols_pin.txt at the VA) 10; no-proto-public (D78) 0; plants 50.
- plants 50: admitted 50, refused 0 (no refusal reasons). All 50 planted together: pin_rows rc 0, 8508 rows, 8508 pass, 0 new fails.
- baseline (clone, unplanted): rc 0, 8458 rows, 8458 pass.
- Every class has both ??_G and ??_E publics; the ??_G was planted (??_E not planted).
- Slot-0 cross-check (not part of the route, which never reads ??_7): for all 60 pairs, the retail dword at slot 0 of
  the class's own ??_7 row equals the fold VA (60 slot0-ok, 0 differs, 0 with no ??_7 row).
- Size: 40 plants took the size of the existing func row at the VA; 10 VAs have no row in symbols_pin.txt or
  symbols.txt (0x0003E9CA, 0x00057FFA, 0x0007823D, 0x000841A6, 0x000F51F5, 0x00107FBF, 0x001212EE, 0x001228D0,
  0x0012A10D, 0x001337F7): size = the prototype proc length of the ??_G (the route checks size against it).
- Rows freed (S8's columns: rows whose only open need is the fold pin): 20 of 20 named freed (S8 17, S9 3), every
  freed row's class admitted or already pinned. Pin-row level only; relink was not run (C0297: one ??_G per fold VA
  relinks; the 14 + 2 classes at 0x00025012 still meet relink's overlap rule).

## Five S8 no-VA / slot-0 targets (slot 0 from the class's ??_7 row in symbols_pin.txt)
- RoachMain: ??_7 0x001F9018, slot 0 -> 0x001337F7, no names there; ??_GRoachMain planted: admitted.
- CrawdadJimmyMain: ??_7 0x001C8648, slot 0 -> 0x0006A74F: ??_E/??_G CrawdadJimmyMain, LanternMain (already pinned).
- MoleTombMain: ??_7 0x001D82E8, slot 0 -> 0x0005F9A5: ??_E/??_G CryptBlockMain, MoleGateMain, MoleTombMain (already
  pinned; the same VA is BellRingerMain's S8 fold target).
- LanternMain: ??_7 0x001DA8D8, slot 0 -> 0x0006A74F (as CrawdadJimmyMain; already pinned).
- Beret: ??_7 0x001DBB88, slot 0 -> 0x0008FEDF: ??_E/??_G Beret, Critter (already pinned).
- So 4 of the 5 need no fold pin: their S8 blocked rows (0x0006A74F, 0x0005F92A, 0x0006A615, 0x0008FEDF) are blocked
  by something other than a missing slot-0 pin.

## Control (wrong name)
- ??_GAppleMain@@UAEPAXI@Z (AppleMain's fold is 0x0003C6C8) planted at 0x00025012: refused,
  `fold-other-name-not-alias`, `route-fold:callee-name-rule`; 24 other rows newly fail while it is planted.

## Hand-pin needs
- None: no plant was refused, so no pin_hand.txt line or compiler_pin.md bullet is needed. All 50 are route-checked
  (callee bytes, alias set) as `disasm-verified` fold-alias rows.

## Targets (S8 blocked and freed rows; S9 last three)
- 0x00025012 [14 classes]: blocks 14 (0x00027F76 0x000281E1 0x0004300B 0x000707B9 0x00071CE0 0x00071F19 0x000720CF 0x00072A10 0x00086624 0x0008AAE0 0x0008B14A 0x0009D8D9 0x00128885 0x00136655); freed 4 (0x000281E1 0x000720CF 0x0008AAE0 0x0008B14A)
- 0x0003C6C8 [7 classes]: blocks 7 (0x0003DF74 0x0005C23D 0x000713BF 0x0007151A 0x000718D9 0x00085F61 0x0010F0F8); freed 3 (0x0003DF74 0x00085F61 0x0010F0F8)
- 0x000E2D89 [8 classes]: blocks 8 (0x000412BC 0x0004A6A3 0x0004FE45 0x0007F8C3 0x00084624 0x00086091 0x0012264A 0x00136907); freed 2 (0x000412BC 0x00136907)
- 0x00073BE0 [3 classes]: blocks 3 (0x00058A18 0x00061AE6 0x00061BE3); freed 1 (0x00061AE6)
- 0x0006C681 [2 classes]: blocks 2 (0x00061953 0x0008B485); freed 1 (0x00061953)
- 0x000223AC [1 class]: blocks 1 (0x00043720); freed 1 (0x00043720)
- 0x000406B0 [1 class]: blocks 1 (0x000615D3); freed 1 (0x000615D3)
- 0x00057FFA [1 class]: blocks 1 (0x00057F9A); freed 1 (0x00057F9A)
- 0x0005F9A5 [1 class]: blocks 1 (0x0006C088); freed 1 (0x0006C088)
- 0x000F51F5 [1 class]: blocks 1 (0x000F5020); freed 1 (0x000F5020)
- 0x000F89C0 [1 class]: blocks 1 (0x0008459D); freed 1 (0x0008459D)
- 0x000244CE [1 class]: blocks 1 (0x0007021B); freed 0 (-)
- 0x00025128 [1 class]: blocks 1 (0x0013C326); freed 0 (-)
- 0x0003E9CA [1 class]: blocks 1 (0x0003E917); freed 0 (-)
- 0x000576D3 [1 class]: blocks 1 (0x000753BD); freed 0 (-)
- 0x0007823D [1 class]: blocks 1 (0x00077FD9); freed 0 (-)
- 0x0007C238 [1 class]: blocks 1 (0x0008BABE); freed 0 (-)
- 0x000841A6 [1 class]: blocks 1 (0x00083F7A); freed 0 (-)
- 0x000F4F4E [1 class]: blocks 1 (0x000F4E73); freed 0 (-)
- 0x00107FBF [1 class]: blocks 1 (0x0009C3EC); freed 0 (-)
- 0x001212EE [1 class]: blocks 1 (0x0005FEED); freed 0 (-)
- 0x001228D0 [1 class]: blocks 1 (0x000585CA); freed 0 (-)
- 0x0012A10D [1 class]: blocks 1 (0x00129E56); freed 0 (-)
- 0x001337F7 [1 class]: blocks 1 (0x001333B2); freed 0 (-)
- 0x0006A74F [1 class]: blocks 1 (0x0006A74F); freed 0 (-)
- 0x0005F9A5 [1 class]: blocks 1 (0x0005F92A); freed 0 (-)
- 0x0006A74F [1 class]: blocks 1 (0x0006A615); freed 0 (-)
- 0x0008FEDF [1 class]: blocks 1 (0x0008FEDF); freed 0 (-)
- 0x00025012 [1 class]: blocks 1 (0x000773A4); freed 1 (0x000773A4)
- 0x000223AC [1 class]: blocks 1 (0x0007548C); freed 1 (0x0007548C)
- 0x00025012 [1 class]: blocks 1 (0x0003E1A5); freed 1 (0x0003E1A5)

## Plants (one line per (class, fold VA); result; slot 0 of the class's own ??_7)
- 0x00025012 ??_GEvilVinceBeginRegionMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001D0C48
- 0x00025012 ??_GFlameWallMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001E70F8
- 0x00025012 ??_GGatesRegionMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DB668
- 0x00025012 ??_GPterybombMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001E2018
- 0x00025012 ??_GVinceInWindmill@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001CC298
- 0x00025012 ??_GVinceKickedByHorse@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001E11E0
- 0x00025012 ??_GVinceLeaveBurlesque@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DC598
- 0x00025012 ??_GVinceLeaveStore1@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DC2A0
- 0x00025012 ??_GVinceLeaveTheater@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DC1C8
- 0x00025012 ??_GVincePlayHorn@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DC398
- 0x00025012 ??_GVinceSwitch@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001F7808
- 0x00025012 ??_GVinceWalkIn@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001F9C48
- 0x00025012 ??_GVinceWindmillGibletsMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001CC340
- 0x00025012 ??_GWalkwayDebrisMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001E1E10
- 0x0003C6C8 ??_GAppleMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001E0FA8
- 0x0003C6C8 ??_GBowlingBallMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001CF768
- 0x0003C6C8 ??_GHeavyObjectMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001F0030
- 0x0003C6C8 ??_GMasqueradeMaskMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DBC10
- 0x0003C6C8 ??_GMoneyMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DBC80
- 0x0003C6C8 ??_GPopcornMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DC018
- 0x0003C6C8 ??_GSpringMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001D7510
- 0x000E2D89 ??_GClockPlatformMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001E0B20
- 0x000E2D89 ??_GClownMissileMain@@UAEPAXI@Z (S8): already-pinned (+??_E); slot 0 ok of ??_7 0x001D2660
- 0x000E2D89 ??_GRidesCannonMain@@UAEPAXI@Z (S8): already-pinned (+??_E); slot 0 ok of ??_7 0x001D3B50
- 0x000E2D89 ??_GSewingBulletMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001D0420
- 0x000E2D89 ??_GTrainingSignMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001F9CE0
- 0x000E2D89 ??_GVinceCutScene@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001F2CA0
- 0x000E2D89 ??_GVinceThrowApple@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001E1078
- 0x000E2D89 ??_GWrenchMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DF7A0
- 0x00073BE0 ??_GVinceGatekeeperJam@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001D8E48
- 0x00073BE0 ??_GVincePinHitMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001D8CF8
- 0x00073BE0 ??_GZombieCryptMain@@UAEPAXI@Z (S8): already-pinned (+??_E); slot 0 ok of ??_7 0x001D6798
- 0x0006C681 ??_GGateHarpMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001D8C78
- 0x0006C681 ??_GSwitchMuseumMain@@UAEPAXI@Z (S8): already-pinned (+??_E); slot 0 ok of ??_7 0x001E20D8
- 0x000223AC ??_GMirrorMonsterRegionMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001D0EB8
- 0x000406B0 ??_GBarMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001D8BF8
- 0x00057FFA ??_GCryptImpMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001D6578
- 0x0005F9A5 ??_GBellRingerMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DAC90
- 0x000F51F5 ??_GMonsterMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001EE380
- 0x000F89C0 ??_GVinceClockPlatform@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001E0AA0
- 0x000244CE ??_GBakeryRegionMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DB3B0
- 0x00025128 ??_GCreditsScroll@@UAEPAXI@Z (S8): already-pinned (+??_E); slot 0 ok of ??_7 0x001FAF84
- 0x0003E9CA ??_GTrapBubbaGatorMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001CFC80
- 0x000576D3 ??_GMuseumUpperDeckCam@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DD244
- 0x0007823D ??_GVinceInBlender@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001DDEC0
- 0x0007C238 ??_GTerradactylMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001E2220
- 0x000841A6 ??_GDigitalClockHud@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001E0858
- 0x000F4F4E ??_GMonsterGiblets@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001EE34C
- 0x00107FBF ??_GCrossBowMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001E6B00
- 0x001212EE ??_GGateMoleMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001D8800
- 0x001228D0 ??_GGbcmlMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001D6638
- 0x0012A10D ??_GVinceCarryLight@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001F7AA8
- 0x001337F7 ??_GRoachMain@@UAEPAXI@Z (S8): admitted; slot 0 ok of ??_7 0x001F9018
- 0x0006A74F ??_GCrawdadJimmyMain@@UAEPAXI@Z (S8): already-pinned (+??_E); slot 0 ok of ??_7 0x001C8648
- 0x0005F9A5 ??_GMoleTombMain@@UAEPAXI@Z (S8): already-pinned (+??_E); slot 0 ok of ??_7 0x001D82E8
- 0x0006A74F ??_GLanternMain@@UAEPAXI@Z (S8): already-pinned (+??_E); slot 0 ok of ??_7 0x001DA8D8
- 0x0008FEDF ??_GBeret@@UAEPAXI@Z (S8): already-pinned (+??_E); slot 0 ok of ??_7 0x001DBB88
- 0x00025012 ??_GKosmoEnter@@UAEPAXI@Z (S9): admitted; slot 0 ok of ??_7 0x001DDBB0
- 0x000223AC ??_GMuseumUpperDeckRegionMain@@UAEPAXI@Z (S9): admitted; slot 0 ok of ??_7 0x001DD2A8
- 0x00025012 ??_GBubbaTrapRegionMain@@UAEPAXI@Z (S9): already-pinned (+??_E); slot 0 ok of ??_7 0x001CF890

## 7.4 T16.c1 recount (`folds.py --tally`, S9 credit fixed)
- Fix: folds.py credited every S9 row freed automatically; S9 (validation.md:4784) has BubbaTrapRegionMain's row
  0x0003E1A5 "freed 0 alone" (it also needs ?LeavingRegion@BubbaTrapRegionMain 0x00023083, V7.4-K15). A T19 item now
  lists its other needs; its row counts only when each is a row in the pin file. `--tally` also credits a group's S8
  freed rows only when every class of the group is pinned (was: any one class).
- HEAD pins (before T16): items S8 pinned 9 / not 48, S9 pinned 1 / not 2; rows freed 0 of 20.
- After T16.c1's K18 rows (50 plants + the 4 at 0x00136462, t16_pins.md) and K15's six lines: S8 pinned 57, S9 pinned 3;
  rows freed 20 of 20. K18 alone frees 19 (0x0003E1A5 waits on K15's ?LeavingRegion line), as V7.4-R11.
- Pin level only; pin_rows --build: 8638 rows, 8638 pass (t16_pins.md). Relink not run (C0297).
