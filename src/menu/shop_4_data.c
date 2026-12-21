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
