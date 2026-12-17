#include "shop_menu.h"

/* 0x800EBF08 */
void ShopMenu_Buy(struct EventScene *unused, ShopMenu *shopMenu)
{
    /* Buying and selling share this page table. */
    g_shopMenuPages[shopMenu->progress.values.page](shopMenu);
}

/* 0x800EBF48 */
void ShopMenu_Sell(struct EventScene *unused, ShopMenu *shopMenu)
{
    /* Buying and selling share this page table. */
    g_shopMenuPages[shopMenu->progress.values.page](shopMenu);
}

/* 0x800F16AC */
ShopMenuPageHandler g_shopMenuPages[3] = { ShopMenu_ShowIntro, UpdateShopMenu, UpdateShopMenu };
