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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_flickering_barrier_data[] = {
    {"DAT/ST1101T.BIN", (void *)&g_flickeringBarrierStates, sizeof(g_flickeringBarrierStates)},
    {"DAT/ST11T.BIN", (void *)&g_flickeringBarrierStates, sizeof(g_flickeringBarrierStates)},
    {"DAT/ST1D01T.BIN", (void *)&g_flickeringBarrierStates, sizeof(g_flickeringBarrierStates)},
    {"DAT/ST1DT.BIN", (void *)&g_flickeringBarrierStates, sizeof(g_flickeringBarrierStates)},
    {0},
};
