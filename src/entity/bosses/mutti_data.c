#include "game_functions.h"
#include "state_tables.h"
#include "scalar_types.h"

void Mutti_Init(Model *self);
void Mutti_RunVariant(Model *self);

/* 0x80107778 in DAT/ST1703T.BIN */
ModelFunc g_muttiStates[] = {
    Mutti_Init,
    Mutti_RunVariant,
    Mutti_ExplodeAndCrash,
};

/* 0x8010779C */
int16_t g_muttiBlastOffsets[16] = {
    256, 96, 128, 0, -256, -64, -128, 0, 256, 64, 128, 0, -256, -96, -128, 0,
};
