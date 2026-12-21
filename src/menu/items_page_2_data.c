#include "menu_data.h"
#include "items_page.h"
#include "item_life_menu.h"
#include "scalar_types.h"

uint32_t UseMedicineBottle(SubScreenMenu *menu);
int UseHyperCartridge(SubScreenMenu *menu);
uint32_t ReadLetter(SubScreenMenu *menu);

/* 0x801E1ECC - what using each item does */
IntHandler g_itemUseActions[] = {
    CommentOnItem, RechargeLifeGauge, UseMedicineBottle, UseHyperCartridge, CommentOnItem,
    CommentOnItem, CommentOnItem,     CommentOnItem,     ReadLetter,        CommentOnItem,
};

/* 0x801E38B9 */
signed char g_chosenScreenX = 0;

/* 0x801E38BA */
signed char g_chosenScreenY = 0;

/* 0x801E38BB */
uint8_t g_savedScreenX = 0;

/* 0x801E38BC */
uint8_t g_savedScreenY = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_items_page_2_data[] = {
    {"COMMON/SUBSCN.BIN", &g_chosenScreenX, sizeof(g_chosenScreenX)},
    {"COMMON/SUBSCN.BIN", &g_chosenScreenY, sizeof(g_chosenScreenY)},
    {"COMMON/SUBSCN.BIN", &g_savedScreenX, sizeof(g_savedScreenX)},
    {"COMMON/SUBSCN.BIN", &g_savedScreenY, sizeof(g_savedScreenY)},
    {0},
};
