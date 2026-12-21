#include "entity_pool_updates.h"
#include "ganburi_limb_steps.h"
#include "state_tables.h"

void GanburiLimb_FlyOut(Model *self);
void GanburiLimb_HoverNearBody(Model *self);
void GanburiLimb_StrikeAtPlayer(Model *self);
void GanburiLimb_ReturnToBody(Model *self);

/* 0x80101440 in DAT/ST41T.BIN */
ModelFunc g_ganburiLimbSteps[] = {
    GanburiLimb_FlyOut,
    GanburiLimb_HoverNearBody,
    GanburiLimb_StrikeAtPlayer,
    GanburiLimb_ReturnToBody,
};
