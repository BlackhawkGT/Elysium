#include "entity_pool_updates.h"
#include "game_globals.h"
#include "state_tables.h"

void Crate_RestOnGround(Model *self);
void Crate_Fall(Model *self);
void Crate_KnockedFlying(Model *self);

/* 0x80105C0C in DAT/ST16T.BIN */
ModelFunc g_crateGroundSteps[] = {
    Crate_RestOnGround,
    Crate_Fall,
    Crate_KnockedFlying,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_crate_6_data[] = {
    {"DAT/ST16T.BIN", (void *)&g_crateGroundSteps, sizeof(g_crateGroundSteps)},
    {"DAT/ST31T.BIN", (void *)&g_crateGroundSteps, sizeof(g_crateGroundSteps)},
    {"DAT/ST36T.BIN", (void *)&g_crateGroundSteps, sizeof(g_crateGroundSteps)},
    {"DAT/ST37T.BIN", (void *)&g_crateGroundSteps, sizeof(g_crateGroundSteps)},
    {"DAT/ST38T.BIN", (void *)&g_crateGroundSteps, sizeof(g_crateGroundSteps)},
    {"DAT/ST4AT.BIN", (void *)&g_crateGroundSteps, sizeof(g_crateGroundSteps)},
    {0},
};
