#include "entity_spawn.h"
#include "message_ids.h"
#include "player.h"
#include "state_tables.h"

/* clang-format off */
/* 0x80107604 */
EntitySpawn g_mandaRuinsAFirstMessageTrigger[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 2, 0, { MESSAGE_MANDA_RUINS_A_LOOK_BEFORE_YOU_LEAP, 0, 4, 1 }, 2368, -2064, 0, 0x594 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107618 */
EntitySpawn g_mandaRuinsASecondMessageTrigger[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, 0x02, 0x1B, 0, 2, 0, { MESSAGE_MANDA_RUINS_A_WATCH_YOUR_STEP, 0, 4, 1 }, 2368, -2064, 0, 0x59B },
};
/* clang-format on */
