# 9.3 T8 second pass: outcomes of the freed rows

Source: docs/evidence/gen9/second_pass_9.3.md `## Freed rows` (102); screen and trials 9.3 T8.c3 (handed off),
finished T8.c4. Built by a T8.c4 scratch script that checks every freed row lands in exactly one bucket.

## Counts

- looked at 102 = deferred-to-c2 16 + screened out 80 + tried 6.
- tried 6: matched 1 of 6; bucketed 5 of 6 with a best line from a real run.
- matched of looked at: 1 of 102.

## Rows

One line per row: VA symbol | outcome.

- 0x00011DEC ?clear@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P6APAVSwampScript@@PAVSwampSceneNode@@@ZU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P6APAVSwampScript@@PAVSwampSceneNode@@@Z@std@@@2@$0A@@std@@@std@@QAEXXZ | screened out: callee/vtable pin still site-corr (pin_rows i10)
- 0x00017FF8 ??0OnionTrapRegionMain@@QAE@PAVSwampSceneNode@@@Z | screened out: callee/vtable pin still site-corr (pin_rows i10)
- 0x00019905 ??_EOnionMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x000223AC ??_ECutsceneRegionMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x00022898 ??0OuthouseDoorRegionMain@@QAE@PAVSwampSceneNode@@@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x00025012 ??_EAssDoorRegionMain@@UAEPAXI@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x00028CCB ??0HannahStartBattleRegionMain@@QAE@PAVSwampSceneNode@@@Z | screened out: callee/vtable pin still site-corr (pin_rows i10)
- 0x0002D8E6 ??_EDockSubMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x0002D967 ??_ECrawdadTrapMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x0002D9BC ??0TheBogWallowRegionMain@@QAE@PAVSwampSceneNode@@@Z | screened out: callee/vtable pin still site-corr (pin_rows i10)
- 0x00030F6F ??_G_Node@?$_Tree_nod@V?$_Tmap_traits@IV?$vector@V?$ResourceHandle@VSoundResource@@@@V?$allocator@V?$ResourceHandle@VSoundResource@@@@@std@@@std@@U?$less@I@2@V?$allocator@U?$pair@$$CBIV?$vector@V?$ResourceHandle@VSoundResource@@@@V?$allocator@V?$ResourceHandle@VSoundResource@@@@@std@@@std@@@std@@@2@$0A@@std@@@std@@QAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x0003737A ?Read@BeepFile@@QAE_NPAXI@Z | screened out: K39 does not touch the blocker (C0520 wall, const-float codegen, weak lead)
- 0x00037459 ??_EFileHandler@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x000374B7 ??_EMemoryFileHandler@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x000374D3 ??_EStandardFileHandler@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x000374EF ??_EZipFileHandler@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x0003750B ??_EAsyncFileHandler@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x0003DA72 ??_EBasicWallSwitchMain@@UAEPAXI@Z | screened out: cut-name/extent wall (re-cut only)
- 0x0003DEB9 ??_EPitFrogMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x0003FD45 ?Message@ScareHouseDoor@@UAEXPAVSwampScript@@HPAX@Z | screened out: K39 does not touch the blocker (C0520 wall, const-float codegen, weak lead)
- 0x00041790 ??0ScareHouseMonsterMain@@QAE@PAVSwampSceneNode@@@Z | screened out: data/code reloc targets still unpinned
- 0x0004271B ??_EVinceCarRide@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x00043095 ??0EvilVinceMirrorBrokenMain@@QAE@PAVSwampSceneNode@@@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x00043F41 ??0HouseOMirrorsRegionMain@@QAE@PAVSwampSceneNode@@@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x0004D2FE ?AnimationTrigger@KosmoBotMidriffMain@@UAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@MMI@Z | screened out: two-term x-z dot before rsqrtss; D165 covers the 3-term Vector3 helper only
- 0x0004FE2D ??0LandORidesLightsMain@@QAE@PAVSwampSceneNode@@@Z | screened out: callee/vtable pin still site-corr (pin_rows i10)
- 0x0005011F ??_EAllSeeingEyeMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x00051E95 ??_EKosmoJustDessertsCutscene@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x00054873 ??0KJDFinalCamera@@QAE@PAVSwampSceneNode@@@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x000576D3 ??_EGameCam@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x00059192 ??_EZombieBakerMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x000618F1 ?Save@BarMain@@UAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ | screened out: cut-name/extent wall (re-cut only)
- 0x00061953 ??0GateHarpMain@@QAE@PAVSwampSceneNode@@@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x000649D0 ??_ERodeoRatMain@@UAEPAXI@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x00066B4C ??_EBlenderWeaponMain@@UAEPAXI@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x00066D5B ?FrameTick@RockChunkMain@@UAEXXZ | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x0006A74F ??_ECrawdadJimmyMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x0006C1F2 ??_EBellMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x0006C681 ??_EFloorHoleMain@@UAEPAXI@Z | screened out: cut-name/extent wall (re-cut only)
- 0x0006E8D0 ??$_Uninitialized_copy@PAUKey@FFlyCtrlData@@PAU12@V?$allocator@UKey@FFlyCtrlData@@@std@@@std@@YAPAUKey@FFlyCtrlData@@PAU12@00AAV?$allocator@UKey@FFlyCtrlData@@@0@@Z | screened out: cut-name/extent wall (re-cut only)
- 0x000716AB ??_EDialogueRegionMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x000720CF ??0VincePlayHorn@@QAE@PAVSwampSceneNode@@@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x00074389 ??_ESkeletonJazzGuyMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x00075945 ?Message@TrainingFrogMain@@UAEXPAVSwampScript@@HPAX@Z | tried -> cut extent (objdiff 25.0, bytes match; cut spans 4 jmp stubs; T8.c4 0e8950589)
- 0x00075DDF ??0TrainingFrogMain@@QAE@PAVSwampSceneNode@@@Z | screened out: data/code reloc targets still unpinned
- 0x000773A4 ??0KosmoEnter@@QAE@PAVSwampSceneNode@@@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x0007823D ??_GVinceInBlender@@UAEPAXI@Z | screened out: cut-name/extent wall (re-cut only)
- 0x0007A228 ?FrameTick@GingerDeadManMain@@EAEXXZ | tried -> stack layout (98.07971, extent 0x16E vs 0x16F; T8.c4 0e8950589)
- 0x0007FAE6 ??_EGasPumpMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x0008459D ??0VinceClockPlatform@@QAE@PAVSwampSceneNode@@@Z | screened out: K39 does not touch the blocker (C0520 wall, const-float codegen, weak lead)
- 0x000857EE ??_EClockFigureDayMain@@UAEPAXI@Z | screened out: cut-name/extent wall (re-cut only)
- 0x00086091 ??0VinceThrowApple@@QAE@PAVSwampSceneNode@@@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x00086624 ??0VinceKickedByHorse@@QAE@PAVSwampSceneNode@@@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x0008B485 ??0SwitchMuseumMain@@QAE@PAVSwampSceneNode@@@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x0008FEDF ??_EBeret@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x00091464 ?Init@DollGivesMissionCutscene@@MAEXXZ | screened out: data/code reloc targets still unpinned
- 0x000923EB ?creationFunc@DollThanksVinceCutscene@@CAPAVSwampScript@@PAVSwampSceneNode@@@Z | screened out: data/code reloc targets still unpinned
- 0x0009DB91 ?IsVinceInTheWay@LiftMain@@AAE_NXZ | screened out: two-term x-z dot before rsqrtss; D165 covers the 3-term Vector3 helper only
- 0x0009DFC9 ?FrameTick@FlamePipesMain@@UAEXXZ | screened out: K38 rows retried in 9.3 T4 or second asm text
- 0x0009E321 ?FrameTick@FlameWallMain@@UAEXXZ | screened out: K38 rows retried in 9.3 T4 or second asm text
- 0x0009F87B ??0BoxGateHintRegionMain@@QAE@PAVSwampSceneNode@@@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x000A27B2 ??_EVinceLaundryCar@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x000A3179 ?Message@VinceLaundryCar@@UAEXPAVSwampScript@@HPAX@Z | screened out: callee/vtable pin still site-corr (pin_rows i10)
- 0x000A4B4E ?AnimationFinished@PropellerMain@@UAEXXZ | screened out: K39 does not touch the blocker (C0520 wall, const-float codegen, weak lead)
- 0x000AA6F2 ??_EAreaLoadRegionMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x000AADCA ?Message@ThrottleUpAirplaneMain@@UAEXPAVSwampScript@@HPAX@Z | screened out: callee/vtable pin still site-corr (pin_rows i10)
- 0x000AE936 ?CalcBounds@GatorNode@@QBEXI@Z | tried -> x87 order (97.434555, extent 0x20C vs 0x210; T8.c4 0e8950589)
- 0x000C28FB ?ChunkRenderSetup@ZoneNode@@IBEXAAUFloodChunk@@ABV?$ResourceHandle@VMaterialResource@@@@AAIPBU_D3DVERTEXATTRIBUTEFORMAT@@@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x000C54D0 ?Swamp_LoadWorld@@YAPAVBeepTDF@@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$Ptr@VBundleWrapper@@@@1@Z | handed back by c2, screened out: sweep 'better' only re-scored the stale best line; codegen blocker unchanged
- 0x000C8A77 ??_EFireFlyNode@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x000C8A93 ??_EFireFlyNodeClone@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x000CB46B ??_ESwampCamera@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x000CB7AC ?ConsiderLight@PotentialLights@@QAEXPBVLightNode@@@Z | tried -> x87/stack layout (D165 helper 64.98: inlined asm member spills d; draft best 76.65 kept; T8.c4 26d77fd17)
- 0x000CBF57 ?GenerateShadowBuffer@LightNode@@QBE?AV?$ResourceHandle@VTextureResource@@@@PBUVector3@@M@Z | screened out: K38 rows retried in 9.3 T4 or second asm text
- 0x000DE0F6 ?GetPlaneEquation@@YA?AUVector4@@ABUVector3@@00@Z | screened out: K39 does not touch the blocker (C0520 wall, const-float codegen, weak lead)
- 0x000DE394 ?IsVisible@Frustum@@QBE_NABUAABox@@M@Z | tried -> matched (T8.c4 eac2d6842; gate 4273 passed, 0 failed of 4273)
- 0x000E8469 ??_ESkullUI@@UAEPAXI@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x000E8A5E ??_EBeadsUI@@UAEPAXI@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x000EC988 ??$_Uninitialized_fill_n@PAUProgressHint@LevelScript@@IU12@V?$allocator@UProgressHint@LevelScript@@@std@@@std@@YAXPAUProgressHint@LevelScript@@IABU12@AAV?$allocator@UProgressHint@LevelScript@@@0@@Z | screened out: callee/vtable pin still site-corr (pin_rows i10)
- 0x000F36DE ?InvalidateScript@MonsterMain@@UAEXXZ | screened out: cut-name/extent wall (re-cut only)
- 0x000F3905 ?CheckAttackDir@MonsterMain@@QAE?AW4AttackDirection@1@XZ | screened out: K38 rows retried in 9.3 T4 or second asm text
- 0x000F5974 ?creationFunc@VinceFallOfDoom@@CAPAVSwampScript@@PAVSwampSceneNode@@@Z | screened out: callee/vtable pin still site-corr (pin_rows i10)
- 0x000F82DF ?StartFallOfDoom@Vince@@QAEXABV?$ResourceHandle@VAnimationResource@@@@@Z | screened out: callee/vtable pin still site-corr (pin_rows i10)
- 0x000FFE20 ?WordWrapCallback@@YAMG@Z | screened out: K39 does not touch the blocker (C0520 wall, const-float codegen, weak lead)
- 0x0010489C ?construct@?$allocator@VLevelStats@@@std@@QAEXPAVLevelStats@@ABV3@@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x0010F88C ?AnimationFinished@BasicWallSwitchMain@@UAEXXZ | screened out: callee/vtable pin still site-corr (pin_rows i10)
- 0x0010FE2A ?FrameTick@BubbaGatorMain@@UAEXXZ | screened out: K38 rows retried in 9.3 T4 or second asm text
- 0x001113F7 ??_EBubbaGatorMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x001138D0 ?PopOverlay@MusicManager@@QAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z | handed back by c2, screened out: sweep 'better' only re-scored the stale best line; codegen blocker unchanged
- 0x00115A82 ??0WalkSounds@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x0012264A ??0VinceCutScene@@QAE@PAVSwampSceneNode@@@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x00128885 ??0VinceSwitch@@QAE@PAVSwampSceneNode@@@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x00129BBE ??_EVinceSwing@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x0012EC47 ??0TrolleyScreen@@QAE@XZ | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x0012EFDE ?push_back@?$vector@UMapInfo@TrolleyScreen@@V?$allocator@UMapInfo@TrolleyScreen@@@std@@@std@@QAEXABUMapInfo@TrolleyScreen@@@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x0012F261 ??_ETrolleyScreen@@UAEPAXI@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x00132414 ?FrameTick@RoachMain@@UAEXXZ | tried -> stack layout (99.95775, frame 0x24 vs 0x30; stop pack; T8.c4 0e8950589)
- 0x0013392E ?InitCurve@WhammyProjectileMain@@AAEXXZ | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x001348F8 ??_EBasketStopperMain@@UAEPAXI@Z | deferred-to-c2: settled by T8.c2 (b8d147661)
- 0x00136462 ??_EWalkWayIntactMain@@UAEPAXI@Z | screened out: ??_E/??_G maker ctor unmatched or only in another unit
- 0x00136655 ??0VinceWalkIn@@QAE@PAVSwampSceneNode@@@Z | screened out: P fired only on fold-alias pin lines for other classes
- 0x00136828 ?FrameTick@TrainingSignMain@@UAEXXZ | screened out: two-term x-z dot before rsqrtss; D165 covers the 3-term Vector3 helper only
