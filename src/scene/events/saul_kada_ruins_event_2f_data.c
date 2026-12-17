#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x800F6D8C */
EntitySpawn g_saulKadaRuinsEvent2FWojigairon[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x45, 2, 0, 0, { 0, 0, 0, 0 }, 256, 0, -768, 1024 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_saul_kada_ruins_event_2f_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsEvent2FWojigairon, sizeof(g_saulKadaRuinsEvent2FWojigairon)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsEvent2FWojigairon, sizeof(g_saulKadaRuinsEvent2FWojigairon)},
    {0},
};
