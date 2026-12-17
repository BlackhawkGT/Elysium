#include "ps1_libgpu.h"
#include "gpu_primitives.h"
#include "world_map_marker_data.h"
#include "minimap_tiles.h"
#include "common_map.h"
#include "colors.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "map_page_menu.h"
#include "minimap_markers.h"
#include "world_functions.h"
#include "map_streams.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "save_state_views.h"

/* 0x800FFFD0 */
void DrawMapCommon(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    int roomHeight;
    uint8_t *visited;
    int offsetX;
    int offsetY;
    uint8_t *tiles;
    int roomWidth;
    int row;
    int col;
    int roomIndex;
    uint32_t unvisitedColor;
    uint32_t color;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x4a:
            case 0x55:
                map->screen.room = 0;
                map->screen.scrollMinX = -160;
                map->screen.scrollMinY = -88;
                map->screen.scrollMaxX = 160;
                map->screen.scrollMaxY = 88;
                map->screen.layoutNumber = 7;
                break;
            case 0x4d:
                map->screen.room = 1;
                map->screen.scrollMinX = -184;
                map->screen.scrollMinY = -160;
                map->screen.scrollMaxX = 184;
                map->screen.scrollMaxY = 160;
                map->screen.layoutNumber = 9;
                break;
            case 0x50:
                map->screen.room = 2;
                map->screen.scrollMinX = -208;
                map->screen.scrollMinY = -240;
                map->screen.scrollMaxX = 208;
                map->screen.scrollMaxY = 240;
                map->screen.layoutNumber = 11;
                break;
            default:
                return;
        }
        map->screen.floorCount = 1;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.floor = 0;
        room = &g_commonMapRooms[map->screen.room][g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_commonMapRooms[map->screen.room][g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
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
    g_mapSpriteTexture.components.clut = 0x7fc0;
    unvisitedColor = map->screen.room != 2 ? 0x303030 : 0;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    for (roomIndex = 0; roomIndex < map->screen.layoutNumber; roomIndex++) {
        room = &g_commonMapRooms[map->screen.room][roomIndex];
        firstCell = g_commonMapRoomCells[map->screen.room][roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - g_commonMapFirstCells[map->screen.room]) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (row = 0; row < roomHeight; row++) {
            for (col = 0; col < roomWidth; col++) {
                tileIndex = row * roomWidth + col;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff) {
                    color = (((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) ? COLOR_NEUTRAL : unvisitedColor;
                    if (color != 0) {
                        g_mapSpriteX = col * 16 + g_mapOriginX;
                        g_mapSpriteY = g_mapOriginY - row * 16;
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
    packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
    packet = DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                                (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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
