#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "forbidden_island_map.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "items.h"
#include "menus.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_ids.h"
#include "message_window.h"
#include "packet_tags.h"
#include "player_equipment_levels.h"
#include "player_struct.h"
#include "player_views.h"
#include "quiz.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "ps1_libgpu.h"
#include "townsperson.h"
#include "weapon.h"
#include "weapon_development_weapon_list.h"
#include "weapon_functions.h"
#include "world_functions.h"

int GetWeaponUpgradeCost(const void *unused, int weapon, int stat);

/* 0x800EB5C4 */
void WeaponDevelopmentMenu_ChooseUpgradeLevel(struct EventScene *scene, WeaponDevelopmentMenu *menu)
{
    int openResult;
    uint32_t choice;
    uint32_t *windowFlags;
    uint32_t flags;
    switch (menu->progress.menu.phases.bytes.phase) {
        case 0:
            menu->upgradeStat = 0;
            menu->progress.menu.phases.bytes.phase++;
        case 1:
            ResetMessageBox(0, 0);
            ResetMessageBox(4, 0);
            menu->progress.menu.phases.bytes.phase++;
        case 2:
            openResult = OpenMessageBox(4, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_STAT_MENU);
            windowFlags = &g_messageBoxes[4].flags;
            flags = *windowFlags & ~MSGWIN_CHOICE_MASK;
            *windowFlags = flags | ((uint32_t)(signed char)menu->upgradeStat * 256 & MSGWIN_CHOICE_MASK);
            if (openResult == -1) {
                break;
            }
            menu->progress.menu.phases.bytes.phase++;
        case 3:
            openResult = OpenMessageBox(0, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_CHOOSE_STAT);
            if (openResult == -1) {
                break;
            }
            menu->progress.menu.phases.bytes.phase++;
        case 4:
            menu->upgradeStat = (g_messageBox4Flags & MSGWIN_CHOICE_MASK) >> 8;
            if ((GetMessageBoxStatus(4) & 4) != 0) {
                choice = g_messageGlobalFlagsUpper16;
                switch (choice & 0xf) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                        menu->upgradeStat = (uint8_t)choice & 0xf;
                        menu->progress.menu.pageStep = 2;
                        menu->progress.menu.phases.bytes.phase = 0;
                        break;
                    case 5:
                    case 6:
                        menu->progress.menu.phases.bytes.phase = 10;
                        break;
                }
            }
            break;
        case 10:
            ResetMessageBox(0, 0);
            ResetMessageBox(4, 0);
            menu->progress.menu.pageStep = 0;
            menu->progress.menu.phases.bytes.phase = 2;
            break;
    }
    WeaponDevelopmentMenu_DrawWeaponStats(menu, 16, 117, menu->weaponItem,
                                          (signed char)menu->upgradeStat | WEAPON_STATS_PREVIEW);
}

/* 0x800EB784 */
void WeaponDevelopmentMenu_BuyUpgrade(struct EventScene *unused, WeaponDevelopmentMenu *menu)
{
    int weapon;
    int opened;
    WeaponLevels *levels;
    Player *player = &g_player;
    weapon = menu->weaponItem - ITEM_FLAG_BASE;
    switch (menu->progress.menu.phases.bytes.phase) {
        case 0:
            switch (menu->progress.menu.phases.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    ResetMessageBox(0, 0);
                    if ((menu->upgradePrice = GetWeaponUpgradeCost(menu, weapon, (signed char)menu->upgradeStat)) < 0) {
                        menu->progress.menu.phases.phases = 4;
                        break;
                    }
                    menu->progress.menu.phases.bytes.subPhase++;
                case 1:
                    opened = OpenMessageBox(0, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_ZENNY_AMOUNT);
                    if (opened == -1)
                        break;
                    menu->progress.menu.phases.bytes.subPhase++;
                case 2:
                    g_messageBox2Number = menu->upgradePrice;
                    opened = OpenMessageBox(2, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_UPGRADE_PRICE);
                    if (opened == -1)
                        break;
                    menu->progress.menu.phases.bytes.subPhase++;
                case 3:
                    if (GetMessageBoxStatus(2) != 0)
                        break;
                    switch ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) >> 8) {
                        case 0:
                            if (g_zenny < menu->upgradePrice) {
                                menu->progress.menu.phases.phases = 3;
                            } else {
                                menu->progress.menu.phases.phases = 2;
                            }
                            break;
                        case 1:
                        case 2:
                            menu->progress.menu.phases.phases = 1;
                            break;
                    }
                    break;
            }
            break;
        case 1:
            ResetMessageBox(0, 0);
            ResetMessageBox(2, 0);
            menu->progress.menu.pageStep = 1;
            menu->progress.menu.phases.phases = 1;
            break;
        case 2:
            switch (menu->progress.menu.phases.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    g_zenny -= menu->upgradePrice;
                    levels = &((PlayerValues *)player)->equipment.weaponLevels[weapon];
                    switch ((signed char)menu->upgradeStat) {
                        case STAT_ATTACK:
                            levels->attack++;
                            break;
                        case STAT_ENERGY:
                            levels->energy++;
                            break;
                        case STAT_RANGE:
                            levels->range++;
                            break;
                        case STAT_RAPID:
                            levels->rapid++;
                            break;
                        default:
                            levels->special++;
                            break;
                    }
                    menu->progress.menu.phases.bytes.subPhase++;
                    break;
                case 1:
                    opened = OpenMessageBox(2, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_UPGRADE_DONE);
                    if (opened == -1)
                        break;
                    menu->progress.menu.phases.bytes.subPhase++;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.menu.phases.phases = 1;
                    }
                    break;
            }
            break;
        case 3:
            switch (menu->progress.menu.phases.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    menu->progress.menu.phases.bytes.subPhase++;
                case 1:
                    opened =
                        OpenMessageBox(2, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_NOT_ENOUGH_ZENNY);
                    if (opened == -1)
                        break;
                    menu->progress.menu.phases.bytes.subPhase++;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.menu.phases.phases = 1;
                    }
                    break;
            }
            break;
        case 4:
            switch (menu->progress.menu.phases.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    menu->progress.menu.phases.bytes.subPhase++;
                case 1:
                    opened = OpenMessageBox(2, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_MAXED_OUT);
                    if (opened == -1)
                        break;
                    menu->progress.menu.phases.bytes.subPhase++;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.menu.phases.phases = 1;
                    }
                    break;
            }
            break;
    }
    if (menu->progress.menu.phases.bytes.phase < 2) {
        WeaponDevelopmentMenu_DrawWeaponStats(menu, 16, 117, menu->weaponItem,
                                              (signed char)menu->upgradeStat | WEAPON_STATS_PREVIEW);
    } else {
        WeaponDevelopmentMenu_DrawWeaponStats(menu, 16, 117, menu->weaponItem, 0);
    }
}

/* Setting and restoring the draw offset keeps the sprite and marker positions local to the map. */
/* 0x800F6568 */
void DrawMapForbiddenIsland(void)
{
    int x;
    int y;
    int roomNumber;
    MapScreenRoom *room;
    DrawArea *drawArea;
    uint32_t *ot;
    uint32_t *packet;
    ScreenRect clipRect;
    struct {
        uint16_t x, y;
    } origin;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;

    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x10:
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x11:
                map->screen.room = 2;
                break;
            default:
                roomNumber = 4;
                if (g_gameplayState.location.bytes.area == 0) {
                    roomNumber = 3;
                }
                map->screen.room = roomNumber;
                break;
        }
        map->screen.floorCount = 1;
        map->screen.lastFloor = 0xff;
        map->screen.scrollMaxY = 256;
        map->screen.scrollMaxX = 256;
        map->screen.floor = 0;
        map->screen.scrollMinY = 0;
        map->screen.scrollMinX = 0;
        room = &g_forbiddenIslandMapRooms[map->screen.room];
        x = room->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
        y = room->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
        map->screen.scrollX = x;
        map->screen.scrollY = y;
        map->screen.initialized++;
    } else {
        room = &g_forbiddenIslandMapRooms[map->screen.room];
        x = room->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
        y = room->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
    }
    if (map->runtime.selectedMarker != 0) {
        map->screen.scrollX = map->runtime.selectedMarker[2];
        map->screen.scrollY = map->runtime.selectedMarker[3];
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    drawArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex];
    clipRect.x = map->screen.windowX;
    clipRect.y = map->screen.windowY + drawArea->rectangle.y;
    clipRect.w = map->screen.windowW;
    clipRect.h = map->screen.windowH;
    SetDrawArea((DR_AREA *)packet, &clipRect);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x88, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin.y = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + drawArea->rectangle.y;
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    g_mapOriginX = 0;
    g_mapOriginY = 0;
    packet[1] = 0x64808080;
    packet[2] = g_mapOriginWord;
    packet[3] = 0x7fc00000;
    packet[4] = 0x1000100;
    *packet = PACKET_TAG(packet + 5, 4);
    packet += 5;
    if (g_gameplayState.storyProgress < 2) {
        uint32_t *nextPacket = packet + 4;
        packet[1] = 0x6000ffff;
        g_mapSpriteX = 89;
        g_mapSpriteY = 219;
        packet[3] = 0x20002;
        packet[2] = g_mapSpritePositionWord;
        *packet = PACKET_TAG(nextPacket, 3);
        packet = nextPacket;
    } else {
        packet = DrawMapIcon(packet, 91, 220, 6);
    }
    packet = DrawMapPlayerArrow(packet, (int16_t)x, (int16_t)y);
    if (GetAutoNavState() == 1 && map->runtime.autoNavMarker != 0) {
        packet = DrawAutoNavMarker(packet, map->runtime.autoNavMarker[2], map->runtime.autoNavMarker[3], 1);
    }
    if (map->runtime.selectedMarker != 0) {
        packet = DrawAutoNavMarker(packet, map->runtime.selectedMarker[2], map->runtime.selectedMarker[3], 0);
    }
    SetDrawArea((DR_AREA *)packet, &drawArea->rectangle);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = drawArea->rectangle.x;
    origin.y = drawArea->rectangle.y;
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = *ot | 0x2000000;
    *ot = PACKET_LINK(g_nextPacket);
    packet += 3;
    g_nextPacket = packet;
}

/* 0x800EBBC8 */
void WeaponDevelopmentMenu_RunCombinePage(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    short item;
    uint32_t messageBoxStatus;
    g_weaponDevelopmentMenuCombineSteps[menu->progress.menu.pageStep](scene, menu);
    WeaponDevelopmentMenu_DrawItemList(menu, 16, 64, 6, 1);
    messageBoxStatus = GetMessageBoxStatus(1);
    if ((messageBoxStatus & 4) != 0 && menu->rows.bytes.cursorRow != 0xff && (item = menu->combineItem) >= 0) {
        OpenMessageBox(2, g_itemDescriptions,
                       item >= ITEM_FLAG_BASE ? (short)(menu->combineItem - ITEM_FLAG_BASE) : item);
    }
}

/* 0x800FA1E4 */
MapScreenRoom g_forbiddenIslandMapRooms[5] = {
    /* 0 */ { 0, 0, 0, 0, 68, 227 },
    /* 1 */ { 0, 0, 0, 0, 84, 189 },
    /* 2 */ { 0, 0, 0, 0, 67, 158 },
    /* 3 */ { 0, 0, 0, 0, 96, 99 },
    /* 4 */ { 0, 0, 0, 0, 154, 66 },
};
