#include "gpu_primitives.h"
#include "state_tables.h"

/* 0x800DB804 */
ScreenRect g_diggerTestVramMoveRect = { 0, 0, 320, 240 };

/* 0x800DB80C */
ScreenRect g_diggerTestSavedVramRect = { 320, 0, 256, 240 };

/* 0x800DB814 */
ScreenRect g_diggerTestSavedVramStripRect = { 576, 0, 64, 240 };
