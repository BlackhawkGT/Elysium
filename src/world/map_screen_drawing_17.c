#include "ps1_libgpu.h"
#include "elysium_map.h"
#include "entity.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "menu_backdrop.h"
#include "menu_drawing_data.h"
#include "packet_tags.h"
#include "render_functions.h"
#include "world_functions.h"
#include "gpu_primitives.h"
#include "world_map_marker_data.h"
#include "minimap_tiles.h"
#include "mother_zone_map.h"
#include "gameplay_state.h"
#include "map_page_menu.h"
#include "minimap_markers.h"
#include "map_streams.h"
#include "player_struct.h"
#include "save_state_views.h"

/* 0x800F7614 */
void DrawElysiumMinimapByPosition(Minimap *minimap)
{
    ScreenRect *screenArea;
    uint32_t *ot;
    ScreenRect mapArea;
    struct {
        uint16_t x, y;
    } origin;
    uint32_t *packet;
    int playerX;
    int playerY;
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[2];
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = minimap->position.halves.x;
    mapArea.y = screenArea->y + 24;
    mapArea.w = mapArea.h = 72;
    SetDrawArea((DR_AREA *)packet, &mapArea);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1b, 0);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    ((MenuBackdropTile *)packet)->color = 0x62808080;
    ((MenuBackdropTile *)packet)->xy = (minimap->position.halves.x & 0xffff) | 0x180000;
    ((MenuBackdropTile *)packet)->wh = 0x480048;
    ((MenuBackdropTile *)packet)->tag = PACKET_TAG(packet + 4, 3);
    packet += 4;
    playerX = g_playerEntity.position.components.x.parts.units >> 6;
    playerY = -(g_playerEntity.position.components.z.parts.units >> 6);
    g_mapOriginX = playerX;
    g_mapOriginY = playerY;
    if (g_mapOriginX > 92) {
        g_mapOriginX = 92;
    } else if (g_mapOriginX < -92) {
        g_mapOriginX = -92;
    }
    if (g_mapOriginY > 92) {
        g_mapOriginY = 92;
    } else if (g_mapOriginY < -92) {
        g_mapOriginY = -92;
    }
    MinimapScroll(6, 0, 0, -0x5c, 0x5c, -0x5c, 0x5c); /* frame interpolation */
    origin.x = -g_mapOriginX + minimap->position.halves.x + 36;
    origin.y = -g_mapOriginY + 60 + screenArea->y;
    /* Sprite and arrow positions are relative to the GPU draw offset. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    BeginMinimapPart(packet, 0); /* frame interpolation */
    PRIM_RGBC((SPRT *)packet) = 0x66a0a0a0;
    PRIM_XY((SPRT *)packet, 0) = 0xff80ff80;
    PRIM_UV((SPRT *)packet) = 0x7f800000;
    PRIM_WH((SPRT *)packet) = 0x1000100;
    ((SPRT *)packet)->tag = PACKET_TAG(packet + 5, 4);
    BeginMinimapPart(packet + 5, 1); /* frame interpolation */
    packet = DrawMapPlayerArrow(packet + 5, playerX, playerY);
    EndMinimapPart(packet); /* frame interpolation */
    SetDrawArea((DR_AREA *)packet, screenArea);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = screenArea->x;
    origin.y = screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    packet[0] = *ot | 0x2000000;
    packet += 3;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x800F2DB4 */
void DrawMapMotherZone(void)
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
    int firstRoom;
    int endRoom;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x43:
                map->screen.layoutNumber = 5;
                map->screen.floor = 0;
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x58:
                map->screen.layoutNumber = 5;
                map->screen.floor = 1;
                map->screen.room = g_gameplayState.location.bytes.area + 5;
                break;
            case 0x44:
                map->screen.layoutNumber = 5;
                map->screen.floor = 2;
                map->screen.room = g_gameplayState.location.bytes.area + 10;
                break;
            case 0x45:
                map->screen.layoutNumber = 6;
                map->screen.floor = 3;
                map->screen.room = g_gameplayState.location.bytes.area + 15;
                break;
            default:
                map->screen.layoutNumber = 5;
                map->screen.floor = 4;
                map->screen.room = g_currentArea + 21;
                break;
        }
        map->screen.floorCount = 5;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x13;
        map->screen.scrollMinX = -256;
        map->screen.scrollMinY = -208;
        map->screen.scrollMaxX = 256;
        map->screen.scrollMaxY = 208;
        room = &g_motherZoneMinimapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_motherZoneMinimapRooms[map->screen.room];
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
        case 2:
            firstRoom = 10;
            endRoom = 15;
            break;
        case 3:
            firstRoom = 15;
            endRoom = 21;
            break;
        default:
            firstRoom = 21;
            endRoom = 26;
            break;
    }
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0xc, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    g_mapSpriteTexture.components.clut = 0x7fc0;
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_motherZoneMinimapRooms[roomIndex];
        firstCell = g_motherZoneRoomCells[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - 0x431) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (row = 0; row < roomHeight; row++) {
            for (col = 0; col < roomWidth; col++) {
                tileIndex = row * roomWidth + col;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff && ((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) {
                    g_mapSpriteX = col * 16 + g_mapOriginX;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    next = packet + 4;
                    g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = 0x7c808080;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    packet[0] = PACKET_TAG(next, 3);
                    packet = next;
                }
            }
        }
    }
    if (map->screen.room >= firstRoom && map->screen.room < endRoom) {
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
