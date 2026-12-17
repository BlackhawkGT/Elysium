#include "game_functions.h"
#include "spinning_platform.h"
#include "state_tables.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_models_spinning_platform_3_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformVariant1States, sizeof(g_spinningPlatformVariant1States)},
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformVariant2States, sizeof(g_spinningPlatformVariant2States)},
    {"DAT/ST14T.BIN", (void *)&g_spinningPlatformVariant1States, sizeof(g_spinningPlatformVariant1States)},
    {"DAT/ST43T.BIN", (void *)&g_spinningPlatformVariant1States, sizeof(g_spinningPlatformVariant1States)},
    {0},
};
