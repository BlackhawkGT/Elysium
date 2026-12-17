#include "birdbot_dock_scene.h"
#include "birdbot_glydes_base_b.h"
#include "bola_calls.h"
#include "character_functions.h"
#include "state_tables.h"
#include "birdbot_pilot.h"
#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_steps.h"
#include "birdbot_movement.h"
#include "teisel_train_scenes.h"
#include "birdbot_defense_setup.h"
#include "birdbot.h"
#include "collision_shape.h"
#include "scalar_types.h"
#include "actor_2c_icefield.h"

void Birdbot_NinoRoofScene_Variant3_Run(Actor *self);
void Birdbot_Stage1802_NinoRoofScene_Variant3_Run(Actor *self);
void Birdbot_NinoRoofScene_Variant2_Run(Actor *self);
void Birdbot_NinoRoofScene_Variant2_Init(Actor *self);
void Birdbot_GlydesBaseB_Run(Actor *self);
void Birdbot_GlydesBaseA_Run(struct Actor *self);
void Birdbot_GlydesBaseB_Init(Actor *self);
void Birdbot_DefensePlatformC_InitKind(Actor *self);
void Birdbot_SetRandomWaitTimer(Actor *self);
void GlydesBaseEnemy_CreateAndHoldModel(Actor *self);
void GlydesBaseEnemy_RemoveHeldModel(Actor *self);
void Birdbot_GlydesBaseA_Init(Actor *self);
void Birdbot_FlyingShipDockScene_Init(Actor *self);
void Birdbot_NinoRoofScene_Variant3_Init(Actor *self);
void Birdbot_Stage1802_NinoRoofScene_Variant3_Init(Actor *self);
void Birdbot_TrainScenes_RunAction(Actor *self, void *track, EventScene *scene);

/* 0x800FA04C */
ActorFunc g_birdbotGlydesBaseBStates[] = {
    Birdbot_GlydesBaseB_Init,
    Birdbot_GlydesBaseB_Run,
};

/* 0x80107450 in DAT/ST1802T.BIN */
ActorFunc g_birdbotNinoRoofSceneVariant2States[] = {
    Birdbot_NinoRoofScene_Variant2_Init,
    Birdbot_NinoRoofScene_Variant2_Run,
};

/* 0x8010232C in DAT/ST3001T.BIN */
ActorFunc g_glydesBaseEnemySteps[] = {
    Birdbot_SetRandomWaitTimer,
    GlydesBaseEnemy_CreateAndHoldModel,
    GlydesBaseEnemy_RemoveHeldModel,
    GlydesBaseEnemy_TurnAround,
};

/* 0x8010236C in DAT/ST3001T.BIN */
ActorFunc g_birdbotGlydesBaseAStates[] = {
    Birdbot_GlydesBaseA_Init,
    Birdbot_GlydesBaseA_Run,
};

/* 0x801070F0 in DAT/ST1703T.BIN */
ActorFunc g_birdbotFlyingShipDockSceneStates[] = {
    Birdbot_FlyingShipDockScene_Init,
    Birdbot_FlyingShipDockScene_Run,
};

/* 0x80107504 in DAT/ST1802T.BIN */
ActorFunc g_birdbotNinoRoofSceneVariant3States[] = {
    Birdbot_NinoRoofScene_Variant3_Init,
    Birdbot_NinoRoofScene_Variant3_Run,
};

ActorFunc g_stage1802BirdbotNinoRoofSceneVariant3States[] = {
    Birdbot_Stage1802_NinoRoofScene_Variant3_Init,
    Birdbot_Stage1802_NinoRoofScene_Variant3_Run,
};

void Birdbot_CalincaTundra_Init(Actor *self);
void Birdbot_SpinningFall(Actor *self);
void Birdbot_BackAwayZigzag(Actor *self);
void Birdbot_CalincaTundra_DashAtPlayer(Actor *self);
void Birdbot_TurnQuarter(Actor *self);
void Birdbot_Fall(Actor *self);
void Birdbot_HopAndFall(Actor *self);
void Birdbot_InitVariant3(Actor *self);
void GlydesBaseEnemy_Update(Actor *self);
void BirdbotPilot_RemoveAndDecrementCount(Actor *self);
void Birdbot_StepBackThenIdle(Actor *self);
void Birdbot_ChaseTarget(Actor *self);
void Birdbot_FlankTarget(Actor *self);
void Birdbot_TurnAfterWallHit(Actor *self);
void Birdbot_ApproachAndLaunchObject(Actor *self);
void Birdbot_TurnToTargetAndAnimate(Actor *self);
void Birdbot_PlayAnimation11WithSound(Actor *self);
void Birdbot_Variant1_DashAtPlayer(Actor *self);
void Birdbot_Variant1_TurnQuarter(Actor *self);
void Birdbot_Variant1_Fall(Actor *self);
void Birdbot_DropWithSound(Actor *self);
void Birdbot_DescendHoverAndLand(Actor *self);
void Birdbot_LandThenRecover(Actor *self);
void Birdbot_WaitUntilFreed(Actor *self);
void Birdbot_RideBesideParent(Actor *self);
void Birdbot_JumpUpAndFlyOff(Actor *self);
void Birdbot_PickUpGlydeBomb(Actor *self);
void Birdbot_CarryGlydeBomb(Actor *self);
void Birdbot_ReleaseGlydeBomb(Actor *self);
void Birdbot_SpinRandomDirection(Actor *self);
void Birdbot_FlyThenLand(Actor *self);

/* 0x800FD5CC in DAT/ST0E01T.BIN */
ActorFunc g_birdbotCalincaTundraSteps[] = {
    Birdbot_SpinningFall, Birdbot_BackAwayZigzag, Birdbot_CalincaTundra_DashAtPlayer,
    Birdbot_TurnQuarter,  Birdbot_Fall,           Birdbot_HopAndFall,
};

/* 0x800FD5E4 in DAT/ST0E01T.BIN */
uint8_t g_unusedBirdbotCalincaTundraWanderTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};

/* 0x8010231C in DAT/ST3001T.BIN */
ActorFunc g_birdbotVariant3States[] = {
    Birdbot_InitVariant3,
    GlydesBaseEnemy_Update,
    BirdbotPilot_RemoveAndDecrementCount,
};

/* 0x80102328 in DAT/ST3001T.BIN */
uint8_t g_unusedBirdbotVariant3Bytes[4] = {
    1,
    9,
    10,
    11,
};

/* 0x801049E0 in DAT/ST15T.BIN */
ActorFunc g_birdbotVariant1Steps[] = {
    Birdbot_StepBackThenIdle,
    Birdbot_ChaseTarget,
    Birdbot_FlankTarget,
    Birdbot_TurnAfterWallHit,
    Birdbot_ApproachAndLaunchObject,
    Birdbot_TurnToTargetAndAnimate,
    Birdbot_PlayAnimation11WithSound,
    Birdbot_Variant1_DashAtPlayer,
    Birdbot_Variant1_TurnQuarter,
    Birdbot_Variant1_Fall,
    Birdbot_DropWithSound,
    Birdbot_DescendHoverAndLand,
    Birdbot_LandThenRecover,
    Birdbot_WaitUntilFreed,
    Birdbot_RideBesideParent,
};

/* 0x80104A1C in DAT/ST15T.BIN */
int16_t g_unusedBirdbotVariant1Halfwords[6] = {
    512, 0, 256, 0, 256, 0,
};

/* 0x80107418 in DAT/ST1802T.BIN */
ActorFunc g_birdbotNinoRoofVariant1Steps[] = {
    Birdbot_JumpUpAndFlyOff,
    Birdbot_PickUpGlydeBomb,
    Birdbot_CarryGlydeBomb,
    Birdbot_ReleaseGlydeBomb,
    Birdbot_SpinRandomDirection,
    Birdbot_FlyThenLand,
    DoNothing,
};

/* 0x80107434 in DAT/ST1802T.BIN */
uint8_t g_unusedBirdbotNinoRoofVariant1WanderTimes[16] = { 60, 30, 60, 90, 60, 30, 60, 90,
                                                           30, 60, 90, 60, 30, 60, 90, 60 };

void Birdbot_TrainScenes_Init(Actor *self, void *data, EventScene *scene);
void Birdbot_GlydesBaseB_Variant0(Actor *self);
void Birdbot_GlydesBaseB_Variant1(Actor *self);
void Birdbot_GlydesBaseB_Variant2(Actor *self);
void Birdbot_GlydesBaseB_Variant3(Actor *self);
void Birdbot_CalincaTundra_Carried(Actor *self);
void Birdbot_RollAndBounce(Actor *self);
void Birdbot_DefensePlatformC_TalkAtCueTime60(Actor *self);
void Birdbot_DoNothing(void *unused);
void Birdbot_DefensePlatformC_TakeHitOnCues(Actor *self);
void Birdbot_DefensePlatformC_TalkAtCueTime206(Actor *self);
void Birdbot_DefensePlatformC_TalkAtCueTime306(Actor *self);
void Birdbot_DoNothing2(Actor *self);
void Birdbot_DoNothing3(Actor *self);
void Birdbot_Carried(Actor *self);
void Birdbot_Variant1_Carried(Actor *self);
void Birdbot_NinoRoofScene_Variant3_HopAndTurn(Actor *self);
void Birdbot_NinoRoofScene_Variant3_WalkTurnSlightlyThenSmoke(Actor *self);
void Birdbot_NinoRoofScene_Variant3_WalkTurnFartherThenSmoke(Actor *self);

/* 0x800EE934 in DAT/ST5301T.BIN */
ActorDataSceneFunc g_birdbotTrainScenesStates[] = {
    Birdbot_TrainScenes_Init,
    Birdbot_TrainScenes_RunAction,
};

/* 0x800FA05C */
ActorFunc g_birdbotGlydesBaseBVariants[] = {
    Birdbot_GlydesBaseB_Variant0,
    Birdbot_GlydesBaseB_Variant1,
    Birdbot_GlydesBaseB_Variant2,
    Birdbot_GlydesBaseB_Variant3,
};

/* 0x800FD5F4 in DAT/ST0E01T.BIN */
ActorFunc g_birdbotCalincaTundraCarrySteps[] = {
    Birdbot_CalincaTundra_Carried,
    Birdbot_RollAndBounce,
};

/* 0x800FFC0C in DAT/ST1902T.BIN */
Handler g_birdbotDefensePlatformCVariants[] = {
    Birdbot_DefensePlatformC_TalkAtCueTime60,
    Birdbot_DoNothing,
    Birdbot_DefensePlatformC_TakeHitOnCues,
    Birdbot_DefensePlatformC_TalkAtCueTime206,
    Birdbot_DefensePlatformC_TalkAtCueTime306,
    Birdbot_DoNothing2,
    Birdbot_DoNothing3,
};

/* 0x80104954 in DAT/ST15T.BIN */
ActorFunc g_birdbotCarrySteps[] = {
    Birdbot_Carried,
    Birdbot_RollAndBounce,
};

/* 0x80104A28 in DAT/ST15T.BIN */
ActorFunc g_birdbotVariant1CarrySteps[] = {
    Birdbot_Variant1_Carried,
    BirdbotPilot_FallAfterThrow,
};

/* 0x80107518 in DAT/ST1802T.BIN */
ActorFunc g_birdbotNinoRoofSceneVariant3RunVariants[] = {
    Birdbot_NinoRoofScene_Variant3_HopAndTurn,
    Birdbot_NinoRoofScene_Variant3_WalkTurnSlightlyThenSmoke,
    Birdbot_NinoRoofScene_Variant3_WalkTurnFartherThenSmoke,
    Birdbot_DoNothing2,
};

/* 0x800FFBF4 in DAT/ST1902T.BIN */
ActorFunc g_birdbotDefensePlatformCStates[] = {
    Birdbot_DefensePlatformC_InitKind,
    Birdbot_DefensePlatformC_RunVariant,
};

void Birdbot_NinoRoofScene_Variant0_Talk(Actor *self, EventScene *scene);
void Birdbot_NinoRoofScene_Variant2_TalkTwice(Actor *self, EventScene *scene);
void Birdbot_NinoRoofScene_Variant3_Talk(Actor *self, EventScene *scene);
void Birdbot_NinoRoofScene_Variant4_Talk(Actor *self, EventScene *scene);

/* 0x80107484 in DAT/ST1802T.BIN */
Handler g_birdbotNinoRoofSceneVariant0Cues[] = {
    Birdbot_DoNothing,
    Birdbot_NinoRoofScene_Variant0_Talk,
    Birdbot_DoNothing,
    Birdbot_DoNothing,
};

/* 0x80107494 in DAT/ST1802T.BIN */
Handler g_birdbotNinoRoofSceneVariant2Cues[] = {
    Birdbot_DoNothing,
    Birdbot_NinoRoofScene_Variant2_TalkTwice,
    Birdbot_DoNothing,
    Birdbot_DoNothing,
};

/* 0x801074A4 in DAT/ST1802T.BIN */
Handler g_birdbotNinoRoofSceneVariant3Cues[] = {
    Birdbot_DoNothing,
    Birdbot_NinoRoofScene_Variant3_Talk,
    Birdbot_DoNothing,
    Birdbot_DoNothing,
};

/* 0x801074B4 in DAT/ST1802T.BIN */
Handler g_birdbotNinoRoofSceneVariant4Cues[] = {
    Birdbot_DoNothing,
    Birdbot_NinoRoofScene_Variant4_Talk,
    Birdbot_DoNothing,
    Birdbot_DoNothing,
};

void Birdbot_FlyingShipDockScene_Variant0(Actor *self);
void Birdbot_FlyingShipDockScene_Variant0_2(Actor *self);
void Birdbot_FlyingShipDockScene_SwapPartsOnCue(Actor *self);
void Birdbot_DoNothing4(Actor *self);

/* 0x80107108 in DAT/ST1703T.BIN */
Handler g_birdbotFlyingShipDockSceneVariants[] = {
    Birdbot_FlyingShipDockScene_Variant0,
    Birdbot_FlyingShipDockScene_Variant0_2,
    Birdbot_DoNothing,
    Birdbot_DoNothing2,
    Birdbot_FlyingShipDockScene_SwapPartsOnCue,
    Birdbot_DoNothing3,
    Birdbot_DoNothing4,
};

void Birdbot_CalincaTundra_RunStep(Actor *self);
void Birdbot_CalincaTundra_RunCarriedStep(Actor *self);

/* 0x800FD5BC in DAT/ST0E01T.BIN */
ActorFunc g_birdbotCalincaTundraStates[3] = {
    Birdbot_CalincaTundra_Init,
    Birdbot_CalincaTundra_RunStep,
    Birdbot_CalincaTundra_RunCarriedStep,
};

/* 0x800FD5C8 in DAT/ST0E01T.BIN */
uint8_t g_unusedBirdbotCalincaTundraBytes[4] = {
    1,
    9,
    10,
    11,
};

void Birdbot_TrainScenes_StartAnimation1(Actor *self, void *data, EventScene *scene);

/* 0x800EE93C */
ActorDataSceneFunc g_birdbotTrainScenesActions[3] = {
    0,
    Birdbot_TrainScenes_StartAnimation1,
    0,
};

/* 0x800FA040 */
CollisionShape g_birdbotGlydesBaseBCollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x800FA054 */
uint8_t g_birdbotGlydesBaseBModels[4] = {
    0,
    0,
    0,
    0,
};

/* 0x800FD5A4 */
CollisionShape g_birdbotCalincaTundraCollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x800FD5FC */
uint8_t g_birdbotCalincaTundraCryDelays[64] = {
    45, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 60, 0, 0, 0,
    60, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 30, 0, 0, 0, 45, 0, 0, 0, 90, 0, 0, 0, 60, 0, 0, 0,
};

/* 0x800FD63C - zero bytes nothing reads */
uint8_t g_unusedBirdbotCalincaTundraZeroBytes[24] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x8010233C */
ReturnSpot g_glydesBaseEnemyReturnSpots[6] = {
    { 64520, 2384, 2730 }, { 64456, 2504, 2730 }, { 64520, 2224, 3413 },
    { 64456, 2104, 3413 }, { 64328, 2032, 0 },    { 64184, 2032, 0 },
};

/* 0x80102398 */
uint16_t g_birdbotPilotBlinkParts[6] = {
    10, 14, 11, 15, 9, 13,
};

/* 0x80104904 in DAT/ST15T.BIN */
CollisionShape g_birdbotVariant0CollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x8010495C in DAT/ST15T.BIN */
uint8_t g_birdbotCryDelays[64] = {
    45, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 60, 0, 0, 0,
    60, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 30, 0, 0, 0, 45, 0, 0, 0, 90, 0, 0, 0, 60, 0, 0, 0,
};

/* 0x801049A8 in DAT/ST15T.BIN */
CollisionCylinder g_birdbotBesideParentExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

/* 0x801049C0 in DAT/ST15T.BIN */
int16_t g_birdbotCloseRanges[6] = {
    160, 64, 64, 64, 64, 0,
};

/* 0x801073F8 */
CollisionCylinder g_birdbotNinoRoofVariant1ExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

void Birdbot_AttachModel(Actor *self);

/* JP 0x800B1150; US 0x800B1164 in COMMON/DEMO.BIN */
ActorFunc g_birdbotDemoStates[] = {
    Birdbot_AttachModel,
    Birdbot_Animate,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_birdbot_data[] = {
    {"COMMON/DEMO.BIN", (void *)&g_birdbotDemoStates, sizeof(g_birdbotDemoStates)},
    {"DAT/ST0E01T.BIN", (void *)&g_birdbotCalincaTundraCarrySteps, sizeof(g_birdbotCalincaTundraCarrySteps)},
    {"DAT/ST0E01T.BIN", (void *)&g_birdbotCalincaTundraCollisionShape, sizeof(g_birdbotCalincaTundraCollisionShape)},
    {"DAT/ST0E01T.BIN", (void *)&g_birdbotCalincaTundraCryDelays, sizeof(g_birdbotCalincaTundraCryDelays)},
    {"DAT/ST0E01T.BIN", (void *)&g_birdbotCalincaTundraStates, sizeof(g_birdbotCalincaTundraStates)},
    {"DAT/ST0E01T.BIN", (void *)&g_birdbotCalincaTundraSteps, sizeof(g_birdbotCalincaTundraSteps)},
    {"DAT/ST0E01T.BIN", (void *)&g_unusedBirdbotCalincaTundraBytes, sizeof(g_unusedBirdbotCalincaTundraBytes)},
    {"DAT/ST0E01T.BIN", (void *)&g_unusedBirdbotCalincaTundraWanderTimes, sizeof(g_unusedBirdbotCalincaTundraWanderTimes)},
    {"DAT/ST0E01T.BIN", (void *)&g_unusedBirdbotCalincaTundraZeroBytes, sizeof(g_unusedBirdbotCalincaTundraZeroBytes)},
    {"DAT/ST0E02T.BIN", (void *)&g_birdbotCalincaTundraCarrySteps, sizeof(g_birdbotCalincaTundraCarrySteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_birdbotCalincaTundraCollisionShape, sizeof(g_birdbotCalincaTundraCollisionShape)},
    {"DAT/ST0E02T.BIN", (void *)&g_birdbotCalincaTundraCryDelays, sizeof(g_birdbotCalincaTundraCryDelays)},
    {"DAT/ST0E02T.BIN", (void *)&g_birdbotCalincaTundraStates, sizeof(g_birdbotCalincaTundraStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_birdbotCalincaTundraSteps, sizeof(g_birdbotCalincaTundraSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_unusedBirdbotCalincaTundraBytes, sizeof(g_unusedBirdbotCalincaTundraBytes)},
    {"DAT/ST0E02T.BIN", (void *)&g_unusedBirdbotCalincaTundraWanderTimes, sizeof(g_unusedBirdbotCalincaTundraWanderTimes)},
    {"DAT/ST0E02T.BIN", (void *)&g_unusedBirdbotCalincaTundraZeroBytes, sizeof(g_unusedBirdbotCalincaTundraZeroBytes)},
    {"DAT/ST0ET.BIN", (void *)&g_birdbotCalincaTundraCarrySteps, sizeof(g_birdbotCalincaTundraCarrySteps)},
    {"DAT/ST0ET.BIN", (void *)&g_birdbotCalincaTundraCollisionShape, sizeof(g_birdbotCalincaTundraCollisionShape)},
    {"DAT/ST0ET.BIN", (void *)&g_birdbotCalincaTundraCryDelays, sizeof(g_birdbotCalincaTundraCryDelays)},
    {"DAT/ST0ET.BIN", (void *)&g_birdbotCalincaTundraStates, sizeof(g_birdbotCalincaTundraStates)},
    {"DAT/ST0ET.BIN", (void *)&g_birdbotCalincaTundraSteps, sizeof(g_birdbotCalincaTundraSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_unusedBirdbotCalincaTundraBytes, sizeof(g_unusedBirdbotCalincaTundraBytes)},
    {"DAT/ST0ET.BIN", (void *)&g_unusedBirdbotCalincaTundraWanderTimes, sizeof(g_unusedBirdbotCalincaTundraWanderTimes)},
    {"DAT/ST0ET.BIN", (void *)&g_unusedBirdbotCalincaTundraZeroBytes, sizeof(g_unusedBirdbotCalincaTundraZeroBytes)},
    {"DAT/ST15T.BIN", (void *)&g_birdbotBesideParentExtraCollisionShapes, sizeof(g_birdbotBesideParentExtraCollisionShapes)},
    {"DAT/ST15T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST15T.BIN", (void *)&g_birdbotCloseRanges, sizeof(g_birdbotCloseRanges)},
    {"DAT/ST15T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST15T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST15T.BIN", (void *)&g_birdbotVariant1CarrySteps, sizeof(g_birdbotVariant1CarrySteps)},
    {"DAT/ST15T.BIN", (void *)&g_birdbotVariant1Steps, sizeof(g_birdbotVariant1Steps)},
    {"DAT/ST15T.BIN", (void *)&g_unusedBirdbotVariant1Halfwords, sizeof(g_unusedBirdbotVariant1Halfwords)},
    {"DAT/ST16T.BIN", (void *)&g_birdbotBesideParentExtraCollisionShapes, sizeof(g_birdbotBesideParentExtraCollisionShapes)},
    {"DAT/ST16T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST16T.BIN", (void *)&g_birdbotCloseRanges, sizeof(g_birdbotCloseRanges)},
    {"DAT/ST16T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST16T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST16T.BIN", (void *)&g_birdbotVariant1CarrySteps, sizeof(g_birdbotVariant1CarrySteps)},
    {"DAT/ST16T.BIN", (void *)&g_birdbotVariant1Steps, sizeof(g_birdbotVariant1Steps)},
    {"DAT/ST16T.BIN", (void *)&g_unusedBirdbotVariant1Halfwords, sizeof(g_unusedBirdbotVariant1Halfwords)},
    {"DAT/ST1703T.BIN", (void *)&g_birdbotBesideParentExtraCollisionShapes, sizeof(g_birdbotBesideParentExtraCollisionShapes)},
    {"DAT/ST1703T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST1703T.BIN", (void *)&g_birdbotCloseRanges, sizeof(g_birdbotCloseRanges)},
    {"DAT/ST1703T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST1703T.BIN", (void *)&g_birdbotFlyingShipDockSceneStates, sizeof(g_birdbotFlyingShipDockSceneStates)},
    {"DAT/ST1703T.BIN", (void *)&g_birdbotFlyingShipDockSceneVariants, sizeof(g_birdbotFlyingShipDockSceneVariants)},
    {"DAT/ST1703T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_birdbotVariant1CarrySteps, sizeof(g_birdbotVariant1CarrySteps)},
    {"DAT/ST1703T.BIN", (void *)&g_birdbotVariant1Steps, sizeof(g_birdbotVariant1Steps)},
    {"DAT/ST1703T.BIN", (void *)&g_unusedBirdbotVariant1Halfwords, sizeof(g_unusedBirdbotVariant1Halfwords)},
    {"DAT/ST1704T.BIN", (void *)&g_birdbotBesideParentExtraCollisionShapes, sizeof(g_birdbotBesideParentExtraCollisionShapes)},
    {"DAT/ST1704T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST1704T.BIN", (void *)&g_birdbotCloseRanges, sizeof(g_birdbotCloseRanges)},
    {"DAT/ST1704T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST1704T.BIN", (void *)&g_birdbotFlyingShipDockSceneStates, sizeof(g_birdbotFlyingShipDockSceneStates)},
    {"DAT/ST1704T.BIN", (void *)&g_birdbotFlyingShipDockSceneVariants, sizeof(g_birdbotFlyingShipDockSceneVariants)},
    {"DAT/ST1704T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST1704T.BIN", (void *)&g_birdbotVariant1CarrySteps, sizeof(g_birdbotVariant1CarrySteps)},
    {"DAT/ST1704T.BIN", (void *)&g_birdbotVariant1Steps, sizeof(g_birdbotVariant1Steps)},
    {"DAT/ST1704T.BIN", (void *)&g_unusedBirdbotVariant1Halfwords, sizeof(g_unusedBirdbotVariant1Halfwords)},
    {"DAT/ST1706T.BIN", (void *)&g_birdbotBesideParentExtraCollisionShapes, sizeof(g_birdbotBesideParentExtraCollisionShapes)},
    {"DAT/ST1706T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST1706T.BIN", (void *)&g_birdbotCloseRanges, sizeof(g_birdbotCloseRanges)},
    {"DAT/ST1706T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST1706T.BIN", (void *)&g_birdbotFlyingShipDockSceneStates, sizeof(g_birdbotFlyingShipDockSceneStates)},
    {"DAT/ST1706T.BIN", (void *)&g_birdbotFlyingShipDockSceneVariants, sizeof(g_birdbotFlyingShipDockSceneVariants)},
    {"DAT/ST1706T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST1706T.BIN", (void *)&g_birdbotVariant1CarrySteps, sizeof(g_birdbotVariant1CarrySteps)},
    {"DAT/ST1706T.BIN", (void *)&g_birdbotVariant1Steps, sizeof(g_birdbotVariant1Steps)},
    {"DAT/ST1706T.BIN", (void *)&g_unusedBirdbotVariant1Halfwords, sizeof(g_unusedBirdbotVariant1Halfwords)},
    {"DAT/ST17T.BIN", (void *)&g_birdbotBesideParentExtraCollisionShapes, sizeof(g_birdbotBesideParentExtraCollisionShapes)},
    {"DAT/ST17T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST17T.BIN", (void *)&g_birdbotCloseRanges, sizeof(g_birdbotCloseRanges)},
    {"DAT/ST17T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST17T.BIN", (void *)&g_birdbotFlyingShipDockSceneStates, sizeof(g_birdbotFlyingShipDockSceneStates)},
    {"DAT/ST17T.BIN", (void *)&g_birdbotFlyingShipDockSceneVariants, sizeof(g_birdbotFlyingShipDockSceneVariants)},
    {"DAT/ST17T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST17T.BIN", (void *)&g_birdbotVariant1CarrySteps, sizeof(g_birdbotVariant1CarrySteps)},
    {"DAT/ST17T.BIN", (void *)&g_birdbotVariant1Steps, sizeof(g_birdbotVariant1Steps)},
    {"DAT/ST17T.BIN", (void *)&g_unusedBirdbotVariant1Halfwords, sizeof(g_unusedBirdbotVariant1Halfwords)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneVariant0Cues, sizeof(g_birdbotNinoRoofSceneVariant0Cues)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2Cues, sizeof(g_birdbotNinoRoofSceneVariant2Cues)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2States, sizeof(g_birdbotNinoRoofSceneVariant2States)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3Cues, sizeof(g_birdbotNinoRoofSceneVariant3Cues)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneVariant4Cues, sizeof(g_birdbotNinoRoofSceneVariant4Cues)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofVariant1ExtraCollisionShapes, sizeof(g_birdbotNinoRoofVariant1ExtraCollisionShapes)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofVariant1Steps, sizeof(g_birdbotNinoRoofVariant1Steps)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST1802T.BIN", (void *)&g_stage1802BirdbotNinoRoofSceneVariant3States, sizeof(g_stage1802BirdbotNinoRoofSceneVariant3States)},
    {"DAT/ST1802T.BIN", (void *)&g_unusedBirdbotNinoRoofVariant1WanderTimes, sizeof(g_unusedBirdbotNinoRoofVariant1WanderTimes)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant0Cues, sizeof(g_birdbotNinoRoofSceneVariant0Cues)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2Cues, sizeof(g_birdbotNinoRoofSceneVariant2Cues)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2States, sizeof(g_birdbotNinoRoofSceneVariant2States)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3Cues, sizeof(g_birdbotNinoRoofSceneVariant3Cues)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3RunVariants, sizeof(g_birdbotNinoRoofSceneVariant3RunVariants)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3States, sizeof(g_birdbotNinoRoofSceneVariant3States)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant4Cues, sizeof(g_birdbotNinoRoofSceneVariant4Cues)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofVariant1ExtraCollisionShapes, sizeof(g_birdbotNinoRoofVariant1ExtraCollisionShapes)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofVariant1Steps, sizeof(g_birdbotNinoRoofVariant1Steps)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST1804T.BIN", (void *)&g_unusedBirdbotNinoRoofVariant1WanderTimes, sizeof(g_unusedBirdbotNinoRoofVariant1WanderTimes)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant0Cues, sizeof(g_birdbotNinoRoofSceneVariant0Cues)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2Cues, sizeof(g_birdbotNinoRoofSceneVariant2Cues)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2States, sizeof(g_birdbotNinoRoofSceneVariant2States)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3Cues, sizeof(g_birdbotNinoRoofSceneVariant3Cues)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3RunVariants, sizeof(g_birdbotNinoRoofSceneVariant3RunVariants)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3States, sizeof(g_birdbotNinoRoofSceneVariant3States)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant4Cues, sizeof(g_birdbotNinoRoofSceneVariant4Cues)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofVariant1ExtraCollisionShapes, sizeof(g_birdbotNinoRoofVariant1ExtraCollisionShapes)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofVariant1Steps, sizeof(g_birdbotNinoRoofVariant1Steps)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST18T.BIN", (void *)&g_unusedBirdbotNinoRoofVariant1WanderTimes, sizeof(g_unusedBirdbotNinoRoofVariant1WanderTimes)},
    {"DAT/ST1902T.BIN", (void *)&g_birdbotDefensePlatformCStates, sizeof(g_birdbotDefensePlatformCStates)},
    {"DAT/ST1902T.BIN", (void *)&g_birdbotDefensePlatformCVariants, sizeof(g_birdbotDefensePlatformCVariants)},
    {"DAT/ST19T.BIN", (void *)&g_birdbotDefensePlatformCStates, sizeof(g_birdbotDefensePlatformCStates)},
    {"DAT/ST19T.BIN", (void *)&g_birdbotDefensePlatformCVariants, sizeof(g_birdbotDefensePlatformCVariants)},
    {"DAT/ST1F01T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST1F01T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST1F01T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST1F02T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST1FT.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST1FT.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST1FT.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotBesideParentExtraCollisionShapes, sizeof(g_birdbotBesideParentExtraCollisionShapes)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotCloseRanges, sizeof(g_birdbotCloseRanges)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotGlydesBaseAStates, sizeof(g_birdbotGlydesBaseAStates)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotPilotBlinkParts, sizeof(g_birdbotPilotBlinkParts)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotVariant1CarrySteps, sizeof(g_birdbotVariant1CarrySteps)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotVariant1Steps, sizeof(g_birdbotVariant1Steps)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotVariant3States, sizeof(g_birdbotVariant3States)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseEnemyReturnSpots, sizeof(g_glydesBaseEnemyReturnSpots)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseEnemySteps, sizeof(g_glydesBaseEnemySteps)},
    {"DAT/ST3001T.BIN", (void *)&g_unusedBirdbotVariant1Halfwords, sizeof(g_unusedBirdbotVariant1Halfwords)},
    {"DAT/ST3001T.BIN", (void *)&g_unusedBirdbotVariant3Bytes, sizeof(g_unusedBirdbotVariant3Bytes)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotBesideParentExtraCollisionShapes, sizeof(g_birdbotBesideParentExtraCollisionShapes)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotCloseRanges, sizeof(g_birdbotCloseRanges)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotGlydesBaseAStates, sizeof(g_birdbotGlydesBaseAStates)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotPilotBlinkParts, sizeof(g_birdbotPilotBlinkParts)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotVariant1CarrySteps, sizeof(g_birdbotVariant1CarrySteps)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotVariant1Steps, sizeof(g_birdbotVariant1Steps)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotVariant3States, sizeof(g_birdbotVariant3States)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseEnemyReturnSpots, sizeof(g_glydesBaseEnemyReturnSpots)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseEnemySteps, sizeof(g_glydesBaseEnemySteps)},
    {"DAT/ST30T.BIN", (void *)&g_unusedBirdbotVariant1Halfwords, sizeof(g_unusedBirdbotVariant1Halfwords)},
    {"DAT/ST30T.BIN", (void *)&g_unusedBirdbotVariant3Bytes, sizeof(g_unusedBirdbotVariant3Bytes)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotBesideParentExtraCollisionShapes, sizeof(g_birdbotBesideParentExtraCollisionShapes)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotCarrySteps, sizeof(g_birdbotCarrySteps)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotCloseRanges, sizeof(g_birdbotCloseRanges)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotCryDelays, sizeof(g_birdbotCryDelays)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotGlydesBaseBCollisionShape, sizeof(g_birdbotGlydesBaseBCollisionShape)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotGlydesBaseBModels, sizeof(g_birdbotGlydesBaseBModels)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotGlydesBaseBStates, sizeof(g_birdbotGlydesBaseBStates)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotGlydesBaseBVariants, sizeof(g_birdbotGlydesBaseBVariants)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotVariant0CollisionShape, sizeof(g_birdbotVariant0CollisionShape)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotVariant1CarrySteps, sizeof(g_birdbotVariant1CarrySteps)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotVariant1Steps, sizeof(g_birdbotVariant1Steps)},
    {"DAT/ST31T.BIN", (void *)&g_unusedBirdbotVariant1Halfwords, sizeof(g_unusedBirdbotVariant1Halfwords)},
    {"DAT/ST5301T.BIN", (void *)&g_birdbotTrainScenesActions, sizeof(g_birdbotTrainScenesActions)},
    {"DAT/ST5301T.BIN", (void *)&g_birdbotTrainScenesStates, sizeof(g_birdbotTrainScenesStates)},
    {"DAT/ST5302T.BIN", (void *)&g_birdbotTrainScenesActions, sizeof(g_birdbotTrainScenesActions)},
    {"DAT/ST5302T.BIN", (void *)&g_birdbotTrainScenesStates, sizeof(g_birdbotTrainScenesStates)},
    {"DAT/ST53T.BIN", (void *)&g_birdbotTrainScenesActions, sizeof(g_birdbotTrainScenesActions)},
    {"DAT/ST53T.BIN", (void *)&g_birdbotTrainScenesStates, sizeof(g_birdbotTrainScenesStates)},
    {0},
};
