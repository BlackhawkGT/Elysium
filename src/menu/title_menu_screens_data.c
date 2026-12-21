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

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_title_menu_screens_data[] = {
    {"COMMON/DEMO.BIN", &g_menuSavedDrawClearBackground, sizeof(g_menuSavedDrawClearBackground)},
    {"COMMON/DEMO.BIN", &g_savedActorTypes, sizeof(g_savedActorTypes)},
    {0},
};
