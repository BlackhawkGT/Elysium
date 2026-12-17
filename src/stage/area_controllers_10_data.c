#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x80103A84 */
EntitySpawn g_calbaniaBaseFrontTwoActorSpawns[2] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x43, 0, 0, 0, { 0, 0, 0, 0 }, -4056, -699, -2134, 3072 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x43, 0, 1, 0, { 0, 0, 0, 0 }, -4094, -683, -1484, 3072 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_area_controllers_10_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaBaseFrontTwoActorSpawns, sizeof(g_calbaniaBaseFrontTwoActorSpawns)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaBaseFrontTwoActorSpawns, sizeof(g_calbaniaBaseFrontTwoActorSpawns)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaBaseFrontTwoActorSpawns, sizeof(g_calbaniaBaseFrontTwoActorSpawns)},
    {0},
};
