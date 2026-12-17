#include "entity_pool_updates.h"
#include "game_functions.h"
#include "ganburi_limb_callbacks.h"
#include "reaverbot_functions.h"
#include "state_tables.h"

void GanburiLimb_Init(Model *self);
void GanburiLimb_Die(Model *self);

/* 0x80101430 in DAT/ST41T.BIN */
ModelFunc g_ganburiLimbStates[] = {
    GanburiLimb_Init,
    GanburiLimb_RunStep,
    GanburiLimb_Die,
    RemoveModelState,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_ganburi_limb_3_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_ganburiLimbStates, sizeof(g_ganburiLimbStates)},
    {"DAT/ST42T.BIN", (void *)&g_ganburiLimbStates, sizeof(g_ganburiLimbStates)},
    {0},
};
