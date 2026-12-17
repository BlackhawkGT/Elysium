#include "door_triggers.h"

/* 0x800E0958 */
TouchedTrigger g_touchedTrigger = { 0, 0, { 0, 0, 0, 0 } };

/* 0x800E0964 - unused bytes */
#if MML2_REGION_JP
uint32_t g_touchedTriggerPadding = 0x34422000;
#else
uint32_t g_touchedTriggerPadding = 0x00B0B0B0;
#endif
