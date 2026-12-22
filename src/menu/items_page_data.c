#include "item_life_menu.h"
#include "items_page.h"
#include "menu_data.h"
#include "message_data.h"
#include "message_script_encoding.h"
#include "scalar_types.h"
#include "state_tables.h"

/* JP 0x801E21D4; US 0x801E23C8 */
/* A one-line message script: the offset of its line, then "00/00" with the slash as 0x4B, and the end code FB 1F.
   The item page writes the count and capacity digits before drawing it. */
/* clang-format off */
ItemCountText g_itemCountText = {
    { 0x02, 0x00, 0x00, 0x00, 0x4b, 0x00, 0x00, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT, 0x00, 0x00, 0x00 }
};
/* clang-format on */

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
const FileTable g_fileTables_menu_items_page_data[] = {
    {"COMMON/SUBSCN.BIN", &g_chosenScreenX, sizeof(g_chosenScreenX)},
    {"COMMON/SUBSCN.BIN", &g_chosenScreenY, sizeof(g_chosenScreenY)},
    {"COMMON/SUBSCN.BIN", &g_itemCountText, sizeof(g_itemCountText)},
    {"COMMON/SUBSCN.BIN", &g_savedScreenX, sizeof(g_savedScreenX)},
    {"COMMON/SUBSCN.BIN", &g_savedScreenY, sizeof(g_savedScreenY)},
    {0},
};
