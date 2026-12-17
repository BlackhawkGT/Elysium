#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F2278 */
/* Each variant has flags, a setting, a puff interval and an unused byte. */
uint8_t g_rocketExhaustSettings[5][4] = {
    { 0x03, 8, 1, 0x60 }, { 0x03, 8, 6, 0x60 }, { 0x83, 8, 1, 0x60 }, { 0x83, 8, 6, 0x60 }, { 0x03, 8, 3, 0x60 },
};
