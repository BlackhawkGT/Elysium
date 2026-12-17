#include "entity.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80104CD8 in DAT/ST15T.BIN */
PaddedShortVector g_johnnyDefensePlatformHandHoldPoint = { 0, 150, 40, 0 };

/* 0x80104CE0 */
uint8_t g_unusedJohnnyDefensePlatformWanderTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_johnny_2_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_johnnyDefensePlatformHandHoldPoint, sizeof(g_johnnyDefensePlatformHandHoldPoint)},
    {"DAT/ST15T.BIN", (void *)&g_unusedJohnnyDefensePlatformWanderTimes, sizeof(g_unusedJohnnyDefensePlatformWanderTimes)},
    {"DAT/ST16T.BIN", (void *)&g_johnnyDefensePlatformHandHoldPoint, sizeof(g_johnnyDefensePlatformHandHoldPoint)},
    {"DAT/ST16T.BIN", (void *)&g_unusedJohnnyDefensePlatformWanderTimes, sizeof(g_unusedJohnnyDefensePlatformWanderTimes)},
    {0},
};
