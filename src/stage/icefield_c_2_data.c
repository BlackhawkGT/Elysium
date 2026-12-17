#include "icefield_c_area_spawns.h"
#include "entity_spawn.h"
#include "message_ids.h"
#include "player.h"

/* clang-format off */
/* 0x800FC374 */
IcefieldCArea0Spawns g_icefieldCArea0Spawns = {
    {
        { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x0A, 0x34, 0, 0, 0, { 1, 0, 0, 0 }, -2560, -768, 7680, 0 },
        { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x0A, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, 0, -768, 7168, 0 },
        { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x0A, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, 2048, -768, 8704, 0 },
    },
    {
        { ENTITY_ACTIVE, 3, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, -9493, -463, -4962, 560 },
        { ENTITY_ACTIVE, 4, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, -8464, -308, -5795, 652 },
        { ENTITY_ACTIVE, 5, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, -8611, -431, -5003, 620 },
        { ENTITY_ACTIVE, 6, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, -9945, -272, -7353, 724 },
        { ENTITY_ACTIVE, 7, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, 2432, -147, -8448, 1192 },
        { ENTITY_ACTIVE, 8, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, -7475, -464, -9428, 1156 },
    },
    {
        { ENTITY_ACTIVE, 9, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, -7443, -521, -2808, 2488 },
        { ENTITY_ACTIVE, 10, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, -6117, -395, -3306, 2212 },
        { ENTITY_ACTIVE, 11, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, -10230, -457, -5696, 2556 },
        { ENTITY_ACTIVE, 12, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, -9714, -318, -8304, 2368 },
        { ENTITY_ACTIVE, 13, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, -10653, -478, -3919, 2472 },
        { ENTITY_ACTIVE, 14, SPAWN_SMALL, 0x08, 0x24, 0, 1, 0, { 0, 0, 0, 0 }, -4515, -499, -9273, 1936 },
    },
    {
        { ENTITY_ACTIVE, 15, SPAWN_MODEL, 0x0C, 0x28, 0, 0, 0, { 128, 0, 0, 0 }, 3328, -768, 4864, 0 },
    },
    {
        { ENTITY_ACTIVE, 16, SPAWN_SMALL, 0x00, 0x11, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 2048 },
    },
    {
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 17, SPAWN_UNIT, 0x08, 0x09, 0, 0, 0, { 1, 0, 0, 0 }, 0, 0, 0, 0 },
    },
    {
        { ENTITY_ACTIVE, 18, SPAWN_MODEL, 0x08, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1616, 4608, 0 },
        { ENTITY_ACTIVE, 19, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
        { ENTITY_ACTIVE, 20, SPAWN_MODEL, 0x08, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, 512, -1184, 4608, 0 },
        { ENTITY_ACTIVE, 21, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, 679, -641, -5577, 3398 },
    },
    {
        { ENTITY_ACTIVE, 22, SPAWN_SMALL, 0x08, 0x1B, 0, 5, 0, { MESSAGE_ICEFIELD_C_REAVERBOT_CLOSE_BY, 0, 1, 0 }, 0, -1, 1024, 0x59A },
    },
    {
        { ENTITY_ACTIVE, 23, SPAWN_SMALL, 0x08, 0x1B, 0, 5, 0, { MESSAGE_ICEFIELD_C_SEE_GRAMPS_SHIP_ASK, 0, 1, 0 }, 0, -1, -4096, 0x59B },
    },
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_icefield_c_2_data[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCArea0Spawns, sizeof(g_icefieldCArea0Spawns)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCArea0Spawns, sizeof(g_icefieldCArea0Spawns)},
    {0},
};
