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
