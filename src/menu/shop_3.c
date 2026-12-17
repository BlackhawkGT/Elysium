#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_functions.h"
#include "scalar_types.h"
#include "shop_menu.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800EDDB4 */
void RefreshShopSoldOutFlags(ShopMenu *shopMenu)
{
    int index;
    /* Each equipment kind starts at 1: its first item is the empty slot, cleared at the end. */
    index = 1;
    do {
        if (IsGameFlagSet(index + (ITEM_FLAG_BASE + ITEM_FIRST_BUSTER_PART)) &&
            IsGameFlagSet(index + (SHOP_STOCK_FLAG_BASE + ITEM_FIRST_BUSTER_PART)))
            ClearGameFlag(index + (SHOP_STOCK_FLAG_BASE + ITEM_FIRST_BUSTER_PART));
        index++;
    } while (index < ITEM_FIRST_HELMET - ITEM_FIRST_BUSTER_PART);
    index = 1;
    do {
        if (IsGameFlagSet(index + (ITEM_FLAG_BASE + ITEM_FIRST_HELMET)) &&
            IsGameFlagSet(index + (SHOP_STOCK_FLAG_BASE + ITEM_FIRST_HELMET)))
            ClearGameFlag(index + (SHOP_STOCK_FLAG_BASE + ITEM_FIRST_HELMET));
        index++;
    } while (index < ITEM_FIRST_ARMOR - ITEM_FIRST_HELMET);
    index = 1;
    do {
        if (IsGameFlagSet(index + (ITEM_FLAG_BASE + ITEM_FIRST_ARMOR)) &&
            IsGameFlagSet(index + (SHOP_STOCK_FLAG_BASE + ITEM_FIRST_ARMOR)))
            ClearGameFlag(index + (SHOP_STOCK_FLAG_BASE + ITEM_FIRST_ARMOR));
        index++;
    } while (index < ITEM_FIRST_SHOES - ITEM_FIRST_ARMOR);
    index = 1;
    do {
        if (IsGameFlagSet(index + (ITEM_FLAG_BASE + ITEM_FIRST_SHOES)) &&
            IsGameFlagSet(index + (SHOP_STOCK_FLAG_BASE + ITEM_FIRST_SHOES)))
            ClearGameFlag(index + (SHOP_STOCK_FLAG_BASE + ITEM_FIRST_SHOES));
        index++;
    } while (index < ITEM_FIRST_KEY - ITEM_FIRST_SHOES);
    index = 0;
    do {
        if (IsGameFlagSet(index + (ITEM_FLAG_BASE + ITEM_ENERGY_CANTEEN)) &&
            IsGameFlagSet(index + (SHOP_STOCK_FLAG_BASE + ITEM_ENERGY_CANTEEN)))
            ClearGameFlag(index + (SHOP_STOCK_FLAG_BASE + ITEM_ENERGY_CANTEEN));
        index++;
    } while (index < 120);
    index = 0;
    do {
        UpdateShopItemSoldOut(shopMenu, (int16_t)(index + SHOP_SPECIAL_FIRST));
        index++;
    } while (index < SHOP_SPECIAL_COUNT);
    ClearGameFlag(ITEM_FLAG_BASE + ITEM_NO_BUSTER_PART);
    ClearGameFlag(ITEM_FLAG_BASE + ITEM_NO_HELMET);
    ClearGameFlag(ITEM_FLAG_BASE + ITEM_NO_ARMOR);
    ClearGameFlag(ITEM_FLAG_BASE + ITEM_NO_SHOES);
    ClearGameFlag(SHOP_STOCK_FLAG_BASE + ITEM_NO_BUSTER_PART);
    ClearGameFlag(SHOP_STOCK_FLAG_BASE + ITEM_NO_HELMET);
    ClearGameFlag(SHOP_STOCK_FLAG_BASE + ITEM_NO_ARMOR);
    ClearGameFlag(SHOP_STOCK_FLAG_BASE + ITEM_NO_SHOES);
}
