#include "ps1_libgpu.h"
#include "calinca_minimap.h"
#include "entity.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state_views.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "minimap_runtime_state.h"
#include "minimap_tiles.h"
#include "outdoor_minimap.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "render_functions.h"
#include "world_functions.h"
#include "world_map_marker_data.h"

/* 0x800F0D5C */
void DrawMinimapCalinca(void)
{
    int roomIndex;
    uint32_t *ot;
    ScreenRect *screenRect;
    ScreenRect rect;
    uint32_t *packet;
    uint16_t pos[2];
    int centerX;
    int centerZ;
    int tileX;
    int tileY;
    MapScreenRoom *room;
    TileSpritePacket *sprite;
    Minimap *minimap = &g_minimapRuntimeState;

    if (minimap->startup.bytes.state != 0) {
        if (g_gameplayState.location.halfword == 0x020e) {
            return;
        }
        if (g_gameplayState.location.bytes.stage == 0xd) {
            roomIndex = 0;
        } else {
            roomIndex = g_gameplayState.location.bytes.area + 1;
        }
        room = &g_calincaMapRooms[roomIndex];
        ot = &g_currentDrawBuffer->orderingTable[2];
        packet = g_nextPacket;
        screenRect = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
        rect.x = minimap->position.halves.x;
        rect.y = screenRect->y + 24;
        rect.w = rect.h = 72;
        SetDrawArea((DR_AREA *)packet, &rect);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        SetDrawMode((DR_MODE *)packet, 1, 1, 0x1b, 0);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        centerX = ((g_mapCellMinX + g_mapCellMaxX) >> 1) - 64;
        centerZ = ((g_mapCellMinZ + g_mapCellMaxZ) >> 1) - 64;
        g_mapOriginX = (g_player.position.components.x.parts.units >> 9) - centerX;
        g_mapOriginY = centerZ - (g_player.position.components.z.parts.units >> 9);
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
        MinimapScroll(9, -centerX, centerZ, -0x5c, 0x5c, -0x5c, 0x5c); /* frame interpolation */
        pos[0] = -g_mapOriginX + minimap->position.halves.x + 36;
        pos[1] = -g_mapOriginY + 60 + screenRect->y;
        SetDrawOffset((DR_OFFSET *)packet, pos);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        BeginMinimapPart(packet, 0); /* frame interpolation */
        g_mapOriginX = centerX - (room->mapX + (g_mapCellCountX >> 1));
        g_mapOriginY = centerZ - (room->mapY - (g_mapCellCountZ >> 1));
        tileY = 0;
        do {
            tileX = 0;
            g_minimapTileV = tileY << 6;
            g_mapSpriteY = g_mapOriginY + g_minimapTileV;
            do {
                sprite = (TileSpritePacket *)packet;
                g_minimapTileU = tileX++ << 6;
                g_mapSpriteX = g_mapOriginX + g_minimapTileU;
                sprite->color = 0x66a0a0a0;
                sprite->uv = *(uint16_t *)&g_minimapTileUv | 0x3fc00000;
                sprite->wh = 0x400040;
                sprite->xy = g_mapSpritePositionWord;
                *packet = PACKET_TAG(packet + 5, 4);
                packet += 5;
            } while (tileX < 4);
            tileY++;
        } while (tileY < 4);
        packet = DrawMapIcon(packet, g_mapOriginX + 31, g_mapOriginY + 136, 0xc);
        BeginMinimapPart(packet, 1); /* frame interpolation */
        packet = DrawMapPlayerArrow(packet, (g_player.position.components.x.parts.units >> 9) - centerX,
                                    centerZ - (g_player.position.components.z.parts.units >> 9));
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
