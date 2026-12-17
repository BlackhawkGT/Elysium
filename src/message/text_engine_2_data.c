#include "scalar_types.h"
#include "state_tables.h"

/* 0x80078F74 */
uint32_t g_waitingMessageBoxes = 0;

/* 0x80078F78 */
/* Nothing reads these in either version. */
uint8_t g_unusedMessageBoxBytes[8] = {
    0, 0, 0, 0, 0, 0, 0, 0,
};
