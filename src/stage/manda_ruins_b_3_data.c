#include "entity_spawn.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F0FD8 */
EntitySpawn g_calincaRollSettings = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x60, 0, 0, 0, { 0, 0, 0, 0 }, -11008, -1078, -4400, 0
};

/* 0x8010546C */
int16_t g_mandaRuinsBSpawnDistances[16] = {
    16384, 12288, 16384, 16384, 8192, 12288, 16384, 12288, 12288, 16384, 16384, 12288, 12288, 16384, 12288, 16384,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_manda_ruins_b_3_data[] = {
    {"DAT/ST0DT.BIN", (void *)&g_calincaRollSettings, sizeof(g_calincaRollSettings)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsBSpawnDistances, sizeof(g_mandaRuinsBSpawnDistances)},
    {0},
};
