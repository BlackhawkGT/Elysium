#include "scalar_types.h"
#include "state_tables.h"

/* 0x800B1304 */
ActorFunc **g_savedActorTypes = 0;

/* 0x800B1308 */
uint8_t g_menuSavedDrawClearBackground = 0;

/* 0x800B1309 - unused bytes */
uint8_t g_menuSavedDrawClearBackgroundPadding = 0;
#if MML2_REGION_JP
uint16_t g_menuSavedDrawClearBackgroundPadding2 = 0;
#else
uint16_t g_menuSavedDrawClearBackgroundPadding2 = 0xA202;
#endif
