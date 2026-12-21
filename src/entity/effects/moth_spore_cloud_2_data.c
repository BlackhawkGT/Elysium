#include "effect_functions.h"
#include "game_functions.h"
#include "model_effect_state_dispatch.h"
#include "state_tables.h"

void MothSporeCloud_Init(Model *self);
void MothSporeCloud_SpreadOut(Model *self);

/* 0x80100EB4 in DAT/ST27T.BIN */
ModelFunc g_mothSporeCloudStates[] = {
    MothSporeCloud_Init,
    MothSporeCloud_SpreadOut,
    RemoveModelState,
};
