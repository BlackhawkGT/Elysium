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
