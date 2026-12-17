#include "ps1_libgpu.h"
#include "map_page_menu.h"
#include "menu_data.h"
#include "message_ids.h"
#include "render_functions.h"
#include "map_window_drawing.h"
#include "message_functions.h"
#include "sub_screen_layout.h"
#include "main_disc_file_requests.h"
#include "sub_screen_page_data.h"
#include "draw_env.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "gpu_primitives.h"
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

void RunMapPageMenu(SubScreenMenu *menu);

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
