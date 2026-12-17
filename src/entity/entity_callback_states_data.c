#include "spinning_platform.h"
#include "state_tables.h"

void SpinningPlatform_Variant1_ShuttleBackAndForth(Model *self);

/* 0x80107F70 in DAT/ST12T.BIN */
ModelFunc g_spinningPlatformVariant1Kinds[] = {
    SpinningPlatform_Variant1_RunMoveSteps,
    SpinningPlatform_Variant1_ShakeOnSignal,
    SpinningPlatform_Variant1_ShuttleBackAndForth,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_entity_callback_states_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformVariant1Kinds, sizeof(g_spinningPlatformVariant1Kinds)},
    {"DAT/ST14T.BIN", (void *)&g_spinningPlatformVariant1Kinds, sizeof(g_spinningPlatformVariant1Kinds)},
    {"DAT/ST43T.BIN", (void *)&g_spinningPlatformVariant1Kinds, sizeof(g_spinningPlatformVariant1Kinds)},
    {0},
};
