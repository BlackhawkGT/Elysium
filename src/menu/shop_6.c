#include "shop_menu.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_functions.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800EE25C */
void UpdateShopItemSoldOut(ShopMenu *shop, short item)
{
    Player *player = &g_player;
    switch (item) {
        case SHOP_SPECIAL_FIRST:
            if ((((int)(int16_t)player->maxLife - 80) >> 4) >= 5) {
                ClearGameFlag(SHOP_SPECIAL_FLAG_BASE);
            }
            break;
        case SHOP_SPECIAL_FIRST + 1:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_ENERGY_CANTEEN) != 0) {
                if ((signed char)g_saveGameplayState.energyCanteenCapacity >= 99) {
                    ClearGameFlag(SHOP_SPECIAL_FLAG_BASE + 1);
                    return;
                }
                SetGameFlag(SHOP_SPECIAL_FLAG_BASE + 1);
                return;
            }
            ClearGameFlag(SHOP_SPECIAL_FLAG_BASE + 1);
            return;
        case SHOP_SPECIAL_FIRST + 2:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_MEDICINE_BOTTLE) != 0) {
                if ((signed char)g_saveGameplayState.medicineCapacity >= 99) {
                    ClearGameFlag(SHOP_SPECIAL_FLAG_BASE + 2);
                    return;
                }
                SetGameFlag(SHOP_SPECIAL_FLAG_BASE + 2);
                return;
            }
            ClearGameFlag(SHOP_SPECIAL_FLAG_BASE + 2);
            return;
    }
}

/* 0x800EDF8C */
void BuyShopItem(ShopMenu *shop, short item)
{
    int price;
    int level;
    int itemFlag;
    short maxLife;
    Player *player = &g_player;
    price = GetShopPrice(item, 1);
    AddZenny(-(uint32_t)price);
    if (item >= ITEM_FLAG_BASE + ITEM_FIRST_BUSTER_PART && item < SHOP_SPECIAL_FIRST) {
        itemFlag = item;
        ClearGameFlag(itemFlag + (SHOP_STOCK_FLAG_BASE - ITEM_FLAG_BASE));
        SetGameFlag(itemFlag);
        switch (itemFlag) {
            case ITEM_FLAG_BASE + ITEM_ENERGY_CANTEEN:
                g_saveGameplayState.energyCanteenCapacity = 5;
                g_saveGameplayState.energyCanteenCharge = 5;
                return;
            case ITEM_FLAG_BASE + ITEM_MEDICINE_BOTTLE:
                g_saveGameplayState.medicineCapacity = 3;
                g_saveGameplayState.medicineDoses = 3;
                return;
            case ITEM_FLAG_BASE + ITEM_TOILET_CLEANER:
                AdjustUpgradeCostMeter(1000);
                ClearGameFlag(itemFlag);
                SetGameFlag(FLAG_FLUTTER_HAS_TOILET_CLEANER);
                return;
            case ITEM_FLAG_BASE + ITEM_HOUSEPLANT:
                AdjustUpgradeCostMeter(1000);
                ClearGameFlag(itemFlag);
                SetGameFlag(FLAG_FLUTTER_HAS_HOUSEPLANT);
                return;
            case ITEM_FLAG_BASE + ITEM_COMIC_BOOK:
                AdjustUpgradeCostMeter(1000);
                ClearGameFlag(itemFlag);
                SetGameFlag(FLAG_FLUTTER_HAS_COMIC_BOOK);
                return;
            case ITEM_FLAG_BASE + ITEM_VASE:
                AdjustUpgradeCostMeter(1000);
                ClearGameFlag(itemFlag);
                SetGameFlag(FLAG_FLUTTER_HAS_VASE);
                return;
            case ITEM_FLAG_BASE + ITEM_WALLPAPER:
                AdjustUpgradeCostMeter(10000);
                ClearGameFlag(itemFlag);
                SetGameFlag(FLAG_FLUTTER_HAS_WALLPAPER);
                return;
            case ITEM_FLAG_BASE + ITEM_PAINTING:
                AdjustUpgradeCostMeter(1000);
                ClearGameFlag(itemFlag);
                SetGameFlag(FLAG_FLUTTER_HAS_PAINTING);
                return;
            case ITEM_FLAG_BASE + ITEM_GAME_CARTRIDGE:
                AdjustUpgradeCostMeter(1000);
                ClearGameFlag(itemFlag);
                SetGameFlag(FLAG_FLUTTER_HAS_GAME_CARTRIDGE);
                return;
        }
    } else {
        switch (item) {
            case SHOP_SPECIAL_FIRST:
                maxLife = player->maxLife;
                level = (maxLife - 80) >> 4;
                if (level >= 0 && level < 5) {
                    player->maxLife += 16;
                    player->life = player->maxLife;
                }
                break;
            case SHOP_SPECIAL_FIRST + 1:
                if ((signed char)g_saveGameplayState.energyCanteenCapacity < 99) {
                    g_saveGameplayState.energyCanteenCharge = g_saveGameplayState.energyCanteenCapacity =
                        g_saveGameplayState.energyCanteenCapacity + 1;
                }
                break;
            case SHOP_SPECIAL_FIRST + 2:
                if ((signed char)g_saveGameplayState.medicineCapacity < 99) {
                    g_saveGameplayState.medicineDoses = g_saveGameplayState.medicineCapacity =
                        g_saveGameplayState.medicineCapacity + 1;
                }
                break;
        }
        UpdateShopItemSoldOut(shop, item);
        return;
    }
}
