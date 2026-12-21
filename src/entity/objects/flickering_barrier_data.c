#include "entity_pool_updates.h"

void FlickeringBarrier_Init(Model *self);
void FlickeringBarrier_Draw(Model *self);
void FlickeringBarrier_OpenAndRemove(Model *self);

/* 0x800F2F7C in DAT/ST11T.BIN */
ModelFunc g_flickeringBarrierStates[3] = {
    FlickeringBarrier_Init,
    FlickeringBarrier_Draw,
    FlickeringBarrier_OpenAndRemove,
};
