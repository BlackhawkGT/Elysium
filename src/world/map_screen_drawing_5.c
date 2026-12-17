#include "ps1_libgpu.h"
#include "map_page_menu.h"
#include "main_draw_commands.h"
#include "world_functions.h"
#include "player_struct.h"
#include "auto_nav.h"
#include "auto_nav_functions.h"
#include "nino_island_minimap.h"
#include "minimap_tiles.h"
#include "libgpu.h"
#include "render_functions.h"
#include "packet_tags.h"
#include "game_globals.h"
#include "gameplay_state.h"

/* 0x800FB91C */
void DrawMapNinoIsland(void)
{
    uint32_t mask;
    uint32_t color;
    uint32_t *ot;
    int x;
    int y;
    int i;
    ScreenRect *screenArea;
    ScreenRect mapArea;
    uint16_t origin[2];
    uint32_t *packet;
    int dx;
    int dy;
    int playerFloor;
    NinoIslandMapRoom *room;
    int showMarker;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x15:
                map->screen.room = 0;
                break;
            case 0x16:
                map->screen.room = 1;
                break;
            case 0x17:
                map->screen.room = 2;
                break;
            case 0x18:
                map->screen.room = g_gameplayState.location.bytes.area + 3;
                break;
            case 0x19:
                map->screen.room = g_gameplayState.location.bytes.area + 6;
                break;
            case 0x1a:
                map->screen.room = g_gameplayState.location.bytes.area + 8;
                break;
            case 0x1b:
                map->screen.room = g_gameplayState.location.bytes.area + 10;
                break;
            default:
                map->screen.room = 0;
                break;
        }
        if (g_gameplayState.storyProgress >= 10) {
            switch (g_gameplayState.location.bytes.stage) {
                case 0x15:
                case 0x16:
                case 0x17:
                    map->screen.floor = 0;
                    break;
                case 0x19:
                    map->screen.floor = g_gameplayState.location.bytes.area != 0;
                    break;
                case 0x1a:
                case 0x1b:
                    map->screen.floor = 1;
                    break;
                default:
                    return;
            }
            map->screen.floorCount = 2;
            map->screen.roomNameStyle = 0x22;
        } else {
            switch (g_gameplayState.location.bytes.stage) {
                case 0x15:
                case 0x16:
                case 0x17:
                    map->screen.floor = 2;
                    break;
                case 0x18:
                    map->screen.floor = g_gameplayState.location.bytes.area == 2;
                    break;
                case 0x19:
                    playerFloor = 3;
                    if (g_gameplayState.location.bytes.area == 0) {
                        playerFloor = 2;
                    }
                    map->screen.floor = playerFloor;
                    break;
                case 0x1a:
                case 0x1b:
                    map->screen.floor = 3;
                    break;
                default:
                    return;
            }
            map->screen.floorCount = 4;
            map->screen.roomNameStyle = 0x24;
        }
        map->screen.lastFloor = 0xff;
        map->screen.scrollMinX = -160;
        map->screen.scrollMinY = -80;
        map->screen.scrollMaxX = 160;
        map->screen.scrollMaxY = 176;
        room = &g_ninoIslandMapRooms[map->screen.room];
        if (room->fixedPosition != 0) {
            x = room->offsetX + room->originX;
            y = room->offsetY + room->originY;
        } else {
            x = (g_player.position.components.x.parts.units >> 6) + room->originX;
            y = room->originY - (g_player.position.components.z.parts.units >> 6);
        }
        map->screen.scrollX = x;
        map->screen.scrollY = y;
        map->screen.initialized++;
    } else {
        room = &g_ninoIslandMapRooms[map->screen.room];
        if (room->fixedPosition != 0) {
            x = room->offsetX + room->originX;
            y = room->offsetY + room->originY;
        } else {
            x = (g_player.position.components.x.parts.units >> 6) + room->originX;
            y = room->originY - (g_player.position.components.z.parts.units >> 6);
        }
    }
    if (map->screen.room == 2) {
        SetNinoIslandMapTiles();
    }
    if (map->runtime.selectedMarker != 0) {
        map->screen.scrollX = (signed char)map->runtime.selectedMarker[2];
        map->screen.scrollY = (signed char)map->runtime.selectedMarker[3];
        if (map->runtime.selectedMarker == g_autoNav.markers) {
            map->screen.floor = g_gameplayState.storyProgress < 10 ? 2 : 0;
        } else if (map->runtime.selectedMarker == g_autoNav.markers + 0x48) {
            map->screen.floor = 1;
        } else {
            playerFloor = 3;
            if (g_gameplayState.storyProgress >= 10)
                playerFloor = 1;
            map->screen.floor = playerFloor;
        }
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    if (g_gameplayState.storyProgress >= 10) {
        mask = 0x80;
        if (map->screen.floor == 0)
            mask = 0x47;
    } else {
        switch (map->screen.floor) {
            case 0:
                mask = 8;
                break;
            case 1:
                mask = 0x20;
                break;
            case 2:
                mask = 0x47;
                break;
            default:
                mask = 0x80;
                break;
        }
    }
    packet = g_nextPacket;
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = map->screen.windowX;
    mapArea.y = map->screen.windowY + screenArea->y;
    mapArea.w = map->screen.windowW;
    mapArea.h = map->screen.windowH;
    ot = &g_currentDrawBuffer->orderingTable[2];
    SetDrawArea((DR_AREA *)packet, &mapArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x88, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = screenArea->y + (-map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1));
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    color = 0x64808080;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    g_mapOriginX = 0;
    g_mapOriginY = 0;
    for (dy = -80; dy < 176; dy += 16) {
        for (dx = -160; dx < 160; dx += 32) {
            g_mapSpriteX = g_mapOriginX + dx;
            g_mapSpriteY = g_mapOriginY + dy;
            packet[1] = 0x64808080;
            packet[3] = (uint32_t)((uint16_t *)&g_mapSpriteTexture.components)[1] << 16 | 0xc0e0;
            packet[4] = 0x100020;
            packet[2] = g_mapSpritePositionWord;
            *packet = PACKET_TAG(packet + 5, 4);
            packet += 5;
        }
    }
    if (g_gameplayState.storyProgress >= 10) {
        packet = AddNinoIslandMapSprites(packet, g_ninoIslandMapSpritesA, color);
        if (map->screen.floor == 0) {
            packet = AddNinoIslandMapSprites(packet, g_ninoIslandMapSpritesB, color);
        }
    } else if (map->screen.floor != 0) {
        packet = AddNinoIslandMapSprites(packet, g_ninoIslandMapSpritesA, color);
        if (map->screen.floor == 2) {
            packet = AddNinoIslandMapSprites(packet, g_ninoIslandMapSpritesB, color);
        }
    }
    for (i = 0; i < 8; i++) {
        if ((1 << i) & mask) {
            room = &g_ninoIslandMapRooms[i];
            g_mapOriginX = room->originX;
            g_mapOriginY = room->originY;
            packet = AddNinoIslandMapSprites(packet, g_ninoIslandMapSprites[i], color);
        }
    }
    if (g_gameplayState.storyProgress >= 10 && map->screen.floor == 0) {
        packet = DrawMapIcon(packet, -19, 122, 2);
    } else if (g_gameplayState.storyProgress >= 7) {
        if (map->screen.floor == 2) {
            packet = DrawMapIcon(packet, -19, 122, 2);
        }
    } else if (map->screen.floor == 2) {
        packet = DrawMapIcon(packet, -60, 144, 2);
    }
    switch (g_gameplayState.location.bytes.stage) {
        case 0x15:
        case 0x16:
        case 0x17:
            playerFloor = g_gameplayState.storyProgress < 10 ? 2 : 0;
            break;
        case 0x18:
            playerFloor = g_gameplayState.location.bytes.area == 2;
            break;
        case 0x19:
            if (g_gameplayState.storyProgress >= 10)
                playerFloor = g_gameplayState.location.bytes.area != 0;
            else {
                playerFloor = 3;
                if (g_gameplayState.location.bytes.area == 0)
                    playerFloor = 2;
            }
            break;
        default:
            playerFloor = 3;
            if (g_gameplayState.storyProgress >= 10)
                playerFloor = 1;
            break;
    }
    /* Dead code - this has no effect. */
    room = &g_ninoIslandMapRooms[map->screen.room];
    if (map->screen.floor == playerFloor) {
        packet = DrawMapPlayerArrow(packet, (int16_t)x, (int16_t)y);
    }
    showMarker = 0;
    if (GetAutoNavState() == 1 && map->runtime.autoNavMarker != 0) {
        if (map->runtime.autoNavMarker == g_autoNav.markers) {
            if (g_gameplayState.storyProgress >= 10) {
                showMarker = map->screen.floor == 0;
            } else if (map->screen.floor == 2) {
                showMarker = 1;
            }
        } else if (map->runtime.autoNavMarker == g_autoNav.markers + 0x48) {
            if (map->screen.floor == 1)
                showMarker = 1;
        } else if (g_gameplayState.storyProgress >= 10) {
            if (map->screen.floor == 1)
                showMarker = 1;
        } else if (map->screen.floor == 3) {
            showMarker = 1;
        }
    }
    if (showMarker) {
        packet = DrawAutoNavMarker(packet, (signed char)map->runtime.autoNavMarker[2],
                                   (signed char)map->runtime.autoNavMarker[3], 1);
    }
    if (map->runtime.selectedMarker != 0) {
        packet = DrawAutoNavMarker(packet, (signed char)map->runtime.selectedMarker[2],
                                   (signed char)map->runtime.selectedMarker[3], 0);
    }
    SetDrawArea((DR_AREA *)packet, screenArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = screenArea->x;
    origin[1] = screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 3;
    g_nextPacket = packet;
}
