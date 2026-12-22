#include "collision_shape.h"
#include "game_functions.h"
#include "game_records.h"
#include "scalar_types.h"
#include "spinning_platform.h"
#include "state_tables.h"

/* 0x80107EE0 in DAT/ST12T.BIN */
ModelFunc g_spinningPlatformStates[] = {
    SpinningPlatform_Init,
    SpinningPlatform_RunSlidingStep,
    SpinningPlatform_RunSpinningStep,
};

/* 0x80107F40 in DAT/ST12T.BIN */
SpinningPlatformAnchor g_spinningPlatformAnchors[4] = {
    { 896, 0, 384, 1024 },
    { -896, 0, 384, 0 },
    { -896, 0, -1408, 3072 },
    { 896, 0, -1408, 2048 },
};

/* 0x80107F6C in DAT/ST12T.BIN */
uint8_t g_spinningPlatformVariant1Models[4] = { 1, 1, 1, 1 };

/* 0x80107F34 in DAT/ST12T.BIN */
CollisionShape g_spinningPlatformVariant1CollisionShape = { -128, 128, -128, 0, -128, 128 };

void SpinningPlatform_Variant2_Init(Model *self);
void SpinningPlatform_Variant2_FallAndSpin(Model *self);
void SpinningPlatform_Variant1_Init(Model *self);

/* 0x80107F28 */
ModelFunc g_spinningPlatformVariant2States[] = {
    SpinningPlatform_Variant2_Init,
    SpinningPlatform_Variant2_FallAndSpin,
};

/* 0x80107F60 in DAT/ST12T.BIN */
ModelFunc g_spinningPlatformVariant1States[] = {
    SpinningPlatform_Variant1_Init,
    SpinningPlatform_Variant1_RunVariant,
    DoNothing,
};

void SpinningPlatform_StartSliding(Model *self);
void SpinningPlatform_SlideBackAndForth(Model *self);
void SpinningPlatform_StartSpinning(Model *self);
void SpinningPlatform_SpinUntilRidden(Model *self);

/* 0x80107EEC in DAT/ST12T.BIN */
ModelFunc g_spinningPlatformSlidingSteps[] = {
    SpinningPlatform_StartSliding,
    SpinningPlatform_SlideBackAndForth,
};

/* 0x80107EF4 in DAT/ST12T.BIN */
ModelFunc g_spinningPlatformSpinningSteps[] = {
    SpinningPlatform_StartSpinning,
    SpinningPlatform_SpinUntilRidden,
};

/* 0x80107EC8 in DAT/ST12T.BIN */
CollisionShape g_spinningPlatformCollisionShape = { -64, 64, -64, 0, -64, 64 };

/* 0x80107ED4 in DAT/ST12T.BIN */
CollisionCylinder g_spinningPlatformExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -32, 32 },
};

void SpinningPlatform_Variant1_WaitForSignal(Model *self);
void SpinningPlatform_Variant1_ShakeForTime(Model *self);
void SpinningPlatform_Variant1_SetNearTarget(Model *self);
void SpinningPlatform_Variant1_MoveToCenterThenPause(Model *self);
void SpinningPlatform_Variant1_SetFarTarget(Model *self);
void SpinningPlatform_Variant1_MoveToNextAnchor(Model *self);

/* 0x80107F7C in DAT/ST12T.BIN */
ModelFunc g_spinningPlatformVariant1MoveSteps[] = {
    SpinningPlatform_Variant1_WaitForSignal,    SpinningPlatform_Variant1_ShakeForTime,
    SpinningPlatform_Variant1_SetNearTarget,    SpinningPlatform_Variant1_MoveToCenterThenPause,
    SpinningPlatform_Variant1_SetFarTarget,     SpinningPlatform_Variant1_MoveToCenterThenPause,
    SpinningPlatform_Variant1_MoveToNextAnchor,
};

void SpinningPlatform_Variant1_ShuttleBackAndForth(Model *self);

/* 0x80107F70 in DAT/ST12T.BIN */
ModelFunc g_spinningPlatformVariant1Kinds[] = {
    SpinningPlatform_Variant1_RunMoveSteps,
    SpinningPlatform_Variant1_ShakeOnSignal,
    SpinningPlatform_Variant1_ShuttleBackAndForth,
};

/* 0x80107EFC */
CollisionShape g_spinningPlatformVariant2CollisionShape = { -128, 128, -128, 0, -128, 128 };

/* 0x80107F08 */
/* x, y, z and heading of each corner, like g_spinningPlatformAnchors. Nothing reads them. */
int16_t g_spinningPlatformVariant2CornerSpots[4][4] = {
    { 896, 0, 384, 1024 },
    { -896, 0, 384, 0 },
    { -896, 0, -1408, 3072 },
    { 896, 0, -1408, 2048 },
};

/* 0x80107F30 */
uint8_t g_spinningPlatformVariant2Models[4] = { 1, 1, 1, 1 };
