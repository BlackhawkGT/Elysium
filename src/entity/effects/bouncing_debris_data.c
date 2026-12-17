#include "bouncing_debris_functions.h"
#include "state_tables.h"

/* 0x80107EC0 in DAT/ST12T.BIN */
ModelFunc g_bouncingDebrisStates[] = {
    BouncingDebris_Init,
    BouncingDebris_TumbleAndFade,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_bouncing_debris_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {"DAT/ST13T.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {"DAT/ST14T.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {"DAT/ST26T.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {"DAT/ST2DT.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {"DAT/ST34T.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {"DAT/ST36T.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {"DAT/ST38T.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {"DAT/ST4DT.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {"DAT/ST4ET.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {"DAT/ST50T.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {"DAT/ST55T.BIN", (void *)&g_bouncingDebrisStates, sizeof(g_bouncingDebrisStates)},
    {0},
};
