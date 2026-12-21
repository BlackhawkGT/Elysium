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
