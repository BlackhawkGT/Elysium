#include "gpu_primitives.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800DB7D4 */
ScreenRect g_frameBufferRect = { 0, 0, 320, 240 };

/* 0x800DB7DC */
ScreenRect g_pauseSavedVramLeftRect = { 320, 0, 256, 240 };

/* 0x800DB7E4 */
ScreenRect g_pauseSavedVramRightRect = { 576, 0, 64, 240 };

/* 0x800DB81C */
ScreenRect g_raceVramMoveRect = { 0, 0, 320, 240 };

/* 0x800DB824 */
ScreenRect g_raceSavedVramRect = { 320, 0, 256, 240 };

/* 0x800DB82C */
ScreenRect g_raceSavedVramStripRect = { 576, 0, 64, 240 };

/* 0x800E0950 */
uint32_t g_pausedMessageFlags = 0;

/* 0x800E0954 */
uint32_t g_pausedWaitingMessageBoxes = 0;

#if MML2_REGION_US
/* 0x800E0BC4 */
/* Padding so the next variable starts on an 8-byte boundary; it holds leftover memory. */
uint32_t g_pausedWaitingMessageBoxesPadding = 0x00ACBABA;
#endif
