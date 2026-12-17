#include "ps1_libgpu.h"
#include "elysium_map.h"
#include "entity.h"
#include "flag_names.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "map_page_menu.h"
#include "menu_drawing_data.h"
#include "packet_tags.h"
#include "render_functions.h"
#include "world_functions.h"
#include "auto_nav.h"
#include "auto_nav_functions.h"
#include "game_functions.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "world_map_marker_data.h"
#include "minimap_tiles.h"
#include "kito_caverns_map.h"
#include "minimap_markers.h"
#include "map_streams.h"
#include "player_struct.h"
#include "save_state_views.h"

/* 0x800F7D28 */
void DrawElysiumMapByPosition(MapScreen *mapScreen)
{
    ScreenRect *screenArea;
    ScreenRect mapArea;
    struct {
        uint16_t x, y;
    } origin;
    int playerX;
    int playerZ;
    uint32_t *packet;
    uint32_t *ot;
    if (mapScreen->scrollPlaced == 0) {
        mapScreen->floorCount = 1;
        mapScreen->lastFloor = 0xff;
        mapScreen->roomNameStyle = 0x12;
        mapScreen->scrollMinX = -96;
        mapScreen->scrollMinY = -96;
        mapScreen->floor = 0;
        mapScreen->scrollMaxX = 96;
        mapScreen->scrollMaxY = 96;
        playerX = g_playerEntity.position.components.x.parts.units >> 6;
        playerZ = -(g_playerEntity.position.components.z.parts.units >> 6);
        mapScreen->scrollX = playerX;
        mapScreen->scrollY = playerZ;
        mapScreen->scrollPlaced++;
    } else {
        playerX = g_playerEntity.position.components.x.parts.units >> 6;
        playerZ = -(g_playerEntity.position.components.z.parts.units >> 6);
    }
    ClampMapScroll();
    mapScreen->lastFloor = mapScreen->floor;
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[2];
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = mapScreen->windowX;
    mapArea.y = mapScreen->windowY + screenArea->y;
    mapArea.w = mapScreen->windowW;
    mapArea.h = mapScreen->windowH;
    SetDrawArea((DR_AREA *)packet, &mapArea);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1b, 0);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = -mapScreen->scrollX + mapScreen->windowX + (mapScreen->windowW >> 1);
    origin.y = -mapScreen->scrollY + mapScreen->windowY + (mapScreen->windowH >> 1) + screenArea->y;
    /* The GPU draw offset positions each sprite. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    PRIM_RGBC((SPRT *)packet) = 0x64808080;
    PRIM_XY((SPRT *)packet, 0) = 0xff80ff80;
    PRIM_UV((SPRT *)packet) = 0x7f800000;
    PRIM_WH((SPRT *)packet) = 0x1000100;
    ((SPRT *)packet)->tag = PACKET_TAG(packet + 5, 4);
    packet = DrawMapPlayerArrow(packet + 5, playerX, playerZ);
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

/* 0x800C2524 */
void SetAreaAutoNav(unsigned id, uint32_t *records, void *data)
{
    AutoNav *autoNav = &g_autoNav;
    uint32_t *area;
    int replan;
    id &= 0xFF;
    replan = 0;
    autoNav->routeState.bytes.flags &= ~(AUTO_NAV_ARRIVED | AUTO_NAV_NO_AREA_ROUTE);
    if ((autoNav->routeState.bytes.flags & AUTO_NAV_ROUTE_SET) != 0) {
        if (autoNav->routeState.bytes.stage == g_gameplayState.location.bytes.stage &&
            autoNav->routeState.bytes.area == g_gameplayState.location.bytes.area) {
            autoNav->routeState.bytes.flags = 2;
            autoNav->routeState.bytes.route = id;
            autoNav->routeState.bytes.stage = 0xFF;
            autoNav->routeState.bytes.area = 0xFF;
            autoNav->nextMarker = 0xFF;
        } else if (id == 0xFF) {
            autoNav->routeState.bytes.flags |= AUTO_NAV_NO_AREA_ROUTE;
        } else if (autoNav->routeState.bytes.route != id) {
            autoNav->routeState.bytes.flags = 0;
            autoNav->routeState.bytes.route = id;
            autoNav->routeState.bytes.stage = 0xFF;
            autoNav->routeState.bytes.area = 0xFF;
            autoNav->nextMarker = 0xFF;
        } else {
            replan = 1;
        }
    } else {
        autoNav->routeState.bytes.flags = 0;
        autoNav->routeState.bytes.route = id;
        autoNav->routeState.bytes.stage = 0xFF;
        autoNav->routeState.bytes.area = 0xFF;
        autoNav->nextMarker = 0xFF;
    }
    autoNav->areaCount = 0;
    autoNav->markerCount = 0;
    autoNav->firstVisitedFlag = FLAG_AREA_VISITED_BASE;
    autoNav->areas = records;
    autoNav->markers = data;
    if (id != 0xFF) {
        area = autoNav->areas;
        while ((*area & 0xFFFF) != 0xFFFF) {
            autoNav->areaCount++;
            autoNav->markerCount += (*area++ & 0xFF000000) >> 24;
        }
        autoNav->firstVisitedFlag = *area >> 16;
        MarkAreaVisited(g_gameplayState.location.bytes.stage, g_gameplayState.location.bytes.area);
        if (replan)
            SetAutoNavDestination(autoNav->routeState.bytes.stage, autoNav->routeState.bytes.area);
    }
}

/* 0x800FC58C */
void DrawMapKitoCaverns(void)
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
        map->screen.floorCount = 2;
        map->screen.floor = g_gameplayState.location.bytes.area >= 0xd;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.scrollMinX = -352;
        map->screen.scrollMinY = -176;
        map->screen.scrollMaxX = 352;
        map->screen.scrollMaxY = 176;
        room = &g_kitoCavernsMapRooms[g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_kitoCavernsMapRooms[g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    if (map->screen.floor == 0) {
        firstRoom = 0;
        endRoom = 13;
    } else {
        firstRoom = 13;
        endRoom = 14;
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + 14]);
    g_mapSpriteTexture.components.clut = 0x7fc0;
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_kitoCavernsMapRooms[roomIndex];
        firstCell = g_kitoCavernsRoomCells[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - 0x274) * 8;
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
    if ((g_gameplayState.location.bytes.area < 0xd && map->screen.floor == 0) ||
        (g_gameplayState.location.bytes.area >= 0xd && map->screen.floor == 1)) {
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
