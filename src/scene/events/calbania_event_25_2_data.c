#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* clang-format off */
/* 0x801031C4 */
EntitySpawn g_calbaniaEvent25GlydeDracheAceDescending = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x1B, 2, 1, 0, { 0, 0, 0, 0 }, -618, -1152, 1918, 2656
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_25_2_data[] = {
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25GlydeDracheAceDescending, sizeof(g_calbaniaEvent25GlydeDracheAceDescending)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25GlydeDracheAceDescending, sizeof(g_calbaniaEvent25GlydeDracheAceDescending)},
    {0},
};
