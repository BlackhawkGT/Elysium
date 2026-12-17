#include "ps1_libgpu.h"
#include "flutter_map.h"
#include "game_macros.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "menu_backdrop.h"
#include "menu_drawing_data.h"
#include "packet_tags.h"
#include "world_functions.h"
#include "render_functions.h"

/* 0x800F3BE4 */
FlutterMapPlacement g_flutterMapPlacers[3] = {
    DrawMapFlutter_ScrollToPlayerOnFloor0,
    DrawMapFlutter_ScrollToPlayerOnFloor1,
    DrawMapFlutter_ScrollToPlayerOnFloor2,
};

/* 0x800F3BF0 */
MapSpriteEntry g_flutterFloor0MapSprites[3] = {
    { -72, -80, 0xC020, 0x3090 },
    { -32, -80, 0x0000, 0xA040 },
    { MAP_SPRITES_END },
};

/* 0x800F3C08 */
MapSpriteEntry g_flutterFloor1MapSprites[3] = {
    { -72, -80, 0xC020, 0x3090 },
    { -32, -80, 0x0050, 0xA040 },
    { MAP_SPRITES_END },
};

/* 0x800F3C20 */
MapSpriteEntry g_flutterFloor2MapSprites[3] = {
    { -72, -80, 0xC020, 0x3090 },
    { -32, -80, 0x00A0, 0xA040 },
    { MAP_SPRITES_END },
};

/* 0x800F3C38 */
MapSpriteEntry *g_flutterMapFloorSprites[3] = {
    g_flutterFloor0MapSprites,
    g_flutterFloor1MapSprites,
    g_flutterFloor2MapSprites,
};

/* 0x800F3C44 */
FlutterMapRoom g_flutterMapRooms[18] = {
    { 0, 48, 0, 3, 255, 0 },    { 24, 0, 0, 3, 0, 0 },    { 0, 38, 2, 3, 255, 0 },  { 6, 12, 0, 3, 255, 0 },
    { 6, -12, 0, 3, 255, 0 },   { 6, -44, 0, 3, 255, 0 }, { -8, 0, 1, 3, 1, 0 },    { -8, -52, 1, 3, 255, 0 },
    { -20, -18, 1, 3, 255, 0 }, { 0, 15, 1, 3, 255, 0 },  { -4, 46, 1, 3, 255, 0 }, { 10, 39, 1, 3, 255, 0 },
    { 8, 0, 2, 3, 2, 0 },       { 0, 2, 2, 3, 255, 0 },   { 8, -57, 2, 3, 255, 0 }, { 0, 0, 0, 1, 1, 1 },
    { 0, 15, 0, 1, 255, 1 },    { -4, 46, 0, 1, 255, 1 },
};

/* 0x800EF284 */
void DrawMapFlutter(void)
{
    int y;
    int x;
    uint32_t *ot;
    ScreenRect mapArea;
    struct {
        uint16_t x, y;
    } origin;
    FlutterMapRoom *room;
    ScreenRect *screenArea;
    uint32_t *packet;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 4:
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 5:
                map->screen.room = g_gameplayState.location.bytes.area + 3;
                break;
            case 6:
                map->screen.room = g_gameplayState.location.bytes.area + 6;
                break;
            case 7:
                map->screen.room = g_gameplayState.location.bytes.area + 12;
                break;
            default:
                map->screen.room = g_gameplayState.location.bytes.area + 15;
                break;
        }
        room = &g_flutterMapRooms[map->screen.room];
        map->screen.floor = room->floor;
        map->screen.floorCount = room->floorCount;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = !room->roomNameStyle ? 0x30 : 0x31;
        map->screen.scrollMinX = -96;
        map->screen.scrollMinY = -96;
        map->screen.scrollMaxX = 96;
        map->screen.scrollMaxY = 96;
        x = room->x;
        y = room->y;
        if (room->placer != 0xff) {
            g_flutterMapPlacers[room->placer](&x, &y);
        }
        map->screen.scrollX = x;
        map->screen.scrollY = y;
        map->screen.initialized++;
    } else {
        room = &g_flutterMapRooms[map->screen.room];
        x = room->x;
        y = room->y;
        if (room->placer != 0xff) {
            g_flutterMapPlacers[room->placer](&x, &y);
        }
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x88, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin.y = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    /* Map sprites are positioned with the GPU draw offset. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    ((MenuBackdropTile *)packet)->color = 0x60e0c0a0;
    ((MenuBackdropTile *)packet)->xy = 0xff80ff80;
    ((MenuBackdropTile *)packet)->wh = 0x1000100;
    *packet = PACKET_TAG(packet + 4, 3);
    packet += 4;
    packet = AddMapSpriteList(packet, g_flutterMapFloorSprites[map->screen.floor + room->roomNameStyle]);
    if (map->screen.floor == room->floor) {
        packet = DrawMapPlayerArrow(packet, (int16_t)x, (int16_t)y);
    }
    SetDrawArea((DR_AREA *)packet, screenArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = screenArea->x;
    origin.y = screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 3;
    g_nextPacket = packet;
}
