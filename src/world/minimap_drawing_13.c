#include "ps1_libgpu.h"
#include "entity.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "menu_backdrop.h"
#include "menu_drawing_data.h"
#include "minimap_runtime_state.h"
#include "minimap_tiles.h"
#include "packet_tags.h"
#include "render_functions.h"
#include "sulphur_bottom_map.h"
#include "world_functions.h"

extern MapSpriteEntry g_sulphurBottomFloor0MapSprites[];
extern MapSpriteEntry g_sulphurBottomFloor1MapSprites[];
extern MapSpriteEntry g_sulphurBottomFloor2MapSprites[];

/* 0x800EB524 */
MapSpriteEntry *g_sulphurBottomMapFloorSprites[3] = {
    g_sulphurBottomFloor0MapSprites,
    g_sulphurBottomFloor1MapSprites,
    g_sulphurBottomFloor2MapSprites,
};

/* 0x800E9F60 */
void DrawMinimapSulphurBottom(void)
{
    ScreenRect *screenArea;
    uint32_t *ot;
    ScreenRect mapArea;
    uint16_t origin[2];
    uint32_t *packet;
    SulphurBottomRoomOffset *room;
    int playerX;
    int playerY;
    Minimap *minimap = &g_minimapRuntimeState;
    if (minimap->startup.bytes.state != 0) {
        switch (minimap->startup.bytes.initialized) {
            case 0:
                switch (g_gameplayState.location.bytes.stage) {
                    case 0x3d:
                        minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                        break;
                    case 0x3e:
                        minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 4;
                        break;
                    default:
                        minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 10;
                        break;
                }
                minimap->startup.bytes.initialized++;
                break;
        }
        room = &g_sulphurBottomMapRooms[minimap->flags.bytes.room];
        ot = &g_currentDrawBuffer->orderingTable[2];
        packet = g_nextPacket;
        screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
        mapArea.x = minimap->position.halves.x;
        mapArea.y = screenArea->y + 24;
        mapArea.w = mapArea.h = 72;
        SetDrawArea((DR_AREA *)packet, &mapArea);
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet += 3;
        SetDrawMode((DR_MODE *)packet, 1, 1, 0x9c, 0);
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet += 3;
        ((MenuBackdropTile *)packet)->color = 0x62808080;
        ((MenuBackdropTile *)packet)->xy = (minimap->position.halves.x & 0xffff) | 0x180000;
        ((MenuBackdropTile *)packet)->wh = 0x480048;
        ((MenuBackdropTile *)packet)->tag = PACKET_TAG(packet + 4, 3);
        packet += 4;
        playerX = (g_playerEntity.position.components.x.parts.units >> 5) + room->x;
        playerY = room->y - (g_playerEntity.position.components.z.parts.units >> 5);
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
        MinimapScroll(5, room->x, room->y, -0x5c, 0x5c, -0x5c, 0x5c); /* frame interpolation */
        origin[0] = -g_mapOriginX + minimap->position.halves.x + 36;
        origin[1] = -g_mapOriginY + 60 + screenArea->y;
        /* Map sprites and the arrow are relative to the GPU draw offset. */
        SetDrawOffset((DR_OFFSET *)packet, origin);
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet += 3;
        BeginMinimapPart(packet, 0); /* frame interpolation */
        packet = AddSulphurBottomMapSprites(
            packet, g_sulphurBottomMapFloorSprites[g_gameplayState.location.bytes.stage - 0x3d], 0x2a0a0a0);
        if (g_gameplayState.location.bytes.stage == 0x3f) {
            PRIM_RGBC((POLY_FT4 *)packet) = 0x2ea0a0a0;
            PRIM_XY((POLY_FT4 *)packet, 0) = 0xffedffec;
            PRIM_XY((POLY_FT4 *)packet, 1) = 0xffed001c;
            PRIM_XY((POLY_FT4 *)packet, 2) = 0x001dffec;
            PRIM_XY((POLY_FT4 *)packet, 3) = 0x001d001c;
            PRIM_UV((POLY_FT4 *)packet) = 0x7fc02020;
            *(uint32_t *)&((POLY_FT4 *)packet)->u1 = 0x009c2050;
            *(uint32_t *)&((POLY_FT4 *)packet)->u2 = 0x5020;
            *(uint32_t *)&((POLY_FT4 *)packet)->u3 = 0x5050;
            ((POLY_FT4 *)packet)->tag = PACKET_TAG(packet + 10, 9);
            packet += 10;
        }
        BeginMinimapPart(packet, 1); /* frame interpolation */
        packet = DrawMapPlayerArrow(packet, (int16_t)playerX, (int16_t)playerY);
        EndMinimapPart(packet); /* frame interpolation */
        SetDrawArea((DR_AREA *)packet, screenArea);
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet += 3;
        origin[0] = screenArea->x;
        origin[1] = screenArea->y;
        SetDrawOffset((DR_OFFSET *)packet, origin);
        packet[0] = *ot | 0x2000000;
        packet += 3;
        *ot = PACKET_ADDRESS(g_nextPacket);
        g_nextPacket = packet;
    }
}
