#include "reflector_spark.h"
#include "broken_map_piece.h"
#include "common_entity_dispatchers.h"
#include "common_model_functions.h"
#include "game_functions.h"
#include "hyper_shell_trail.h"
#include "pickup_states.h"
#include "smoke_ribbon_trail.h"
#include "state_tables.h"
#include "shield_arm_shield.h"
#include "shield_arm_burst_functions.h"
#include "machine_gun_shell_casing_states.h"
#include "missile_object_functions.h"
#include "spread_buster_spark.h"
#include "aqua_blaster_stream.h"
#include "drill_arm_spin_work.h"
#include "effect_functions.h"
#include "explosion_work.h"
#include "collision_shape.h"
#include "scalar_types.h"

void SmallAmistal_LaunchForward(Model *self);
void SmallAmistal_ScatterSideways(Model *self);
void SmallAmistal_ChasePlayer(Model *self);
void MissileObject_LaunchAtPlayer(SceneObject *missile, struct LinkedMissileData *missileData);
void MissileObject_FlyAndExplode(SceneObject *missile, struct LinkedMissileData *missileData);
void FadeOutScreenFlash(SceneObject *self, struct LinkedMissileData *data);

/* 0x800FEAD8 in DAT/ST2DT.BIN */
ModelFunc g_smallAmistalSteps[] = {
    SmallAmistal_LaunchForward,
    SmallAmistal_ScatterSideways,
    SmallAmistal_ChasePlayer,
    DoNothing,
};

/* 0x801014AC */
MissileObjectFunc g_missileObjectStates[] = {
    MissileObject_LaunchAtPlayer,
    MissileObject_FlyAndExplode,
    FadeOutScreenFlash,
};

void DroppedPickup_Init(Model *self, struct DroppedPickupData *data);
void BouncePickupToRest(Model *self, struct DroppedPickupData *data);
void FloatPickupTowardPlayer(Model *self, struct DroppedPickupData *data);
void CollectPickup(Model *self, struct DroppedPickupData *data);
void HyperShellTrail_Init(Model *self, HyperShellTrail *trail);
void HyperShellTrail_FollowShell(Model *self, HyperShellTrail *trail);
void ExplosionCluster_Init(Model *self, ExplosionClusterWork *data);
void ExplosionCluster_SpawnExplosions(Model *self, ExplosionClusterWork *data);
void RubbleChunk_Init(Model *self);
void RubbleChunk_RunStep(Model *self);
void RubbleChunk_RunCarriedStep(Model *self);
void HitSparks_Init(Model *self, uint8_t *sparks);
void HitSparks_DrawUntilTimeUp(Model *self, uint8_t *sparks);

extern TumblingChunkFrame g_tumblingChunkCornerSet0[];
extern TumblingChunkFrame g_tumblingChunkCornerSet1[];
extern TumblingChunkFrame g_tumblingChunkCornerSet2[];
extern TumblingChunkFrame g_tumblingChunkCornerSet3[];

/* 0x800DCB6C in COMMON/GAME.BIN */
DroppedPickupStateFunc g_droppedPickupStates[4] = {
    DroppedPickup_Init,
    BouncePickupToRest,
    FloatPickupTowardPlayer,
    CollectPickup,
};

/* 0x800DCBCC in COMMON/GAME.BIN */
void (*g_hyperShellTrailStates[])(Model *self, HyperShellTrail *trail) = {
    HyperShellTrail_Init,
    HyperShellTrail_FollowShell,
};

/* 0x800DCBD4 in COMMON/GAME.BIN */
GeetzWingtipTrailFunc g_smokeRibbonTrailStates[2] = {
    InitTrailFromOwner,
    DrawOwnerTrail,
};

/* 0x800DCC08 in COMMON/GAME.BIN */
ExplosionClusterFunc g_explosionClusterStates[] = {
    ExplosionCluster_Init,
    ExplosionCluster_SpawnExplosions,
};

/* 0x800DCD3C in COMMON/GAME.BIN */
void (*g_rubbleChunkStates[3])(struct Model *) = {
    RubbleChunk_Init,
    RubbleChunk_RunStep,
    RubbleChunk_RunCarriedStep,
};

/* 0x800DD06C in COMMON/GAME.BIN */
/* The corner sets UpdateBrokenMapPiece tumbles the pieces through. */
TumblingChunkFrame *g_tumblingChunkCorners[4] = {
    g_tumblingChunkCornerSet0,
    g_tumblingChunkCornerSet1,
    g_tumblingChunkCornerSet2,
    g_tumblingChunkCornerSet3,
};

/* 0x800DD08C in COMMON/GAME.BIN */
void (*g_hitSparksStates[])(Model *self, uint8_t *sparks) = {
    HitSparks_Init,
    HitSparks_DrawUntilTimeUp,
};

void BusterCannonBurst_Init(Model *self, signed char *sparks);
void BusterCannonBurst_ExpandAndFlare(Model *self, signed char *sparks);
void BusterCannonBurst_FadeFlare(Model *self, signed char *sparks);
void ReflectorArmBounceSpark_Init(Model *self, ReflectorSpark *sparks);
void ReflectorArmBounceSpark_DrawUntilTimeUp(Model *self, ReflectorSpark *sparks);
void ShieldArmShield_Init(Model *self, ShieldArmShieldWork *data);
void ShieldArmShield_Hold(Model *self, ShieldArmShieldWork *state);
void ShieldArmBurst_Init(Model *self, ShieldArmBurstWork *data);
void ShieldArmBurst_ExpandAndHit(Model *self, ShieldArmBurstWork *data);
void MachineGunShellCasing_Init(Model *self, EffectModelData *data);
void MachineGunShellCasing_FallAndBounce(Model *self, EffectModelData *state);
void SpreadBusterSpark_Init(Model *self, SparkSet *sparks);
void SpreadBusterSpark_DrawUntilTimeUp(Model *self, SparkSet *data);
void AquaBlasterStream_Init(Model *self, SparkTrail *data);
void AquaBlasterStream_FollowWhileFiring(Model *self, SparkTrail *data);
void AquaBlasterStream_FadeOut(Model *self, SparkTrail *data);
void DrillArmSpin_Init(Model *self, DrillArmSpinWork *data);
void DrillArmSpin_GrowWhileFiring(Model *self, DrillArmSpinWork *data);
void DrillArmSpin_ShrinkAndRemove(Model *self, DrillArmSpinWork *data);

/* 0x8010B7F4 in COMMON/PL00R03.BIN */
void (*g_busterCannonBurstStates[])(Model *self, signed char *sparks) = {
    BusterCannonBurst_Init,
    BusterCannonBurst_ExpandAndFlare,
    BusterCannonBurst_FadeFlare,
};

/* JP 0x8010AD1C; US 0x8010AD20 in COMMON/PL00R08.BIN */
void (*g_reflectorArmBounceSparkStates[])(Model *self, ReflectorSpark *sparks) = {
    ReflectorArmBounceSpark_Init,
    ReflectorArmBounceSpark_DrawUntilTimeUp,
};

/* 0x8010BAF4 in COMMON/PL00R09.BIN */
ShieldArmShieldFunc g_shieldArmShieldStates[] = {
    ShieldArmShield_Init,
    ShieldArmShield_Hold,
};

/* 0x8010BB08 in COMMON/PL00R09.BIN */
ShieldArmBurstFunc g_shieldArmBurstStates[] = {
    ShieldArmBurst_Init,
    ShieldArmBurst_ExpandAndHit,
};

/* 0x8010BEF8 in COMMON/PL00R0C.BIN */
MachineGunShellCasingFunc g_machineGunShellCasingStates[] = {
    MachineGunShellCasing_Init,
    MachineGunShellCasing_FallAndBounce,
};

/* 0x8010AFB8 in COMMON/PL00R0D.BIN */
SpreadBusterSparkFunc g_spreadBusterSparkStates[] = {
    SpreadBusterSpark_Init,
    SpreadBusterSpark_DrawUntilTimeUp,
};

/* 0x8010B298 in COMMON/PL00R0E.BIN */
AquaBlasterStreamFunc g_aquaBlasterStreamStates[] = {
    AquaBlasterStream_Init,
    AquaBlasterStream_FollowWhileFiring,
    AquaBlasterStream_FadeOut,
};

/* 0x8010ABF0 in COMMON/PL00R10.BIN */
DrillArmSpinFunc g_drillArmSpinStates[] = {
    DrillArmSpin_Init,
    DrillArmSpin_GrowWhileFiring,
    DrillArmSpin_ShrinkAndRemove,
};

void RubbleChunk_CarryUntilThrown(Model *self);
void RubbleChunk_FlyAfterThrow(Model *self);

/* 0x800DCD50 in COMMON/GAME.BIN */
ModelFunc g_rubbleChunkCarriedSteps[] = {
    RubbleChunk_CarryUntilThrown,
    RubbleChunk_FlyAfterThrow,
};

void Explosion_Init(Model *self, ExplosionWork *data);
void Explosion_GrowAndDealDamage(Model *self, ExplosionWork *data);

/* 0x800DCC00 in COMMON/GAME.BIN */
void (*g_explosionStates[])(Model *self, ExplosionWork *data) = {
    Explosion_Init,
    Explosion_GrowAndDealDamage,
};

/* 0x800DCB30 */
CollisionShape g_pickupCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800DCB9C */
signed char g_doubleSwingingDoorSines[8] = {
    -1, 0, 1, 0, -1, 0, 1, 0,
};

/* 0x800DCBA4 */
signed char g_slidingDoubleDoorSines[8] = {
    -1, 0, 1, 0, -1, 0, 1, 0,
};

/* 0x800DCC10 */
CollisionShape g_rubbleChunkCollisionShapes[4] = {
    { -32, 32, -16, 0, -32, 32 },
    { -32, 32, -16, 16, -32, 32 },
    { -32, 32, -16, 16, -32, 32 },
    { -32, 32, -32, 32, -32, 32 },
};

/* 0x800DCC40 */
CollisionCylinder g_rubbleChunkExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 64, 0 },
};

/* 0x800DCC4C */
int16_t g_rubbleChunkCarryPositions[4][4] = {
    { 0, -20, -56, 0 },
    { 0, -22, -56, 0 },
    { 0, -22, -56, 0 },
    { 0, -44, -64, 0 },
};

/* 0x800DCC7C */
uint8_t g_rubbleChunkSizesByStage[48][4] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 1, 2, 3 }, { 2, 3, 2, 1 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

/* 0x800DCD6C */
TumblingChunkFrame g_tumblingChunkCornerSet0[16] = {
    { { { 0, -6, 13 }, { -15, -2, -13 }, { 15, 1, 13 }, { -17, -2, -14 } } },
    { { { -6, 0, 13 }, { -10, -7, -16 }, { 9, 6, 17 }, { -11, -7, -18 } } },
    { { { 0, 0, 15 }, { -16, 0, -11 }, { 17, 0, 12 }, { -18, 0, -12 } } },
    { { { -6, -6, 12 }, { -11, 4, -16 }, { 11, -5, 16 }, { -13, 4, -18 } } },
    { { { -13, -7, -5 }, { 14, 4, -12 }, { -17, -6, 11 }, { 16, 5, -13 } } },
    { { { 4, -8, -13 }, { 11, 5, 14 }, { -13, -7, -16 }, { 13, 6, 15 } } },
    { { { 12, -8, -2 }, { -9, 5, 16 }, { 8, -7, -18 }, { -9, 6, 18 } } },
    { { { 3, -9, 11 }, { -18, 6, -4 }, { 19, -7, 4 }, { -21, 6, -4 } } },
    { { { -10, -11, 5 }, { -2, 7, -18 }, { 0, -9, 19 }, { -2, 8, -21 } } },
    { { { -8, -11, -8 }, { 16, 7, -6 }, { -19, -9, 5 }, { 18, 8, -7 } } },
    { { { 4, -12, -9 }, { 10, 8, 14 }, { -12, -9, -16 }, { 12, 8, 15 } } },
    { { { 7, -13, 0 }, { -8, 9, 15 }, { 7, -11, -17 }, { -8, 10, 17 } } },
    { { { 0, -15, 5 }, { -17, 10, -2 }, { 17, -12, 2 }, { -19, 11, -3 } } },
    { { { 0, -15, 5 }, { -17, 9, -5 }, { 17, -10, 5 }, { -19, 9, -6 } } },
    { { { -1, -15, 4 }, { -15, 9, -9 }, { 15, -11, 8 }, { -17, 10, -10 } } },
    { { { -2, -15, 0 }, { 5, 10, -16 }, { -6, -12, 16 }, { 6, 11, -18 } } },
};

/* 0x800DCE2C */
TumblingChunkFrame g_tumblingChunkCornerSet1[16] = {
    { { { -15, -8, 1 }, { 0, -7, 14 }, { 14, 11, -13 }, { 0, -7, 14 } } },
    { { { -16, -7, -2 }, { -7, 0, 14 }, { 19, 6, -10 }, { -7, 0, 14 } } },
    { { { -16, 0, 4 }, { 0, 0, 16 }, { 16, 0, -16 }, { 0, 0, 16 } } },
    { { { -17, -2, -3 }, { -6, -7, 13 }, { 20, 6, -8 }, { -6, -7, 13 } } },
    { { { 2, -2, -17 }, { -14, -8, -6 }, { 7, 7, 20 }, { -14, -8, -6 } } },
    { { { 16, -3, 2 }, { 4, -9, -13 }, { -20, 8, 7 }, { 4, -9, -13 } } },
    { { { 4, -3, 15 }, { 13, -9, -2 }, { -15, 8, -15 }, { 13, -9, -2 } } },
    { { { -15, -3, 7 }, { 3, -10, 12 }, { 11, 9, -18 }, { 3, -10, 12 } } },
    { { { -11, -3, -13 }, { -11, -11, 5 }, { 18, 10, 7 }, { -11, -11, 5 } } },
    { { { 9, -4, -13 }, { -8, -12, -8 }, { -5, 11, 18 }, { -8, -12, -8 } } },
    { { { 15, -4, 5 }, { 5, -12, -10 }, { -20, 12, 1 }, { 5, -12, -10 } } },
    { { { 0, -4, 16 }, { 8, -14, 0 }, { -8, 13, -17 }, { 8, -14, 0 } } },
    { { { -16, -4, 3 }, { 0, -15, 5 }, { 15, 15, -8 }, { 0, -15, 5 } } },
    { { { -16, -5, 0 }, { 0, -15, 5 }, { 15, 16, -5 }, { 0, -15, 5 } } },
    { { { -16, -5, -4 }, { -1, -16, 4 }, { 15, 16, 0 }, { -1, -16, 4 } } },
    { { { 4, -5, -16 }, { -2, -16, 0 }, { -3, 16, 15 }, { -2, -16, 0 } } },
};

/* 0x800DCEEC */
TumblingChunkFrame g_tumblingChunkCornerSet2[16] = {
    { { { -15, -8, 1 }, { 0, -7, 14 }, { 0, 6, -15 }, { 14, -1, 17 } } },
    { { { -16, -7, -2 }, { -7, 0, 14 }, { 6, 0, -15 }, { 7, 6, 20 } } },
    { { { -16, 0, 4 }, { 0, 0, 16 }, { 0, 0, -16 }, { 16, 0, 16 } } },
    { { { -17, -2, -3 }, { -6, -7, 13 }, { 5, 6, -14 }, { 9, -7, 19 } } },
    { { { 2, -2, -17 }, { -14, -8, -6 }, { 13, 7, 5 }, { -20, -8, 9 } } },
    { { { 16, -3, 2 }, { 4, -9, -13 }, { -5, 8, 12 }, { -11, -9, -19 } } },
    { { { 4, -3, 15 }, { 13, -9, -2 }, { -14, 8, 1 }, { 12, -9, -18 } } },
    { { { -15, -3, 7 }, { 3, -10, 12 }, { -4, 9, -13 }, { 19, -10, 7 } } },
    { { { -11, -3, -13 }, { -11, -11, 5 }, { 10, 10, -6 }, { -3, -11, 19 } } },
    { { { 9, -4, -13 }, { -8, -12, -8 }, { 7, 11, 7 }, { -20, -12, 2 } } },
    { { { 15, -4, 5 }, { 5, -12, -10 }, { -6, 11, 9 }, { -10, -12, -18 } } },
    { { { 0, -4, 16 }, { 8, -14, 0 }, { -9, 13, -1 }, { 9, -14, -16 } } },
    { { { -16, -4, 3 }, { 0, -15, 5 }, { -1, 14, -6 }, { 16, -15, 3 } } },
    { { { -16, -5, 0 }, { 0, -15, 5 }, { -1, 14, -6 }, { 16, -14, 6 } } },
    { { { -16, -5, -4 }, { -1, -16, 4 }, { 0, 15, -5 }, { 14, -15, 9 } } },
    { { { 4, -5, -16 }, { -2, -16, 0 }, { 1, 15, -1 }, { -6, -16, 15 } } },
};

/* 0x800DCFAC */
TumblingChunkFrame g_tumblingChunkCornerSet3[16] = {
    { { { -8, -9, 13 }, { 14, 2, 9 }, { -15, 0, -18 }, { 14, 10, -9 } } },
    { { { -13, -4, 11 }, { 10, 6, 13 }, { -8, -7, -21 }, { 18, 6, -6 } } },
    { { { -8, 0, 16 }, { 16, 0, 8 }, { -16, 0, -16 }, { 16, 0, -12 } } },
    { { { -14, -7, 10 }, { 11, -4, 12 }, { -10, 6, -20 }, { 19, 4, -5 } } },
    { { { -11, -8, -13 }, { -13, -4, 12 }, { 19, 7, -10 }, { 4, 5, 18 } } },
    { { { 12, -9, -11 }, { -13, -5, -12 }, { 10, 8, 18 }, { -19, 6, 4 } } },
    { { { 14, -9, 6 }, { 5, -5, -17 }, { -13, 8, 17 }, { -12, 6, -16 } } },
    { { { -4, -10, 14 }, { 17, -5, 1 }, { -20, 9, -8 }, { 12, 7, -15 } } },
    { { { -15, -11, -1 }, { 3, -6, 16 }, { 2, 10, -20 }, { 15, 8, 9 } } },
    { { { -2, -12, -14 }, { -16, -6, 6 }, { 19, 11, -3 }, { -7, 8, 16 } } },
    { { { 12, -12, -6 }, { -12, -6, -13 }, { 9, 11, 17 }, { -18, 9, -1 } } },
    { { { 7, -14, 8 }, { 5, -7, -16 }, { -10, 13, 15 }, { -6, 10, -17 } } },
    { { { -8, -15, 6 }, { 16, -8, 0 }, { -17, 14, -4 }, { 15, 11, -7 } } },
    { { { -8, -16, 5 }, { 16, -7, 3 }, { -17, 13, -7 }, { 15, 12, -4 } } },
    { { { -9, -16, 1 }, { 14, -7, 7 }, { -15, 14, -10 }, { 15, 12, 1 } } },
    { { { 0, -17, -8 }, { -6, -8, 15 }, { 5, 15, -16 }, { -4, 12, 15 } } },
};

/* 0x800DD07C */
HitSparkVariant g_hitSparksVariants[2] = {
    { 127, 32, 32, 16, 256, 128 },
    { 63, 16, 12, 4, 512, 384 },
};

/* 0x8010BAFC */
CollisionShape g_shieldArmBurstBox = { -1, 1, -1, 1, -1, 1 };

/* 0x800DCBB8 in COMMON/GAME.BIN */
signed char g_slidingDoubleDoorFixedWidthSines[8] = {
    -1, 0, 1, 0, -1, 0, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_common_common_models_3_data[] = {
    {"COMMON/GAME.BIN", (void *)&g_doubleSwingingDoorSines, sizeof(g_doubleSwingingDoorSines)},
    {"COMMON/GAME.BIN", (void *)&g_droppedPickupStates, sizeof(g_droppedPickupStates)},
    {"COMMON/GAME.BIN", (void *)&g_explosionClusterStates, sizeof(g_explosionClusterStates)},
    {"COMMON/GAME.BIN", (void *)&g_hitSparksVariants, sizeof(g_hitSparksVariants)},
    {"COMMON/GAME.BIN", (void *)&g_pickupCollisionShape, sizeof(g_pickupCollisionShape)},
    {"COMMON/GAME.BIN", (void *)&g_rubbleChunkCarriedSteps, sizeof(g_rubbleChunkCarriedSteps)},
    {"COMMON/GAME.BIN", (void *)&g_rubbleChunkCarryPositions, sizeof(g_rubbleChunkCarryPositions)},
    {"COMMON/GAME.BIN", (void *)&g_rubbleChunkCollisionShapes, sizeof(g_rubbleChunkCollisionShapes)},
    {"COMMON/GAME.BIN", (void *)&g_rubbleChunkExtraCollisionShapes, sizeof(g_rubbleChunkExtraCollisionShapes)},
    {"COMMON/GAME.BIN", (void *)&g_rubbleChunkSizesByStage, sizeof(g_rubbleChunkSizesByStage)},
    {"COMMON/GAME.BIN", (void *)&g_slidingDoubleDoorFixedWidthSines, sizeof(g_slidingDoubleDoorFixedWidthSines)},
    {"COMMON/GAME.BIN", (void *)&g_slidingDoubleDoorSines, sizeof(g_slidingDoubleDoorSines)},
    {"COMMON/GAME.BIN", (void *)&g_smokeRibbonTrailStates, sizeof(g_smokeRibbonTrailStates)},
    {"COMMON/GAME.BIN", (void *)&g_tumblingChunkCornerSet0, sizeof(g_tumblingChunkCornerSet0)},
    {"COMMON/GAME.BIN", (void *)&g_tumblingChunkCornerSet1, sizeof(g_tumblingChunkCornerSet1)},
    {"COMMON/GAME.BIN", (void *)&g_tumblingChunkCornerSet2, sizeof(g_tumblingChunkCornerSet2)},
    {"COMMON/GAME.BIN", (void *)&g_tumblingChunkCornerSet3, sizeof(g_tumblingChunkCornerSet3)},
    {"COMMON/GAME.BIN", (void *)&g_tumblingChunkCorners, sizeof(g_tumblingChunkCorners)},
    {"COMMON/PL00R09.BIN", (void *)&g_shieldArmBurstBox, sizeof(g_shieldArmBurstBox)},
    {"COMMON/PL00R09.BIN", (void *)&g_shieldArmBurstStates, sizeof(g_shieldArmBurstStates)},
    {"COMMON/PL00R09.BIN", (void *)&g_shieldArmShieldStates, sizeof(g_shieldArmShieldStates)},
    {"COMMON/PL00R0C.BIN", (void *)&g_machineGunShellCasingStates, sizeof(g_machineGunShellCasingStates)},
    {"COMMON/PL00R0D.BIN", (void *)&g_spreadBusterSparkStates, sizeof(g_spreadBusterSparkStates)},
    {"COMMON/PL00R0E.BIN", (void *)&g_aquaBlasterStreamStates, sizeof(g_aquaBlasterStreamStates)},
    {"COMMON/PL00R10.BIN", (void *)&g_drillArmSpinStates, sizeof(g_drillArmSpinStates)},
    {"DAT/ST2DT.BIN", (void *)&g_smallAmistalSteps, sizeof(g_smallAmistalSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_smallAmistalSteps, sizeof(g_smallAmistalSteps)},
    {"DAT/ST4FT.BIN", (void *)&g_smallAmistalSteps, sizeof(g_smallAmistalSteps)},
    {"DAT/ST55T.BIN", (void *)&g_smallAmistalSteps, sizeof(g_smallAmistalSteps)},
    {"DAT/ST5CT.BIN", (void *)&g_missileObjectStates, sizeof(g_missileObjectStates)},
    {0},
};
