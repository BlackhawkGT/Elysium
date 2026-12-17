#include "ps1_libc.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "menu_functions.h"
#include "message_ids.h"
#include "position_math_functions.h"
#include "save_state_views.h"
#include "shop_menu.h"
#include "shop_tables.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "controller.h"
#include "math_macros.h"
#include "sound_names.h"
#include "message_flags.h"

/* 0x800EC7B4 */
void ShopMenu_RechargeCanteen(struct EventScene *unused, ShopMenu *shop)
{
    int opened;
    int missingCharges;
    switch (shop->progress.values.page) {
        case 0:
            switch (shop->progress.values.step) {
                case 0:
                    ResetMessageBox(1, 0);
                    ResetMessageBox(2, 0);
                    ResetMessageBox(3, 0);
                    ResetMessageBox(4, 0);
                    shop->progress.values.step++;
                case 1:
                    opened = OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].refillMenu);
                    if (opened == -1) {
                        return;
                    }
                    shop->progress.values.step++;
                case 2:
                    opened = OpenMessageBox(2, g_shopDialogueMessages, MESSAGE_SHOP_RECHARGE_MENU);
                    if (opened == -1) {
                        return;
                    }
                    shop->progress.values.step++;
                    break;
                case 3:
                    if (GetMessageBoxStatus(2) != 0) {
                        return;
                    }
                    switch ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) >> 8) {
                        case 0:
                            shop->progress.values.page = 1;
                            shop->progress.values.step = 0;
                            break;
                        case 1:
                            shop->progress.values.page = 2;
                            shop->progress.values.step = 0;
                            break;
                        case 2:
                        case 3:
                            shop->progress.values.step = 4;
                            break;
                    }
                    ResetMessageBox(4, 0);
                    break;
                case 4:
                    shop->progress.steps = 0;
                    break;
            }
            break;
        case 1:
            switch (shop->progress.values.step) {
                case 0:
                    ResetMessageBox(3, 0);
                    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_ENERGY_CANTEEN) == 0) {
                        shop->progress.values.page = 3;
                        shop->progress.values.step = 0;
                        return;
                    }
                    if ((signed char)g_saveGameplayState.energyCanteenCharge ==
                        (signed char)g_saveGameplayState.energyCanteenCapacity) {
                        shop->progress.values.page = 3;
                        shop->progress.values.step = 10;
                        return;
                    }
                    missingCharges = (signed char)g_saveGameplayState.energyCanteenCapacity -
                                     (signed char)g_saveGameplayState.energyCanteenCharge;
                    shop->price = missingCharges * 100;
                    shop->progress.values.step++;
                case 1:
                    g_messageNumber = shop->price;
                    opened = OpenMessageBox(3, g_shopDialogueMessages,
                                            g_shopMessageTable[shop->shopIndex].canteenRefillPrice);
                    if (opened == -1) {
                        return;
                    }
                    shop->progress.values.step++;
                case 2:
                    if (GetMessageBoxStatus(3) != 0) {
                        return;
                    }
                    switch ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) >> 12) {
                        case 0:
                            shop->progress.values.step = 5;
                            break;
                        case 1:
                        case 2:
                            shop->progress.values.page = 0;
                            shop->progress.values.step = 0;
                            break;
                    }
                    break;
                case 5:
                    if (shop->price > g_saveGameplayState.current.zenny) {
                        shop->progress.values.page = 3;
                        shop->progress.values.step = 20;
                        return;
                    }
                    AddZenny(-shop->price);
                    g_saveGameplayState.energyCanteenCharge = g_saveGameplayState.energyCanteenCapacity;
                    shop->progress.values.step++;
                case 6:
                    ResetMessageBox(4, 0);
                    shop->progress.values.step++;
                case 7:
                    opened =
                        OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].refillThanks);
                    if (opened == -1) {
                        return;
                    }
                    shop->progress.values.step++;
                case 8:
                    if (GetMessageBoxStatus(4) != 0) {
                        return;
                    }
                    shop->progress.values.page = 0;
                    shop->progress.values.step = 4;
                    break;
            }
            break;
        case 2:
            switch (shop->progress.values.step) {
                case 0:
                    ResetMessageBox(3, 0);
                    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_MEDICINE_BOTTLE) == 0) {
                        shop->progress.values.page = 3;
                        shop->progress.values.step = 0;
                        return;
                    }
                    if ((signed char)g_saveGameplayState.medicineDoses ==
                        (signed char)g_saveGameplayState.medicineCapacity) {
                        shop->progress.values.page = 3;
                        shop->progress.values.step = 10;
                        return;
                    }
                    missingCharges = (signed char)g_saveGameplayState.medicineCapacity -
                                     (signed char)g_saveGameplayState.medicineDoses;
                    shop->price = missingCharges * 1000;
                    shop->progress.values.step++;
                case 1:
                    g_messageNumber = shop->price;
                    opened = OpenMessageBox(3, g_shopDialogueMessages,
                                            g_shopMessageTable[shop->shopIndex].medicineRefillPrice);
                    if (opened == -1) {
                        return;
                    }
                    shop->progress.values.step++;
                case 2:
                    if (GetMessageBoxStatus(3) != 0) {
                        return;
                    }
                    switch ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) >> 12) {
                        case 0:
                            shop->progress.values.step = 5;
                            break;
                        case 1:
                        case 2:
                            shop->progress.values.page = 0;
                            shop->progress.values.step = 0;
                            break;
                    }
                    break;
                case 5:
                    if (shop->price > g_saveGameplayState.current.zenny) {
                        shop->progress.values.page = 3;
                        shop->progress.values.step = 20;
                        return;
                    }
                    AddZenny(-shop->price);
                    g_saveGameplayState.medicineDoses = g_saveGameplayState.medicineCapacity;
                    shop->progress.values.step++;
                case 6:
                    ResetMessageBox(4, 0);
                    shop->progress.values.step++;
                case 7:
                    opened =
                        OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].refillThanks);
                    if (opened == -1) {
                        return;
                    }
                    shop->progress.values.step++;
                case 8:
                    if (GetMessageBoxStatus(4) != 0) {
                        return;
                    }
                    shop->progress.values.page = 0;
                    shop->progress.values.step = 4;
                    break;
            }
            break;
        case 3:
            switch (shop->progress.values.step) {
                case 0:
                    opened = OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].notOwned);
                    if (opened != -1) {
                        shop->progress.values.step = 100;
                    }
                    break;
                case 10:
                    opened = OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].alreadyFull);
                    if (opened != -1) {
                        shop->progress.values.step = 100;
                    }
                    break;
                case 20:
                    opened = OpenMessageBox(4, g_shopDialogueMessages,
                                            g_shopMessageTable[shop->shopIndex].refillNotEnoughZenny);
                    if (opened != -1) {
                        shop->progress.values.step = 100;
                    }
                    break;
                case 100:
                    if (GetMessageBoxStatus(4) == 0) {
                        shop->progress.values.page = 0;
                        shop->progress.values.step = 0;
                    }
                    break;
            }
            break;
    }
}

/* 0x800EC148 */
void UpdateShopMenu(ShopMenu *shop)
{
    uint8_t listMode;
    uint32_t choice;
    int result;
    listMode = 0;
    if (shop->progress.values.mode == 2) {
        listMode = 2;
    }
    if (shop->progress.values.page == 2) {
        listMode |= 1;
    }
    switch (shop->progress.values.step) {
        case 0:
            switch (shop->progress.values.subStep) {
                case 0:
                    ResetMessageBox(2, 0);
                    shop->cursorRow = 0;
                    shop->topRow = 0;
                    shop->slideData.slides = 0;
                    shop->progress.values.subStep++;
                case 1:
                    result = OpenMessageBox(2, g_shopDialogueMessages, MESSAGE_SHOP_BLANK_PANEL);
                    if (result == -1) {
                        break;
                    }
                    shop->progress.values.subStep++;
                case 2:
                    ResetMessageBox(1, 0);
                    BuildShopItemList(shop, listMode);
                    MoveShopMenuCursor(shop);
                    if (shop->itemCount <= 0) {
                        shop->cursorRow = 0xff;
                    }
                    shop->progress.values.subStep++;
                case 3:
                    result = OpenMessageBox(1, g_shopDialogueMessages, MESSAGE_SHOP_BLANK_LIST);
                    if (result == -1) {
                        break;
                    }
                    shop->progress.values.subStep++;
                case 4:
                    if (GetMessageBoxStatus(2) & 4) {
                        shop->progress.values.subStep++;
                    }
                    break;
                case 5:
                    result = MoveShopMenuCursor(shop);
                    shop->item = g_shopItemList[shop->topRow + shop->cursorRow];
                    if ((GetMessageBoxStatus(1) & 4) && shop->cursorRow != 0xff) {
                        OpenMessageBox(4, g_itemDescriptions, shop->item - ITEM_FLAG_BASE);
                    }
                    if (result != 0) {
                        if (shop->item == ITEM_LIST_END) {
                            result = -1;
                        }
                        if (result > 0) {
                            if (shop->progress.values.mode == 1) {
                                shop->progress.values.step = 1;
                            } else {
                                shop->progress.values.step = 2;
                            }
                            shop->progress.values.subStep = 0;
                        } else {
                            ResetMessageBox(2, 0);
                            shop->progress.values.subStep = 6;
                        }
                    }
                    break;
                case 6:
                    if (GetMessageBoxStatus(2) == 0) {
                        if (shop->shopIndex == 0) {
                            shop->progress.values.page = 0;
                            shop->progress.values.subStep = 0;
                        } else if (listMode & 2) {
                            shop->progress.values.page = 0;
                            shop->progress.values.subStep = 0;
                        } else {
                            shop->progress.steps = 0;
                        }
                    }
                    break;
            }
            break;
        case 1:
            switch (shop->progress.values.subStep) {
                case 0:
                    ResetMessageBox(4, 0);
                    ResetMessageBox(3, 0);
                    shop->price = GetShopPrice(shop->item, 1);
                    if (shop->price > g_zenny) {
                        shop->progress.values.subStep = 10;
                        break;
                    }
                    shop->progress.values.subStep++;
                case 1:
                    if (GetMessageBoxStatus(1) & 4) {
                        if (shop->item >= ITEM_FLAG_BASE + ITEM_TOILET_CLEANER &&
                            shop->item <= ITEM_FLAG_BASE + ITEM_GAME_CARTRIDGE) {
                            result = OpenMessageBox(3, g_shopDialogueMessages,
                                                    g_shopMessageTable[shop->shopIndex].upgradeConfirm);
                        } else {
                            result =
                                OpenMessageBox(3, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].confirm);
                        }
                        if (result != -1) {
                            shop->progress.values.subStep++;
                        }
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(3) != 0) {
                        break;
                    }
                    choice = (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) >> 12;
                    if (choice == 0) {
                        BuyShopItem(shop, shop->item);
                        BuildShopItemList(shop, listMode);
                        MoveShopMenuCursor(shop);
                        shop->progress.values.subStep++;
                    } else if (choice <= 2) {
                        shop->progress.values.step = 0;
                        shop->progress.values.subStep = 5;
                    }
                    break;
                case 3:
                    result = OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].thanks);
                    if (result == -1) {
                        break;
                    }
                    shop->progress.values.subStep++;
                case 4:
                    if (GetMessageBoxStatus(4) == 0) {
                        shop->progress.values.step = 0;
                        shop->progress.values.subStep = 5;
                    }
                    break;
                case 10:
                    result =
                        OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].notEnoughZenny);
                    if (result == -1) {
                        break;
                    }
                    shop->progress.values.subStep++;
                case 11:
                    if (GetMessageBoxStatus(4) == 0) {
                        shop->progress.values.step = 0;
                        shop->progress.values.subStep = 5;
                    }
                    break;
            }
            break;
        case 2:
            switch (shop->progress.values.subStep) {
                case 0:
                    ResetMessageBox(4, 0);
                    ResetMessageBox(3, 0);
                    shop->progress.values.subStep++;
                case 1:
                    if (GetMessageBoxStatus(1) & 4) {
                        result = OpenMessageBox(3, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].confirm);
                        if (result != -1) {
                            shop->progress.values.subStep++;
                        }
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(3) != 0) {
                        break;
                    }
                    choice = (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) >> 12;
                    if (choice != 0) {
                        if (choice <= 2) {
                            shop->progress.values.step = 0;
                            shop->progress.values.subStep = 5;
                        }
                        break;
                    }
                    SetGameFlag(shop->item + (SHOP_STOCK_FLAG_BASE - ITEM_FLAG_BASE));
                    ClearGameFlag(shop->item);
                    switch (shop->item) {
                        case 0x441:
                            AdjustUpgradeCostMeter(-5000);
                            ClearGameFlag(shop->item + (SHOP_STOCK_FLAG_BASE - ITEM_FLAG_BASE));
                            break;
                        case 0x44d:
                        case 0x44e:
                        case 0x44f:
                            ClearGameFlag(shop->item + (SHOP_STOCK_FLAG_BASE - ITEM_FLAG_BASE));
                            break;
                    }
                    shop->price = (GetShopPrice(shop->item, 0) + 3) >> 2;
                    AddZenny(shop->price);
                    BuildShopItemList(shop, listMode);
                    MoveShopMenuCursor(shop);
                    shop->progress.values.subStep++;
                    break;
                case 3:
                    result = OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].thanks);
                    if (result == -1) {
                        break;
                    }
                    shop->progress.values.subStep++;
                case 4:
                    if (GetMessageBoxStatus(4) == 0) {
                        shop->progress.values.step = 0;
                        shop->progress.values.subStep = 5;
                    }
                    break;
            }
            break;
    }
    if (GetMessageBoxStatus(2) & 4) {
        DrawShopMenu(shop, listMode);
    }
}

/* 0x800F9F34 */
int MoveShopMenuCursor(ShopMenu *shop)
{
    short cursor;
    short scroll;
    int clicked; /* native UI */

    if (shop->slideData.values.cursorSlide != 0) {
        if (shop->slideData.values.cursorSlide > 0) {
            shop->slideData.values.cursorSlide--;
        } else {
            shop->slideData.values.cursorSlide++;
        }
        return 0;
    }
    if (shop->slideData.values.scrollSlide != 0) {
        if (ABS(shop->slideData.values.scrollSlide) < 3) {
            if (shop->slideData.values.scrollSlide > 0) {
                if (--shop->slideData.values.scrollSlide == 0) {
                    shop->topRow++;
                }
            } else {
                if (++shop->slideData.values.scrollSlide == 0) {
                    shop->topRow--;
                }
            }
        } else {
            if (shop->slideData.values.scrollSlide > 0) {
                shop->slideData.values.scrollSlide -= 3;
                shop->topRow++;
            } else {
                shop->slideData.values.scrollSlide += 3;
                shop->topRow--;
            }
        }
        return 0;
    }
    if (g_controller0.pressed & CANCEL_BUTTON) {
        PlaySound(SOUND_MENU_CANCEL);
        return -1;
    }
    if (shop->itemCount == 0) {
        shop->cursorRow = 0xff;
        return 0;
    }
    if (shop->topRow + shop->visibleRows > shop->itemCount) {
        if (shop->topRow != 0) {
            shop->topRow--;
        } else if (shop->cursorRow >= shop->itemCount) {
            shop->cursorRow = shop->itemCount - 1;
        }
    }
    cursor = shop->cursorRow;
    scroll = shop->topRow;
    if ((g_controller0.held & (PAD_R1 | PAD_L1)) != (PAD_R1 | PAD_L1)) {
        if (g_controller0.repeat & PAD_R1) {
            if (cursor == shop->visibleRows - 1) {
                scroll += shop->visibleRows - 1;
            } else {
                cursor = shop->visibleRows - 1;
            }
        }
        if (g_controller0.repeat & PAD_L1) {
            if (cursor == 0) {
                scroll -= shop->visibleRows - 1;
            } else {
                cursor = 0;
            }
        }
    }
    if (g_controller0.repeat & PAD_UP) {
        cursor--;
    }
    if (g_controller0.repeat & PAD_DOWN) {
        cursor++;
    }
    clicked = ListPointer(shop, &cursor, &scroll); /* native UI */
    if (scroll < 0) {
        cursor = 0;
        scroll = 0;
    }
    if (cursor < 0) {
        if (cursor + scroll < 0) {
            scroll = 0;
        } else {
            scroll--;
        }
        cursor = 0;
    }
    if (shop->itemCount > shop->visibleRows) {
        if (cursor + scroll >= shop->itemCount) {
            cursor = shop->visibleRows - 1;
            scroll = shop->itemCount - cursor - 1;
        } else if (cursor >= shop->visibleRows) {
            cursor = shop->visibleRows - 1;
            scroll++;
        }
    } else {
        scroll = 0;
        if (cursor >= shop->itemCount) {
            cursor = shop->itemCount - 1;
        }
    }
    if (cursor != shop->cursorRow || scroll != shop->topRow) {
        if (cursor != shop->cursorRow) {
            shop->slideData.values.cursorSlide = cursor - shop->cursorRow;
            shop->cursorRow = cursor;
        } else {
            shop->slideData.values.scrollSlide = scroll - shop->topRow;
            if (ABS(shop->slideData.values.scrollSlide) > 1) {
                shop->slideData.values.scrollSlide *= 3;
            } else {
                shop->slideData.values.scrollSlide *= 2;
            }
        }
        PlaySound(SOUND_MENU_CURSOR);
        return 0;
    }
    if ((g_controller0.pressed & CONFIRM_BUTTON) || clicked) { /* native UI */
        PlaySound(SOUND_MENU_CONFIRM);
        return 1;
    }
    return 0;
}
