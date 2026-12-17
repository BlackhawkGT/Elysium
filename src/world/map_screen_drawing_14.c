#include "ps1_libgpu.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "saul_kada_island_map.h"
#include "world_functions.h"
#include "render_functions.h"

/* 0x800FB008 */
MapScreenRoom g_saulKadaMapRooms[21] = {
    /* 0 */ { 0, 0, 0, 0, 153, 203 },
    /* 1 */ { 0, 0, 0, 0, 98, 203 },
    /* 2 */ { 0, 0, 0, 0, 114, 154 },
    /* 3 */ { 0, 0, 0, 0, 114, 138 },
    /* 4 */ { 0, 0, 0, 0, 91, 107 },
    /* 5 */ { 0, 0, 0, 0, 90, 102 },
    /* 6 */ { 0, 0, 1, 0, 96, 100 },
    /* 7 */ { 0, 0, 1, 0, 94, 104 },
    /* 8 */ { 0, 0, 1, 0, 95, 97 },
    /* 9 */ { 0, 0, 0, 0, 121, 121 },
    /* 10 */ { 0, 0, 0, 0, 122, 118 },
    /* 11 */ { 0, 0, 1, 0, 129, 113 },
    /* 12 */ { 0, 0, 1, 0, 132, 113 },
    /* 13 */ { 0, 0, 1, 0, 142, 117 },
    /* 14 */ { 0, 0, 0, 0, 86, 83 },
    /* 15 */ { 0, 0, 0, 0, 84, 65 },
    /* 16 */ { 0, 0, 0, 0, 93, 69 },
    /* 17 */ { 0, 0, 0, 0, 107, 75 },
    /* 18 */ { 0, 0, 0, 0, 115, 92 },
    /* 19 */ { 0, 0, 0, 0, 116, 108 },
    /* 20 */ { 0, 0, 0, 0, 117, 120 },
};

/* 0x800F5E28 */
void DrawMapSaulKadaIsland(void)
{
    int x;
    int y;
    MapScreenRoom *room;
    ScreenRect *screenArea;
    uint32_t *ot;
    uint32_t *packet;
    MapPointWord *mapOrigin;
    ScreenRect mapArea;
    struct {
        uint16_t x, y;
    } origin;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;

    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x48:
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x29:
                map->screen.room = g_gameplayState.location.bytes.area + 2;
                break;
            case 0x2a:
                map->screen.room = g_gameplayState.location.bytes.area + 4;
                break;
            case 0x2b:
                map->screen.room = g_gameplayState.location.bytes.area + 9;
                break;
            case 0x2c:
                map->screen.room = 13;
                break;
            case 0x3b:
                map->screen.room = g_gameplayState.location.bytes.area + 14;
                break;
            case 0x3c:
                map->screen.room = g_gameplayState.location.bytes.area + 16;
                break;
            default:
                return;
        }
        map->screen.floorCount = 1;
        map->screen.lastFloor = 0xff;
        map->screen.scrollMaxY = 256;
        map->screen.scrollMaxX = 256;
        map->screen.floor = 0;
        map->screen.roomNameStyle = 0;
        map->screen.scrollMinY = 0;
        map->screen.scrollMinX = 0;
        room = &g_saulKadaMapRooms[map->screen.room];
        if (room->width != 0) {
            x = room->mapX;
            y = room->mapY;
        } else {
            x = room->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
            y = room->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
        }
        map->screen.scrollX = x;
        map->screen.scrollY = y;
        map->screen.initialized++;
    } else {
        room = &g_saulKadaMapRooms[map->screen.room];
        if (room->width != 0) {
            x = room->mapX;
            y = room->mapY;
        } else {
            x = room->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
            y = room->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
        }
    }
    if (map->runtime.selectedMarker != 0) {
        map->screen.scrollX = map->runtime.selectedMarker[2];
        map->screen.scrollY = map->runtime.selectedMarker[3];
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
    /* The GPU draw offset positions every marker. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    mapOrigin = &g_mapOrigin;
    mapOrigin->point.x = 0;
    PRIM_RGBC((SPRT *)packet) = 0x64808080;
    PRIM_UV((SPRT *)packet) = 0x7fc00000;
    g_mapOriginY = 0;
    PRIM_WH((SPRT *)packet) = 0x1000100;
    PRIM_XY((SPRT *)packet, 0) = mapOrigin->word;
    *packet = PACKET_TAG(packet + 5, 4);
    packet += 5;
    if (g_gameplayState.storyProgress < 13) {
        packet = DrawMapIcon(packet, 172, 190, 7);
    } else {
        packet = DrawMapIcon(packet, 125, 99, 6);
    }
    packet = DrawMapPlayerArrow(packet, (int16_t)x, (int16_t)y);
    if (GetAutoNavState() == 1 && map->runtime.autoNavMarker != 0) {
        packet = DrawAutoNavMarker(packet, map->runtime.autoNavMarker[2], map->runtime.autoNavMarker[3], 1);
    }
    if (map->runtime.selectedMarker != 0) {
        packet = DrawAutoNavMarker(packet, map->runtime.selectedMarker[2], map->runtime.selectedMarker[3], 0);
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
