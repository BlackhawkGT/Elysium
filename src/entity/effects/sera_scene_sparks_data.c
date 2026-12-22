#include "state_tables.h"

void SeraSceneSparks_ChooseSceneEffect(Model *self);
void SeraSceneSparks_SpiralSparksUp(Model *self);
void SeraSceneSparks_SwirlSpriteSparks(Model *self);
void SeraSceneSparks_CircleThenSpiralUp(Model *self);
void SeraSceneSparks_PullSparksInward(Model *self);
void SeraSceneSparks_SpiralScatteredSparks(Model *self);

/* 0x80101268 */
ModelFunc g_seraSceneSparksStates[] = {
    SeraSceneSparks_ChooseSceneEffect,  SeraSceneSparks_SpiralSparksUp,   SeraSceneSparks_SwirlSpriteSparks,
    SeraSceneSparks_CircleThenSpiralUp, SeraSceneSparks_PullSparksInward, SeraSceneSparks_SpiralScatteredSparks,
};
