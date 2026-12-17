#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x800FC2B8 */
EntitySpawn g_mandaEvent1CJagdKrabbe[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x11, 2, 0, 0, { 0, 0, 0, 0 }, 0, -224, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_manda_event_1c_data[] = {
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1CJagdKrabbe, sizeof(g_mandaEvent1CJagdKrabbe)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1CJagdKrabbe, sizeof(g_mandaEvent1CJagdKrabbe)},
    {0},
};
