#include "ps1_libgpu.h"
#include "game_globals.h"
#include "minimap_cell_state.h"
#include "calbania_minimap.h"
#include "render_functions.h"

/* 0x80105714 */
uint8_t GetMandaRuinsMinimapCellState(uint8_t tile)
{
    switch (g_currentStage & 0xff) {
        case 0x12:
            switch (tile) {
                case 0x21:
                case 0x2c:
                case 0x34:
                case 0x3c:
                case 0x3e:
                case 0x3f:
                case 0x43:
                case 0x44:
                case 0x45:
                case 0x47:
                    return 0xff;
            }
            break;
        case 0x13:
            switch (tile) {
                case 0x16:
                case 0x2e:
                case 0x43:
                case 0x45:
                case 0x49:
                case 0x4a:
                    return 0xff;
            }
            break;
        default:
            switch (tile) {
                case 3:
                case 0xe:
                case 0x2e:
                case 0x2f:
                case 0x30:
                case 0x31:
                case 0x3e:
                case 0x3f:
                    return 0xff;
            }
            break;
    }
    return tile;
}

/* 0x800FFC68 */
void DrawMinimapCalbaniaIsland(void)
{
    DrawArea *drawArea;
    uint32_t *ot;
    ScreenRect clipRect;
    struct {
        uint16_t x, y;
    } origin;
    MapScreenRoom *room;
    uint32_t *packet;
    Minimap *minimap = &g_minimapRuntimeState;
    int tileX, tileY;
    int x, y;
    TileSpritePacket *sprite;

    if (minimap->startup.bytes.state == 0) {
        return;
    }
    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x1f:
                minimap->flags.bytes.room = 0;
                break;
            case 0x21:
                minimap->flags.bytes.room = 1;
                break;
            case 0x22:
                minimap->flags.bytes.room = 2;
                break;
            case 0x23:
                minimap->flags.bytes.room = 3;
                break;
            default:
                return;
        }
        minimap->startup.bytes.initialized++;
    }
    room = &g_calbaniaIslandMapRooms[minimap->flags.bytes.room];
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    drawArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex];
    clipRect.x = minimap->position.halves.x;
    clipRect.y = drawArea->rectangle.y + 24;
    clipRect.w = clipRect.h = 72;
    SetDrawArea((DR_AREA *)packet, &clipRect);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, g_calbaniaIslandMinimapPages[minimap->flags.bytes.room], 0);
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
    x = (uint16_t)g_mapOriginX;
    y = -(uint16_t)g_mapOriginY + 60;
    origin.x = minimap->position.halves.x - x + 36;
    origin.y = drawArea->rectangle.y + y;
    /* Draws sixteen tiles positioned by the GPU draw offset. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    BeginMinimapPart(packet, 0); /* frame interpolation */
    g_mapOriginX = -(room->mapX + (uint8_t)(g_mapCellCountX >> 1));
    g_mapOriginY = (uint8_t)(g_mapCellCountZ >> 1) - room->mapY;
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
    if (g_gameplayState.storyProgress < 17) {
        if (minimap->flags.bytes.room == 3) {
            packet = DrawMapIcon(packet, 1, -8, 0xe);
        } else {
            packet = DrawMapIcon(packet, g_mapOriginX + 179, g_mapOriginY + 183, 0xe);
        }
    } else {
        if (minimap->flags.bytes.room == 0) {
            packet = DrawMapIcon(packet, 1, 6, 0xe);
        } else {
            packet = DrawMapIcon(packet, g_mapOriginX + 132, g_mapOriginY + 75, 0xe);
        }
    }
    BeginMinimapPart(packet, 1); /* frame interpolation */
    packet = DrawMapPlayerArrow(packet, g_player.position.components.x.parts.units >> 9,
                                -(g_player.position.components.z.parts.units >> 9));
    EndMinimapPart(packet); /* frame interpolation */
    SetDrawArea((DR_AREA *)packet, &drawArea->rectangle);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = drawArea->rectangle.x;
    origin.y = drawArea->rectangle.y;
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 3;
    g_nextPacket = packet;
}
