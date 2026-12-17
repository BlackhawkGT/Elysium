#include "main_memory_card_io.h"
#include "menus.h"
#include "scalar_types.h"

void LoadGameMenu_Open(LoadGameMenu *menu);
void LoadGameMenu_HandleCardErrors(LoadGameMenu *menu, MainMemoryCardState *card);
void LoadGameMenu_ListSaves(LoadGameMenu *menu);
void LoadGameMenu_ChooseCard(LoadGameMenu *menu, MainMemoryCardState *card);
void LoadGameMenu_ChooseSave(LoadGameMenu *menu, MainMemoryCardState *card);
void LoadGameMenu_LoadSave(LoadGameMenu *menu, MainMemoryCardState *card);

/* 0x800B12E8 */
LoadGameMenuStep g_loadGameMenuSteps[] = {
    { .menu = LoadGameMenu_Open },
    { .menu = LoadGameMenu_Open },
    { .withCard = LoadGameMenu_HandleCardErrors },
    { .menu = LoadGameMenu_ListSaves },
    { .withCard = LoadGameMenu_ChooseCard },
    { .withCard = LoadGameMenu_ChooseSave },
    { .withCard = LoadGameMenu_LoadSave },
};

/* 0x800B10CC */
/* The tiles of the scrolling 32x32 banner for each difficulty. */
#if MML2_REGION_JP
uint8_t g_titleDifficultyBannerTiles[3][44] = {
    { 63, 63, 63, 63, 63, 63, 63, 0,  1,  2,  3,  4,  5,  6,  63, 63, 63, 63, 63, 63, 63, 63,
      63, 8,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 63, 63, 63, 63, 63, 63 },
    { 39, 39, 39, 39, 39, 39, 40, 41, 42, 43, 44, 45, 46, 47, 39, 39, 39, 39, 39, 39, 39, 39,
      48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 39, 39, 39, 39, 39, 39 },
    { 63, 63, 63, 63, 63, 63, 63, 24, 25, 26, 27, 28, 29, 63, 63, 63, 63, 63, 63, 63, 32, 33,
      34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 63 },
};
#else
uint8_t g_titleDifficultyBannerTiles[3][44] = {
    { 63, 63, 63, 63, 63, 63, 32, 33, 34, 35, 36, 37, 38, 39, 63, 63, 63, 63, 63, 63, 63, 63,
      63, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 63, 63, 63, 63, 63 },
    { 63, 63, 63, 63, 63, 63, 40, 41, 42, 43, 44, 45, 46, 47, 63, 63, 63, 63, 63, 63, 63, 63,
      63, 63, 63, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 63, 63, 63, 63, 63, 63, 63, 63 },
    { 63, 63, 63, 63, 0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 63, 63, 63, 63, 63, 63, 63,
      63, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 63, 63, 63, 63, 63, 63 },
};
#endif

/* 0x800B130C */
LoadGameMenu g_saveMenu = { { { 0, 0, 0, 0 } }, { 0 }, 0, 0, 0, { 0 }, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_title_screen_data[] = {
    {"COMMON/DEMO.BIN", (void *)&g_saveMenu, sizeof(g_saveMenu)},
    {0},
};
