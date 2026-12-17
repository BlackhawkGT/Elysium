#include "state_tables.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_models_spinning_platform_9_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformVariant1MoveSteps, sizeof(g_spinningPlatformVariant1MoveSteps)},
    {"DAT/ST14T.BIN", (void *)&g_spinningPlatformVariant1MoveSteps, sizeof(g_spinningPlatformVariant1MoveSteps)},
    {"DAT/ST43T.BIN", (void *)&g_spinningPlatformVariant1MoveSteps, sizeof(g_spinningPlatformVariant1MoveSteps)},
    {0},
};
