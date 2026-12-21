#include "game_functions.h"
#include "object_functions.h"
#include "state_tables.h"

void GlydeMissile_CalincaTundra_FlyAtTarget(Model *self);
void GlydeMissile_CalincaTundra_CarriedThenThrown(Model *self);

/* 0x800FD96C in DAT/ST0E01T.BIN */
ModelFunc g_glydeMissileCalincaTundraStates[] = {
    GlydeMissile_CalincaTundra_Init,
    GlydeMissile_CalincaTundra_FlyAtTarget,
    GlydeMissile_CalincaTundra_CarriedThenThrown,
    GlydeMissile_CalincaTundra_Explode,
};
