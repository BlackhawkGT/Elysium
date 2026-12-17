#include "gemeinschaft_glyde_car_shot.h"
#include "missile_calinca_states.h"
#include "state_tables.h"

/* 0x800FD898 in DAT/ST0E01T.BIN */
CalincaMissileStateFunc g_missileCalincaTundraStates[] = {
    GemeinschaftGlydeCarShot_LaunchMissile,
    GemeinschaftGlydeCarShot_FlyMissile,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_missile_calinca_tundra_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_missileCalincaTundraStates, sizeof(g_missileCalincaTundraStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_missileCalincaTundraStates, sizeof(g_missileCalincaTundraStates)},
    {"DAT/ST0ET.BIN", (void *)&g_missileCalincaTundraStates, sizeof(g_missileCalincaTundraStates)},
    {0},
};
