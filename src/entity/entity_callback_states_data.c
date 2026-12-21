#include "spinning_platform.h"
#include "state_tables.h"

void SpinningPlatform_Variant1_ShuttleBackAndForth(Model *self);

/* 0x80107F70 in DAT/ST12T.BIN */
ModelFunc g_spinningPlatformVariant1Kinds[] = {
    SpinningPlatform_Variant1_RunMoveSteps,
    SpinningPlatform_Variant1_ShakeOnSignal,
    SpinningPlatform_Variant1_ShuttleBackAndForth,
};
