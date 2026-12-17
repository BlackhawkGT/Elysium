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
#include "manda_ruins_map.h"
#include "map_rooms.h"
#include "minimap_markers.h"
#include "minimap_runtime_state.h"
#include "minimap_tiles.h"
#include "minimap_cell_state.h"
#include "player_struct.h"
#include "gameplay_state_views.h"
#include "flag_names.h"
#include "packet_tags.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "world_functions.h"
#include "world_map_marker_data.h"

/* 0x80104D14 */
void DrawMinimapMandaRuins(void)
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
    uint8_t tile;
    int markerColor;
    uint32_t color;
    uint32_t *packet;

    if (g_gameplayState.location.halfword == 0x0612) {
        return;
    }
    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x12:
                minimap->flags.bytes.layoutNumber = 7;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                minimap->stage.textureV = 0;
                break;
            case 0x13:
                minimap->flags.bytes.layoutNumber = 11;
                minimap->stage.textureV = 0x60;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 6;
                break;
            default:
                minimap->flags.bytes.layoutNumber = 5;
                minimap->stage.textureV = 0xc0;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 17;
                break;
        }
        minimap->position.halves.visitStart = g_mandaRuinsRoomVisitStarts[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_mandaRuinsMapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    if (g_gameplayState.location.bytes.stage == 0x13) {
        if (g_gameplayState.location.bytes.area == 2 && cellIndex == 31) {
            visited[3] |= 0x40;
            visited[4] |= 1;
        } else if (g_gameplayState.location.bytes.area == 3 && cellIndex == 4) {
            visited[0] |= 0x80;
        } else if (g_gameplayState.location.bytes.area == 6 && cellIndex == 18) {
            visited[1] |= 0x20;
            visited[2] |= 0x80;
        } else if (g_gameplayState.location.bytes.area == 7 && cellIndex == 4) {
            visited[0] |= 0x20;
        } else if (g_gameplayState.location.bytes.area == 8 && cellIndex == 7) {
            visited[0] |= 0x40;
        } else if (g_gameplayState.location.bytes.area == 1 && cellIndex == 9) {
            visited[1] |= 0x20;
        }
    }
    if (minimap->startup.bytes.state == 0) {
        return;
    }
    unvisitedColor = IsGameFlagSet(FLAG_MANDA_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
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
    bits *= 8;
    switch (g_gameplayState.location.bytes.stage) {
        case 0x12:
            g_mapSpriteTexture.components.clut = 0x7dc0;
            break;
        case 0x13:
            g_mapSpriteTexture.components.clut = 0x7dc1;
            break;
        default:
            g_mapSpriteTexture.components.clut = 0x7dcd;
            break;
    }
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = GetMandaRuinsMinimapCellState(*(tiles + (uint16_t)bits + cellIndex));
            if (tile != 0xff) {
                color = ((visited[cellIndex >> 3] >> (cellIndex & 7)) & 1) ? COLOR_NEUTRAL : unvisitedColor;
                if (color != 0) {
                    g_mapSpriteX = g_mapOriginX + col * 16;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    tile = GetMandaRuinsMapTile(tile, minimap->flags.bytes.room);
                    g_mapSpriteTexture.components.u = (tile & 0xf) << 4;
                    g_mapSpriteV = minimap->stage.textureV + (tile & 0xf0);
                    packet[1] = color | 0x7e000000;
                    packet[2] = g_mapSpritePositionWord;
                    packet[3] = g_mapSpriteTexture.word;
                    *packet = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_MANDA_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = g_frameCounter & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        markers = g_mandaRuinsMapMarkers[minimap->flags.bytes.room];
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
