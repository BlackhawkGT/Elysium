#include "frame_counter.h"
#include "ps1_libgpu.h"
#include "auto_nav_functions.h"
#include "game_runtime_records.h"
#include "menu_drawing_data.h"
#include "main_draw_commands.h"
#include "map_window_drawing.h"
#include "menu_drawing.h"
#include "message_data.h"
#include "render_functions.h"
#include "wrapped_weapon_updates.h"
#include "draw_env.h"

#include "angles.h"
#include "effect_sprite.h"
#include "equipment_menu.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_data.h"
#include "menus.h"
#include "minimap_runtime_state.h"
#include "message_functions.h"
#include "gameplay_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "gpu_primitives.h"
#include "gameplay_render_list.h"
#include "entity_pool_updates.h"
#include "model_drawing.h"
#include "libgpu.h"
#include "texture_pages.h"

/* 0x801DC244 */
void ListOwnedEquipment(SubScreenMenu *menu, int visibleRows, uint16_t kind, uint32_t flags)
{
    uint16_t savedVisibleRows = visibleRows;
    signed char start, n;
    uint8_t excluded[4];
    short count, i, k;
    start = 1;
    n = 1;
    switch (kind) {
        case 0:
            start = 0;
            n = 0;
            break;
        case 1:
            start = 3;
            excluded[0] = g_equipmentPagePlayer->equippedSpecialWeapon;
            break;
        case 2:
            n = 3;
            for (i = 0; i < n; i++)
                excluded[i] = g_equipmentPagePlayer->busterParts[i];
            break;
        case 3:
            excluded[0] = g_equipmentPagePlayer->helmet;
            break;
        case 4:
            excluded[0] = g_equipmentPagePlayer->armor;
            break;
        case 5:
            excluded[0] = g_equipmentPagePlayer->shoes;
            break;
        default:
            return;
    }
    for (i = 0; i < 130; i++)
        g_menuList[i] = 0;
    count = 0;
    if (kind == 2) {
        for (i = 0; i < g_equipmentKindCounts[kind]; i++) {
            if (flags & PARTS_LIST_HIDE_EQUIPPED) {
                for (k = n - 1; k != -1; k--) {
                    if (excluded[k] == g_equipmentPagePlayer->ownedBusterParts[i])
                        break;
                }
                if (k >= 0)
                    continue;
            }
            if (g_equipmentPagePlayer->ownedBusterParts[i] == 0)
                break;
            g_menuList[count++] = g_equipmentPagePlayer->ownedBusterParts[i];
        }
    } else {
        for (i = start; i < g_equipmentKindCounts[kind]; i++) {
            if (IsGameFlagSet(g_equipmentKindFirstItems[kind] + ITEM_FLAG_BASE + i)) {
                if (flags & PARTS_LIST_HIDE_EQUIPPED) {
                    for (k = n - 1; k != -1; k--) {
                        if (excluded[k] == i)
                            break;
                    }
                    if (k >= 0)
                        continue;
                }
                g_menuList[count++] = i;
            }
        }
    }
    if (flags & PARTS_LIST_EMPTY_ENTRY)
        g_menuList[count++] = 0;
    menu->listCount = (uint8_t)count;
    menu->visibleRows = savedVisibleRows;
}

/* 0x801D931C */
void ListOwnedItems(SubScreenMenu *menu, int kind)
{
    int i;
    uint8_t count;
    count = 0;
    for (i = 129; i >= 0; i--) {
        g_menuList[i] = 0;
    }
    if (kind == 0) {
        for (i = 0; i < 82; i++) {
            if (IsGameFlagSet(i + 0x400) != 0) {
                g_menuList[count++] = i + 0x400;
            }
        }
    } else if (kind == 1) {
        for (i = 0; i < 48; i++) {
            if (IsGameFlagSet(i + 0x3D0) != 0) {
                g_menuList[count++] = i + 0x3D0;
            }
        }
    }
    g_menuList[count] = -1;
    menu->itemCount = count;
    menu->listCount = (count + 1) >> 1;
    menu->visibleRows = 7;
}

/* 0x801E27D8 */
int16_t g_equipmentKindCounts[6] = { 82, 18, 32, 3, 8, 6 };

/* 0x801E27E4 */
int16_t g_equipmentKindFirstItems[6] = {
    ITEM_ENERGY_CANTEEN, 0, ITEM_FIRST_BUSTER_PART, ITEM_FIRST_HELMET, ITEM_FIRST_ARMOR, ITEM_FIRST_SHOES,
};

/* 0x801DC634 */
void DrawPartsList(SubScreenMenu *menu, short windowX, short windowY, short visibleRows, uint16_t equipmentKind,
                   uint32_t flags)
{
    int rowY;
    uint8_t equippedItems[3];
    int drawX;
    int iconX;
    int drawY;
    int windowRows;
    int equipmentKindIndex;
    int textY;
    short clipRowCount;
    short rowIndex;
    short equippedItemIndex;
    int listIndex;
    int leftX;
    signed char scrollSlide;
    signed char equippedItemCount;
    uint8_t equipmentIconIndex;
    uint8_t cursorPulsePhase;
    uint8_t cursorPulseColor;
    uint32_t *packet;
    uint32_t *orderingTable;
    ScreenRect clipRect;
    uint16_t clipY;
    uint16_t messageIndex;
    uint32_t textPosition;
    unsigned char *itemNames;
    int native; /* native UI */
    listIndex = 0;
    ListOwnedEquipment(menu, visibleRows, equipmentKind, flags);
    equippedItemCount = 1;
    switch (equipmentKind) {
        case 0:
            equippedItemCount = 0;
            break;
        case 1:
            equippedItems[0] = g_equipmentPagePlayer->equippedSpecialWeapon;
            break;
        case 2:
            equippedItemCount = 3;
            for (rowIndex = 0; rowIndex < equippedItemCount; rowIndex++)
                equippedItems[rowIndex] = g_equipmentPagePlayer->busterParts[rowIndex];
            break;
        case 3:
            equippedItems[0] = g_equipmentPagePlayer->helmet;
            break;
        case 4:
            equippedItems[0] = g_equipmentPagePlayer->armor;
            break;
        case 5:
            equippedItems[0] = g_equipmentPagePlayer->shoes;
            break;
        default:
            return;
    }
    drawX = windowX;
    drawY = windowY;
    windowRows = visibleRows;
    DrawMenuWindow(menu, drawX, drawY, 176, windowRows * 16 + 8, 1);
    equipmentKindIndex = equipmentKind;
    if (equipmentKindIndex != 1) {
        if (equipmentKindIndex != 0) {
            if (equipmentKindIndex < 6) {
                uint32_t packetLink;
                orderingTable = &g_currentDrawBuffer->orderingTable[4];
                packet = g_nextPacket;
                packet[0] = PACKET_LINK(packet + 2) | 0x1000000;
                packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
                packet += 2;
                packetLink = *orderingTable;
                packet[1] = 0x64808080;
                packet[2] = ((drawY - 3) << 16) | ((drawX + 8) & 0xffff);
                packet[3] = 0x7f1160c0;
                packet[4] = GPU_WH(48, 8);
                packet[0] = (packetLink & 0xffffff) | 0x4000000;
                *orderingTable = PACKET_LINK(g_nextPacket);
                packet += 5;
                g_nextPacket = packet;
            }
        }
    }
    {
        int scrollAmount;
        iconX = windowX + 8;
        rowY = windowY + 4;
        scrollAmount = menu->listScrollSlide;
        if (scrollAmount != 0) {
            if (scrollAmount >= 0 ? scrollAmount < 3 : -scrollAmount < 3) {
                scrollSlide = menu->listScrollSlide;
                if (scrollSlide > 0) {
                    switch (scrollSlide % 3) {
                        case 1:
                            rowY -= 10;
                            break;
                        case 2:
                            rowY -= 5;
                            break;
                    }
                } else {
                    switch (-scrollSlide % 3) {
                        case 1:
                            rowY -= 5;
                            break;
                        case 2:
                            rowY -= 10;
                            break;
                    }
                }
            }
        }
    }
    native = DrawPartsListUI(menu, windowX, windowY, visibleRows, equipmentKind, flags, equippedItems, /* native UI */
                             equippedItemCount); /* native UI */
    if (!native) { /* native UI */
    packet = g_nextPacket;
    g_nextPacket += 3;
    orderingTable = &g_currentDrawBuffer->orderingTable[3];
    SetDrawArea((DR_AREA *)packet, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    *packet = 0x2000000 | *orderingTable;
    *orderingTable = PACKET_LINK(packet);
    clipRowCount = menu->listCount < visibleRows ? menu->listCount : visibleRows;
    rowIndex = 0;
    if (clipRowCount + 1 > 0) {
        do {
            textY = rowY + 2;
            listIndex = menu->listTop + rowIndex;
            if (menu->listScrollSlide < 0)
                listIndex--;
            if (g_equipmentKindFirstItems[equipmentKind] + g_menuList[listIndex] >= 0) {
                messageIndex = (uint16_t)g_equipmentKindFirstItems[equipmentKind] + (uint16_t)g_menuList[listIndex];
                textPosition = ((textY & 0x1ff) << 10) | ((iconX + 16) & 0x3ff);
                itemNames = (unsigned char *)&g_itemNames;
                if (g_equipmentKindFirstItems[equipmentKind] + g_menuList[listIndex] >= ITEM_FLAG_BASE)
                    messageIndex -= ITEM_FLAG_BASE;
                ParseMessageScriptSegment(textPosition, itemNames, (short)messageIndex, 0x10);
            }
            if ((flags & PARTS_LIST_HIDE_EQUIPPED) == 0 && g_menuList[listIndex] != 0) {
                for (equippedItemIndex = 0; equippedItemCount > equippedItemIndex; equippedItemIndex++) {
                    if (g_menuList[listIndex] == equippedItems[equippedItemIndex]) {
                        orderingTable = &g_currentDrawBuffer->orderingTable[3];
                        packet = g_nextPacket;
                        switch (equipmentKind) {
                            case 1:
                                equipmentIconIndex = 0;
                                break;
                            case 2:
                                equipmentIconIndex = 1;
                                break;
                            case 3:
                                equipmentIconIndex = 2;
                                break;
                            case 4:
                                equipmentIconIndex = 3;
                                break;
                            case 5:
                                equipmentIconIndex = 4;
                                break;
                            default:
                                equipmentIconIndex = 0;
                                break;
                        }
                        packet[0] = PACKET_LINK(packet + 2) | 0x1000000;
                        packet[1] = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
                        packet[2] = PACKET_LINK(PACKET_AT(*orderingTable & 0xffffff)) | 0x3000000;
                        packet[3] = 0x7c808080;
                        packet[4] = (rowY << 16) | (iconX & 0xffff);
                        packet[5] = g_itemIconTextures[equipmentIconIndex];
                        *orderingTable = PACKET_LINK(g_nextPacket);
                        packet += 6;
                        g_nextPacket = packet;
                    }
                }
            }
            if ((flags & PARTS_LIST_MARK_SELECTED) != 0 && menu->selectedItem == listIndex) {
                uint32_t packetLink;
                uint32_t lowerRightCorner;
                uint32_t upperLeftCorner;
                uint32_t lowerLeftCorner;
                int rightX;
                packet = g_nextPacket;
                orderingTable = &g_currentDrawBuffer->orderingTable[3];
                packet[0] = PACKET_LINK(packet + 6) | 0x5000000;
                packet[1] = 0x48808080;
                leftX = (iconX + 15) & 0xffff;
                upperLeftCorner = ((rowY + 2) << 16) | leftX;
                rightX = (iconX + 136) & 0xffff;
                lowerLeftCorner = ((rowY + 15) << 16) | leftX;
                packet[2] = upperLeftCorner;
                packet[3] = ((rowY + 2) << 16) | rightX;
                lowerRightCorner = ((rowY + 15) << 16) | rightX;
                packet[4] = lowerRightCorner;
                packet[5] = 0x55555555;
                packetLink = *orderingTable;
                packet += 6;
                packet[1] = 0x48808080;
                packet[2] = upperLeftCorner;
                packet[3] = lowerLeftCorner;
                packet[4] = lowerRightCorner;
                packet[5] = 0x55555555;
                packet[0] = (packetLink & 0xffffff) | 0x5000000;
                *orderingTable = PACKET_LINK(g_nextPacket);
                packet += 6;
                g_nextPacket = packet;
            }
            rowY += 16;
        } while (++rowIndex < clipRowCount + 1);
    }
    packet = g_nextPacket;
    g_nextPacket += 3;
    orderingTable = &g_currentDrawBuffer->orderingTable[3];
    clipRect.x = windowX + 8;
    clipY = g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y + 5;
    clipRect.y = windowY + clipY;
    clipRect.w = 148;
    clipRect.h = clipRowCount * 16 - 1;
    SetDrawArea((DR_AREA *)packet, &clipRect);
    *packet = 0x2000000 | *orderingTable;
    *orderingTable = PACKET_LINK(packet);
    } /* end of native UI */
    if ((flags & PARTS_LIST_DESCRIPTION) != 0) {
        if (g_equipmentKindFirstItems[equipmentKind] + g_menuList[menu->listTop + menu->listCursor] >= 0) {
            uint32_t *itemDescriptions;
            messageIndex = (uint16_t)g_equipmentKindFirstItems[equipmentKind] +
                           (uint16_t)g_menuList[menu->listTop + menu->listCursor];
            itemDescriptions = g_itemDescriptions;
            if (g_equipmentKindFirstItems[equipmentKind] + g_menuList[menu->listTop + menu->listCursor] >=
                ITEM_FLAG_BASE)
                messageIndex = (uint16_t)g_equipmentKindFirstItems[equipmentKind] +
                               (uint16_t)g_menuList[menu->listTop + menu->listCursor] - ITEM_FLAG_BASE;
            OpenMessageBox(3, itemDescriptions, (short)messageIndex);
        }
    }
    if (native) /* native UI */
        return; /* native UI */
    if ((flags & PARTS_LIST_CURSOR) != 0 && menu->listFocused != 0 && menu->listCount > 0) {
        uint32_t packetLink;
        int cursorY;
        int cursorBaseY;
        cursorPulsePhase = (g_frameCounter >> 1) & 0x1f;
        if (cursorPulsePhase <= 16u)
            cursorPulseColor = cursorPulsePhase * 8 + 0x7f;
        else
            cursorPulseColor = ~((cursorPulsePhase - 16) * 8);
        iconX = windowX + 23;
        cursorBaseY = windowY;
        cursorY = menu->listCursor * 16 + 6;
        rowY = cursorBaseY + cursorY;
        orderingTable = &g_currentDrawBuffer->orderingTable[4];
        packet = g_nextPacket;
        packetLink = *orderingTable & 0xffffff;
        packet[1] = 0x60000000 | ((uint32_t)cursorPulseColor & 0xffffff);
        packet[2] = (rowY << 16) | (iconX & 0xffff);
        packet[3] = 0xe007a;
        packet[0] = packetLink | 0x3000000;
        *orderingTable = PACKET_LINK(g_nextPacket);
        packet += 4;
        g_nextPacket = packet;
    }
    DrawScrollBar(menu, windowX + 160, windowY);
}

/* 0x801D86FC */
void DrawMenuChoices(SubScreenMenu *menu, MenuChoice *choice, int unused)
{
    signed char *level;
    MenuChoiceHeader *header;
    uint32_t *packet;
    uint32_t *next;
    uint32_t *ot;
    unsigned remaining;
    int i;
    int slideDone;
    short x, y;
    uint16_t clut;
    uint32_t color;
    UIChoice shown[12]; /* native UI */

    slideDone = 1;
    header = &choice->data.header;
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[4];
    choice++;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += 2;
    level = menu->navigation.levels;
    remaining = header->level;
    while (remaining-- > 0)
        level++;
    remaining = header->deeperLevels;
    while (remaining-- > 0) {
        if (*level <= 2)
            break;
        level++;
    }
    for (i = 0; i < header->count; i++) {
        x = choice->data.icon.x;
        y = choice->data.icon.y;
        if (*level > 2) {
            clut = 0x7f51;
            if (*level - 3 == i)
                clut = 0x7f50;
        } else {
            if (menu->cursor == i)
                clut = 0x7f13;
            else
                clut = choice->data.icon.clut;
            if ((signed char)menu->choicesSliding != 0 && header->slideIn != 0 &&
                (menu->choicesSlideStep << 24 >> 20) < x) {
                /* The slide step is a signed byte, 16 pixels per step. */
                x = menu->choicesSlideStep << 24 >> 20;
                slideDone = 0;
            }
        }
        color = 0x808080;
        if (clut == 0x7f13 && choice->data.icon.clut == 0x7f51)
            clut = 0x7f50;
        next = packet + 5;
        packet[0] = PACKET_TAG(next, 4);
        packet[1] = color | 0x64000000;
        packet[2] = (y << 16) | x;
        packet[3] = (uint32_t)clut << 16 | choice->data.icon.uv;
        packet[4] = choice->data.icon.w;
        if (i < 12) { /* native UI */
            shown[i].x = x;
            shown[i].y = y;
            shown[i].fullX = choice->data.icon.x;
            shown[i].uv = choice->data.icon.uv;
            shown[i].palette = clut;
            shown[i].width = (uint16_t)choice->data.icon.w;
            shown[i].height = (uint16_t)(choice->data.icon.w >> 16);
        } /* end of native UI */
        choice++;
        packet = next;
    }
    if (!DrawChoicesUI(header, 7, shown, header->count, level - menu->navigation.levels, *level <= 2)) { /* native UI */
    *(packet - 5) = *ot | 0x4000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
    } /* end of native UI */
    if (*level <= 2) {
        if (slideDone)
            menu->choicesSliding = 0;
        if ((signed char)menu->choicesSliding != 0)
            menu->choicesSlideStep++;
    }
    if ((signed char)menu->choicesSliding == 2) {
        menu->choicesSliding = 0;
        menu->choicesSlideStep = 0;
    }
}

/* 0x801D8958 */
void DrawPageFrame(SubScreenMenu *menu, int page)
{
    uint32_t *packet;
    uint32_t *ot;
    if (g_pageTitleChoices[page] != 0) {
        if (g_pageTitleHeights[page] != 0) {
            DrawMenuWindow(menu, 16, 32, 64, g_pageTitleHeights[page], 2);
        }
        DrawMenuChoices(menu, g_pageTitleChoices[page], -1);
    }
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[4];
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += 2;
    switch (page) {
        case 0:
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = GPU_XY(120, 16);
            packet[3] = 0x7f101090;
            packet[4] = GPU_WH(80, 16);
            packet += 5;
            break;
        case 1:
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = GPU_XY(120, 16);
            packet[3] = 0x7f101090;
            packet[4] = GPU_WH(80, 16);
            packet += 5;
            break;
        case 2:
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = GPU_XY(g_englishVersion ? 112 : 120, 16);
            packet[3] = 0x7f101090;
            packet[4] = GPU_WH(g_englishVersion ? 96 : 80, 16);
            packet += 5;
            break;
        case 3:
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = GPU_XY(112, 16);
            packet[3] = 0x7f101090;
            packet[4] = GPU_WH(96, 16);
            packet += 5;
            break;
    }
    packet[0] = PACKET_TAG(PACKET_AT(*ot), 1);
    packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 2;
    g_nextPacket = packet;
    DrawMenuWindow(menu, g_pageFrameWindows[page].x, g_pageFrameWindows[page].y, g_pageFrameWindows[page].w,
                   g_pageFrameWindows[page].h, 0);
}

/* JP 0x801D7CBC; US 0x801D7CC4 */
void DrawStageLocationName(void)
{
    int nameId;
    int floorOffset;
    int roomStyle;
    MapScreenRuntimeState *map = &g_mapScreenRuntimeState;
    nameId = g_stageLocationNameIds[g_gameplayState.location.bytes.stage];
    if ((map->floor.bytes.roomNameStyle & MAP_ROOM_NAME_STYLE_MASK) != 0) {
        ParseMessageScriptSegment(0x2f820, (unsigned char *)g_locationNames, nameId, 1);
        roomStyle = map->floor.bytes.roomNameStyle & MAP_ROOM_NAME_STYLE_MASK;
        switch (roomStyle) {
            case 0x10:
                roomStyle = map->floor.bytes.roomNameStyle & 0xf;
                floorOffset = map->floor.bytes.floor + 0x48;
                nameId = roomStyle + floorOffset;
                break;
            case 0x20:
                floorOffset = map->floor.bytes.floor - 0x44;
                roomStyle = map->floor.bytes.roomNameStyle & 0xf;
                roomStyle -= floorOffset;
                nameId = roomStyle - 1;
                break;
            case 0x30:
                switch ((map->floor.bytes.roomNameStyle & 0xf) + map->floor.bytes.floor) {
                    case 0:
                        nameId = 2;
                        break;
                    case 1:
                        nameId = 7;
                        break;
                    default:
                        nameId = 0xd;
                        break;
                }
                break;
        }
        ParseMessageScriptSegment(0x2f8a4, (unsigned char *)g_locationNames, nameId + 0x20, 1);
    } else {
        ParseMessageScriptSegment(0x2f868, (unsigned char *)g_locationNames, nameId, 1);
    }
}

/* 0x801D7550 */
void ListAutoNavDestinations(SubScreenMenu *menu)
{
    int count;
    int areaIndex;
    uint32_t visitedArea;
    uint32_t *area;
    uint32_t stage;
    AutoNav *areas = &g_autoNav;
    count = 0;
    for (areaIndex = 129; areaIndex >= 0; areaIndex--) {
        g_menuList[areaIndex] = 0;
    }
    if (GetAutoNavState() == 1) {
        g_menuList[count++] = -1;
    }
    area = areas->areas;
    areaIndex = 0;
    if (area != 0 && (*area & 0xffff) != 0xffff) {
        visitedArea = *area;
        do {
            if (((visitedArea >> 12) & 0xf) == 0) {
                stage = visitedArea & 0xff;
                if (g_gameplayState.location.bytes.stage != stage ||
                    g_gameplayState.location.bytes.area != ((visitedArea >> 8) & 0xf)) {
                    if (IsAreaVisited(stage, (visitedArea >> 8) & 0xf) != 0) {
                        g_menuList[count] = areaIndex;
                        count++;
                    }
                }
            }
            visitedArea = *++area;
            areaIndex++;
        } while ((visitedArea & 0xffff) != 0xffff);
    }
    menu->listCount = count;
    menu->visibleRows = 3;
}

/* 0x801D8B94 */
void DrawScrollBar(SubScreenMenu *menu, short x, short y)
{
    uint32_t *primitive;
    uint32_t *orderingTable;
    short itemCount;
    short clampedItemCount;
    short count;
    int span;
    int y1;
    int thumbHeight;
    int slide;

    itemCount = menu->listCount;
    clampedItemCount = menu->listCount < 0 ? 0 : menu->listCount;
    count = menu->visibleRows;
    y1 = y;
    span = (count - 2) * 16 + 8;
    primitive = g_nextPacket;
    orderingTable = &g_currentDrawBuffer->orderingTable[4];
    primitive[0] = PACKET_TAG(primitive + 2, 1);
    primitive[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    primitive += 2;
    primitive[0] = PACKET_TAG(primitive + 5, 4);
    primitive[1] = 0x64808080;
    primitive[2] = (y1 << 16) | (x & 0xffff);
    primitive[3] = 0x7f5310f0;
    primitive[4] = GPU_WH(8, 16);
    primitive += 5;
    y1 += 16;
    primitive[0] = PACKET_TAG(primitive + 10, 9);
    primitive[1] = 0x2c808080;
    setClut((POLY_FT4 *)primitive, 304, 509);
    setTPage((POLY_FT4 *)primitive, 0, 0, 448, 0);
    setXYWH((POLY_FT4 *)primitive, x, y1, 8, span);
    setUVWH((POLY_FT4 *)primitive, 240, 32, 8, 1);
    primitive += 10;
    primitive[0] = PACKET_TAG(primitive + 5, 4);
    primitive[1] = 0x64808080;
    primitive[2] = ((y1 + span) << 16) | (x & 0xffff);
    primitive[3] = 0x7f5328f0;
    primitive[4] = GPU_WH(8, 16);
    primitive += 5;
    slide = menu->listCursorSlide + menu->listScrollSlide;
    if (slide != 0) {
        if (slide < 0) {
            y1 = y + 8;
            primitive[0] = PACKET_TAG(primitive + 5, 4);
            primitive[1] = 0x64808080;
            primitive[2] = (y1 << 16) | (x & 0xffff);
            primitive[3] = 0x7f5310f8;
            primitive[4] = GPU_WH(8, 8);
            primitive += 5;
        } else {
            y1 = y + 16 + span;
            primitive[0] = PACKET_TAG(primitive + 5, 4);
            primitive[1] = 0x64808080;
            primitive[2] = (y1 << 16) | (x & 0xffff);
            primitive[3] = 0x7f5318f8;
            primitive[4] = GPU_WH(8, 8);
            primitive += 5;
        }
    }
    y1 = y + 16;
    if (itemCount <= 0) {
        thumbHeight = 0;
    } else if (count < clampedItemCount) {
        thumbHeight = (span * count + (clampedItemCount - 1)) / clampedItemCount;
        y1 += span * menu->listTop / clampedItemCount;
    } else {
        thumbHeight = span;
    }
    primitive[0] = *orderingTable | 0x9000000;
    primitive[1] = 0x2c808080;
    setClut((POLY_FT4 *)primitive, 304, 509);
    setTPage((POLY_FT4 *)primitive, 0, 0, 448, 0);
    setXYWH((POLY_FT4 *)primitive, x, y1, 7, thumbHeight);
    setUVWH((POLY_FT4 *)primitive, 248, 32, 7, 1);
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    primitive += 10;
    g_nextPacket = primitive;
}

/* 0x801DE508 */
void ShowMenuActors(void *menu, int view, uint32_t layer)
{
    DR_AREA *area;
    DR_OFFSET *offsetPacket;
    ScreenRect clip;
    BoxPoint offset;

    SwitchToFastMemoryStack();
    UpdateMenuActors();
    RestoreStack();
    area = (*(DR_AREA **)&g_nextPacket)++;
    SetDrawArea(area, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    offsetPacket = (*(DR_OFFSET **)&g_nextPacket)++;
    addPrim(&g_currentDrawBuffer->orderingTable[layer & 0xff], area);
    offset.x = g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.x;
    offset.y = g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y;
    SetDrawOffset(offsetPacket, (unsigned short *)&offset.x);
    addPrim(&g_currentDrawBuffer->orderingTable[layer & 0xff], offsetPacket);
    DrawMenuActors();
    offsetPacket = (*(DR_OFFSET **)&g_nextPacket)++;
    addPrims(&g_currentDrawBuffer->orderingTable[layer & 0xff], SceneOrderingTable(g_drawBufferIndex) + SceneDepths() - 1, /* farther view */
             SceneOrderingTable(g_drawBufferIndex)); /* farther view */
    offset.x = g_menuActorViews[view].x;
    offset.y = g_menuActorViews[view].y + g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y;
    SetDrawOffset(offsetPacket, (unsigned short *)&offset.x);
    addPrim(&g_currentDrawBuffer->orderingTable[layer & 0xff], offsetPacket);
    area = (*(DR_AREA **)&g_nextPacket)++;
    clip = g_menuActorClipRects[view];
    clip.y += g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y;
    SetDrawArea(area, &clip);
    addPrim(&g_currentDrawBuffer->orderingTable[layer & 0xff], area);
}
