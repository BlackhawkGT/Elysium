#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x800FDF3C */
EntitySpawn g_saulKadaEvent5DBlitzkrieg[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x73, 0, 0, 0, { 0, 0, 0, 0 }, 0, -192, 0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x73, 1, 0, 0, { 0, 0, 0, 0 }, 0, -256, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x72, 0, 0, 0, { 0, 0, 0, 0 }, -416, -256, -416, 512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x0C, 0, 0, 0, { 0, 0, 0, 0 }, -544, -256, -544, 2560 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x0C, 0, 1, 0, { 0, 0, 0, 0 }, -544, -256, -256, 3584 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x00, 0x0C, 0, 2, 0, { 0, 0, 0, 0 }, -256, -256, -448, 1024 },
    { ENTITY_ACTIVE, 6, SPAWN_SMALL, 0x00, 0x28, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_saul_kada_event_5d_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_saulKadaEvent5DBlitzkrieg, sizeof(g_saulKadaEvent5DBlitzkrieg)},
    {"DAT/ST3CT.BIN", (void *)&g_saulKadaEvent5DBlitzkrieg, sizeof(g_saulKadaEvent5DBlitzkrieg)},
    {0},
};
