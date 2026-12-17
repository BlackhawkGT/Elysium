#include "ps1_libgpu.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "sulphur_bottom_map.h"
#include "draw_env.h"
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
#include "mother_zone_map.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "world_functions.h"
#include "world_map_marker_data.h"

/* 0x800EA820 */
uint32_t *AddSulphurBottomMapSprites(uint32_t *packet, MapSpriteEntry *sprites, uint32_t color)
{
    uint32_t *next;

    /* The list already holds screen coordinates. */
    while (*(uint32_t *)&sprites->x != 0xffffffff) {
        PRIM_RGBC((SPRT *)packet) = color | 0x64000000;
        PRIM_XY((SPRT *)packet, 0) = *(uint32_t *)&sprites->x;
        PRIM_UV((SPRT *)packet) = sprites->uv | 0x7fc00000;
        PRIM_WH((SPRT *)packet) = (sprites->size & 0xff) | (sprites->size & 0xff00) << 8;
        next = packet + 5;
        ((SPRT *)packet)->tag = PACKET_TAG(next, 4);
        packet = next;
        sprites++;
    }
    return packet;
}

/* 0x800F23F4 */
void DrawMinimapMotherZone(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    Minimap *minimap = &g_minimapRuntimeState;
    uint16_t bits;
    uint32_t *ot;
    ScreenRect *screenArea;
    uint8_t *visited;
    MapScreenRoom *room;
    uint8_t *tiles;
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
    uint32_t *packet;

    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x43:
                minimap->flags.bytes.layoutNumber = 5;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                break;
            case 0x58:
                minimap->flags.bytes.layoutNumber = 5;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 5;
                break;
            case 0x44:
                minimap->flags.bytes.layoutNumber = 5;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 10;
                break;
            case 0x45:
                minimap->flags.bytes.layoutNumber = 6;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 15;
                break;
            default:
                minimap->flags.bytes.layoutNumber = 5;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 21;
                break;
        }
        minimap->position.halves.visitStart = g_motherZoneRoomCells[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_motherZoneMinimapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    switch (minimap->flags.bytes.room) {
        case 0:
            switch (cellIndex) {
                case 7:
                    for (col = 5; col <= 9; col++) {
                        visited[col >> 3] |= 1 << (col & 7);
                    }
                    break;
                case 12:
                    for (col = 10; col <= 14; col++) {
                        visited[col >> 3] |= 1 << (col & 7);
                    }
                    break;
                case 17:
                    for (col = 15; col <= 29; col++) {
                        visited[col >> 3] |= 1 << (col & 7);
                    }
                    break;
            }
            break;
        case 8:
        case 11:
        case 17:
            switch (cellIndex) {
                case 15:
                    visited[0] |= 2;
                    visited[1] |= 1;
                    visited[2] |= 0x40;
                    visited[3] |= 0x20;
                    break;
                case 16:
                    visited[0] |= 4;
                    visited[1] |= 2;
                    visited[2] |= 0x80;
                    visited[3] |= 0x40;
                    break;
                case 17:
                    visited[0] |= 8;
                    visited[1] |= 4;
                    visited[3] |= 0x81;
                    break;
                case 18:
                    visited[0] |= 0x10;
                    visited[1] |= 8;
                    visited[3] |= 2;
                    visited[4] |= 1;
                    break;
                case 19:
                    visited[0] |= 0x20;
                    visited[1] |= 0x10;
                    visited[3] |= 4;
                    visited[4] |= 2;
                    break;
            }
            break;
        case 22:
            switch (cellIndex) {
                case 9:
                    visited[1] |= 0xc;
                    break;
                case 15:
                    visited[2] |= 3;
                    break;
                case 19:
                    visited[0] |= 0x80;
                    visited[1] |= 0x20;
                    visited[3] |= 0x82;
                    break;
                case 20:
                    visited[1] |= 0x41;
                    visited[3] |= 4;
                    visited[4] |= 1;
                    break;
                case 21:
                    visited[2] |= 0xc0;
                    visited[3] |= 0x38;
                    visited[4] |= 0xe;
                    break;
            }
            break;
    }
    if (minimap->startup.bytes.state == 0) {
        return;
    }
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = minimap->position.halves.x;
    mapArea.y = screenArea->y + 24;
    mapArea.w = mapArea.h = 72;
    SetDrawArea((DR_AREA *)packet, &mapArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0xc, 0);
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
    bits = (bits - 0x431) << 3;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    w = room->width;
    h = room->height;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginX = minimap->flags.bytes.room == 2 ? roomX - w * 8 - 8 : roomX - w * 8;
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + bits + cellIndex);
            if (tile >= 0x70 && tile <= 0x72) {
                tile = 0xff;
            }
            if (tile != 0xff && ((visited[cellIndex >> 3] >> (cellIndex & 7)) & 1)) {
                g_mapSpriteX = g_mapOriginX + col * 16;
                g_mapSpriteY = g_mapOriginY - row * 16;
                g_mapSpriteTexture.components.u = (tile & 0xf) << 4;
                g_mapSpriteV = tile & 0xf0;
                packet[1] = 0x7e808080;
                packet[3] = g_mapSpriteTexture.word;
                packet[2] = g_mapSpritePositionWord;
                *packet = PACKET_TAG(packet + 4, 3);
                packet += 4;
            }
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
