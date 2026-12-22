#include "audio_data.h"
#include "draw_env.h"
#include "equipment_page.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_runtime_records.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "main_disc_file_requests.h"
#include "main_draw_commands.h"
#include "map_page_menu.h"
#include "map_window_drawing.h"
#include "math_macros.h"
#include "menu_data.h"
#include "menu_drawing.h"
#include "menu_drawing_data.h"
#include "menus.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "options_menu.h"
#include "packet_tags.h"
#include "render_functions.h"
#include "ps1_libgpu.h"
#include "sub_screen_layout.h"
#include "sub_screen_page_data.h"
#include "texture_pages.h"

/* 0x801D706C */
void SetMiniMapDisplay(SubScreenMenu *menu)
{
    MessageWindow *window;
    uint32_t flags;
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            g_minimapChoice = g_gameplayState.minimapSetting == 0;
            menu->savedCursor = g_minimapChoice;
            menu->cursor = menu->savedCursor;
            menu->navigation.menu.step = 1;
            break;
        case 1:
            OpenMessageBox(2, g_mapPageMessages, MESSAGE_MAP_PAGE_MINIMAP_TOGGLE);
            window = &g_messageBoxes[2];
            flags = window->flags & ~MSGWIN_CHOICE_MASK;
            window->flags = flags | (((uint32_t)g_minimapChoice << MSGWIN_CHOICE_SHIFT) & MSGWIN_CHOICE_MASK);
            menu->navigation.menu.step = 3;
            break;
        case 2:
            ReturnToPreviousMenu(menu, 2);
            break;
        case 3:
            if (GetMessageBoxStatus(2) == 0) {
                switch ((g_messageGlobalFlags & MSGWIN_CHOICE_MASK) >> MSGWIN_CHOICE_SHIFT) {
                    case 0:
                        g_gameplayState.minimapSetting = 1;
                        g_minimapChoice = 0;
                        break;
                    case 1:
                        g_gameplayState.minimapSetting = 0;
                        g_minimapChoice = 1;
                        break;
                }
                menu->navigation.menu.step = 2;
            } else {
                switch ((g_messageBox2Flags & MSGWIN_CHOICE_MASK) >> MSGWIN_CHOICE_SHIFT) {
                    case 0:
                        g_minimapChoice = 0;
                        break;
                    case 1:
                        g_minimapChoice = 1;
                        break;
                }
            }
            break;
    }
    OpenMessageBox(0, g_mapPageMessages, g_minimapChoice);
    menu->cursor = menu->savedCursor;
}

/* 0x801D69C4 */
void ShowMapPage(SubScreenMenu *menu)
{
    g_mapPageSteps[menu->navigation.menu.page](menu);
    DrawPageFrame(menu, 0);
    if (menu->mapLoaded == 0 && (g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
        menu->mapLoaded = 1;
    }
    if (menu->navigation.menu.page != 0 && menu->navigation.menu.page != 2) {
        DrawSubScreenMapWindow(menu);
    }
    menu->cursor = menu->savedCursor;
}

extern ScreenRect g_mapPageVramCopies[8];
extern signed char g_stageMapFiles[96];
extern MapPageFileRange g_mapPageFileRanges[9];
extern MenuChoice g_mapPageChoices[5];
extern uint8_t g_mapPageNextSteps[4];

/* 0x801D6A68 */
/* Map artwork comes from one DAT file. A stage without a map has file -1, which reads the map page's last menu
   node just before the ranges; its second word is 0, so nothing loads. */
void RunMapPageMenu(SubScreenMenu *menu)
{
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    int page = menu->navigation.menu.page;
    unsigned int i;
    signed char c;
    MapPageFileRange *range;
    switch (page) {
        case 0:
            menu->transition = 0;
            ResetMenuCursor(menu);
            i = 4;
            while (i-- > 0) {
                MoveImage2(&g_mapPageVramCopies[i], g_mapPageVramCopies[i + 4].x, g_mapPageVramCopies[i + 4].y);
            }
            range = MapPageFileRangeOf(g_stageMapFiles[g_gameplayState.location.bytes.stage]); /* PS1 wrap */
            if (range->size != 0) {
                QueueDiscFileRange(0x37, range->offset, range->size);
                menu->mapLoaded = 0;
            } else {
                menu->mapLoaded = 1;
            }
            map->screen.state = 1;
            map->runtime.initialized = 0;
            map->runtime.selectedMarker = 0;
            if (g_stageMapDrawer == 0) {
                g_mapPageChoices[1].data.icon.clut = 0x7f51;
            } else {
                g_mapPageChoices[1].data.icon.clut = 0x7f12;
            }
            if (GetAutoNavState() & 2) {
                g_mapPageChoices[2].data.icon.clut = 0x7f51;
            } else {
                g_mapPageChoices[2].data.icon.clut = 0x7f12;
            }
            menu->navigation.menu.page = 1;
            break;
        case 1:
            MoveMenuCursor(menu, 1);
            if (g_controller0.pressed & CONFIRM_BUTTON) {
                c = g_mapPageNextSteps[menu->cursor];
                menu->navigation.menu.page = c;
                if (g_mapPageChoices[menu->cursor + 1].data.icon.clut == 0x7f51) {
                    if (c == 3) {
                        menu->navigation.menu.page = page;
                    }
                    if (menu->navigation.menu.page == 4) {
                        menu->navigation.menu.page = page;
                        return;
                    }
                }
            }
            break;
        case 2:
            if (menu->mapLoaded != 0) {
                i = 4;
                while (i-- > 0) {
                    MoveImage2(&g_mapPageVramCopies[i + 4], g_mapPageVramCopies[i].x, g_mapPageVramCopies[i].y);
                }
                ReturnToPreviousMenu(menu, 1);
                return;
            }
            break;
    }
}

/* 0x801D769C */
void DrawAutoNavDestinationName(uint32_t textPosition, uint8_t stage, uint8_t area)
{
    short textX;
    short textY;
    short color;
    AreaName *areaName;
    uint16_t nameIds;
    uint16_t key;
    short hasRoomName;
    uint16_t placeName;
    uint16_t roomName;
    placeName = 0;
    roomName = 0;
    hasRoomName = 1;
    textX = textPosition & 0x3ff;
    textY = textPosition >> 10 & 0x1ff;
    color = textPosition >> 19 & 0xf;
    key = area << 8 | stage;
    if (area != 0xff) {
        areaName = g_areaNames;
        while (1) {
            if (*(uint8_t *)areaName == 0xff)
                break;
            if (areaName->key == key) {
                nameIds = areaName->nameIds;
                placeName = nameIds >> 8 & 0x1f;
                roomName = nameIds & 0xff;
                /* The top bit marks a destination without a room name. */
                hasRoomName = (nameIds >> 15) ^ 1;
                break;
            }
            areaName++;
        }
        ParseMessageScriptSegment(PackMessagePos(textX, textY, color), (uint8_t *)g_locationNames, placeName, 1);
        if (hasRoomName != 0) {
            ParseMessageScriptSegment(PackMessagePos(textX + 120, textY, color), (uint8_t *)g_locationNames,
                                      roomName + 0x20, 1);
        }
    } else {
        ParseMessageScriptSegment(PackMessagePos(textX, textY, color), (uint8_t *)g_locationNames, 0x1f,
                                  g_englishVersion ? 0 : 1);
    }
}

/* 0x801D7DF4 */
void DrawMapScrollArrows(uint32_t color, uint32_t edges)
{
    uint32_t *ot;
    uint32_t *packet;
    ot = &g_currentDrawBuffer->orderingTable[2];
    int labelsDrawn = DrawMapFloorLabelsUI(g_mapScreenState.floor > 0, /* native UI */
                                           g_mapScreenState.floor < g_mapScreenState.floorCount - 1); /* native UI */
    packet = g_nextPacket;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += 2;
    if (!labelsDrawn) { /* native UI */
    if (g_mapScreenState.floor > 0) {
        ((P_TAG *)packet)->tag = PACKET_TAG(packet + 5, 4);
        PRIM_RGBC((SPRT *)packet) = GPU_SPRITE_COLOR | 0x808080;
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(268, 36);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(48, 72, 0x7F10);
        PRIM_WH((SPRT *)packet) = GPU_WH(32, 8);
        packet += 5;
    }
    if (g_mapScreenState.floor < g_mapScreenState.floorCount - 1) {
        ((P_TAG *)packet)->tag = PACKET_TAG(packet + 5, 4);
        PRIM_RGBC((SPRT *)packet) = GPU_SPRITE_COLOR | 0x808080;
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(88, 36);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(48, 64, 0x7F10);
        PRIM_WH((SPRT *)packet) = GPU_WH(40, 8);
        packet += 5;
    }
    } /* end of native UI */
    ((P_TAG *)packet)->tag = PACKET_TAG(PACKET_AT(*ot), 1);
    ((DR_TPAGE *)packet)->code[0] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += 2;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
    if (edges != 0) {
        int i;
        uint32_t arrowColor;
        ArrowTriangle *arrow;
        if (g_controller0.held & PAD_UP) {
            edges |= 0x10;
        }
        if (g_controller0.held & PAD_DOWN) {
            edges |= 0x20;
        }
        if (g_controller0.held & PAD_LEFT) {
            edges |= 0x40;
        }
        if (g_controller0.held & PAD_RIGHT) {
            edges |= 0x80;
        }
        ot = &g_currentDrawBuffer->orderingTable[2];
        for (i = 0; i < 4; i++) {
            arrow = &g_mapScrollArrows[i];
            if ((edges >> i) & 0x10) {
                arrowColor = color | (color >> 1);
            } else {
                arrowColor = color;
            }
            if ((edges >> i) & 1) {
                ((P_TAG *)packet)->tag = PACKET_TAG(packet + 5, 4);
                PRIM_RGBC((POLY_F3 *)packet) = arrowColor | 0x20000000;
                PRIM_XY((POLY_F3 *)packet, 0) = arrow->a;
                PRIM_XY((POLY_F3 *)packet, 1) = arrow->b;
                PRIM_XY((POLY_F3 *)packet, 2) = arrow->c;
                packet += 5;
                ((P_TAG *)packet)->tag = PACKET_TAG(packet + 7, 6);
                PRIM_RGBC((LINE_F4 *)packet) = (arrowColor >> 1) | 0x4c000000;
                PRIM_XY((LINE_F4 *)packet, 0) = arrow->a;
                PRIM_XY((LINE_F4 *)packet, 1) = arrow->b;
                PRIM_XY((LINE_F4 *)packet, 2) = arrow->c;
                PRIM_XY((LINE_F4 *)packet, 3) = arrow->a;
                ((LINE_F4 *)packet)->pad = 0x55555555;
                packet += 7;
            }
        }
        *(packet - 7) = *ot | 0x6000000;
        *ot = PACKET_ADDRESS(g_nextPacket);
        g_nextPacket = packet;
    }
}

/* 0x801D77E0 */
void DrawDestinationList(SubScreenMenu *menu, short x, short y)
{
    AutoNav *runtime = &g_autoNav;
    int textX, rowY, listIndex;
    uint32_t *packet;
    uint32_t *ot;
    short rowCount;
    short j;
    uint8_t stage, brightness, area, pulse;
    ScreenRect clipRect;
    uint32_t *visited;

    textX = x + 24;
    rowY = y + 4;
    if (menu->listScrollSlide != 0) {
        if (ABS(menu->listScrollSlide) < 3) {
            if (menu->listScrollSlide > 0) {
                switch (menu->listScrollSlide % 3) {
                    case 1:
                        rowY -= 10;
                        break;
                    case 2:
                        rowY -= 5;
                        break;
                }
            } else {
                switch (-menu->listScrollSlide % 3) {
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
    BEGIN_DESTINATION_LIST_SLIDE(menu, y, rowY); /* widescreen */
    packet = g_nextPacket;
    g_nextPacket += 3;
    ot = &g_currentDrawBuffer->orderingTable[3];
    SetDrawArea((DR_AREA *)packet, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(packet);
    if (menu->listCount < menu->visibleRows) {
        rowCount = menu->listCount;
    } else {
        rowCount = menu->visibleRows;
    }
    for (j = 0; j < rowCount + 1; j++) {
        listIndex = menu->listTop + j;
        if (menu->listScrollSlide < 0) {
            listIndex--;
        }
        listIndex = g_menuList[listIndex];
        if (listIndex >= 0) {
            visited = runtime->areas + listIndex;
            stage = *visited;
            area = *visited >> 8 & 0xf;
        } else {
            stage = 0xff;
            area = 0xff;
        }
        DrawAutoNavDestinationName((rowY & 0x1ff) << 10 | (textX & 0x3ff), stage, area);
        rowY += 16;
    }
    packet = g_nextPacket;
    g_nextPacket += 3;
    ot = &g_currentDrawBuffer->orderingTable[3];
    clipRect.x = x + 8;
    clipRect.y = g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y + (y + 5);
    clipRect.w = 268;
    clipRect.h = rowCount * 16 - 1;
    SetDrawArea((DR_AREA *)packet, &clipRect);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(packet);
    EndScrollSlide(); /* widescreen */
    DrawListRowsUI(x + 8, y + 4, 0x10c, rowCount, menu->listFocused != 0 && menu->listCount > 0); /* native UI */
    if (menu->listFocused != 0 && menu->listCount > 0) {
        pulse = g_frameCounter >> 1 & 0x1f;
        if (pulse <= 16) {
            brightness = pulse * 8 + 0x7f;
        } else {
            brightness = ~((pulse - 16) * 8);
        }
        textX = x + 16;
        rowY = y + 3 + menu->listCursor * 16;
        ot = &g_currentDrawBuffer->orderingTable[4];
        packet = g_nextPacket;
        GPU_PACKET_FIELD(packet, TILE, tag) = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 3);
        GPU_PACKET_FIELD(packet, TILE, r0) = brightness | 0x60000000;
        GPU_PACKET_FIELD(packet, TILE, x0) = rowY << 16 | (uint16_t)textX;
        GPU_PACKET_FIELD(packet, TILE, w) = GPU_WH(250, 14);
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += GPU_PACKET_WORDS(TILE);
        g_nextPacket = packet;
        listIndex = menu->listTop + menu->listCursor;
        if (menu->listScrollSlide < 0) {
            listIndex--;
        }
        listIndex = g_menuList[listIndex];
        if (listIndex >= 0) {
            visited = runtime->areas + listIndex;
            stage = *visited;
            area = *visited >> 8 & 0xf;
            g_mapScreenRuntimeState.selectedMarker = FindAutoNavMarker(stage, area);
        } else {
            g_mapScreenRuntimeState.selectedMarker = 0;
        }
    }
    DrawScrollBar(menu, x + 272, y);
    DrawMenuWindow(menu, x, y, 288, 56, 1);
}

/* 0x801D7220 */
void DrawSubScreenMapWindow(SubScreenMenu *menu)
{
    uint32_t *ot;
    uint32_t *packet;
    MapMenuData *map;
    short xpos;
    short ypos;
    map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (menu->mapLoaded != 0) {
        if (g_stageMapDrawer != 0) {
            BeginShiftedMapWindow(); /* widescreen */
            g_stageMapDrawer();
            EndShiftedMapWindow(); /* widescreen */
        } else {
            ot = &g_currentDrawBuffer->orderingTable[3];
            packet = g_nextPacket;
            GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
            GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            GPU_PACKET_FIELD(packet, TILE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(TILE), 3);
            GPU_PACKET_FIELD(packet, TILE, r0) = 0x62202020;
            GPU_PACKET_FIELD(packet, TILE, x0) = PACK_XY(map->screen.windowX, map->screen.windowY);
            GPU_PACKET_FIELD(packet, TILE, w) = PACK_XY(map->screen.windowW, map->screen.windowH);
            packet += GPU_PACKET_WORDS(TILE);
            xpos = (map->screen.windowW >> 1) + map->screen.windowX - 15;
            ypos = (map->screen.windowH >> 1) + map->screen.windowY - 4;
            GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 4);
            GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
            GPU_PACKET_FIELD(packet, SPRT, u0) = GPU_UV_CLUT(192, 112, 0x7F11);
            GPU_PACKET_FIELD(packet, SPRT, x0) = PACK_XY(xpos, ypos);
            GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(30, 8);
            *ot = PACKET_ADDRESS(g_nextPacket);
            packet += GPU_PACKET_WORDS(SPRT);
            g_nextPacket = packet;
        }
        if (GetAutoNavState() & 2) {
            ot = &g_currentDrawBuffer->orderingTable[3];
            packet = g_nextPacket;
            GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
            GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            GPU_PACKET_FIELD(packet, TILE, tag) = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 3);
            GPU_PACKET_FIELD(packet, TILE, r0) = 0x62202020;
            GPU_PACKET_FIELD(packet, TILE, x0) = PACK_XY(map->screen.windowX, map->screen.windowY);
            GPU_PACKET_FIELD(packet, TILE, w) = PACK_XY(map->screen.windowW, map->screen.windowH);
            packet += GPU_PACKET_WORDS(TILE);
            *ot = PACKET_ADDRESS(g_nextPacket);
            g_nextPacket = packet;
        }
    } else {
        ot = &g_currentDrawBuffer->orderingTable[3];
        packet = g_nextPacket;
        GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
        GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        GPU_PACKET_FIELD(packet, TILE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(TILE), 3);
        GPU_PACKET_FIELD(packet, TILE, r0) = 0x62202020;
        GPU_PACKET_FIELD(packet, TILE, x0) = PACK_XY(map->screen.windowX, map->screen.windowY);
        GPU_PACKET_FIELD(packet, TILE, w) = PACK_XY(map->screen.windowW, map->screen.windowH);
        packet += GPU_PACKET_WORDS(TILE);
        xpos = (map->screen.windowW >> 1) + map->screen.windowX - 32;
        ypos = (map->screen.windowH >> 1) + map->screen.windowY - 4;
        GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 4);
        GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
        GPU_PACKET_FIELD(packet, SPRT, x0) = PACK_XY(xpos, ypos);
        GPU_PACKET_FIELD(packet, SPRT, u0) = GPU_UV_CLUT(192, 104, 0x7F11);
        GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(64, 8);
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += GPU_PACKET_WORDS(SPRT);
        g_nextPacket = packet;
    }
}

/* 0x801E03EC */
void DrawOptionSettings(SubScreenMenu *menu)
{
#if MML2_REGION_JP
    enum { OPTIONS_ROW_HEIGHT = 16, OPTIONS_ROW_COUNT = 7, OPTIONS_FOOTER_Y = 148, OPTIONS_VOLUME_Y = 134 };
#else
    enum { OPTIONS_ROW_HEIGHT = 18, OPTIONS_ROW_COUNT = 6, OPTIONS_FOOTER_Y = 145, OPTIONS_VOLUME_Y = 128 };
#endif
    MenuChoice *optionChoices[9];
    uint8_t choices[8];
    uint32_t *packet;
    uint32_t *ot;
    uint32_t *frontOt;
    uint32_t option;
    uint32_t choice;
    MenuChoice *header;
    MenuChoice *choiceSprite;
    int barWidth;
    uint16_t clut;
    uint32_t color;
    if (g_controller0.type == CONTROLLER_TYPE_ANALOG) {
        choices[0] = g_gameplayState.buttonSettings.values.analogButtonLayout;
        optionChoices[0] = g_controllerButtonChoices;
    } else {
        choices[0] = g_gameplayState.buttonSettings.values.buttonLayout;
        optionChoices[0] = g_digitalControllerButtonChoices;
    }
    packet = g_nextPacket;
    choices[1] = g_gameplayState.buttonSettings.values.invertLook;
    choices[2] = g_gameplayState.autoLockSettings.values.mainWeaponAutoLockOn;
    choices[3] = g_gameplayState.autoLockSettings.values.specialWeaponAutoLockOn;
    choices[4] = g_gameplayState.buttonSettings.values.vibrationOff;
#if MML2_REGION_JP
    choices[5] = 1 - g_gameplayState.messageRubyEnabled;
    choices[6] = g_gameplayState.monoSound;
#else
    choices[5] = g_gameplayState.monoSound;
#endif
    optionChoices[1] = g_pointOfViewChoices;
    optionChoices[2] = g_mainWeaponAimChoices;
    optionChoices[3] = g_specialWeaponAimChoices;
    optionChoices[4] = g_vibrationChoices;
#if MML2_REGION_JP
    optionChoices[5] = g_rubyTextChoices;
    optionChoices[6] = g_soundOutputChoices;
    optionChoices[7] = g_lockOnChoices;
    optionChoices[8] = g_soundVolumeChoices;
#else
    optionChoices[5] = g_soundOutputChoices;
    optionChoices[6] = g_lockOnChoices;
    optionChoices[7] = g_soundVolumeChoices;
#endif
    frontOt = &g_currentDrawBuffer->orderingTable[5];
    GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
    GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += GPU_PACKET_WORDS(DR_TPAGE);
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_FOOTER_Y << 16) | 16U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f122000;
    GPU_PACKET_FIELD(packet, SPRT, w) = 0x100020;
    packet += GPU_PACKET_WORDS(SPRT);
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_FOOTER_Y << 16) | 48U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f122010;
    GPU_PACKET_FIELD(packet, SPRT, w) = 0x100010;
    packet += GPU_PACKET_WORDS(SPRT);
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(PACKET_AT(*frontOt & 0xffffff), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_FOOTER_Y << 16) | 64U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f12c000;
    GPU_PACKET_FIELD(packet, SPRT, w) = 0x100020;
    *frontOt = PACKET_ADDRESS(g_nextPacket);
    packet += GPU_PACKET_WORDS(SPRT);
    g_nextPacket = packet;
#if MML2_REGION_JP
    DrawMenuWindow(menu, 16, 31, 288, 125, 2);
#else
    DrawMenuWindow(menu, 16, 31, 288, 122, 2);
#endif
    ot = &g_currentDrawBuffer->orderingTable[4];
    packet = g_nextPacket;
    GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
    GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += GPU_PACKET_WORDS(DR_TPAGE);
    option = 0;
    do {
        GPU_PACKET_FIELD(packet, POLY_FT4, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_FT4), 9);
        setClut((POLY_FT4 *)packet, 288, 508);
        GPU_PACKET_FIELD(packet, POLY_FT4, r0) = 0x2c808080;
        setTPage((POLY_FT4 *)packet, 0, 0, 448, 0);
        setXYWH((POLY_FT4 *)packet, 76, option * OPTIONS_ROW_HEIGHT + 44, 204, 8);
        setUVWH((POLY_FT4 *)packet, 0x88, 0x90, 8, 8);
        packet += GPU_PACKET_WORDS(POLY_FT4);
        GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
        GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
        GPU_PACKET_FIELD(packet, SPRT, x0) = (option * OPTIONS_ROW_HEIGHT + 44) << 16 | 0x44;
        GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f129080;
        GPU_PACKET_FIELD(packet, SPRT, w) = 0x80008;
        packet += GPU_PACKET_WORDS(SPRT);
        GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
        GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
        GPU_PACKET_FIELD(packet, SPRT, x0) = (option * OPTIONS_ROW_HEIGHT + 44) << 16 | 0x118;
        GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f129090;
        GPU_PACKET_FIELD(packet, SPRT, w) = 0x80008;
        packet += GPU_PACKET_WORDS(SPRT);
        option++;
    } while (option < OPTIONS_ROW_COUNT);
    for (option = 0; option < OPTIONS_ROW_COUNT + 2; option++) {
        choiceSprite = optionChoices[option];
        header = choiceSprite;
        choiceSprite++;
        for (choice = 0; choice < header->data.header.count; choice++) {
            color = 0x808080;
            if (option < OPTIONS_ROW_COUNT) {
                clut = 0x7f51;
                if (choice == choices[option]) {
                    clut = 0x7f50;
                }
            } else {
                clut = 0x7f90;
            }
            GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
            GPU_PACKET_FIELD(packet, SPRT, r0) = GPU_SPRITE_COLOR | color;
            GPU_PACKET_FIELD(packet, SPRT, x0) = choiceSprite->data.icon.y << 16 | choiceSprite->data.icon.x;
            GPU_PACKET_FIELD(packet, SPRT, u0) = clut << 16 | choiceSprite->data.icon.uv;
            GPU_PACKET_FIELD(packet, SPRT, w) = choiceSprite->data.icon.w;
            choiceSprite++;
            packet += GPU_PACKET_WORDS(SPRT);
        }
    }
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_VOLUME_Y << 16) | 120U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f919000;
    GPU_PACKET_FIELD(packet, SPRT, w) = 0x100040;
    packet += GPU_PACKET_WORDS(SPRT);
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_VOLUME_Y << 16) | 216U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f919000;
    GPU_PACKET_FIELD(packet, SPRT, w) = 0x100040;
    packet += GPU_PACKET_WORDS(SPRT);
    barWidth = ((g_audioState.musicVolume + 7) >> 3) * 3 + 8;
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_VOLUME_Y << 16) | 120U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f919040;
    GPU_PACKET_FIELD(packet, SPRT, w) = barWidth & 0xffff | 0x100000;
    packet += GPU_PACKET_WORDS(SPRT);
    barWidth = ((g_audioState.effectsVolume + 7) >> 3) * 3 + 8;
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_VOLUME_Y << 16) | 216U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f919040;
    GPU_PACKET_FIELD(packet, SPRT, w) = barWidth & 0xffff | 0x100000;
    packet += GPU_PACKET_WORDS(SPRT);
    GPU_PACKET_FIELD(packet - GPU_PACKET_WORDS(SPRT), SPRT, tag) = *ot | 0x4000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}
