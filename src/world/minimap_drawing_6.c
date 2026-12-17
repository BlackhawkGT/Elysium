#include "ps1_libgpu.h"
#include "outdoor_minimap.h"
#include "game_globals.h"
#include "minimap_tiles.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "world_functions.h"
#include "render_functions.h"

/* 0x800F1674 */
void DrawMinimapOutdoor(void)
{
    int playerZ;
    ScreenRect *screenArea;
    uint32_t *ot;
    int playerX;
    ScreenRect clipRect;
    uint16_t origin[2];
    uint32_t *packet;
    int roomIndex;
    int centerX;
    int centerZ;
    MapScreenRoom *room;
    int row;
    int col;
    Minimap *map = &g_minimapRuntimeState;
    TileSpritePacket *sprite;
    uint32_t clut;

    if (map->startup.bytes.state == 0) {
        return;
    }
    if (map->startup.bytes.initialized == 0) {
        map->stage.areaEntranceMarkerShown = 0;
        switch (g_gameplayState.location.bytes.stage) {
            case 8:
                map->flags.bytes.room = 0;
                break;
            case 9:
                map->flags.bytes.room = 1;
                break;
            case 0xb:
                map->flags.bytes.room = 2;
                break;
            case 0x30:
                map->flags.bytes.room = g_gameplayState.location.bytes.area + 3;
                map->stage.areaEntranceMarkerShown = 1;
                break;
            case 0x31:
                map->flags.bytes.room = g_gameplayState.location.bytes.area + 6;
                map->stage.areaEntranceMarkerShown = 1;
                break;
            case 0x20:
                map->flags.bytes.room = 8;
                break;
            case 0x29:
                map->flags.bytes.room = g_gameplayState.location.bytes.area + 9;
                map->stage.areaEntranceMarkerShown = 2;
                break;
            case 0x2a:
                map->flags.bytes.room = g_gameplayState.location.bytes.area + 11;
                map->stage.areaEntranceMarkerShown = 2;
                break;
            case 0x2b:
                map->flags.bytes.room = g_gameplayState.location.bytes.area + 13;
                map->stage.areaEntranceMarkerShown = 2;
                break;
            case 0x3b:
                map->flags.bytes.room = g_gameplayState.location.bytes.area + 15;
                map->stage.areaEntranceMarkerShown = 2;
                break;
            case 0x3c:
                map->flags.bytes.room = g_gameplayState.location.bytes.area + 17;
                map->stage.areaEntranceMarkerShown = 2;
                break;
            default:
                return;
        }
        if (map->stage.areaEntranceMarkerShown == 2 && g_gameplayState.storyProgress >= 13) {
            map->stage.areaEntranceMarkerShown = 0;
        }
        map->startup.bytes.initialized++;
    }
    roomIndex = map->flags.bytes.room;
    room = &g_outdoorMinimapRooms[roomIndex];
    g_polygonTexture = g_outdoorMinimapCluts[roomIndex];
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    clipRect.x = (uint16_t)map->position.halves.x;
    clipRect.y = screenArea->y + 24;
    clipRect.w = clipRect.h = 72;
    SetDrawArea((DR_AREA *)packet, &clipRect);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, g_polygonTpage, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    centerX = (((g_mapCellMinX + g_mapCellMaxX) >> 1) - 64) * 8;
    centerZ = (((g_mapCellMinZ + g_mapCellMaxZ) >> 1) - 64) * 8;
    playerX = g_player.position.components.x.parts.units >> 6;
    playerZ = g_player.position.components.z.parts.units >> 6;
    g_mapOriginX = playerX - centerX;
    g_mapOriginY = centerZ - playerZ;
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
    MinimapScroll(6, -centerX, centerZ, -0x5c, 0x5c, -0x5c, 0x5c); /* frame interpolation */
    origin[0] = -g_mapOriginX + (uint16_t)map->position.halves.x + 36;
    origin[1] = -g_mapOriginY + 60 + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    BeginMinimapPart(packet, 0); /* frame interpolation */
    g_mapOriginX = centerX - (room->mapX + (g_mapCellCountX >> 1));
    g_mapOriginY = centerZ - (room->mapY - (g_mapCellCountZ >> 1));
    /* Draws sixteen 64-pixel tiles. */
    for (row = 0; row < 4; row++) {
        g_minimapTileV = row << 6;
        g_mapSpriteY = g_mapOriginY + g_minimapTileV;
        for (col = 0; col < 4;) {
            sprite = (TileSpritePacket *)packet;
            g_minimapTileU = col++ << 6;
            g_mapSpriteX = g_mapOriginX + g_minimapTileU;
            sprite->color = 0x66a0a0a0;
            clut = g_polygonClut;
            sprite->wh = GPU_WH(64, 64);
            sprite->uv = (clut << 16) | g_minimapTileUv.pair;
            sprite->xy = g_mapSpritePositionWord;
            *packet = PACKET_TAG(packet + 5, 4);
            packet += 5;
        }
    }
    if (map->flags.bytes.room == 0) {
        packet = DrawMapIcon(packet, -29 - centerX, centerZ - 6, 8);
    } else if (map->flags.bytes.room == 0x14 && g_gameplayState.storyProgress >= 13) {
        packet = DrawMapIcon(packet, 9 - centerX, centerZ + 2, 10);
    }
    if (map->stage.areaEntranceMarkerShown != 0) {
        packet = DrawEntranceMarker(packet, (map->entrance.halves.x >> 6) - centerX,
                                    centerZ - (map->entrance.halves.z >> 6));
    }
    BeginMinimapPart(packet, 1); /* frame interpolation */
    packet = DrawMapPlayerArrow(packet, playerX - centerX, centerZ - playerZ);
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
