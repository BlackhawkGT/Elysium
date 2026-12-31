#include "birdbot.h"
#include "bola_calls.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_steps.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "teisel_train_scenes.h"

void Birdbot_NinoRoofScene_Variant3_Run(Actor *self);
void Birdbot_Stage1802_NinoRoofScene_Variant3_Run(Actor *self);
void Birdbot_NinoRoofScene_Variant2_Run(Actor *self);
void Birdbot_NinoRoofScene_Variant2_Init(Actor *self);
void Birdbot_GlydesBaseB_Run(Actor *self);
void Birdbot_GlydesBaseA_Run(struct Actor *self);
void Birdbot_GlydesBaseB_Init(Actor *self);
void Birdbot_DefensePlatformC_InitKind(Actor *self);
void Birdbot_SetRandomWaitTimer(Actor *self);
void Birdbot_Variant3_CreateAndHoldModel(Actor *self);
void Birdbot_Variant3_RemoveHeldModel(Actor *self);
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
ActorFunc g_birdbotVariant3Steps[] = {
    Birdbot_SetRandomWaitTimer,
    Birdbot_Variant3_CreateAndHoldModel,
    Birdbot_Variant3_RemoveHeldModel,
    Birdbot_Variant3_TurnAround,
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
void Birdbot_Variant3_Update(Actor *self);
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
    Birdbot_Variant3_Update,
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
ReturnSpot g_birdbotVariant3ReturnSpots[6] = {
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

/* 0x801074E4 in DAT/ST18T.BIN */
int16_t g_birdbotNinoRoofSceneTurns0[6] = {
    -512, -512, -512, -512, 0, 0,
};

/* 0x801074F0 in DAT/ST18T.BIN */
int16_t g_birdbotNinoRoofSceneTurns1[6] = {
    768, 768, 768, 768, 0, 0,
};

/* 0x801074FC in DAT/ST1802T.BIN */
int16_t *g_birdbotNinoRoofSceneTurnLists[2] = {
    g_birdbotNinoRoofSceneTurns0,
    g_birdbotNinoRoofSceneTurns1,
};

/* 0x801074D8 */
CollisionShape g_birdbotNinoRoofSceneVariant3CollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x8010750C */
uint8_t g_birdbotNinoRoofSceneVariant3Models[8] = { 0, 1, 2, 3, 0, 0, 0, 0 };

/* 0x80107514 */
uint8_t g_birdbotNinoRoofSceneVariant3Animations[4] = {
    8,
    9,
    9,
    7,
};

void Birdbot_GlydesBaseA_TalkAtCueTime65(Actor *self);
void Birdbot_GlydesBaseA_Variant3(Actor *self);
void Birdbot_GlydesBaseA_Variant4(Actor *self);

/* 0x8010237C in DAT/ST3001T.BIN */
ActorFunc g_birdbotGlydesBaseAVariants[] = {
    DoNothing,
    Birdbot_GlydesBaseA_BlinkTwiceAndAnimateOnSignal,
    Birdbot_GlydesBaseA_TalkAtCueTime65,
    Birdbot_GlydesBaseA_Variant3,
    Birdbot_GlydesBaseA_Variant4,
    Birdbot_GlydesBaseA_Variant4,
    Birdbot_GlydesBaseA_Variant4,
};

void Birdbot_NinoRoofScene_Variant0(Actor *self);
void Birdbot_NinoRoofScene_Variant2(Actor *self);
void Birdbot_NinoRoofScene_Variant3(Actor *self);
void Birdbot_NinoRoofScene_Variant4(Actor *self);
void Birdbot_NinoRoofScene_Variant5(Actor *self);
void DoNothingForOpaqueRecord(Actor *self);
void DoNothingForOpaqueRecord2(Actor *self);

/* 0x80107468 */
ActorFunc g_birdbotNinoRoofSceneVariant2RunVariants[] = {
    Birdbot_NinoRoofScene_Variant0, DoNothingForOpaqueRecord,       Birdbot_NinoRoofScene_Variant2,
    Birdbot_NinoRoofScene_Variant3, Birdbot_NinoRoofScene_Variant4, Birdbot_NinoRoofScene_Variant5,
    DoNothingForOpaqueRecord2,
};

/* 0x800F9F30 in DAT/ST1001T.BIN */
CollisionShape g_birdbotCollisionShape = { -256, 256, -640, 0, -256, 256 };

/* 0x80107444 */
CollisionShape g_birdbotNinoRoofSceneVariant2CollisionShape = { -24, 24, -64, 0, -24, 24 };
