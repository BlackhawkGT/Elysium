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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_moth_spore_cloud_2_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_mothSporeCloudStates, sizeof(g_mothSporeCloudStates)},
    {"DAT/ST28T.BIN", (void *)&g_mothSporeCloudStates, sizeof(g_mothSporeCloudStates)},
    {"DAT/ST34T.BIN", (void *)&g_mothSporeCloudStates, sizeof(g_mothSporeCloudStates)},
    {"DAT/ST42T.BIN", (void *)&g_mothSporeCloudStates, sizeof(g_mothSporeCloudStates)},
    {"DAT/ST55T.BIN", (void *)&g_mothSporeCloudStates, sizeof(g_mothSporeCloudStates)},
    {0},
};
