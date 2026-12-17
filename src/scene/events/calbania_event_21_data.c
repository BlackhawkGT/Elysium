#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x80102CA4 */
EntitySpawn g_calbaniaEvent21Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x2D, 2, 3, 0, { 0, 0, 0, 0 }, -2643, -832, -344, 2048 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_21_data[] = {
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent21Entity, sizeof(g_calbaniaEvent21Entity)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent21Entity, sizeof(g_calbaniaEvent21Entity)},
    {0},
};
