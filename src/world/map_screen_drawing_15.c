#include "frame_counter.h"
#include "ps1_libgpu.h"
#include "draw_env.h"
#include "colors.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "map_render_state.h"
#include "map_rooms.h"
#include "minimap_markers.h"
#include "minimap_runtime_state.h"
#include "minimap_tiles.h"
#include "nino_ruins_map.h"
#include "flag_names.h"
#include "packet_tags.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "world_functions.h"
#include "world_map_marker_data.h"
#include "abandoned_mine_map.h"
#include "map_page_menu.h"
#include "map_streams.h"

/* 0x800F881C */
void DrawMinimapNinoRuins(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    Minimap *minimap = &g_minimapRuntimeState;
    ScreenRect *screenArea;
    uint32_t *ot;
    int unvisitedColor;
    uint8_t *visited;
    MapScreenRoom *room;
    uint8_t *tiles;
    MapItemMarker *markers;
    int bits;
    int cellIndex;
    int roomX;
    int roomZ;
    int minX;
    int minY;
    int w;
    int h;
    int row;
    int col;
    int tile;
    int markerColor;
    uint32_t color;
    uint32_t *packet;

    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x35:
                minimap->flags.bytes.layoutNumber = 6;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                break;
            case 0x36:
                minimap->flags.bytes.layoutNumber = 14;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 6;
                break;
            case 0x37:
                minimap->flags.bytes.layoutNumber = 16;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 20;
                break;
            default:
                minimap->flags.bytes.layoutNumber = 13;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 36;
                break;
        }
        minimap->position.halves.visitStart = g_ninoRuinsRoomCells[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_ninoRuinsMapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    if (minimap->startup.bytes.state == 0) {
        return;
    }
    unvisitedColor = IsGameFlagSet(FLAG_NINO_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
    packet = g_nextPacket;
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = minimap->position.halves.x;
    mapArea.y = screenArea->y + 24;
    mapArea.w = mapArea.h = 72;
    ot = &g_currentDrawBuffer->orderingTable[2];
    SetDrawArea((DR_AREA *)packet, &mapArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    packet[1] = 0x62808080;
    packet[2] = (uint16_t)minimap->position.halves.x | 0x180000;
    packet[3] = 0x480048;
    *packet = PACKET_TAG(packet + 4, 3);
    packet += 4;
    roomX = ((room->cellX + 1 + room->width) * 512 - 32768) >> 6;
    roomZ = ((room->cellZ + 1 + room->height) * 512 - 32768) >> 6;
    g_mapOriginX = (g_playerEntity.position.components.x.parts.units >> 6) - roomX;
    g_mapOriginY = roomZ - (g_playerEntity.position.components.z.parts.units >> 6);
    w = minX = ((room->width * 16 - 72) >> 1) + 32;
    w += roomX;
    minX = roomX - minX;
    h = minY = ((room->height * 16 - 72) >> 1) + 32;
    h += roomZ;
    minY = roomZ - minY;
    if (g_mapOriginX > w) {
        g_mapOriginX = w;
    } else if (g_mapOriginX < minX) {
        g_mapOriginX = minX;
    }
    if (g_mapOriginY > h) {
        g_mapOriginY = h;
    } else if (g_mapOriginY < minY) {
        g_mapOriginY = minY;
    }
    MinimapScroll(6, -roomX, roomZ, minX, w, minY, h); /* frame interpolation */
    origin[0] = -g_mapOriginX + minimap->position.halves.x + 36;
    origin[1] = -g_mapOriginY + 60 + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    BeginMinimapPart(packet, 0); /* frame interpolation */
    bits = (bits - 0x2f1) * 8;
    g_mapSpriteTexture.components.clut = 0x7dc8;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if (tile >= 0x70 && tile <= 0x77) {
                tile = 0xff;
            }
            if (tile != 0xff) {
                color = ((visited[cellIndex >> 3] >> (cellIndex & 7)) & 1) ? COLOR_NEUTRAL : unvisitedColor;
                if (color != 0) {
                    g_mapSpriteX = g_mapOriginX + col * 16;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    g_mapSpriteTexture.components.u = (tile & 0xf) << 4;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = color | 0x7e000000;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    *packet = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = (g_ticksPerFrame == 3 ? g_frameCounter * 2 : g_frameCounter) & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        markers = g_ninoRuinsMapMarkers[minimap->flags.bytes.room];
        color |= (color << 8) & 0xff00;
        while (markers->flag != MAP_MARKERS_END) {
            if (IsGameFlagSet(markers->flag) == 0) {
                markerColor = color | 0x62000000;
            } else {
                markerColor = 0x62008080;
            }
            packet[1] = markerColor;
            packet[2] = (((markers->x >> 6) - roomX - 2) & 0xffff) | ((roomZ - (markers->z >> 6) - 2) << 16);
            packet[3] = 0x40004;
            *packet = PACKET_TAG(packet + 4, 3);
            packet += 4;
            markers++;
        }
    }
    packet = DrawEntranceMarker(packet, (minimap->entrance.halves.x >> 6) - roomX,
                                roomZ - (minimap->entrance.halves.z >> 6));
    BeginMinimapPart(packet, 1); /* frame interpolation */
    packet = DrawMapPlayerArrow(packet, (g_playerEntity.position.components.x.parts.units >> 6) - roomX,
                                roomZ - (g_playerEntity.position.components.z.parts.units >> 6));
    EndMinimapPart(packet); /* frame interpolation */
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

void DrawMinimapNinoRuins_NinoRuinsB(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    Minimap *minimap = &g_minimapRuntimeState;
    ScreenRect *screenArea;
    uint32_t *ot;
    int unvisitedColor;
    uint8_t *visited;
    MapScreenRoom *room;
    uint8_t *tiles;
    MapItemMarker *markers;
    int bits;
    int cellIndex;
    int roomX;
    int roomZ;
    int minX;
    int minY;
    int w;
    int h;
    int row;
    int col;
    int tile;
    int markerColor;
    uint32_t color;
    uint32_t *packet;

    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x35:
                minimap->flags.bytes.layoutNumber = 6;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                break;
            case 0x36:
                minimap->flags.bytes.layoutNumber = 14;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 6;
                break;
            case 0x37:
                minimap->flags.bytes.layoutNumber = 16;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 20;
                break;
            default:
                minimap->flags.bytes.layoutNumber = 13;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 36;
                break;
        }
        minimap->position.halves.visitStart = g_ninoRuinsRoomCells[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_ninoRuinsMapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    if (minimap->startup.bytes.state == 0) {
        return;
    }
    unvisitedColor = IsGameFlagSet(FLAG_NINO_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
    packet = g_nextPacket;
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = minimap->position.halves.x;
    mapArea.y = screenArea->y + 24;
    mapArea.w = mapArea.h = 72;
    ot = &g_currentDrawBuffer->orderingTable[2];
    SetDrawArea((DR_AREA *)packet, &mapArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    packet[1] = 0x62808080;
    packet[2] = (uint16_t)minimap->position.halves.x | 0x180000;
    packet[3] = 0x480048;
    *packet = PACKET_TAG(packet + 4, 3);
    packet += 4;
    roomX = ((room->cellX + 1 + room->width) * 512 - 32768) >> 6;
    roomZ = ((room->cellZ + 1 + room->height) * 512 - 32768) >> 6;
    g_mapOriginX = (g_playerEntity.position.components.x.parts.units >> 6) - roomX;
    g_mapOriginY = roomZ - (g_playerEntity.position.components.z.parts.units >> 6);
    w = minX = ((room->width * 16 - 72) >> 1) + 32;
    w += roomX;
    minX = roomX - minX;
    h = minY = ((room->height * 16 - 72) >> 1) + 32;
    h += roomZ;
    minY = roomZ - minY;
    if (g_mapOriginX > w) {
        g_mapOriginX = w;
    } else if (g_mapOriginX < minX) {
        g_mapOriginX = minX;
    }
    if (g_mapOriginY > h) {
        g_mapOriginY = h;
    } else if (g_mapOriginY < minY) {
        g_mapOriginY = minY;
    }
    MinimapScroll(6, -roomX, roomZ, minX, w, minY, h); /* frame interpolation */
    origin[0] = -g_mapOriginX + minimap->position.halves.x + 36;
    origin[1] = -g_mapOriginY + 60 + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    BeginMinimapPart(packet, 0); /* frame interpolation */
    bits = (bits - 0x2f1) * 8;
    g_mapSpriteTexture.components.clut = 0x7dc8;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if (tile >= 0x70 && tile <= 0x77) {
                tile = 0xff;
            }
            if (tile != 0xff) {
                color = ((visited[cellIndex >> 3] >> (cellIndex & 7)) & 1) ? COLOR_NEUTRAL : unvisitedColor;
                if (color != 0) {
                    g_mapSpriteX = g_mapOriginX + col * 16;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    g_mapSpriteTexture.components.u = (tile & 0xf) << 4;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = color | 0x7e000000;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    *packet = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = (g_ticksPerFrame == 3 ? g_frameCounter * 2 : g_frameCounter) & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        markers = g_ninoRuinsBNinoRuinsMapMarkers[minimap->flags.bytes.room];
        color |= (color << 8) & 0xff00;
        while (markers->flag != MAP_MARKERS_END) {
            if (IsGameFlagSet(markers->flag) == 0) {
                markerColor = color | 0x62000000;
            } else {
                markerColor = 0x62008080;
            }
            packet[1] = markerColor;
            packet[2] = (((markers->x >> 6) - roomX - 2) & 0xffff) | ((roomZ - (markers->z >> 6) - 2) << 16);
            packet[3] = 0x40004;
            *packet = PACKET_TAG(packet + 4, 3);
            packet += 4;
            markers++;
        }
    }
    packet = DrawEntranceMarker(packet, (minimap->entrance.halves.x >> 6) - roomX,
                                roomZ - (minimap->entrance.halves.z >> 6));
    BeginMinimapPart(packet, 1); /* frame interpolation */
    packet = DrawMapPlayerArrow(packet, (g_playerEntity.position.components.x.parts.units >> 6) - roomX,
                                roomZ - (g_playerEntity.position.components.z.parts.units >> 6));
    EndMinimapPart(packet); /* frame interpolation */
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

/* 0x800FCDC8 */
void DrawMapAbandonedMine(void)
{
    ScreenRect mapArea;
    int16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    int roomHeight;
    uint8_t *visited;
    uint32_t unvisitedColor;
    uint32_t firstRoom;
    uint32_t endRoom;
    int offsetX;
    int offsetY;
    uint8_t *tiles;
    int roomWidth;
    int y;
    int x;
    uint32_t roomIndex;
    uint32_t color;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        if (g_gameplayState.location.bytes.area < 5) {
            map->screen.floor = 0;
        } else if (g_gameplayState.location.bytes.area < 10) {
            map->screen.floor = 1;
        } else {
            map->screen.floor = 2;
        }
        map->screen.floorCount = 3;
        map->screen.lastFloor = 0xff;
        map->screen.scrollMinX = -224;
        map->screen.scrollMinY = -160;
        map->screen.scrollMaxX = 224;
        map->screen.scrollMaxY = 160;
        room = &g_abandonedMineMapRooms[g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_abandonedMineMapRooms[g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    switch (map->screen.floor) {
        case 0:
            firstRoom = 0;
            endRoom = 5;
            break;
        case 1:
            firstRoom = 5;
            endRoom = 10;
            break;
        default:
            firstRoom = 10;
            endRoom = 13;
            break;
    }
    unvisitedColor = map->screen.floor == 0 ? 0x303030 : 0;
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = map->screen.windowX;
    mapArea.y = map->screen.windowY + screenArea->y;
    mapArea.w = map->screen.windowW;
    mapArea.h = map->screen.windowH;
    SetDrawArea((DR_AREA *)packet, &mapArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + 13]);
    g_mapSpriteTexture.components.clut = 0x7fc0;
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_abandonedMineMapRooms[roomIndex];
        firstCell = g_abandonedMineRoomVisitStarts[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - 0x1bc) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (y = 0; y < roomHeight; y++) {
            for (x = 0; x < roomWidth; x++) {
                tileIndex = y * roomWidth + x;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff) {
                    color = (((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) ? COLOR_NEUTRAL : unvisitedColor;
                    if (color != 0) {
                        g_mapSpriteX = x * 16 + g_mapOriginX;
                        g_mapSpriteY = g_mapOriginY - y * 16;
                        next = packet + 4;
                        g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                        g_mapSpriteV = tile & 0xf0;
                        packet[1] = color | 0x7c000000;
                        packet[3] = g_mapSpriteTexture.word;
                        packet[2] = g_mapSpritePositionWord;
                        packet[0] = PACKET_TAG(next, 3);
                        packet = next;
                    }
                }
            }
        }
    }
    if (map->screen.floor == g_abandonedMineAreaFloors[g_gameplayState.location.bytes.area]) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
    }
    SetDrawArea((DR_AREA *)packet, screenArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = screenArea->x;
    origin[1] = screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    packet[0] = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 3;
    g_nextPacket = packet;
}
