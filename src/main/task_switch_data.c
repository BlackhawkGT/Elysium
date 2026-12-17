#include "scalar_types.h"
#include "state_tables.h"

/* 0x80078D1C */
uint32_t g_taskRestartPending = 0;

/* 0x80078F28 */
uintptr_t g_taskRestartEntry = 0;

/* 0x80078F2C */
uint8_t g_unusedTaskSwitchBytes[4] = { 0, 0, 0, 0 };
