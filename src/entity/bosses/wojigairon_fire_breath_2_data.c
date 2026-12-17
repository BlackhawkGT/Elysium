#include "game_functions.h"
#include "state_tables.h"
#include "wojigairon_fire_breath.h"

void WojigaironFireBreath_GrowAndDraw(Model *self);

/* 0x800F2630 */
ModelFunc g_wojigaironFireBreathStates[] = {
    WojigaironFireBreath_Init,
    WojigaironFireBreath_GrowAndDraw,
    RemoveModelState,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_wojigairon_fire_breath_2_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironFireBreathStates, sizeof(g_wojigaironFireBreathStates)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironFireBreathStates, sizeof(g_wojigaironFireBreathStates)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironFireBreathStates, sizeof(g_wojigaironFireBreathStates)},
    {0},
};
