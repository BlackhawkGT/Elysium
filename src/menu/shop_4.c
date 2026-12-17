#include "game_globals.h"
#include "shop_menu.h"

extern ShopMenuStateHandler g_shopMenuStates[4];

/* 0x800EBD08 */
void RunShopMenuState(EventScene *scene)
{
    uint8_t step = g_shopMenu.progress.values.mode;
    g_shopMenuStates[step](scene, &g_shopMenu);
}
