#include "state_tables.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_models_spinning_platform_5_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformSlidingSteps, sizeof(g_spinningPlatformSlidingSteps)},
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformSpinningSteps, sizeof(g_spinningPlatformSpinningSteps)},
    {"DAT/ST13T.BIN", (void *)&g_spinningPlatformSlidingSteps, sizeof(g_spinningPlatformSlidingSteps)},
    {"DAT/ST13T.BIN", (void *)&g_spinningPlatformSpinningSteps, sizeof(g_spinningPlatformSpinningSteps)},
    {0},
};
