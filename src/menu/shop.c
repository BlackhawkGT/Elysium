#include "animation_pose_build.h"
#include "callbacks_entity.h"
#include "draw_env.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_event_74_steps.h"
#include "frame_counter.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "menu_data.h"
#include "menu_drawing_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_format.h"
#include "message_functions.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "shop_menu.h"
#include "shop_price_text.h"
#include "shop_scene_steps.h"
#include "shop_tables.h"
#include "ps1_libgpu.h"
#include "texture_pages.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"

void RefreshShopSoldOutFlags(ShopMenu *shopMenu);

/* 0x800EBBC4 */
void ShowShopMessageAndEndScene(EventScene *scene)
{
    signed char opened;
    int messageBoxStatus;
    ShopMenu *menu = &g_shopMenu;
    switch (scene->phase) {
        case 0:
            ResetMessageBox(4, 0);
            scene->phase++;
        case 1:
            opened = OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[menu->shopIndex].farewell);
            if (opened == -1) {
                break;
            }
            scene->phase++;
        case 2:
            messageBoxStatus = GetMessageBoxStatus(4);
            if (messageBoxStatus == 0) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            ClearGameFlag(FLAG_SHOP_REQUESTED);
            ClearGameFlag(FLAG_SECOND_SHOP_REQUESTED);
            ResetMessageBox(1, 0);
            SetMessageGlobalModeFlags(0);
            scene->phase++;
            return;
        case 4:
            RestoreSceneControlLock();
            FinishEventScene();
            g_cameraMode = 2;
            g_waitingMessageBoxes &= ~1u;
    }
}

/* 0x800EBD48 */
void ShopMenu_Greet(EventScene *scene, ShopMenu *shop)
{
    int opened;
    int messageBoxStatus;
    switch (shop->progress.values.page) {
        case 0:
            ResetMessageBox(1, 0);
            ResetMessageBox(2, 0);
            ResetMessageBox(3, 0);
            ResetMessageBox(4, 0);
            shop->progress.values.page++;
        case 1:
            opened = OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].greeting);
            if (opened == -1) {
                break;
            }
            shop->progress.values.page++;
        case 2:
            opened = OpenMessageBox(2, g_shopDialogueMessages, MESSAGE_SHOP_MAIN_MENU);
            if (opened != -1) {
                shop->progress.values.page++;
                return;
            }
            break;
        case 3:
            messageBoxStatus = GetMessageBoxStatus(2);
            if (messageBoxStatus == 0) {
                switch ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) >> 8) {
                    case 0:
                        shop->progress.steps = 1;
                        if (shop->shopIndex == 1) {
                            shop->progress.values.page = 1;
                            ResetMessageBox(4, 0);
                            return;
                        }
                        break;
                    case 1:
                        shop->progress.steps = 2;
                        ResetMessageBox(4, 0);
                        return;
                    case 2:
                        shop->progress.steps = 3;
                        ResetMessageBox(4, 0);
                        return;
                    case 3:
                    case 4:
                        EVENT_START_STEP(scene, 2);
                }
                ResetMessageBox(4, 0);
            }
    }
}

/* 0x800EBF88 */
void ShopMenu_ShowIntro(ShopMenu *shop)
{
    int opened;
    switch (shop->progress.values.step) {
        case 0:
            ResetMessageBox(1, 0);
            ResetMessageBox(2, 0);
            ResetMessageBox(3, 0);
            ResetMessageBox(4, 0);
            shop->progress.values.step++;
        case 1:
            if (shop->progress.values.mode == 1)
                opened = OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].menuRepeat);
            else
                opened = OpenMessageBox(4, g_shopDialogueMessages, g_shopMessageTable[shop->shopIndex].menu);
            if (opened == -1)
                break;
            shop->progress.values.step++;
        case 2:
            opened = OpenMessageBox(2, g_shopDialogueMessages, MESSAGE_SHOP_BUY_MENU);
            if (opened == -1)
                break;
            shop->progress.values.step++;
        case 3:
            if (GetMessageBoxStatus(2) == 0) {
                switch ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) >> 8) {
                    case 0:
                        shop->unusedChoice = 0;
                        shop->progress.values.page = 1;
                        shop->progress.values.step = 0;
                        break;
                    case 1:
                        shop->unusedChoice = 1;
                        shop->progress.values.page = 2;
                        shop->progress.values.step = 0;
                        break;
                    case 2:
                    case 3:
                        shop->progress.steps = 0;
                }
                ResetMessageBox(4, 0);
            }
    }
}

/* 0x800EDC84 */
void AddShopStockForProgress(void *shopMenu)
{
    uint8_t *itemList;
    uint8_t item;
    int i;
    int j;
    for (i = 0; i <= (uint8_t)g_storyProgress; i++) {
        if (IsGameFlagSet(i + SHOP_STOCK_FLAG_BASE) == 0) {
            itemList = g_shopStockByProgress[i];
            if (itemList != 0) {
                for (j = 0; (item = itemList[j++]) != 0xff;) {
                    SetGameFlag(item + SHOP_STOCK_FLAG_BASE);
                }
            }
            itemList = g_shopExtraStockByProgress[i];
            if (itemList != 0) {
                for (j = 0; (item = itemList[j++]) != 0xff;) {
                    SetGameFlag(item + SHOP_STOCK_FLAG_BASE);
                }
            }
            SetGameFlag(i + SHOP_STOCK_FLAG_BASE);
        }
    }
}

/* 0x800F14EC */
ShopMessages g_shopMessageTable[2] = {
    { 10, 13, 16, 19, 22, 25, 28, 31, 34, 37, 40, 43, 46, 49, 0, 0 },
    { 55, 58, 61, 64, 67, 70, 73, 76, 79, 82, 85, 88, 91, 94, 97, 0 },
};

/* 0x800ED080 */
void BuildShopItemList(ShopMenu *shop, int mode)
{
    int itemCount;
    int excludedCount;
    int i;
    int j;
    int id;
    uint16_t base;
    uint16_t count;
    Player *player = &g_player;
    itemCount = 0;
    excludedCount = 0;
    mode &= 3;
    for (i = 0; i < SHOP_SPECIAL_COUNT; i++) {
        UpdateShopItemSoldOut(shop, i + SHOP_SPECIAL_FIRST);
    }
    base = g_shopItemListLayout[mode & 1].base;
    count = g_shopItemListLayout[mode & 1].count;
    if (mode & 2) {
        for (j = 0; g_shopSellExclusions[j] != -1; j++) {
            g_shopExcludedItems[excludedCount++] = g_shopSellExclusions[j];
        }
        if (mode & 1) {
            for (i = 0; i < 3; i++) {
                g_shopExcludedItems[excludedCount++] =
                    (signed char)player->busterParts[i] + (ITEM_FLAG_BASE + ITEM_FIRST_BUSTER_PART);
            }
            g_shopExcludedItems[excludedCount++] = (signed char)player->helmet + (ITEM_FLAG_BASE + ITEM_FIRST_HELMET);
            g_shopExcludedItems[excludedCount++] = player->armor + (ITEM_FLAG_BASE + ITEM_FIRST_ARMOR);
            g_shopExcludedItems[excludedCount++] = player->shoes + (ITEM_FLAG_BASE + ITEM_FIRST_SHOES);
        }
        for (i = 0; i < count; i++) {
            for (j = 0; j < excludedCount; j++) {
                if (g_shopExcludedItems[j] == ITEM_FLAG_BASE + base + i) {
                    break;
                }
            }
            if (j == excludedCount && IsGameFlagSet(ITEM_FLAG_BASE + base + i) != 0) {
                g_shopItemList[itemCount++] = base + ITEM_FLAG_BASE + i;
            }
        }
    } else {
        if (shop->shopIndex == 0 && (mode & 1) == 0) {
            for (i = 0; i < SHOP_SPECIAL_COUNT; i++) {
                if (IsGameFlagSet(i + SHOP_SPECIAL_FLAG_BASE) != 0) {
                    g_shopItemList[itemCount++] = i + SHOP_SPECIAL_FIRST;
                }
            }
        }
        for (i = 0; i < count; i++) {
            id = base + i;
            if (shop->shopIndex == 0) {
                if (id >= 0xbc) {
                    continue;
                }
            } else if (id < 0xbc) {
                continue;
            }
            if (IsGameFlagSet(id + SHOP_STOCK_FLAG_BASE) != 0) {
                g_shopItemList[itemCount++] = id + ITEM_FLAG_BASE;
            }
        }
    }
    g_shopItemList[itemCount++] = ITEM_LIST_END;
    shop->itemCount = itemCount;
    shop->visibleRows = 6;
}

/* 0x800FB4A4 */
void DrawShopItemIcon(int screenX, short screenY, short item)
{
    uint32_t *packet;
    uint32_t *orderingTable;
    uint8_t icon;
    if (item >= ITEM_FIRST_BUSTER_PART && item < ITEM_FIRST_HELMET) {
        icon = 0;
    } else if (item >= ITEM_FIRST_HELMET && item < ITEM_FIRST_ARMOR) {
        icon = 2;
    } else if (item >= ITEM_FIRST_ARMOR && item < ITEM_FIRST_SHOES) {
        icon = 3;
    } else if (item >= ITEM_FIRST_SHOES && item < ITEM_FIRST_KEY) {
        icon = 1;
    } else if (item >= 0x83 && item < 0x88) {
        icon = 9;
    } else if (item >= 0x88 && item < 0xbc) {
        icon = 6;
    } else if (item >= 0xcd && item < 0xd0) {
        icon = 10;
    } else if (item >= 0xbc && item < 0xbe) {
        icon = 8;
    } else if (item >= 0xbe && item < 0xc1) {
        icon = 7;
#if MML2_REGION_JP
    } else if (item >= 0xc2 && item < 0xf7) {
#else
    } else if (item >= 0xc3 && item < 0xf7) {
#endif
        icon = 8;
    } else {
        icon = 5;
    }
    packet = g_nextPacket;
    orderingTable = &g_currentDrawBuffer->orderingTable[3];
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
    packet[2] = PACKET_TAG(PACKET_AT(*orderingTable & 0xffffff), 3);
    packet[3] = 0x7c808080;
    packet[4] = (screenY << 16) | (screenX & 0xffff);
    packet[5] = g_shopItemIconTextures[icon];
    packet += 6;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x800513B8 */
int GetShopPrice(short item, int applyReputation)
{
    Player *player = &g_player;
    int row;
    int price;
    if (item < ITEM_FLAG_BASE || item >= 0x480) {
        if (item < 0x480 || item >= 0x580) {
            return 0;
        }
        item += 0x100;
    }
    switch (item) {
        case SHOP_SPECIAL_FIRST:
            row = ((int16_t)player->maxLife - 80) >> 4;
            if (row < 0 || row > 4) {
                return 0;
            }
            price = g_lifeGaugeUpgradePrices[row];
            break;
        case SHOP_SPECIAL_FIRST + 1:
            row = (signed char)g_saveGameplayState.energyCanteenCapacity;
            if (row < 0 || row > 99) {
                return 0;
            }
            if (row > 14) {
                row = 14;
            }
            price = g_canteenUpgradePrices[row];
            break;
        case SHOP_SPECIAL_FIRST + 2:
            row = (signed char)g_saveGameplayState.medicineCapacity;
            if (row < 0 || row > 99) {
                return 0;
            }
            if (row > 14) {
                row = 14;
            }
            price = g_medicineUpgradePrices[row];
            break;
        default:
            price = g_shopPrices[item - ITEM_FLAG_BASE];
            break;
    }
    if (price < 0) {
        price = -price * 500;
    }
    if (applyReputation != 0) {
        switch (g_gameplayState.reputationLevel) {
            case 0:
                price = 4 * price / 5;
                break;
            case 1:
                break;
            case 2:
                price = price * 6 / 5;
                break;
        }
    }
    if (price > 9999999) {
        price = 9999999;
    }
    return price;
}

/* 0x800FA320 */
void DrawShopMenu(ShopMenu *shop, uint32_t listMode)
{
    uint8_t dimmed;
    uint32_t *packet;
    uint32_t *orderingTable;
    int y;
    signed char scroll;
    int row;
    int rowCount;
    int listIndex;
    int price;
    int item;
    int attr;
    int x;
    uint8_t color;
    ScreenRect rect;

    if (DrawShopListUI(shop, listMode & 3)) /* native UI */
        return; /* native UI */
    x = 37;
    y = 63;
    dimmed = shop->progress.values.step != 0;
    listMode &= 3;
    scroll = shop->slideData.values.scrollSlide;
    if (scroll != 0 && (scroll < 0 ? -scroll : scroll) < 3) {
        if (shop->slideData.values.scrollSlide > 0) {
            switch ((signed char)(shop->slideData.values.scrollSlide % 3)) {
                case 1:
                    y -= 10;
                    break;
                case 2:
                    y -= 5;
                    break;
            }
        } else {
            switch (-shop->slideData.values.scrollSlide % 3) {
                case 1:
                    y -= 5;
                    break;
                case 2:
                    y -= 10;
                    break;
            }
        }
    }
    packet = g_nextPacket;
    orderingTable = &g_currentDrawBuffer->orderingTable[3];
    g_nextPacket += 3;
    SetDrawArea((DR_AREA *)packet, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    packet[0] = *orderingTable | 0x2000000;
    *orderingTable = PACKET_ADDRESS(packet);
    if (shop->itemCount > 6) {
        rowCount = 6;
    } else {
        rowCount = shop->itemCount;
    }
    for (row = 0; row < rowCount + 1; row++) {
        listIndex = shop->topRow + row;
        if (shop->slideData.values.scrollSlide < 0) {
            listIndex--;
        }
        if (dimmed) {
            color = 8;
        } else {
            color = 0;
        }
        item = g_shopItemList[listIndex];
        if (item != ITEM_LIST_END) {
            if (listMode & 2) {
                price = (GetShopPrice(item, 0) + 3) >> 2;
            } else {
                price = GetShopPrice(item, 1);
                if (price > g_gameplayState.zenny) {
                    color |= 8;
                }
            }
            FormatMessageInteger(price, g_shopPriceTexts[row].line.digits, 0);
            attr = (color << 19) | ((y & 0x1ff) << 10);
            ParseMessageScriptSegment(attr | ((x + 150) & 0x3ff), g_shopPriceTexts[row].script, 0, 0x10);
            item -= ITEM_FLAG_BASE;
            if (item < 0) {
                item = 0;
            }
            ParseMessageScriptSegment(attr | ((x + 15) & 0x3ff), (uint8_t *)g_itemNames,
                                      item < ITEM_FLAG_BASE ? item : item - ITEM_FLAG_BASE, 0x10);
            DrawShopItemIcon(x, y - 2, item);
        } else {
            ParseMessageScriptSegment((color << 19) | ((y & 0x1ff) << 10) | ((x + 15) & 0x3ff), (uint8_t *)g_itemNames,
                                      0x105, 0x10);
        }
        y += 16;
    }
    packet = g_nextPacket;
    g_nextPacket += 3;
    orderingTable = &g_currentDrawBuffer->orderingTable[3];
    rect.x = 25;
    rect.y = g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y + 62;
    rect.w = 276;
    rect.h = rowCount * 16 - 1;
    SetDrawArea((DR_AREA *)packet, &rect);
    packet[0] = *orderingTable | 0x2000000;
    *orderingTable = PACKET_ADDRESS(packet);
    if (shop->cursorRow != 0xff) {
        if (dimmed) {
            x = 24;
            color = 0x60;
        } else {
            x = g_shopCursorSway[(g_frameCounter >> 1) % 16] + 24;
            color = 0x80;
        }
        packet = g_nextPacket;
        orderingTable = &g_currentDrawBuffer->orderingTable[3];
        y = shop->cursorRow * 16 + 63;
        packet[0] = PACKET_TAG(packet + 2, 1);
        packet[1] = GPU_DRAW_MODE(0x1f, 1, 0);
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        packet[0] = *orderingTable | 0x4000000;
        packet[1] = GPU_SPRITE_COLOR | (color << 16) | (color << 8) | color;
        packet[2] = (y << 16) | (x & 0xffff);
        packet[3] = GPU_UV_CLUT(192, 144, 0x7F3C);
        packet[4] = GPU_WH(12, 12);
        *orderingTable = PACKET_ADDRESS(g_nextPacket);
        packet += GPU_PACKET_WORDS(SPRT);
        g_nextPacket = packet;
    }
    /* The arrows brighten and dim over a 32-frame cycle. */
    color = g_frameCounter & 0x1f;
    color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
    /* Each scroll arrow is a filled triangle with a closed green outline. */
    if (shop->topRow > 0) {
        orderingTable = &g_currentDrawBuffer->orderingTable[3];
        packet = g_nextPacket;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = (color << 8) | 0x20000000;
        packet[2] = g_shopUpArrowPoints[0];
        packet[3] = g_shopUpArrowPoints[1];
        packet[4] = g_shopUpArrowPoints[2];
        packet += GPU_PACKET_WORDS(POLY_F3);
        packet[0] = *orderingTable | 0x6000000;
        packet[1] = 0x4c008000;
        packet[2] = g_shopUpArrowPoints[0];
        packet[3] = g_shopUpArrowPoints[1];
        packet[4] = g_shopUpArrowPoints[2];
        packet[5] = g_shopUpArrowPoints[0];
        packet[6] = 0x55555555;
        *orderingTable = PACKET_ADDRESS(g_nextPacket);
        packet += 7;
        g_nextPacket = packet;
    }
    if (shop->itemCount - shop->topRow > shop->visibleRows) {
        orderingTable = &g_currentDrawBuffer->orderingTable[3];
        packet = g_nextPacket;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = (color << 8) | 0x20000000;
        packet[2] = g_shopDownArrowPoints[0];
        packet[3] = g_shopDownArrowPoints[1];
        packet[4] = g_shopDownArrowPoints[2];
        packet += GPU_PACKET_WORDS(POLY_F3);
        packet[0] = *orderingTable | 0x6000000;
        packet[1] = 0x4c008000;
        packet[2] = g_shopDownArrowPoints[0];
        packet[3] = g_shopDownArrowPoints[1];
        packet[4] = g_shopDownArrowPoints[2];
        packet[5] = g_shopDownArrowPoints[0];
        packet[6] = 0x55555555;
        *orderingTable = PACKET_ADDRESS(g_nextPacket);
        packet += 7;
        g_nextPacket = packet;
    }
}

/* 0x800EBB78 */
void RunShopSceneUntilClosed(EventScene *scene)
{
    /* The timeline ends with the byte 0xff. */
    if ((uint8_t)scene->timeline->part != 0xff) {
        RunShopMenuState(scene);
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800EBADC */
void OpenShopScene(EventScene *scene)
{
    ShopMenu *menu = &g_shopMenu;
    SetMessageGlobalModeFlags(2);
    BeginEventSceneTimeline(g_shopSceneSetup, g_shopSceneTimeline);
    ResetSceneViewState();
    AdvanceEventSceneTimeline();
    ZeroWordRange(menu, &menu->price);
    if (IsGameFlagSet(FLAG_SECOND_SHOP_REQUESTED) != 0) {
        menu->shopIndex = 1;
    } else {
        menu->shopIndex = 0;
    }
    AddShopStockForProgress(menu);
    RefreshShopSoldOutFlags(menu);
    EVENT_START_STEP(scene, 1);
}

/* JP 0x800F1514; US 0x800F1820 in DAT/ST0AT.BIN */
EventStep g_shopSceneTimeline[2] = {
    { 0, 0, -1, RunShopMenuState },
    { 0xff, 0, 0, 0 },
};

/* JP 0x800F1524; US 0x800F1830 in DAT/ST0AT.BIN */
/* The last of the door scenes' camera views (pitch, heading from the player, distance). */
PaddedShortVector g_unusedShopSceneCameraViews[1] = {
    { 208, 2048, 800, 0 },
};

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

extern ShopMenuStateHandler g_shopMenuStates[4];

/* 0x800EBD08 */
void RunShopMenuState(EventScene *scene)
{
    uint8_t step = g_shopMenu.progress.values.mode;
    g_shopMenuStates[step](scene, &g_shopMenu);
}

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

/* 0x800EBAA0 */
void RunShopScene(EventScene *scene)
{
    g_shopSceneSteps[scene->step](scene);
}

/* 0x800F1690 */
EventSceneStepFunc g_shopSceneSteps[3] = { OpenShopScene, RunShopSceneUntilClosed, ShowShopMessageAndEndScene };
