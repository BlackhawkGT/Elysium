#include "ps1_libgpu.h"
#include "draw_env.h"
#include "gpu_primitives.h"
#include "forbidden_island_map.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "minimap_runtime_state.h"
#include "minimap_tiles.h"
#include "outdoor_minimap.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "render_functions.h"

/* 0x800FAD00 */
void DrawMinimapForbiddenIsland(void)
{
    uint8_t roomIndex;
    uint32_t *ot;
    ScreenRect *screenRect;
    ScreenRect rect;
    uint16_t pos[2];
    uint32_t *packet;
    MapScreenRoom *room;
    TileSpritePacket *sprite;
    uint32_t *next;
    int tileX;
    int tileY;
    Minimap *minimap = &g_minimapRuntimeState;

    if (minimap->startup.bytes.state != 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x10:
                roomIndex = g_gameplayState.location.bytes.area;
                break;
            case 0x11:
                roomIndex = 2;
                break;
            default:
                roomIndex = 4;
                if (g_currentArea == 0) {
                    roomIndex = 3;
                }
                break;
        }
        packet = g_nextPacket;
        screenRect = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
        rect.x = minimap->position.halves.x;
        rect.y = screenRect->y + 24;
        rect.w = rect.h = 72;
        room = &g_forbiddenIslandMapRooms[roomIndex];
        ot = &g_currentDrawBuffer->orderingTable[2];
        SetDrawArea((DR_AREA *)packet, &rect);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        SetDrawMode((DR_MODE *)packet, 1, 1, 0x1C, 0);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        g_mapOriginX = g_player.position.components.x.parts.units >> 9;
        g_mapOriginY = -(g_player.position.components.z.parts.units >> 9);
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
        MinimapScroll(9, 0, 0, -0x5c, 0x5c, -0x5c, 0x5c); /* frame interpolation */
        pos[0] = -g_mapOriginX + minimap->position.halves.x + 36;
        pos[1] = -g_mapOriginY + 60 + screenRect->y;
        SetDrawOffset((DR_OFFSET *)packet, pos);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        BeginMinimapPart(packet, 0); /* frame interpolation */
        g_mapOriginX = -(room->mapX + (g_mapCellCountX >> 1));
        g_mapOriginY = (g_mapCellCountZ >> 1) - room->mapY;
        tileY = 0;
        do {
            tileX = 0;
            g_minimapTileV = tileY << 6;
            g_mapSpriteY = g_mapOriginY + g_minimapTileV;
            do {
                sprite = (TileSpritePacket *)packet;
                g_minimapTileU = tileX++ << 6;
                g_mapSpriteX = g_mapOriginX + g_minimapTileU;
                sprite->color = 0x66A0A0A0;
                sprite->uv = *(uint16_t *)&g_minimapTileUv | 0x7C480000;
                sprite->wh = 0x400040;
                sprite->xy = g_mapSpritePositionWord;
                *packet = PACKET_TAG(packet + 5, 4);
                packet += 5;
            } while (tileX < 4);
            tileY++;
        } while (tileY < 4);
        if (g_storyProgress < 2U) {
            PRIM_RGBC((TILE *)packet) = 0x6200FFFF;
            if (roomIndex == 0) {
                g_mapSpriteX = 3;
                g_mapSpriteY = 26;
            } else {
                g_mapSpriteX = g_mapOriginX + 89;
                g_mapSpriteY = g_mapOriginY + 219;
            }
            next = packet + 4;
            PRIM_WH((TILE *)packet) = 0x20002;
            PRIM_XY((TILE *)packet, 0) = g_mapSpritePositionWord;
            *packet = PACKET_TAG(next, 3);
            packet = next;
        } else if (roomIndex == 0) {
            packet = DrawMapIcon(packet, 5, 27, 0xE);
        } else {
            packet = DrawMapIcon(packet, g_mapOriginX + 91, g_mapOriginY + 220, 0xE);
        }
        BeginMinimapPart(packet, 1); /* frame interpolation */
        packet = DrawMapPlayerArrow(packet, g_player.position.components.x.parts.units >> 9,
                                    -(g_player.position.components.z.parts.units >> 9));
        EndMinimapPart(packet); /* frame interpolation */
        SetDrawArea((DR_AREA *)packet, screenRect);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        pos[0] = screenRect->x;
        pos[1] = screenRect->y;
        SetDrawOffset((DR_OFFSET *)packet, pos);
        *packet = *ot | 0x2000000;
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += 3;
        g_nextPacket = packet;
    }
}
