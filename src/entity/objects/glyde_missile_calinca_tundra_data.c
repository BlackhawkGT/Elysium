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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_glyde_missile_calinca_tundra_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_glydeMissileCalincaTundraStates, sizeof(g_glydeMissileCalincaTundraStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeMissileCalincaTundraStates, sizeof(g_glydeMissileCalincaTundraStates)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeMissileCalincaTundraStates, sizeof(g_glydeMissileCalincaTundraStates)},
    {0},
};
