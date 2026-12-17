#include "ps1_libgpu.h"
#include "auto_nav_functions.h"
#include "calinca_minimap.h"
#include "gpu_primitives.h"
#include "world_map_marker_data.h"
#include "minimap_tiles.h"
#include "game_globals.h"
#include "gameplay_state.h"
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

/* 0x800EC034 */
void DrawMapCalinca(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    uint32_t *packet;
    MapScreenRoom *room;
    int roomIndex;
    int cellX;
    int cellZ;
    int x;
    int y;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    switch (g_gameplayState.location.bytes.stage) {
        case 0xd:
            roomIndex = 0;
            break;
        case 0xe:
            roomIndex = g_gameplayState.location.bytes.area + 1;
            break;
        case 8:
            roomIndex = g_gameplayState.location.bytes.area + 4;
            break;
        case 9:
            roomIndex = 6;
            break;
        case 0xa:
            switch (g_gameplayState.location.bytes.area) {
                case 0:
                    roomIndex = 7;
                    break;
                case 1:
                    roomIndex = 8;
                    break;
                case 2:
                    roomIndex = 9;
                    break;
                case 3:
                    roomIndex = 7;
                    break;
                default:
                    roomIndex = 9;
                    break;
            }
            break;
        case 0xb:
            roomIndex = g_gameplayState.location.bytes.area + 10;
            break;
        case 0xc:
            roomIndex = g_gameplayState.location.bytes.area + 12;
            break;
        default:
            roomIndex = g_gameplayState.location.bytes.area + 15;
            break;
    }
    room = &g_calincaMapRooms[roomIndex];
    cellX = ((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX;
    cellZ = ((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ;
    if (room->width != 0) {
        x = room->mapX;
        y = room->mapY;
    } else {
        x = room->mapX + cellX;
        y = room->mapY - cellZ;
    }
    if (map->screen.initialized == 0) {
        map->screen.floorCount = 1;
        map->screen.lastFloor = 0xff;
        map->screen.floor = 0;
        map->screen.scrollX = x;
        map->screen.scrollY = y;
        map->screen.scrollMinY = 0;
        map->screen.scrollMinX = 0;
        map->screen.scrollMaxY = 256;
        map->screen.scrollMaxX = 256;
        map->screen.initialized++;
    }
    map->screen.lastFloor = map->screen.floor;
    if (map->runtime.selectedMarker != 0) {
        map->screen.scrollX = map->runtime.selectedMarker[2];
        map->screen.scrollY = map->runtime.selectedMarker[3];
    }
    ClampMapScroll();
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
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    g_mapOriginX = 0;
    g_mapOriginY = 0;
    packet[1] = 0x64808080;
    packet[2] = g_mapOriginWord;
    packet[3] = 0x7fc00000;
    packet[4] = 0x1000100;
    packet[0] = PACKET_TAG(packet + 5, 4);
    packet += 5;
    packet = DrawMapIcon(packet, 31, 136, 4);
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
    origin[0] = screenArea->x;
    origin[1] = screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    packet[0] = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 3;
    g_nextPacket = packet;
}
