#include "shop_menu.h"
#include "state_tables.h"

void ShopMenu_Greet(struct EventScene *scene, ShopMenu *shop);
void ShopMenu_Buy(struct EventScene *unused, ShopMenu *shopMenu);
void ShopMenu_Sell(struct EventScene *unused, ShopMenu *shopMenu);
void ShopMenu_RechargeCanteen(struct EventScene *unused, ShopMenu *shop);

/* 0x800F169C in DAT/ST0AT.BIN */
ShopMenuStateHandler g_shopMenuStates[4] = {
    ShopMenu_Greet,
    ShopMenu_Buy,
    ShopMenu_Sell,
    ShopMenu_RechargeCanteen,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_shop_4_data[] = {
    {"DAT/ST0AT.BIN", (void *)&g_shopMenuStates, sizeof(g_shopMenuStates)},
    {"DAT/ST1A01T.BIN", (void *)&g_shopMenuStates, sizeof(g_shopMenuStates)},
    {"DAT/ST1AT.BIN", (void *)&g_shopMenuStates, sizeof(g_shopMenuStates)},
    {"DAT/ST1B01T.BIN", (void *)&g_shopMenuStates, sizeof(g_shopMenuStates)},
    {"DAT/ST1BT.BIN", (void *)&g_shopMenuStates, sizeof(g_shopMenuStates)},
    {"DAT/ST2502T.BIN", (void *)&g_shopMenuStates, sizeof(g_shopMenuStates)},
    {"DAT/ST25T.BIN", (void *)&g_shopMenuStates, sizeof(g_shopMenuStates)},
    {"DAT/ST2901T.BIN", (void *)&g_shopMenuStates, sizeof(g_shopMenuStates)},
    {"DAT/ST29T.BIN", (void *)&g_shopMenuStates, sizeof(g_shopMenuStates)},
    {"DAT/ST3BT.BIN", (void *)&g_shopMenuStates, sizeof(g_shopMenuStates)},
    {"DAT/ST3FT.BIN", (void *)&g_shopMenuStates, sizeof(g_shopMenuStates)},
    {0},
};
