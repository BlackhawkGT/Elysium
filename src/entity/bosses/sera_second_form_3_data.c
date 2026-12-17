#include "handler_tables.h"
#include "state_tables.h"

void SeraFirstFormSpark_ChooseSceneEffect(Model *self);
void SeraFirstFormSpark_SpiralSparksUp(Model *self);
void SeraFirstFormSpark_SwirlSpriteSparks(Model *self);
void SeraFirstFormSpark_CircleThenSpiralUp(Model *self);
void SeraFirstFormSpark_PullSparksInward(Model *self);
void SeraFirstFormSpark_SpiralScatteredSparks(Model *self);

/* 0x80101268 */
ModelFunc g_seraSceneSparksStates[] = {
    SeraFirstFormSpark_ChooseSceneEffect, SeraFirstFormSpark_SpiralSparksUp,
    SeraFirstFormSpark_SwirlSpriteSparks, SeraFirstFormSpark_CircleThenSpiralUp,
    SeraFirstFormSpark_PullSparksInward,  SeraFirstFormSpark_SpiralScatteredSparks,
};
