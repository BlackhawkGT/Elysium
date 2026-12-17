#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x800F6B5C */
EntitySpawn g_saulKadaRuinsEvent2DScreenWave[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0, 0, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_saul_kada_ruins_event_2d_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsEvent2DScreenWave, sizeof(g_saulKadaRuinsEvent2DScreenWave)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsEvent2DScreenWave, sizeof(g_saulKadaRuinsEvent2DScreenWave)},
    {0},
};
