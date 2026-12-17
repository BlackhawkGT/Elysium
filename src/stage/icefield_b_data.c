#include "auto_nav.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_spawn.h"
#include "handler_tables.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"

void DoNothing();
void UpdateIcefieldB_Area0_Story1(StageEventState *state);
void UpdateIcefieldB_Area0_Story2To20(void);

/* 0x800F2AC4 */
Handler g_icefieldBAreaUpdatesStory0[1] = {
    DoNothing,
};

/* 0x800F2AC8 */
Handler g_icefieldBAreaUpdatesStory1[1] = {
    UpdateIcefieldB_Area0_Story1,
};

/* 0x800F2ACC */
Handler g_icefieldBAreaUpdatesStory2To20[1] = {
    UpdateIcefieldB_Area0_Story2To20,
};

/* 0x800F2AD0 */
/* Indexed by story progress, then by area. */
SceneStateCallback *g_icefieldBAreaUpdates[21] = {
    g_icefieldBAreaUpdatesStory0,     g_icefieldBAreaUpdatesStory1,     g_icefieldBAreaUpdatesStory2To20,
    g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20,
    g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20,
    g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20,
    g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20,
    g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20,
    g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20, g_icefieldBAreaUpdatesStory2To20,
};

/* clang-format off */
/* 0x800F2B24 in DAT/ST1101T.BIN */
EntitySpawn g_icefieldBUnusedSnowlbits[3] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 4206, -910, 3633, 2048 },
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 3374, -908, 3626, 2048 },
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 3829, -954, 2733, 2048 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F2BD8 */
EntitySpawn g_icefieldBPohs[4] = {
    { ENTITY_ACTIVE,  9, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 1, 0, { 0, 0, 0, 0 }, 2901, -1794, -8896, 0 },
    { ENTITY_ACTIVE, 10, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 1, 0, { 0, 0, 0, 0 }, 3347, -1087, -5371, 0 },
    { ENTITY_ACTIVE, 11, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 1, 0, { 0, 0, 0, 0 }, 3888, -1794, -5371, 0 },
    { ENTITY_ACTIVE, 12, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 1, 0, { 0, 0, 0, 0 }, 3840,  -745, -1853, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F2C3C */
EntitySpawn g_icefieldBArea0Story1MessageTrigger[2] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1B, 0, 5, 0, { MESSAGE_ICEFIELD_B_PERSON_UP_AHEAD, 0, 1, 0 }, 0, -1, -11264, 0x598 },
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1B, 0, 5, 0, { MESSAGE_ICEFIELD_B_REAVERBOT_CLOSING_IN, 0, 1, 0 }, 0, -1,  -1024, 0x599 },
};
/* clang-format on */

/* 0x800F2C78 */
int16_t g_icefieldBPohLines[36] = {
    -10752, -7936, -7936, -4096, 12863, 262, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,      0,     0,     0,     0,     0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F2CC0 */
AutoNavMarker g_icefieldBEarlyAutoNavExits[10] = {
    { 0xDA5B0010, 0, 0 },          { 0x80800004, 2304, -13568 },  { 0x80800110, 12032, 18688 },
    { 0x80800010, -4864, -26368 }, { 0x80800011, 4864, -11008 },  { 0x80800110, 3328, -12032 },
    { 0x8080001D, 2816, 13056 },   { 0x80800011, -13568, -8448 }, { 0x8080011D, 13568, 3328 },
    { 0x8080001D, 768, -7424 },
};

/* 0x800F2D10 */
AutoNavMarker g_icefieldBLateAutoNavExits[10] = {
    { 0xDA5B0010, 0, 0 },          { 0x80800104, 2256, -13056 },  { 0x80800110, 12032, 18688 },
    { 0x80800010, -4864, -26368 }, { 0x80800011, 4864, -11008 },  { 0x80800110, 3328, -12032 },
    { 0x8080001D, 2816, 13056 },   { 0x80800011, -13568, -8448 }, { 0x8080021D, 13568, 3328 },
    { 0x8080001D, 768, -7424 },
};

/* 0x800F2D60 */
uint32_t g_icefieldBEarlyAutoNavAreas[7] = {
    0x1000004, 0x2011010, 0x2031110, 0x2051011, 0x207101D, 0x109111D, 0x7A0FFFF,
};

/* 0x800F2D7C */
uint32_t g_icefieldBLateAutoNavAreas[7] = {
    0x1000104, 0x2011010, 0x2031110, 0x2051011, 0x207101D, 0x109121D, 0x7A0FFFF,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_icefield_b_data[] = {
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBArea0Story1MessageTrigger, sizeof(g_icefieldBArea0Story1MessageTrigger)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBAreaUpdates, sizeof(g_icefieldBAreaUpdates)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBAreaUpdatesStory0, sizeof(g_icefieldBAreaUpdatesStory0)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBAreaUpdatesStory1, sizeof(g_icefieldBAreaUpdatesStory1)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBAreaUpdatesStory2To20, sizeof(g_icefieldBAreaUpdatesStory2To20)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBEarlyAutoNavAreas, sizeof(g_icefieldBEarlyAutoNavAreas)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBEarlyAutoNavExits, sizeof(g_icefieldBEarlyAutoNavExits)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBLateAutoNavAreas, sizeof(g_icefieldBLateAutoNavAreas)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBLateAutoNavExits, sizeof(g_icefieldBLateAutoNavExits)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBPohLines, sizeof(g_icefieldBPohLines)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBPohs, sizeof(g_icefieldBPohs)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBUnusedSnowlbits, sizeof(g_icefieldBUnusedSnowlbits)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBArea0Story1MessageTrigger, sizeof(g_icefieldBArea0Story1MessageTrigger)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBAreaUpdates, sizeof(g_icefieldBAreaUpdates)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBAreaUpdatesStory0, sizeof(g_icefieldBAreaUpdatesStory0)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBAreaUpdatesStory1, sizeof(g_icefieldBAreaUpdatesStory1)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBAreaUpdatesStory2To20, sizeof(g_icefieldBAreaUpdatesStory2To20)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBEarlyAutoNavAreas, sizeof(g_icefieldBEarlyAutoNavAreas)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBEarlyAutoNavExits, sizeof(g_icefieldBEarlyAutoNavExits)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBLateAutoNavAreas, sizeof(g_icefieldBLateAutoNavAreas)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBLateAutoNavExits, sizeof(g_icefieldBLateAutoNavExits)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBPohLines, sizeof(g_icefieldBPohLines)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBPohs, sizeof(g_icefieldBPohs)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBUnusedSnowlbits, sizeof(g_icefieldBUnusedSnowlbits)},
    {0},
};
