#include "auto_nav.h"
#include "entity.h"
#include "entity_spawn.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"

/* Area 1 spawns these two with the junk shop code this stage shares with the Sulphur Bottom dock. */

/* clang-format off */
/* 0x800F7CD4 */
EntitySpawn g_stageAreaSecondSpawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1B, 0, 5, 0, { MESSAGE_ICEFIELD_A_SHAPES_WERE_PEOPLE, 0, 18, 0 }, 0, -1, -768, 0x142 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7D10 */
EntitySpawn g_stageAreaFirstSpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x37, 0, 0, 0, { 0, 0, 0, 0 }, 4608, -864, 2560, 2048 },
};
/* clang-format on */

/* 0x800F7D24 */
uint8_t g_unusedIcefieldAArea1Bytes[64] = {
    0x3F, 0x32, 0x06, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

/* 0x800F7D64 */
AutoNavMarker g_icefieldAEarlyAutoNavExits[10] = {
    { 0xDA5B0010, 0, 0 },          { 0x80800004, 2304, -13568 },  { 0x80800110, 12032, 18688 },
    { 0x80800010, -4864, -26368 }, { 0x80800011, 4864, -11008 },  { 0x80800110, 3328, -12032 },
    { 0x8080001D, 2816, 13056 },   { 0x80800011, -13568, -8448 }, { 0x8080011D, 13568, 3328 },
    { 0x8080001D, 768, -7424 },
};

/* 0x800F7DB4 */
AutoNavMarker g_icefieldALateAutoNavExits[10] = {
    { 0xDA5B0010, 0, 0 },          { 0x80800104, 2256, -13056 },  { 0x80800110, 12032, 18688 },
    { 0x80800010, -4864, -26368 }, { 0x80800011, 4864, -11008 },  { 0x80800110, 3328, -12032 },
    { 0x8080001D, 2816, 13056 },   { 0x80800011, -13568, -8448 }, { 0x8080021D, 13568, 3328 },
    { 0x8080001D, 768, -7424 },
};

/* 0x800F7E04 */
uint32_t g_icefieldAEarlyAutoNavAreas[7] = {
    0x1000004, 0x2011010, 0x2031110, 0x2051011, 0x207101D, 0x109111D, 0x7A0FFFF,
};

/* 0x800F7E20 */
uint32_t g_icefieldALateAutoNavAreas[7] = {
    0x1000104, 0x2011010, 0x2031110, 0x2051011, 0x207101D, 0x109121D, 0x7A0FFFF,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_icefield_a_3_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEarlyAutoNavAreas, sizeof(g_icefieldAEarlyAutoNavAreas)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEarlyAutoNavExits, sizeof(g_icefieldAEarlyAutoNavExits)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldALateAutoNavAreas, sizeof(g_icefieldALateAutoNavAreas)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldALateAutoNavExits, sizeof(g_icefieldALateAutoNavExits)},
    {"DAT/ST1001T.BIN", (void *)&g_stageAreaFirstSpawn, sizeof(g_stageAreaFirstSpawn)},
    {"DAT/ST1001T.BIN", (void *)&g_stageAreaSecondSpawn, sizeof(g_stageAreaSecondSpawn)},
    {"DAT/ST1001T.BIN", (void *)&g_unusedIcefieldAArea1Bytes, sizeof(g_unusedIcefieldAArea1Bytes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEarlyAutoNavAreas, sizeof(g_icefieldAEarlyAutoNavAreas)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEarlyAutoNavExits, sizeof(g_icefieldAEarlyAutoNavExits)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldALateAutoNavAreas, sizeof(g_icefieldALateAutoNavAreas)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldALateAutoNavExits, sizeof(g_icefieldALateAutoNavExits)},
    {"DAT/ST10T.BIN", (void *)&g_stageAreaFirstSpawn, sizeof(g_stageAreaFirstSpawn)},
    {"DAT/ST10T.BIN", (void *)&g_stageAreaSecondSpawn, sizeof(g_stageAreaSecondSpawn)},
    {"DAT/ST10T.BIN", (void *)&g_unusedIcefieldAArea1Bytes, sizeof(g_unusedIcefieldAArea1Bytes)},
    {0},
};
