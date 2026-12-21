#include "entity.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80104CD8 in DAT/ST15T.BIN */
PaddedShortVector g_johnnyDefensePlatformHandHoldPoint = { 0, 150, 40, 0 };

/* 0x80104CE0 */
uint8_t g_unusedJohnnyDefensePlatformWanderTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};
