#include "frame_counter.h"
#include "ps1_libgpu.h"
#include "gpu_primitives.h"
#include "world_map_marker_data.h"
#include "minimap_tiles.h"
#include "manda_ruins_map.h"
#include "map_rooms.h"
#include "flag_names.h"
#include "colors.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gameplay_state_views.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "map_page_menu.h"
#include "minimap_markers.h"
#include "minimap_runtime_state.h"
#include "world_functions.h"
#include "map_streams.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "save_state_views.h"

/* 0x80102A04 */
void DrawMapMandaRuins(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    uint32_t unvisitedColor;
    int offsetX;
    int offsetY;
    int firstRoom;
    int endRoom;
    uint8_t *tiles;
    uint8_t textureV;
    int roomHeight;
    uint8_t *visited;
    int roomWidth;
    int y;
    int x;
    int roomIndex;
    uint32_t color;
    uint32_t *packet;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapItemMarker *marker;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;

    if (g_gameplayState.location.halfword == 0x0612) {
        return;
    }
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x12:
                map->screen.layoutNumber = 7;
                map->screen.floor = 2;
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x13:
                map->screen.layoutNumber = 11;
                map->screen.floor = 1;
                map->screen.room = g_gameplayState.location.bytes.area + 6;
                break;
            default:
                map->screen.layoutNumber = 5;
                map->screen.floor = 0;
                map->screen.room = g_gameplayState.location.bytes.area + 17;
                break;
        }
        map->screen.floorCount = 3;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.scrollMinX = -176;
        map->screen.scrollMinY = -176;
        map->screen.scrollMaxX = 192;
        map->screen.scrollMaxY = 192;
        room = &g_mandaRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_mandaRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    switch (map->screen.floor) {
        case 2:
            firstRoom = 0;
            endRoom = 6;
            textureV = 0;
            g_mapSpriteTexture.components.clut = 0x7dc0;
            break;
        case 1:
            firstRoom = 6;
            endRoom = 17;
            textureV = 0x60;
            g_mapSpriteTexture.components.clut = 0x7dc1;
            break;
        default:
            firstRoom = 17;
            endRoom = 22;
            textureV = 0xc0;
            g_mapSpriteTexture.components.clut = 0x7dcd;
            break;
    }
    unvisitedColor = IsGameFlagSet(FLAG_MANDA_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_mandaRuinsMapRooms[roomIndex];
        firstCell = g_mandaRuinsRoomVisitStarts[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell *= 8;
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
                        tile = GetMandaRuinsMapTile(tile, roomIndex);
                        g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                        g_mapSpriteV = textureV + (tile & 0xf0);
                        packet[1] = color | 0x7c000000;
                        packet[2] = g_mapSpritePositionWord;
                        packet[3] = *(uint32_t *)&g_mapSpriteTexture.components;
                        *packet = PACKET_TAG(packet + 4, 3);
                        packet += 4;
                    }
                }
            }
        }
    }
    if (map->screen.floor == 1) {
        g_mapSpriteTexture.components.clut = 0x7dc0;
        textureV = 0;
        room = &g_mandaRuinsMapRooms[0];
        firstCell = g_mandaRuinsRoomVisitStarts[0];
        visited = &g_collisionWorkspace[firstCell];
        firstCell *= 8;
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
                        tile = GetMandaRuinsMapTile(tile, 0);
                        g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                        g_mapSpriteV = textureV + (tile & 0xf0);
                        packet[1] = color | 0x7c000000;
                        packet[2] = g_mapSpritePositionWord;
                        packet[3] = *(uint32_t *)&g_mapSpriteTexture.components;
                        *packet = PACKET_TAG(packet + 4, 3);
                        packet += 4;
                    }
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_MANDA_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = (g_frameCounter >> 1) & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        color |= (color << 8) & 0xff00;
        for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
            room = &g_mandaRuinsMapRooms[roomIndex];
            marker = g_mandaRuinsMapMarkers[roomIndex];
            x = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
            y = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
            while (marker->flag != MAP_MARKERS_END) {
                packet[1] = IsGameFlagSet(marker->flag) == 0 ? color | 0x60000000 : 0x60008080;
                packet[2] = (((marker->x >> 6) - x - 2) & 0xffff) | ((y - (marker->z >> 6) - 2) << 16);
                packet[3] = 0x40004;
                packet[0] = PACKET_TAG(packet + 4, 3);
                packet += 4;
                marker++;
            }
        }
    }
    if (g_gameplayState.location.bytes.stage == 0x14 - map->screen.floor) {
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
