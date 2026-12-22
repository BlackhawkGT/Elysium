#ifndef MML2_GAME_GLOBALS_H
#define MML2_GAME_GLOBALS_H

#include "event_scene.h"
#include "founder_statue_work.h"
#include "scene_actors.h"
#include "entity_stats.h"
#include "barrell_motion.h"
#include "main_video.h"
#include "handler_tables.h"
#include "race_countdown.h"
#include "sub_screen_tables.h"
#include "collision_shape.h"
#include "models_props.h"
#include "effect_sprite.h"

#include "wojigairon_tables.h"
#include "sulphur_bottom_deck_effect_data.h"
#include "debris_chunk_collision.h"
#include "stage_spawner_data.h"
#include "sprite_row_style.h"
#include "scene_script.h"
#include "roll.h"
#include "hover_gustaff_placement.h"
#include "opening_crowd_placement.h"
#include "extending_beam_styles.h"
#include "shop_tables.h"
#include "saul_kada_model_row_spots.h"
#include "runtime_stage_records.h"
#include "callbacks.h"
#include "struct_copies.h"
#include "flutter_flames.h"
#include "weapon_records.h"
#include "indexed_entity_records.h"
#include "stage_46_event_data.h"
#include "scene_timeline_blocks.h"
#include "juunid_dispatch.h"
#include "flutter_fire.h"
#include "race_state.h"
#include "auto_nav.h"
#include "callbacks_entity.h"
#include "cell_area.h"
#include "player_struct.h"
#include "player_record.h"
#include "data_flutter_fire_data.h"
#include "packet_tags.h"
#include "collision_probe.h"
#include "collision_shape.h"
#include "entity_spawn.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "game_records.h"
#include "gameplay_state.h"
#include "hit_record.h"
#include "position_spot.h"
#include "runtime_effect_tables.h"
#include "spawners.h"
#include "camera.h"
#include "scalar_types.h"
#include "stage_1c_event_data.h"
#include "state_tables.h"
#include "townsperson_data.h"
#include "traveling_pulse_glow.h"
#include "stage_tables.h"
#include "walk_routes.h"
#include "area_signal.h"
#include "stage_palette_fades.h"

extern Effect g_effects[16];
extern uint32_t g_effectReleaseMask;
extern uint32_t g_smallEntityReleaseMask;
extern void *g_animatedQuadData;
extern SpriteKeyframe *g_animatedSpriteAnimations[10];
extern CollisionShape g_drillBonBombCollisionShape[2];
extern CollisionShape g_drillBonVariant3CollisionShape;
extern void *g_lensFlareData;
extern CollisionShape g_openingPart2PropsCollisionShape;
#define g_playerLookPitch (g_cameraState.lookPitch)
extern void *g_screenOverlayData;
extern CollisionShape g_spinningPlatformVariant1CollisionShape;
extern CollisionShape g_zimmermanDownedCollisionShape;
extern uint8_t g_backgroundBlue;
extern uint8_t g_backgroundGreen;
extern uint8_t g_backgroundRed;
extern uint16_t g_birdbotBlinkParts[];
extern SceneActorData *g_bluecherMotion;
extern SceneActorData *g_gatzAfterForbiddenIslandData;
extern MenuChoice g_busterPartsChoices[3];
extern SceneWord g_calincaRuinsEvent4ACameraScript[34];
extern EventStep g_calincaRuinsEvent4ATimeline[];
#ifndef g_controller0Type
#define g_controller0Type (*(uint16_t *)&g_controller0.type)
#endif
#define g_currentArea (g_saveGameplayState.current.location.bytes.area)
extern CollisionShape g_dataFlutterFireCollisionShape;
extern FaceAnimation g_dataFlutterScenesMotionScript[3];
extern EntityStats **g_entityStats;
extern EntityStats **g_entityVariantStats;
#define g_eventSceneCue (g_eventScene.cue)
#define g_eventSceneFlags (g_eventScene.flags)
#define g_eventSceneFrame (g_eventScene.actorTimeData.actor.actorTime)
extern int16_t g_fingeriiAttackZones[4][4];
extern SceneObjectFunc g_galgalfummiBubbleStates[];
extern FaceAnimation g_geetzHumanFormAfterGeetzBattleEyeAnimations[];
extern FaceAnimation g_geetzHumanFormAfterGeetzBattleMouthAnimations[];
extern ActorFunc g_glydeTochkaSteps[];
extern FaceAnimation g_glydeTrainScenesEyeAnimations[];
extern FaceAnimation g_glydeTrainScenesMouthAnimations[];
extern uint8_t g_glydesAirshipNinoRoofAnimations[8];
extern uint8_t g_horokkoModeSteps[];
extern uint8_t g_abandonedMineHorokkoModeSteps[];
#define g_messageRubyEnabled (g_saveGameplayState.current.messageRubyEnabled)
extern ActorFunc g_mimicSteps[];
extern ActorFunc g_abandonedMineMimicSteps[];
extern uint32_t g_modelReleaseMask;
extern Model g_models[64];
extern ActorFunc g_ninoGunCrewmanSteps[];
extern ActorFunc g_norieibiVariant1OutOfWaterSteps[];
extern OpeningCrowdStage03Placement *g_openingCrowdStage03Placements[];
extern Handler g_pigVariant1Actors[];
extern Player g_player;
#define g_playerAnimationFrozen (g_player.holdAnimation)
#define g_playerFlags (g_player.flags)
#define g_playerLife (g_player.life)
#define g_playerRotY (g_player.rotation.heading)
#define g_playerUpperBodyPosition (&g_player.partPositions[1].x)
extern CollisionShape g_pokteQuizTrioCollisionShape;
extern CollisionCylinder g_pokteQuizTrioExtraCollisionShape[1];
extern FaceAnimation g_rollNinoArrivalEyeAnimations[];
extern FaceAnimation g_rollNinoArrivalMouthAnimations[];
extern uint32_t g_saveIconImage[32];
extern uint16_t g_saveIconPalette[16];
extern ActorFunc g_servbotCommonWatchThenHopPhases[];
extern SpawnerByKind g_spawnerByKind;
extern SpawnerPool g_spawners;
extern SpinningPlatformAnchor g_spinningPlatformAnchors[];
extern uint8_t g_spinningPlatformVariant1Models[4];
extern EventSceneStepFunc g_stage1CEventSteps[];
#define g_stageEventState (g_stageEventEntityTable.event)
#define g_storyProgress (g_saveGameplayState.current.storyProgress)
extern FaceAnimation g_teiselKimotomaEyeAnimations[];
extern FaceAnimation g_teiselKimotomaMouthAnimations[];
extern SceneActorData *g_teiselMotionTrack;
extern FaceAnimation g_teiselOpeningPart2EyeAnimations[];
extern FaceAnimation g_teiselOpeningPart2MouthAnimations[];
extern ActorSceneFunc g_theMasterVariants[];
extern CollisionShape g_townspersonKitoCollisionShape;
extern CollisionShape g_townspersonNinoHangarCollisionShape;
extern CollisionCylinder g_townspersonNinoHangarExtraCollisionShapes[1];
extern CollisionShape g_townspersonTalkingCollisionShape;
extern CollisionCylinder g_townspersonTalkingExtraCollisionShapes[1];
extern CollisionShape g_townspersonYosyonkeCityCollisionShape;
extern FaceAnimation g_tronPokteVariant1EyeAnimations[];
extern FaceAnimation g_tronPokteVariant1MouthAnimations[];
extern FaceAnimation g_tronRunSceneFromAnimation1EyeAnimations[];
extern FaceAnimation g_tronRunSceneFromAnimation1MouthAnimations[];
extern FaceAnimation g_tronRunTalkingSceneFromAnimation0EyeAnimations[];
extern FaceAnimation g_tronRunTalkingSceneFromAnimation0MouthAnimations[];
extern uint32_t g_unitReleaseMask;
extern Unit g_units[64];
extern SceneObjectFunc g_wojigaironHomingOrbStates[];
extern EntitySpawn g_abandonedMineArea0StartEntities[2];
extern CollisionShape g_blitzkriegCollisionShape;
extern FaceCue g_bluecherSceneWalkAnimation15To16EyeCues[2];
extern FaceCue g_bluecherSceneWalkAnimation15To16MouthCues[2];
extern CollisionShape g_bolaTrainScenesCollisionShape;
extern CollisionShape g_calincaRuinsBarrierCollisionShape;
extern EntitySpawn g_calincaRuinsCArea6Entities[4];
extern CollisionShape g_dataFlutterScenesCollisionShape;
extern EntitySpawn g_defenseAreaAArea3Entities[3];
extern EntitySpawn g_defenseAreaAArea5Entities[3];
extern EntitySpawn g_defenseAreaBArea14Entities[4];
extern EntitySpawn g_defenseAreaBArea4Entities[4];
extern PositionSpot g_defensePlatformBPropsVariant2HighSpot;
extern EntitySpawn g_elysiumArea2MessageTrigger[1];
extern EntitySpawn g_elysiumArea3Horokko[1];
extern CollisionShape g_elysiumShuttleCollisionShape;
extern EntitySpawn g_elysiumUnit1Es[4];
extern CollisionShape g_flutterOpeningPart2CollisionShape;
extern PositionSpot g_flyingShipDockHighSpot;
extern CollisionShape g_geetzHumanFormAfterGeetzBattleCollisionShape;
extern ModelFunc g_glydeBombDroppedSteps[];
extern CollisionShape g_glydeTrainScenesCollisionShape;
extern CollisionShape g_glydesAirshipNinoRoofCollisionShape;
extern CollisionShape g_glydesBaseGateKeyCollisionShape;
extern CollisionShape g_guildmasterFlyingShipDockSceneCollisionShape;
extern EntitySpawn g_icefieldAArea0MessageTrigger[1];
extern EntitySpawn g_icefieldAArea0Npcs[2];
extern CollisionShape g_jagdKrabbePokteCollisionShape;
extern CollisionShape g_kickableCanCollisionShape;
extern CollisionCylinder g_kickableCanExtraCollisionShapes[1];
extern EntitySpawn g_kimotomaCavernsUnderwaterEntities[2];
extern CollisionShape g_kimotomaHostageCollisionShape;
extern EntitySpawn g_kitoCavernsArea11Sharukurusus[2];
extern FlaggedEntitySpawn g_kitoCavernsArea7Miroc;
extern CollisionShape g_klaymoorNinoRuinsVariant3CollisionShape;
extern CollisionShape g_klaymoorNinoRuinsVariant4CollisionShape;
extern CollisionShape g_lobbedShotCollisionShape;
extern EntitySpawn g_mandaRuinsCArea3Npc[1];
extern CollisionShape g_mandomantalCollisionShape;
extern EntitySpawn g_motherZoneAArea2Entities[5];
extern EntitySpawn g_motherZoneERimblemenji[1];
extern EntitySpawn g_ninoRuinsAArea3Npc[1];
extern EntitySpawn g_ninoRuinsDArea8Fish[8];
extern EntitySpawn g_ninoRuinsDMandomantalAndFish[17];
/* The code that reads this is linked into several files, and each of them defines its own table under this name. */
extern CollisionCylinder g_doorKeyExtraCollisionShapes[1];
extern CollisionCylinder g_ninoRuinsADoorKeyExtraCollisionShapes[1];
extern CollisionShape g_openingCrowdStage02CollisionShape;
extern CollisionShape g_openingCrowdStage03CollisionShape;
#define g_playerPosX (g_player.position.components.x)
#define g_playerPosY (g_player.position.components.y)
#define g_playerPosZ (g_player.position.components.z)
extern CollisionShape g_rollNinoArrivalCollisionShape;
extern CollisionShape g_rushMammooBeamCollisionShape;
extern EntitySpawn g_saulKadaRuinsAArea0MessageTrigger[1];
extern EntitySpawn g_saulKadaRuinsAArea1MessageTrigger[1];
extern EntitySpawn g_saulKadaRuinsBArea2MessageTrigger[1];
extern EntitySpawn g_saulKadaRuinsBArea2SecondMessageTrigger[1];
extern EntitySpawn g_saulKadaRuinsCArea3DrillBon[1];
extern CollisionShape g_seraExplodingShotCollisionShape;
extern CollisionShape g_seraLaserBeamCollisionShape;
extern AnimatedSpriteVariant g_spriteTextureInfos[10];
extern FaceCue g_stage1CEventPart0Cue0EyeCues[3];
extern FaceCue g_stage1CEventPart0Cue0MouthCues[2];
extern FaceCue g_stage1CEventPart0Cue1EyeCues[4];
extern FaceCue g_stage1CEventPart0Cue1MouthCues[6];
extern CollisionShape g_sulphurBottomSailorOpeningPart2CollisionShape;
extern CollisionShape g_sulphurBottomSailorSecondCollisionShape;
extern CollisionShape g_sulphurBottomShipCollisionShape;
extern CollisionShape g_teiselKimotomaCollisionShape;
extern CollisionShape g_teiselOpeningPart2CollisionShape;
extern FaceCue g_teiselSceneAnimation17EyeCues[2];
extern FaceCue g_teiselSceneAnimation17MouthCues[2];
extern CollisionShape g_townspersonKimotomaECollisionShape;
extern FaceCue g_tronEndingMotion2EyeCues[2];
extern FaceCue g_tronEndingMotion2MouthCues[3];
extern CollisionShape g_tronPokteVariant1CollisionShape;
extern CollisionShape g_tronSceneCollisionShape;
extern CollisionShape g_tronTalkingCollisionShape;
extern EntitySpawn g_tutorialArea2SmallEntity[1];
extern EntitySpawn g_yosyonkeCityArea0Actors[2];
extern EntitySpawn g_yosyonkeDJoesRoomActors[3];
extern Stage1CEventData *g_stage1CEventProgress;
extern ActorFunc g_appoAndDahCalbaniaAtEndSteps[];
extern ActorFunc g_bolaVariant0Variants[];
extern ActorFunc g_bolaMandaRuinsBVariant1Variants[];
extern ActorFunc *g_dataFlutterFireVariantSteps[];
extern ActorFunc g_frongelMandaRuinsCarriedSteps[2];
extern ActorFunc g_jakkoAppearVariants[];
extern ActorFunc g_juraidChasePhases[];
extern ActorFunc g_juraidTurnToDirectionPhases[];
extern ActorFunc g_mammooVariant3Steps[];
extern ActorFunc g_ninoRuinsFishSteps[2];
extern ActorFunc g_tarbleShooterSteps[];
#define g_modelBufferIndex (*(uint8_t *)FAST_MEMORY(0x1F80000C))
extern int16_t g_menuList[130];
extern uint32_t g_mapWindowRect;
extern uint32_t g_mapWindowW;
#define g_controller0Pressed (g_controller0.pressed)
extern uint8_t g_itemPageNextSteps[4];
extern uint8_t g_itemPageListKinds[4];
#define g_messageItem (*(uint16_t *)&g_messageBoxes[1].itemValue)
extern uint32_t g_messageGlobalFlags;
extern uint32_t g_subScreenMessages[];
extern Player *g_itemPagePlayer;
extern uint8_t g_bodyPartsMenuNextSteps[4];
extern CollisionShape g_midosuVariant1CollisionShape;
extern CollisionShape g_seraSecondFormSceneCollisionShape;
extern FaceAnimation g_seraSecondFormSceneEyeAnimations[];
extern FaceAnimation g_seraSecondFormSceneMouthAnimations[];
#define g_playerBodyPoints (*(PlayerBodyPoint(*)[15])(void *)&g_player.partPositions)
#define g_playerStateBits (g_player.status)
#define g_playerAction (g_player.action)
#define g_playerInteractTarget (g_player.interactTarget)
#define g_playerInvincibleSigned (*(signed char *)&g_player.invincible)
extern int16_t rcossin_tbl[];
#define g_currentSpecialWeapon (g_player.currentSpecialWeapon)
#define g_mapCells (*(struct MapCell **)FAST_MEMORY_POINTER(0x1F800088))
/* The same fast-memory slot, read as bytes while the map header is parsed. */
#define g_mapCellBytes (*(uint8_t **)FAST_MEMORY_POINTER(0x1F800088))
#define g_mapCellMinX (*(uint8_t *)FAST_MEMORY(0x1F800094))
#define g_mapCellMinZ (*(uint8_t *)FAST_MEMORY(0x1F800095))
#define g_mapCellMaxX (*(uint8_t *)FAST_MEMORY(0x1F800096))
#define g_mapCellMaxZ (*(uint8_t *)FAST_MEMORY(0x1F800097))
#define g_mapCellCountX (*(uint8_t *)FAST_MEMORY(0x1F800098))
#define g_mapCellCountZ (*(uint8_t *)FAST_MEMORY(0x1F800099))
#define g_mapVisibilityHeightScale (*(uint8_t *)FAST_MEMORY(0x1F80009A))
extern ActorFunc **g_actorTypes;
extern ModelFunc **g_modelTypes;
extern SceneObjectFunc *g_objectTypes;
extern UnitFunc *g_unitTypes;
extern SmallEntityFunc *g_smallTypes;
extern SpawnTrigger **g_stageSpawnTriggers;
extern GroupSpawn **g_stageSpawnGroups;
extern StageEncounters *g_stageEncounters;
extern AreaSignal *g_areaSignals;
#define g_stagePaletteFades (*(StagePaletteFade **)FAST_MEMORY_POINTER(0x1F8000AC))
extern uint8_t *g_cellZones;
extern WalkRoutePoint **g_stageWalkRoutes;
extern EventSceneStepFunc *g_stageEventScenes;
extern struct MainDiscSegment *g_stageVoiceClips;
extern struct MainDiscSegment *g_stageVoiceClipsHigh;
extern void (*g_minimapDrawer)();
extern void (*g_stageMapDrawer)();
extern ActorFunc *g_kimotomaBActorTypes[];
extern ModelFunc *g_kimotomaBModelTypes[];
extern UnitFunc g_kimotomaBUnitTypes[];
extern SpawnTrigger *g_kimotomaBSpawnTriggers[];
extern GroupSpawn *g_kimotomaBSpawnGroups[];
extern WalkRoutePoint *g_kimotomaBWalkRoutes[];
extern EventSceneStepFunc g_kimotomaBEventScenes[];
extern SceneObjectFunc g_kimotomaBObjectTypes[16];
extern SmallEntityFunc g_kimotomaBSmallTypes[16];
#define g_specialWeaponAutoLockOn (g_saveGameplayState.current.autoLockSettings.values.specialWeaponAutoLockOn)
#define g_mainWeaponAutoLockOn (g_saveGameplayState.current.autoLockSettings.values.mainWeaponAutoLockOn)
extern uint16_t g_flutterTintStartValues[6];
extern SpriteKeyframe g_flutterTintKeyframes[][16];
extern Handler g_kickHitStates[];
extern SceneObjectFunc g_drillBonLaunchedArmSaulKadaRuinsSteps[];
extern ActorFunc g_bolaFollowerSteps[];
extern EntitySpawn g_abandonedMineArea11Entities[3];
extern Actor g_actors[32];
extern uint8_t *g_eventEntities[32];
extern ModelFunc g_appleStates[];
extern uint16_t g_arcAndSpawnStartValues[2];
extern BarrellMotion *g_barrellMotion;
extern CollisionShape g_barrellOpeningPart1CollisionShape;
extern FaceAnimation g_barrellOpeningPart1PartSwaps[];
extern FaceCue g_barrellSceneWalkAnimation9To10EyeCues[2];
extern FaceCue g_barrellSceneWalkAnimation9To10MouthCues[2];
extern FaceCue g_bluecherSceneAnimation10To11EyeCues[3];
extern FaceCue g_bluecherSceneAnimation10To11MouthCues[2];
extern FaceCue g_bluecherSceneAnimation8To9EyeCues[2];
extern FaceCue g_bluecherSceneAnimation8To9MouthCues[10];
extern EntitySpawn g_calbaniaBaseFrontLateEntities[4];
/* Several stages define their own table under this name, for the area update code they share. */
extern EntitySpawn g_stageAreaSpawnPair[2];
extern EntitySpawn g_sulphurBottomDockStageAreaSpawnPair[2];
extern EntitySpawn g_sulphurBottomAStageAreaSpawnPair[2];
extern EntitySpawn g_calincaRuinsCArea5Entities[1];
extern EntitySpawn g_calincaRuinsCArea8Entities[1];
extern CollisionShape g_defenseAreaCrumblingFloorCollisionShape;
extern CollisionShape g_defenseAreaCrumblingFloorKind1CollisionShape;
extern uint8_t g_defenseAreaCrumblingFloorKindModels[8];
extern uint8_t g_defenseAreaCrumblingFloorModels[4];
#define g_difficulty (g_saveGameplayState.current.difficulty)
extern CollisionShape g_floatingTreasureCollisionShape;
extern CollisionCylinder g_floatingTreasureExtraCollisionShapes[2];
extern CollisionCylinder g_flutterBedroomKind0CollisionShapes;
extern CollisionCylinder g_flutterBedroomKind1CollisionShapes;
extern CollisionCylinder g_flutterBedroomKind2CollisionShapes;
extern ModelFunc g_flyingShipDockPropsActiveSteps[];
extern SceneActorData *g_gatzHumanFormMotionTrack;
extern FaceCue g_gatzHumanFormVariant0Cue1EyeCues[5];
extern FaceCue g_gatzHumanFormVariant0Cue1MouthCues[24];
extern uint8_t g_golbeshModeAnimations[4];
extern uint8_t g_golbeshModeStartFrames[4];
extern ActorFunc g_horokkoRiseSteps[];
extern uint32_t g_kitoVillageEarlyAutoNavAreas[10];
extern AutoNavMarker g_kitoVillageEarlyAutoNavExits[16];
extern uint32_t g_kitoVillageLateAutoNavAreas[10];
extern AutoNavMarker g_kitoVillageLateAutoNavExits[16];
extern CollisionShape g_mammooCollisionShape;
extern EntitySpawn g_ninoRoofHangarEntities[2];
#define g_playerOnEntity (*(signed char *)&g_player.onEntity)
extern EntitySpawn g_poktePlainsArea0Entities[13];
#define g_minimapFlags (g_minimapRuntimeState.flags.bytes.flags)
extern CollisionShape g_rollFlyingShipDockSceneCollisionShape;
extern FaceAnimation g_rollFlyingShipDockSceneEyeAnimations[];
extern FaceAnimation g_rollFlyingShipDockSceneMouthAnimations[];
extern ActorFunc g_rollNinoRoofRepairSteps[];
extern FaceAnimation g_rollOpeningFlutterSceneEyeAnimations[];
extern CollisionShape g_rollOpeningFlutterSceneCollisionShape;
extern FaceAnimation g_rollOpeningFlutterSceneMouthAnimations[];
extern EntitySpawn g_ruminoaBMastersRoomPeople[2];
extern EntitySpawn g_saulKadaRuinsBArea8BossFight[6];
extern EntitySpawn g_saulKadaRuinsBArea8Units[3];
extern EntitySpawn g_saulKadaRuinsCArea4MessageTrigger[1];
extern EntitySpawn g_saulKadaRuinsCArea4BalKaccheAreaTrigger[1];
extern StageAreaUpdate g_stage55AreaUpdates[];
#define g_stageEntities (g_stageEventEntityTable.event.entities[0])
extern CollisionShape g_sulphurBottomCannonCollisionShape;
extern CollisionShape g_sulphurBottomShipOpeningPart1CollisionShape;
extern ActorDataSceneFunc g_sulphurBottomShipOpeningPart1Scenes[];
extern FaceCue g_teiselSceneAnimation13To14EyeCues[2];
extern FaceCue g_teiselSceneAnimation13To14MouthCues[18];
extern CollisionShape g_townspersonYosyonkeACollisionShape;
extern CollisionShape g_townspersonYosyonkeDCollisionShape;
extern CollisionShape g_townspersonYosyonkeShopsCollisionShape;
extern SceneActorData *g_tronMotionTrack;
extern FaceCue g_tronSceneAnimation12To13EyeCues[2];
extern FaceCue g_tronSceneAnimation12To13MouthCues[9];
#define g_upgradeCostLevel (g_saveGameplayState.current.upgradeCostLevel)
#define g_weaponFireStatus (*(uint8_t *)&g_player.weaponFireFlags)
extern FaceCue g_yunaAfterForbiddenIslandVariant0EyeCues[2];
extern FaceCue g_yunaAfterForbiddenIslandVariant0MouthCues[2];
extern SceneActorData *g_yunaMotionTrack;
extern CollisionShape g_yunaOpeningPart2CollisionShape;
extern int16_t g_yunaOpeningPart2HopHeights[28];
extern FaceAnimation g_yunaOpeningPart2EyeAnimations[];
extern FaceAnimation g_yunaOpeningPart2MouthAnimations[];
extern ModelFunc g_saulKadaRuinsKeyVariant3Steps[];
extern EntitySpawn g_abandonedMineArea1FirstVisitEntity[1];
extern EntitySpawn g_abandonedMineArea1LaterEntity[1];
extern EntitySpawn g_abandonedMineArea1ReturnEntity[1];
extern ActorFunc g_appoAndDahCalbaniaStates[];
extern ActorFunc g_appoAndDahFrontOfBaseStates[];
extern CollisionShape g_appoAndDahEvent20CollisionShape;
#define g_attackClaimFlagsStorage (g_gameplayState.attackClaimFlags)
/* The same word as g_gameplayState.attackClaimFlags, reached as its own symbol. */
#define g_attackClaimFlagsWord (g_saveGameplayState.current.attackClaimFlags.word)
extern PaddedShortVector g_birdbotCarryParts;
extern ActorFunc g_birdbotVariant1Steps[15];
extern CollisionShape g_blitzkriegVariant1CollisionShape;
extern FaceCue g_bluecherSulphurBottomWalkInEyeCues[6];
extern FaceCue g_bluecherSulphurBottomWalkInMouthCues[7];
extern FaceCue g_bluecherSulphurBottomTalkEyeCues[3];
extern FaceCue g_bluecherSulphurBottomTalkMouthCues[4];
extern CollisionShape g_bolaMotionListCollisionShape;
extern CollisionShape g_bonneDrachePokteCollisionShape;
extern uint8_t g_bonneTankFirstAnimations[8];
extern CollisionShape g_bonneTankSceneCollisionShape;
extern FaceAnimation g_calbaniaEvent1DPlayerEyeAnimations[];
extern FaceAnimation g_calbaniaEvent1DPlayerMouthAnimations[];
extern int16_t g_calbaniaEvent20RiseHeights[60];
extern EventStep *g_calbaniaEvent22Timelines[];
extern EntitySpawn g_calincaEvent73Entity[1];
extern short g_cosTable64[64];
extern struct RaceState *g_currentRace;
extern EntitySpawn g_defenseAreaAArea12Entities[2];
extern int16_t g_defenseAreaCountingGroups[16];
extern int16_t g_defenseAreaBDefenseAreaCountingGroups[16];
extern EntitySpawn g_defenseAreaBArea10Entities[2];
extern EntitySpawn g_defenseAreaBArea1Entities[3];
extern EntitySpawn g_defenseAreaBArea7Entities[2];
extern EntitySpawn g_defensePlatformCArea0Actors[3];
extern PositionSpot g_defensePlatformCAttachedGlowSpot1;
extern PositionSpot g_defensePlatformCAttachedGlowSpot2;
extern PositionSpot g_defensePlatformCAttachedGlowSpot3;
extern CollisionShape g_drillBonSaulKadaRuinsBVariant1CollisionShape;
extern EntitySpawn g_elysiumCenterMessageTriggers[2];
extern EntitySpawn g_elysiumCenterReaverbots[11];
extern EntitySpawn g_elysiumCenterUnit1Es[4];
extern EntitySpawn g_elysiumShuttleBayEntities[3];
extern uint8_t g_equipmentPageNextSteps[4];
extern Player *g_equipmentPagePlayer;
extern CollisionShape g_examinableObjectCollisionShape;
extern CollisionCylinder g_examinableObjectExtraCollisionShapes[1];
#define g_firstBackgroundLayerHeight (g_backgroundLayers[0].height)
extern Handler g_floatingTreasureStates[];
extern FaceAnimation g_flutterEvent4CPlayerEyeAnimations[];
extern FaceAnimation g_flutterEvent4CPlayerMouthAnimations[];
extern FlutterFireState *g_flutterFireCounters;
extern ActorFunc g_flutterFlyingShipDockVariant1States[];
extern CollisionShape g_flyingShipDockCollisionShape;
extern CollisionShape g_flyingShipDockElevatorCollisionShape[2];
extern CollisionShape g_gatzSulphurBottomSceneCollisionShape;
extern DirectionalHitRecord g_giwanFrontHitRecord;
#define g_giwanFrontHit (g_giwanFrontHitRecord.record.flags)
#define g_giwanFrontHitX (g_giwanFrontHitRecord.record.x)
#define g_giwanFrontHitZ (g_giwanFrontHitRecord.record.z)
extern uint16_t g_glydeCarDebugCounter;
extern int16_t g_glydesAirshipNinoRoofImpactSpots[4];
extern int16_t g_glydesAirshipNinoRoofSecondImpactSpot[4];
extern int16_t g_glydesAirshipNinoRoofThirdImpactSpot[4];
extern CollisionShape g_guildmasterNinoArrivalCollisionShape;
extern CollisionShape g_gunTurretCollisionShape;
extern uint16_t g_hangekalCaughtFlags[4];
extern CollisionShape g_hangekalCollisionShape;
extern CollisionCylinder g_hangekalExtraCollisionShapes[1];
extern CollisionShape g_hangekalVariant1CollisionShape;
extern CollisionShape g_harinCeilingCollisionShape;
extern CollisionShape g_hoverGustaffSaulKadaRuinsBVariant1CollisionShape;
extern ActorFunc g_juraidTurnAroundPhases[];
extern ActorFunc g_juraidSpinAttackPhases[];
extern ActorFunc g_juraidSteps[];
extern ModelFunc g_juunidMoveSteps[4];
extern EntitySpawn g_kimotomaAArea0Npc[1];
extern EntitySpawn g_kimotomaDArea0Townspeople[2];
extern CollisionShape g_kimotomaTruckCollisionShape;
extern CollisionCylinder g_kimotomaTruckExtraCollisionShape;
#define g_mainFlowStateAll (*(uint32_t *)&g_mainFlowState)
extern EntitySpawn g_mandaEvent1CJagdKrabbe[1];
extern EntitySpawn g_mandaRuinsEvent09StageEntities[2];
#define g_mapPieces (*(struct MapPieceList **)FAST_MEMORY_POINTER(0x1F80008C))
extern ActorFunc g_midosuVariant1States[];
extern ActorFunc g_mirumijeeSteps[];
#define g_modelLiveMask (g_modelLiveMasks[0])
#define g_modelLiveMaskHigh (g_modelLiveMasks[1])
extern CollisionShape g_bobbingRuinsItemCollisionShape;
extern CollisionShape g_ninoDefenseGunCollisionShape;
extern EntitySpawn g_ninoEvent3DStageEntities[9];
extern uint32_t g_ninoShipDockAutoNavAreas[18];
extern AutoNavMarker g_ninoShipDockAutoNavExits[32];
extern uint32_t g_objectLiveMask;
extern SceneObject g_objects[32];
extern CollisionShape g_otomarnCollisionShape;
extern CollisionCylinder g_otomarnExtraCollisionShapes[1];
extern int16_t g_otomarnSpeeds[4];
extern ModelFunc g_otomarnSwimSteps[];
extern CollisionShape g_parabolaGunCollisionShape;
extern ActorFunc g_parabolaGunStates[];
extern CollisionShape g_pigCollisionShape;
extern CollisionCylinder g_pigExtraCollisionShapes[1];
#define g_playerAirborne (g_player.airborne)
#define g_playerControlLock (g_player.controlLock)
#define g_playerPosXHigh16 (g_player.position.components.x.parts.units)
#define g_playerRotOffsetXY (*(uint32_t *)&g_player.rotationOffset)
extern EntitySpawn g_pokteCavernsBArea1Giwan[1];
extern int32_t g_quailbonTargetCellX;
extern int32_t g_quailbonTargetCellZ;
#define g_quizCourse1Record (g_saveGameplayState.quizCourse1Record)
#define g_quizCourse2Record (g_saveGameplayState.quizCourse2Record)
#define g_quizCourse3Record (g_saveGameplayState.quizCourse3Record)
extern CollisionShape g_recoillessBatteryCollisionShape;
extern CollisionShape g_rimblemenjiGelGlobCollisionShape;
extern FaceAnimation g_rollEndingEyeAnimations[];
extern FaceAnimation g_rollEndingMouthAnimations[];
extern CollisionShape g_rollFlutterBeforeElysiumCollisionShape;
extern FaceAnimation g_rollFlutterBeforeElysiumEyeAnimations[];
extern FaceAnimation g_rollFlutterBeforeElysiumMouthAnimations[];
extern CollisionShape g_rollTalkerCollisionShape;
extern CollisionCylinder g_rollTalkerExtraCollisionShapes[1];
extern EntitySpawn g_saulKadaDesertOasisActors[2];
extern EntitySpawn g_saulKadaDesertOasisMessageTrigger[1];
extern CollisionShape g_saulKadaRuinsKeyCollisionShape;
extern CollisionShape g_scatteredPieceCollisionShape;
#define g_sceneHeldButtons (g_eventController.held)
extern struct SeraAfterForbiddenIslandData *g_seraAfterForbiddenIslandMotionTrack;
extern uint8_t g_seraSweepingBeamWidths[4];
extern ActorFunc g_servbotCalincaTundraVariant1Steps[];
extern FaceAnimation g_servbotEndingEyeAnimations[];
extern CollisionShape g_servbotMoleCollisionShape;
extern CollisionShape g_shieldArmBurstBox;
extern CollisionShape g_shoebafunCollisionShape;
extern int16_t g_sinTable64[64];

/* The two body points each player status spark runs between. */
extern uint8_t g_statusSparkPointPairs[16];
extern uint16_t g_stage02BlinkingQuadCorner0X;
extern int16_t g_stage02BlinkingQuadCorner0Y;
extern int16_t g_stage02BlinkingQuadCorner1X;
extern int16_t g_stage02BlinkingQuadCorner2X;
extern int16_t g_stage02BlinkingQuadCorner2Y;
extern EventStep g_stage02EventTimeline[];
extern EventStep g_stage03EventTimeline[28];
extern FaceCue g_stage1CEventPart3Cue2EyeCues[3];
extern FaceCue g_stage1CEventPart3Cue2MouthCues[3];
extern EntityFacing g_stage46Event31NinoDefenseGunShellRotation1;
extern EntityFacing g_stage46Event31NinoDefenseGunShellRotation2;
extern int16_t g_stage46Event31NinoDefenseGunShellSpot1[4];
extern int16_t g_stage46Event31NinoDefenseGunShellSpot2[8];
extern EntitySpawn g_sulphurBottomBStorageRoomModel1[1];
extern EntitySpawn g_sulphurBottomBStorageRoomModel2[1];
extern EntitySpawn g_sulphurBottomBStorageRoomModel3[1];
extern FaceCue g_sulphurBottomDeckEvent59Part7Cue1EyeCues[4];
extern FaceCue g_sulphurBottomDeckEvent59Part7Cue1MouthCues[6];
extern FaceCue g_sulphurBottomDeckEvent59Part7Cue4EyeCues[8];
extern FaceCue g_sulphurBottomDeckEvent59Part7Cue4MouthCues[6];
extern FaceCue g_seraSulphurBottomEyeCues[3];
extern FaceCue g_seraSulphurBottomMouthCues[9];
extern FaceCue g_teiselApplyMotionCuesEyeCues[7];
extern FaceCue g_teiselApplyMotionCuesMouthCues[21];
extern FaceCue g_teiselSulphurBottomApplyCuesEyeCues[3];
extern FaceCue g_teiselSulphurBottomApplyCuesMouthCues[8];
extern CollisionShape g_townspersonYosyonkeCityVariant3CollisionShape;
extern CollisionShape g_townspersonYosyonkeCondominiumCollisionShape[2];
extern FaceCue g_tronEndingMotion1EyeCues[2];
extern FaceCue g_tronEndingMotion1MouthCues[3];
extern FaceCue g_tronSulphurBottomVariant0EyeCues[5];
extern FaceCue g_tronSulphurBottomVariant0MouthCues[5];
extern FaceCue g_tronSulphurBottomVariant1EyeCues[5];
extern FaceCue g_tronSulphurBottomVariant1MouthCues[11];
extern uint8_t g_vibrationChoiceValues[4];
#define g_vibrationOff (g_saveGameplayState.current.buttonSettings.values.vibrationOff)
extern short g_weaponDevelopmentItems[];
extern CollisionShape g_wolfonSceneCollisionShape;
extern EntitySpawn g_yosyonkeRollSettings;
extern FaceCue g_yunaSulphurBottomCue0EyeCues[3];
extern FaceCue g_yunaSulphurBottomCue1EyeCues[4];
extern FaceCue g_yunaSulphurBottomCue2EyeCues[5];
extern FaceCue g_yunaSulphurBottomCue4EyeCues[10];
extern FaceCue g_yunaSulphurBottomCue6EyeCues[5];
extern FaceCue g_yunaSulphurBottomCue7EyeCues[7];
extern FaceCue g_yunaSulphurBottomCue8EyeCues[10];
extern FaceCue g_yunaSulphurBottomCue0MouthCues[4];
extern FaceCue g_yunaSulphurBottomCue1MouthCues[4];
extern FaceCue g_yunaSulphurBottomCue2MouthCues[10];
extern FaceCue g_yunaSulphurBottomCue4MouthCues[8];
extern FaceCue g_yunaSulphurBottomCue6MouthCues[12];
extern FaceCue g_yunaSulphurBottomCue7MouthCues[8];
extern FaceCue g_yunaSulphurBottomCue8MouthCues[13];
extern CollisionShape g_zimmermanVariant1CollisionShape;
extern SceneWord *g_calbaniaEvent22Commands[];
extern SceneWord g_stage02EventCameraScript[];
extern SceneWord g_stage03EventCameraScript[];
/* The same byte as g_formationState.nextEncounterMusicMode. */
#define g_nextEncounterMusicMode (g_formationState.nextEncounterMusicMode)
extern int16_t g_parabolaGunSmokeSpots[4][4];
extern int16_t *g_blitzkriegShockwaveData;
extern CollisionShape g_damagingParticlesCollisionShape;
extern SceneObjectFunc g_drillBonLaunchedArmVariant1Steps[];
extern Handler g_flutterCAreaScripts[];
extern uint16_t g_flutterFireFlameIntervals[4];
extern CollisionShape g_gasCloudCollisionShape;
extern CollisionShape g_ninoDefenseGunShellCollisionShape;
extern uint8_t g_risingSmokeSettings[38][4];
extern ModelFunc g_calincaTrainCalincaTundraSteps[];
extern uint8_t *g_sulphurBottomShipData;
extern WorldMapCursorData g_worldMapCursorData;
extern CollisionShape g_servbotEndingCollisionShape;
extern uint32_t g_actorLiveMask;
extern ActorFunc g_appoAndDahFrontOfBaseEscortSteps[];
extern ActorFunc g_appoAndDahFrontOfBaseDownedSteps[];
extern CollisionShape g_barrellPhotoCollisionShape;
extern ModelDataSceneFunc g_barrellPhotoStates[];
extern int16_t g_birdbotAttackRanges[6];
extern int16_t g_birdbotCloseRanges[6];
extern CollisionShape g_bluecherSulphurBottomSceneCollisionShape;
extern FaceAnimation g_bluecherSulphurBottomSceneEyeAnimations[3];
extern FaceAnimation g_bluecherSulphurBottomSceneMouthAnimations[1];
extern CollisionShape g_bluecherOpeningPart2CollisionShape;
extern FaceAnimation g_bluecherOpeningPart2EyeAnimations[9];
extern FaceAnimation g_bluecherOpeningPart2MouthAnimations[3];
extern signed char g_bolaTrainScenesFadeDelays[16];
extern CollisionShape g_crateCollisionShape;
extern CollisionCylinder g_crateExtraCollisionShapes[1];
#define g_currentStage (g_saveGameplayState.current.location.bytes.stage)
extern DataPathPoint g_dataPathPoints[4][8];
#define g_equippedSpecialWeapon (g_player.equippedSpecialWeapon)
#define g_eventSceneCueTime (g_eventScene.cueTime)
extern CollisionCylinder g_flyingShipDockKind1CollisionShapes;
extern CollisionCylinder g_flyingShipDockKind2CollisionShapes;
extern CollisionShape g_flyingShipDockPropCollisionShape;
extern CollisionCylinder g_founderStatueExtraCollisionShapes;
extern CollisionShape g_galgalfummiExplodingCollisionShape;
extern CollisionShape g_galgalfummiDroppingCollisionShape;
extern ActorSceneFunc g_gatzSulphurBottomSceneVariants[];
extern FaceCue g_geetzHumanFormAfterForbiddenIslandVariant0EyeCues[2];
extern FaceCue g_geetzHumanFormAfterForbiddenIslandVariant0MouthCues[8];
extern FaceCue g_geetzHumanFormAfterForbiddenIslandVariant1Cue1EyeCues[2];
extern FaceCue g_geetzHumanFormAfterForbiddenIslandVariant1Cue1MouthCues[6];
extern FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2Cue3EyeCues[5];
extern FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2Cue3MouthCues[13];
extern SceneActorData *g_geetzHumanFormMotionTrack;
extern CollisionCylinder g_glydeBombExtraCollisionShapes[1];
extern uint32_t g_glydeCarSweepVoices[4];
extern uint32_t g_glydeCarVoiceRoll;
extern CollisionShape g_glydeMissileNinoRoofCollisionShape;
extern CollisionCylinder g_glydeMissileNinoRoofExtraCollisionShapes[1];
extern SceneActorData *g_glydeMotionTrack;
extern FaceCue g_glydeSceneAnimation5EyeCues[2];
extern FaceCue g_glydeSceneAnimation5MouthCues[2];
extern CollisionShape g_homingTorpedoCollisionShapes[];
extern CollisionCylinder g_homingTorpedoExtraCollisionShapes[];
extern CollisionShape g_hunterSeekerShotCollisionShape;
extern uint8_t *g_janfodenAnimations[2];
extern CollisionShape g_johnnyDefensePlatformCollisionShape;
extern CollisionCylinder g_johnnyDefensePlatformExtraCollisionShapes[1];
extern CollisionShape g_kimotomaCPropsCollisionShape[2];
extern CollisionCylinder g_kimotomaCPropsExtraCollisionShapes[1];
extern uint16_t g_klaymoorHurtSounds[4];
extern CollisionShape g_klaymoorNinoRuinsCollisionShape;
extern CollisionShape g_klaymoorPokteCollisionShape[2];
extern CollisionShape g_ktoxAirshipStage02CollisionShape;
extern uint8_t g_lockedUpReporterPartCycle[28];
extern CollisionShape g_lockedUpReporterStage03CollisionShape;
extern CollisionShape g_megaManKitchenOutfitCollisionShape;
extern FaceAnimation g_megaManKitchenOutfitEyeAnimations[14];
extern FaceAnimation g_megaManKitchenOutfitMouthAnimations[23];
extern ModelFunc g_muttiStates[];
extern CollisionShape g_ninoGunCrewmanCollisionShape;
extern CollisionCylinder g_ninoGunCrewmanExtraCollisionShapes[5];
extern CollisionShape g_ninoRuinsFishCollisionShape;
extern CollisionCylinder g_ninoRuinsFishExtraCollisionShapes[1];
extern CollisionShape g_pigVariant1CollisionShape;
#define g_playerHandPositionZ (g_playerBodyPoints[4].packed.z)
#define g_playerCarryFlags (g_player.carryFlags)
#define g_playerPosYHigh16 (g_player.position.components.y.parts.units)
#define g_playerPosZHigh16 (g_player.position.components.z.parts.units)
extern CollisionShape g_raceHourglassCollisionShape;
extern uint16_t g_rimblemenjiSprayAngles[16];
extern CollisionShape g_rollCalincaTundraCollisionShape;
extern CollisionCylinder g_rollCalincaTundraExtraCollisionShapes[1];
extern CollisionShape g_rollNinoRoofCollisionShape;
extern uint8_t g_rollNinoRoofSceneAnimations[8];
extern CollisionShape g_rollNinoRoofSceneCollisionShape;
extern FaceAnimation g_rollNinoRoofSceneEyeAnimations[];
extern FaceAnimation g_rollNinoRoofSceneMouthAnimations[];
extern int16_t g_rotatingIceBladeHitDistances[2];
extern int16_t g_rotatingIceBladeHitSizes[2];
extern CollisionShape g_ruinsBoulderCollisionShape;
extern CollisionShape g_saulKadaRuinsDoorKeyCollisionShape;
extern ModelFunc g_saulKadaRuinsDoorKeySteps[];
#define g_secondStageEntity (g_stageEventEntityTable.event.entities[1])
extern FaceCue g_seraAfterForbiddenIslandVariant0Cue7EyeCues[3];
extern FaceCue g_seraAfterForbiddenIslandVariant0Cue7MouthCues[2];
extern CollisionShape g_seraMissileBlastCollisionShape;
extern CollisionShape g_servbotCalincaTundraVariant1CollisionShape;
extern FaceCue g_servbotEndingTalkThenWalkMouthCues[3];
extern CollisionShape g_servbotCollisionShape;
extern CollisionCylinder g_servbotSmallExtraShapes[1];
extern CollisionCylinder g_servbotLargeExtraShapes[1];
extern ActorFunc g_servbotSteps[];
extern ActorFunc g_servbotThrowerSteps[];
extern ActorFunc g_shuModes[];
extern ActorFunc g_shuScriptedSteps[];
extern CollisionShape g_slidingDoorCollisionShape[2];
extern CollisionShape g_slidingStonePillarCollisionShape[1];
extern CollisionShape g_smallBusterShotCollisionShape;
extern CollisionShape g_spinningArmTrapCollisionShape;
extern int16_t g_spinningArmTrapTopSpeeds[4];
extern int16_t g_spinningBladeTrapSpeeds[1][2];
extern FaceCue g_teiselSceneAnimation1To3EyeCues[2];
extern FaceCue g_teiselSceneAnimation1To3MouthCues[15];
extern CollisionShape g_thrownGoodsCollisionShape;
extern ActorFunc g_townspersonPokteSteps[];
extern ActorFunc g_townspersonBehaviorSteps[];
extern TravelingPulseGlowData *g_travelingPulseGlowData;
extern CollisionShape g_treasureChestDefaultCollisionShape;
extern CollisionCylinder g_treasureChestExtraCollisionShapes[1];
extern FaceCue g_tronSceneAnimation11EyeCues[2];
extern FaceCue g_tronSceneAnimation11MouthCues[2];
extern FaceCue g_tronSceneAnimationFrom4EyeCues[3];
extern FaceCue g_tronSceneAnimationFrom4MouthCues[3];
#define g_vramStagingRows (g_mainVramStagingBuffers.pending)
#define g_vramStagingRowsCommitted ((uint8_t *)g_mainVramStagingBuffers.committed)
extern signed char g_weaponLevels;
extern WeaponRecord g_weaponRecords[18];
extern CollisionShape g_wojigaironCollisionShape;
extern uint8_t g_wojigaironStatsRows[4];
extern CollisionShape g_yunaArmCollisionShape;
extern SceneActorData *g_yunaBodyMotionTrack;
extern CollisionShape g_bazookaRocketCollisionShape;
extern CollisionShape g_bolaShotCollisionShape;
extern CollisionShape g_drillArmShotCollisionShape;
extern uint16_t g_flutterFireFlameRiseSpeeds[4];
extern uint16_t g_flutterFireFlameStartSizes[4];
#define g_playerEntity (*(EntityBody *)&g_player)
#define g_playerRotX (g_player.rotation.pitch)
#define g_playerUnderwater (g_player.underwater)
extern uint8_t g_risingSmokeFrames[8];
extern ModelFunc g_risingSmokeSteps[];
extern CollisionShape g_seraCirclingOrbCollisionShape;
#define g_specialWeaponFiring (g_player.specialWeaponFiring)
extern CollisionShape g_aquaBlasterSprayCollisionShape;
extern EntityPosition g_galgalfummiJumpSpots[];
extern CollisionShape g_harinShotCollisionShapes[];
extern FlameTexture g_flutterFireFlameTextures[];
extern EntitySpawn g_calbaniaPlainsBAppoAndDah[2];
extern StageAreaUpdate *g_defensePlatformCAreaScripts[];
extern uint8_t g_diaryMenuEntries[];
extern FlutterFlameFrame g_flutterFireFlameFrames[4][64];
extern PositionSpot g_glydesBaseItemSpots[3];
extern EntitySpawn g_icefieldASpawns[12];
#define g_invertLookSetting (g_saveGameplayState.current.buttonSettings.values.invertLook)
extern uint32_t g_itemDescriptions[];
extern EntitySpawn g_kimotomaAArea0Townspeople[3];
extern int16_t g_kimotomaEGlowWallSecondSpot[8];
extern int16_t g_kimotomaEGlowWallFirstSpot[4];
extern EntitySpawn g_kitoVillageVillagersBeforeSchoolSupplies[5];
extern EntitySpawn g_kitoVillageVillagersAfterSchoolSupplies[4];
#define g_playerVelocityZ (g_player.velocity.z)
extern EntitySpawn g_pokteMayorsHomeProps[1];
extern EntitySpawn g_pokteMayorsHomeResidentSpawns[3];
extern EntitySpawn g_stageAreaSpawn[1];
extern EntitySpawn g_yosyonkeDStageAreaSpawn[1];
extern EntitySpawn g_yosyonkeCStageAreaSpawn[1];
extern EntitySpawn g_sulphurBottomAStageAreaSpawn[1];
extern EntitySpawn g_poktePlainsStageAreaSpawn[1];
extern EntitySpawn g_calincaTundraAStageAreaSpawn[1];
extern EntitySpawn g_motherZoneFSeraSecondForm;
extern struct ShopMenu g_shopMenu;
extern SceneWord g_shopSceneSetup[];
extern EventStep g_shopSceneTimeline[2];
#define g_staffRollSkipped (g_audioStreamState.stopRequested)
#define g_stageEventStep (g_stageEventEntityTable.event.step)
#define g_stageEventSubstep (g_stageEventEntityTable.event.subStep)
extern PositionSpot g_sulphurBottomDeckEvent59SideUnitSpots[8];
extern EntitySpawn g_flutterWeaponDevelopmentSpawn[1];

/* 0x80101930 in ST19T and ST1902T, right after g_weaponPreviewInsetPoint. Nothing spawns it. */
extern EntitySpawn g_defensePlatformCWeaponDevelopmentSpawn[1];
extern EntitySpawn g_yosyonkeBArea0Actor[1];
extern uint8_t g_darkEngurbotHorokkoVariants[4];
extern uint8_t g_darkEngurbotReleaseOutcomes[16];
extern CollisionShape g_flutterNinoArrivalCollisionShape;
extern CollisionShape g_frongelVariant1CollisionShape;
extern CollisionCylinder g_frongelVariant1ExtraCollisionShapes[1];
extern CollisionShape g_glydeMachineGunCollisionShape;
extern uint8_t g_glydeTankTurnRates[16];
extern uint8_t g_glydeTankWaitTimes[16];
extern uint8_t g_calbaniaBaseFrontGlydeTankWaitTimes[16];
extern uint8_t g_glydesAirshipFlyingShipDockAnimations[4];
extern CollisionShape g_glydesAirshipFlyingShipDockCollisionShape;
extern uint8_t g_glydesBaseTankAimTimes[16];
extern uint8_t g_glydesBaseTankTurnRates[16];
extern CollisionShape g_harinCollisionShape;
extern signed char g_horokkoHomeTurnRates[16];
extern CollisionShape g_inmiiCollisionShape;
extern CollisionCylinder g_inmiiExtraCollisionShapes[1];
extern CollisionShape g_juraidCollisionShape;
extern CollisionShape g_juunidCollisionShape;
extern CollisionShape g_kuruguruCollisionShape;
extern CollisionCylinder g_kuruguruExtraCollisionShapes[1];
extern ActorFunc g_mammooVariant0Steps[];
extern CollisionShape g_mammooVariant3CollisionShape;
extern ActorFunc g_mammooVariant3States[];
extern CollisionShape g_matrixBatteryCollisionShape;
extern CollisionShape g_miitanCollisionShape;
extern uint8_t g_parabolaGunVariant1Animations[8];
extern CollisionShape g_parabolaGunVariant1CollisionShape;
extern uint32_t g_particleQuadColors[8];
#define g_playerVelocityY (g_player.velocity.y)
extern CollisionShape g_quailbonCollisionShape;
extern uint8_t g_quailbonModelVariants[4];
extern EntityPosition g_rushMammooArenaCenter;
extern uint16_t g_sharukurusuApproachAngles[2];
extern CollisionShape g_sharukurusuCollisionShape;
extern uint8_t g_sharukurusuModelVariants[4];
extern CollisionShape g_smallAmistalCollisionShape;
extern EntitySpawn g_abandonedMineEvent54Entities[3];
extern SpriteKeyframeSettings g_arcAndBounceKeyframeSettings[1];
extern SpriteKeyframe g_arcAndBounceKeyframes[16];
extern uint32_t g_busterPartsSortMessages[];
extern FaceAnimation g_calbaniaEvent10PlayerEyeAnimations[];
extern FaceAnimation g_calbaniaEvent10PlayerMouthAnimations[];
extern EntitySpawn g_calincaEvent12Entity[1];
extern FaceAnimation g_calincaEvent12PlayerEyeAnimations[];
extern FaceAnimation g_calincaEvent12PlayerMouthAnimations[];
extern EntitySpawn g_calincaEvent4DCue7Entity[1];
extern EntitySpawn g_calincaEvent4DEntity[1];
extern FaceAnimation g_calincaEvent72PlayerEyeAnimations[];
extern FaceAnimation g_calincaEvent72PlayerMouthAnimations[];
extern AutoNavMarker g_calincaTundraBAutoNavExits[46];
extern uint32_t g_calincaTundraBAutoNavTargets[24];
#define g_cameraMode (g_cameraState.modeData.bytes.mode)
extern uint32_t g_clearSaveBuffer;
#define g_currentRegion (g_saveGameplayState.current.region)

/* Kept in fast memory. */
#define g_drawDistance (*(uint16_t *)FAST_MEMORY(0x1F800010))
extern uint16_t g_drawDistances[3];
extern EventStep g_eventScene4Timeline[];
extern EntitySpawn g_flutterABridgeNpc[1];
extern EntitySpawn g_flutterABridgeRollAndNpc[2];
extern void (*g_flutterBAreaScripts[])(void);
extern EntitySpawn g_flutterEDeckFires[4];
extern EntitySpawn g_forbiddenIslandEvent2AStageEntities[3];
#define g_gameMode (g_saveGameplayState.current.gameMode)
extern EntitySpawn g_icefieldAArea0Story1MessageTrigger[3];
extern uint16_t g_kimotomaACentralAreaDefeatFlags[8];
extern uint32_t g_kimotomaAEarlyAutoNavAreas[25];
extern AutoNavMarker g_kimotomaAEarlyAutoNavExits[50];
extern uint32_t g_kimotomaALateAutoNavAreas[25];
extern AutoNavMarker g_kimotomaALateAutoNavExits[50];
extern uint32_t g_kimotomaFFloorTestShape[3];
extern CellArea g_kimotomaFSpawnArea;
#define g_mainFlowStateAndPhase (*(uint16_t *)&g_mainFlowState)
extern uint16_t g_mammooSpawnerSpawnDelays[11];
extern CountedSpawn g_defensePlatformASpawns[4];
extern EntitySpawn g_motherZoneDArea3Entities[5];
extern EntitySpawn g_motherZoneEvent6CSera[3];
extern SceneWord g_motherZoneEvent75CameraScript[];
extern FaceAnimation g_motherZoneEvent75PlayerEyeAnimations[];
extern FaceAnimation g_motherZoneEvent75PlayerMouthAnimations[];
extern EventStep g_motherZoneEvent75Timeline[];
extern EntitySpawn g_ninoRuinsBArea3Entity;
extern EntitySpawn g_ninoRuinsBArea4Crates[2];
extern NinoRuinsAArea5Spawns g_ninoRuinsAArea5Spawns;
#define g_ninoRuinsAArea5Klaymoor (g_ninoRuinsAArea5Spawns.klaymoor)
extern EntitySpawn g_ninoRuinsBArea5Models[3];
extern EntitySpawn g_ninoRuinsDArea2Entity;
extern EntitySpawn g_ninoRuinsDArea7Crates[2];
#define g_orderingTable (*(uint32_t **)FAST_MEMORY_POINTER(0x1F800048))
extern uint16_t g_discRequestFlags;
/* g_discRequestFlags bits. */
/* Set while the disc request queue holds requests. */
#define DISC_REQUESTS_QUEUED 0x001
/* Set by a seek request until the drive reports a position within 16 sectors of the target. */
#define DISC_SEEKING 0x002
#define DISC_READING_DATA 0x004
#define DISC_PAUSED 0x008
#define DISC_STOPPED 0x010
/* Set by every disc error and aborted read. */
#define DISC_ERROR 0x020
/* Set while the drive reports its lid open, until the drive is ready again. */
#define DISC_LID_OPENED 0x040
/* Set while a read, seek or voice stream uses the drive. */
#define DISC_DRIVE_BUSY 0x080
#define MAIN_DISC_WRONG_FORMAT 0x100
#define MAIN_DISC_EXECUTABLE_MISSING 0x200
#define g_playerAnimationStatus (g_player.animationStatus)
#define g_playerInvincible (g_player.invincible)
#define g_pointDrawDistance (*(uint16_t *)FAST_MEMORY(0x1F800012))
extern uint16_t g_pointDrawDistances[3];
extern FlaggedEntitySpawn g_pokteCavernsAGroup4Spawn;
extern uint32_t g_poktePlainsAutoNavAreas[13];
extern AutoNavMarker g_poktePlainsAutoNavExits[22];
#define g_regionChangeCounters (g_saveGameplayState.regionChanges.counters[0])
extern int16_t g_kimotomaCExplosionSpot1[4];
extern int16_t g_kimotomaCExplosionSpot2[4];
extern int16_t g_kimotomaCExplosionSpot3[4];
extern EntitySpawn g_saulKadaRuinsEvent2DEntities[6];
extern EntitySpawn g_saulKadaRuinsEvent2DMessageTriggers[2];
extern EntitySpawn g_saulKadaRuinsEvent42Entities[2];
extern EntitySpawn g_saulKadaRuinsEvent42HoverGustaff[1];
extern SaulKadaModelRowSpot g_saulKadaRuinsEvent43ModelRowSpots[3];
extern EntitySpawn g_saulKadaRuinsEvent47Entities[4];
extern EntitySpawn g_saulKadaRuinsEvent47MessageTrigger[1];
extern EntitySpawn g_saulKadaRuinsEvent47KeyMover[1];
#define g_screenFadeOverlay (*(uint8_t *)&g_screenFadeState.overlay)
extern uint32_t g_shopDialogueMessages[];
extern ShopMessages g_shopMessageTable[2];
extern MenuChoice g_sortBusterPartsChoices[6];
extern MenuChoice g_sortBusterPartsChoicesJapanese[6];
extern EntitySpawn g_stage1CEventWeatherParticles[1];
extern uint32_t g_stage39Event05AnswerVoices[4];
extern uint32_t g_stageSharedValuesEnd;
extern FaceCue g_sulphurBottomDeckEvent59Part7Cue2EyeCues[7];
extern FaceCue g_sulphurBottomDeckEvent59Part7Cue2MouthCues[3];
extern FaceCue g_sulphurBottomDeckEvent59Part7Cue8EyeCues[4];
extern FaceCue g_sulphurBottomDeckEvent59Part7Cue8MouthCues[2];
extern SceneWord g_sulphurBottomEvent64CameraScript[];
extern SceneWord g_sulphurBottomEvent64RepeatCameraScript[];
extern EventStep g_sulphurBottomEvent64RepeatTimeline[3];
extern EventStep g_sulphurBottomEvent64Timeline[9];
extern CollisionShape g_townspersonYosyonkeAVariant2CollisionShape;
extern CollisionCylinder g_townspersonYosyonkeAVariant2ExtraCollisionShapes;
extern EntitySpawn g_tutorialArea0Actor[1];
extern EntitySpawn g_tutorialArea0ActorAfterFight[1];
#define g_viewMatrix (*(MATRIX *)FAST_MEMORY(0x1F800014))
#define g_cameraPosition (*(ShortVector *)FAST_MEMORY(0x1F800034))
extern uint16_t g_vramTextureFrameSequence[6];
extern uint32_t g_waitingMessageBoxes;
extern uint32_t g_weaponDevelopmentMessages[];
extern uint32_t g_yosyonkeAAutoNavAreas[24];
extern AutoNavMarker g_yosyonkeAAutoNavExits[46];
extern EntitySpawn g_yosyonkeAJoesLabSpawns[5];
extern EntitySpawn g_yosyonkeAJoesLabModel[1];
extern uint8_t g_zimmermanFirstSpawn[4];
extern uint8_t g_zimmermanNextSpawn[4];
extern PropData *g_afterForbiddenIslandPropsData;
extern CollisionShape g_appoAndDahCalbaniaCollisionShape;
extern CollisionCylinder g_appoAndDahCalbaniaExtraCollisionShapes[1];
extern int16_t g_appoAndDahCalbaniaLongRoute[66];
extern int16_t g_appoAndDahCalbaniaShortRoute[42];
extern CollisionShape g_appoAndDahFrontOfBaseCollisionShape;
extern CollisionCylinder g_appoAndDahFrontOfBaseExtraCollisionShapes;
extern CollisionShape g_appoAndDahEvent1DCollisionShape;
extern CollisionShape g_appoAndDahShotCollisionShape;
extern CollisionShape g_barrellOpeningPart2CollisionShape;
extern FaceCue g_barrellSceneAnimation0To2EyeCues[2];
extern FaceCue g_barrellSceneAnimation0To2MouthCues[6];
extern FaceCue g_barrellSceneAnimation12To14EyeCues[2];
extern FaceCue g_barrellSceneAnimation12To14MouthCues[19];
extern CollisionShape g_birdbotGlydesBaseACollisionShape;
extern uint8_t g_birdbotGlydesBaseAModels[8];
extern CollisionShape g_blitzkriegLandingCollisionShape;
extern uint32_t g_blitzkriegSpotDistances[2];
extern ActorFunc g_blitzkriegBurrowSteps[];
extern uint8_t g_blitzkriegSurfaceAttackChances[8];
extern FaceCue g_bluecherSceneAnimation0To2EyeCues[4];
extern FaceCue g_bluecherSceneAnimation0To2MouthCues[11];
extern FaceCue g_bluecherSceneAnimation12To14EyeCues[3];
extern FaceCue g_bluecherSceneAnimation12To14MouthCues[11];
extern signed char g_bolaFadeDelays[16];
extern ModelFunc g_breakableFloorStates[];
extern uint16_t g_calincaRuinsAppearingFloorTriggers[4];
extern uint32_t g_colorBurstColors[4];
extern ModelFunc g_crateGroundSteps[];
extern int16_t g_crumblingFloorRespawnDelays[4];
extern ActorFunc g_dataFlutterFireStates[];
extern const int16_t g_dataHomeSpot[4];
extern CollisionShape g_distantGatzCollisionShape;
extern uint32_t g_explosionTextures[9];
extern ExtendingBeamStyle g_extendingBeamStyles[3];
extern int16_t g_fireballBounceSpeeds[3][2];
extern CollisionShape g_gatzOpeningPart2CollisionShape;
extern CollisionShape g_glydeMissileCollisionShape;
extern CollisionCylinder g_glydeMissileExtraCollisionShapes[1];
extern uint8_t g_glydeNinoRoofAnimations[4];
extern CollisionShape g_glydeNinoRoofCollisionShape;
extern FaceAnimation g_glydeNinoRoofEyeAnimations[];
extern FaceAnimation g_glydeNinoRoofMouthAnimations[];
extern HoverGustaffPlacementData g_hoverGustaffPlacementData;
extern ActorFunc g_hoverGustaffStates[];
extern CollisionShape g_icefieldCapsuleCollisionShape;
extern uint8_t g_klaymoorAttackChoices[16];
extern ActorFunc g_klaymoorNinoRuinsSteps[];
extern uint8_t g_klaymoorVariantAttackChoices[8];
extern CollisionShape g_matrixBatteryShellCollisionShape;
extern uint16_t g_matrixBatteryShellGravities[4];
extern CollisionShape g_mimicCollisionShape;
extern CollisionCylinder g_mimicExtraCollisionShapes[1];
extern uint8_t g_mimicModel[4];
extern CollisionShape g_muttiCollisionShape;
extern uint16_t g_muttiDamagedShipSmokePoints[2][4];
extern CollisionShape g_ninoCrateWorkerCollisionShape[2];
#define g_playerAnimation (g_player.animation)
/* The texture coordinates of the four corners of the polygon being built, in the GPU's corner order. */
#define g_corner0Uv (*(uint16_t *)FAST_MEMORY(0x1F800160))
#define g_corner1Uv (*(uint16_t *)FAST_MEMORY(0x1F800162))
#define g_corner2Uv (*(uint16_t *)FAST_MEMORY(0x1F800164))
#define g_corner3Uv (*(uint16_t *)FAST_MEMORY(0x1F800166))
#define g_corner0U (*(uint8_t *)FAST_MEMORY(0x1F800160))
#define g_corner0V (*(uint8_t *)FAST_MEMORY(0x1F800161))
#define g_corner1U (*(uint8_t *)FAST_MEMORY(0x1F800162))
#define g_corner2V (*(uint8_t *)FAST_MEMORY(0x1F800165))
#define g_corner3U (*(uint8_t *)FAST_MEMORY(0x1F800166))
#define g_corner3V (*(uint8_t *)FAST_MEMORY(0x1F800167))
#define g_polygonClut (*(uint16_t *)FAST_MEMORY(0x1F800178))
#define g_polygonTpage (*(uint16_t *)FAST_MEMORY(0x1F80017A))
/* The clut and the texture page as one word. */
#define g_polygonTexture (*(uint32_t *)FAST_MEMORY(0x1F800178))
#define g_polygonAverageScreenY (*(uint16_t *)FAST_MEMORY(0x1F8001D6))
/* What the GTE leaves for the polygon's two triangle halves: their facing, or in some drawers the projection flags. */
#define g_polygonFirstHalfFacing (*(int *)FAST_MEMORY(0x1F8001E8))
#define g_polygonSecondHalfFacing (*(int *)FAST_MEMORY(0x1F8001EC))
/* The GTE flags of a single projection, in the same word as g_polygonFirstHalfFacing. */
#define g_projectionFlags (*(int *)FAST_MEMORY(0x1F8001E8))
extern RollPathPoint g_rollAbandonedMineArea0Path[];
extern RollPathPoint g_rollAbandonedMineArea1Path[];
extern CollisionShape g_rollVariant1CollisionShape;
extern CollisionShape g_rollingBombCollisionShape;
extern CollisionShape g_saulKadaRuinsFlameJetCollisionShape;
extern CollisionShape g_saulKadaRuinsKeyVariant3CollisionShape;
extern CollisionShape g_seraSecondFormFloorTestShape;
extern CollisionShape g_seraSecondFormVariant3CollisionShape;
extern FaceAnimation g_seraSecondFormVariant3EyeAnimations[];
extern FaceAnimation g_seraSecondFormVariant3MouthAnimations[];
extern signed char g_servbotBounceWaitTimes[16];
extern ActorFunc g_servbotCommonStates[];
extern uint16_t g_servbotExtraTumbleSpeeds[16];
extern ActorFunc g_servbotRouteSteps[];
extern ActorFunc g_servbotStates[];
extern uint16_t g_servbotReplaceSounds[4];
extern CollisionShape g_servbotThrowerCollisionShape;
extern CollisionCylinder g_servbotThrowerExtraCollisionShapes[1];
extern ActorFunc g_shuStates[];
extern uint32_t g_sulphurBottomDeckSpriteRowFrameUVs[4];
extern FaceCue g_teiselSceneAnimation9To11EyeCues[5];
extern FaceCue g_teiselSceneAnimation9To11MouthCues[8];
extern HitRecord *g_thrownGoodsData;
extern CollisionShape g_toyDuckCollisionShape;
extern CollisionCylinder g_toyDuckExtraCollisionShapes[1];
extern ModelFunc g_toyDuckStates[];
extern signed char g_wojigaironShotJitter[4];
extern uint8_t g_wojigaironLaunchHomingOrbsStatsRows[4];
extern uint8_t g_wojigaironSprayFlameAtPlayerStatsRows[4];
extern SceneVariantPair g_flutterAExitArrivals[];
extern SceneTrackEasing *g_sceneTrackEasings[];
extern PlacementStyle g_sulphurBottomDeckSpriteRowStyles[];
extern PlacementStyle g_sulphurBottomDeckRaisedSpriteRowStyles[];
extern CollisionShape g_shiningLaserCollisionShape;
extern CollisionShape g_barrellEndingCollisionShape;
extern SmallEntity g_smallEntities[32];
extern PlayerStateFunc g_playerStates[];
extern Camera g_cameraState;

#include "background_layers.h"
#include "message_window.h"
#include "controller.h"
#include "runtime_startup.h"
#include "collision_links.h"
#include "minimap_runtime_state.h"
#include "stage_event_reset.h"
#include "save_state_views.h"
#include "main_vram_staging.h"
#define g_controller1PressedLow8 (*(uint8_t *)(void *)&g_controller1.pressed)
#define g_controller1HeldLow8 (*(uint8_t *)(void *)&g_controller1.held)

#include "screen_fade_state.h"
#include "main_flow_functions.h"
#include "formation_state.h"
#endif
