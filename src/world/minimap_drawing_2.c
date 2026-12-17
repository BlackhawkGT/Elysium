#include "frame_counter.h"
#include "ps1_libgpu.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_window.h"
#include "packet_tags.h"
#include "random.h"
#include "scalar_types.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "map_cell_grid.h"
#include "map_page_menu.h"
#include "map_rooms.h"
#include "map_window_drawing.h"
#include "saul_kada_island_map.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_struct.h"
#include "world_functions.h"
#include "world_map_marker_data.h"
#include "minimap_tiles.h"
#include "render_functions.h"
#include "manda_island_map.h"

/* 0x800EF854 */
uint32_t *AddMapSpriteList(uint32_t *packet, MapSpriteEntry *sprites)
{
    uint32_t *next;
    while (sprites->x != MAP_SPRITES_END) {
        /* Sprite positions are already in screen coordinates. */
        packet[1] = 0x64808080;
        packet[2] = (uint16_t)sprites->x | ((uint32_t)(uint16_t)sprites->y << 16);
        packet[3] = sprites->uv | 0x7fc00000;
        packet[4] = (sprites->size & 0xff) | ((sprites->size & 0xff00) << 8);
        next = packet + 5;
        *packet = PACKET_TAG(next, 4);
        packet = next;
        sprites++;
    }
    return packet;
}

/* 0x800F0BDC */
void DrawMinimapMandaIsland(void)
{
    uint32_t *ot;
    MapScreenRoom *room;
    ScreenRect *screenArea;
    ScreenRect mapArea;
    uint32_t *packet;
    uint16_t origin[2];
    Minimap *minimap = &g_minimapRuntimeState;
    int tileX, tileY;
    int x, y;
    TileSpritePacket *sprite;

    if (minimap->startup.bytes.state != 0) {
        switch (minimap->startup.bytes.initialized) {
            case 0:
                if (g_gameplayState.location.bytes.stage == 0x24) {
                    minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                } else {
                    minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 3;
                }
                minimap->startup.bytes.initialized++;
                break;
        }
        room = &g_mandaIslandMapRooms[minimap->flags.bytes.room];
        ot = &g_currentDrawBuffer->orderingTable[2];
        packet = g_nextPacket;
        screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
        mapArea.x = minimap->position.halves.x;
        mapArea.y = screenArea->y + 24;
        mapArea.w = mapArea.h = 72;
        SetDrawArea((DR_AREA *)packet, &mapArea);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        SetDrawMode((DR_MODE *)packet, 1, 1, 0x1c, 0);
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
        origin[0] = minimap->position.halves.x - x + 36;
        origin[1] = screenArea->y + y;
        /* Draws sixteen tiles positioned by the GPU draw offset. */
        SetDrawOffset((DR_OFFSET *)packet, origin);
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
                sprite->color = 0x66a0a0a0;
                sprite->uv = *(uint16_t *)&g_minimapTileUv | 0x7fc00000;
                sprite->wh = 0x400040;
                sprite->xy = g_mapSpritePositionWord;
                *packet = PACKET_TAG(packet + 5, 4);
                packet += 5;
            } while (tileX < 4);
            tileY++;
        } while (tileY < 4);
        if (minimap->flags.bytes.room == 0) {
            packet = DrawMapIcon(packet, 13, -9, 0xe);
        } else {
            packet = DrawMapIcon(packet, g_mapOriginX + 149, g_mapOriginY + 156, 0xe);
        }
        BeginMinimapPart(packet, 1); /* frame interpolation */
        packet = DrawMapPlayerArrow(packet, g_player.position.components.x.parts.units >> 9,
                                    -(g_player.position.components.z.parts.units >> 9));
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
}

/* 0x800F784C */
void DrawMinimapSaulKadaIsland(void)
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
        minimap->startup.bytes.initialized++;
    }
    room = &g_saulKadaMapRooms[g_gameplayState.location.bytes.area];
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    drawArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex];
    clipRect.x = minimap->position.halves.x;
    clipRect.y = drawArea->rectangle.y + 24;
    clipRect.w = clipRect.h = 72;
    SetDrawArea((DR_AREA *)packet, &clipRect);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1b, 0);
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
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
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
            sprite->color = 0x66a0a0a0;
            sprite->uv = *(uint16_t *)&g_minimapTileUv | 0x7fc00000;
            sprite->wh = 0x400040;
            sprite->xy = g_mapSpritePositionWord;
            *packet = PACKET_TAG(packet + 5, 4);
            packet += 5;
        } while (tileX < 4);
        tileY++;
    } while (tileY < 4);
    if (g_gameplayState.storyProgress < 13) {
        if (g_gameplayState.location.bytes.area == 0) {
            packet = DrawMapIcon(packet, 4, 5, 0xf);
        } else {
            packet = DrawMapIcon(packet, g_mapOriginX + 172, g_mapOriginY + 190, 0xf);
        }
    } else {
        packet = DrawMapIcon(packet, g_mapOriginX + 125, g_mapOriginY + 99, 0xe);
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

uint32_t *DrawMinimapBlips(void *unused, MinimapLayout *room, uint32_t *packet);

/* 0x800E90B4 */
void DrawMinimapStage59To5B(void)
{
    uint32_t *ot;
    uint32_t *packet;
    MinimapLayout *map;
    Minimap *minimap = &g_minimapRuntimeState;

    if (minimap->startup.bytes.state != 0) {
        if (minimap->startup.bytes.initialized == 0) {
            minimap->startup.bytes.initialized++;
            minimap->flags.bytes.room = g_gameplayState.location.bytes.stage - 0x59;
        }
        map = &g_stage59To5BMinimaps[minimap->flags.bytes.room];
        ot = &g_currentDrawBuffer->orderingTable[2];
        packet = g_nextPacket;
        SetDrawMode((DR_MODE *)packet, 1, 1, 0x1b, 0);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        g_mapOriginX = map->x + (uint16_t)minimap->position.halves.x;
        g_mapOriginY = map->y;
        packet[1] = 0x64808080;
        packet[2] = g_mapOriginWord;
        packet[3] = 0x3fc01010;
        packet[4] = GPU_WH(96, 96);
        *packet = PACKET_TAG(packet + 5, 4);
        packet += 5;
        packet = DrawMinimapBlips(minimap, map, packet);
        MinimapScroll(9, 0, 0, 0, 0, 0, 0); /* frame interpolation */
        BeginMinimapPart(packet, 1); /* frame interpolation */
        packet = DrawMapPlayerArrow(
            packet, (int16_t)((g_mapOriginX + map->ox) + (g_player.position.components.x.parts.units >> 9)),
            (int16_t)((g_mapOriginY + map->oz) - (g_player.position.components.z.parts.units >> 9)));
        EndMinimapPart(packet); /* frame interpolation */
        /* Link the 7-word arrow packet into the ordering table. */
        packet -= 7;
        *packet = *ot | 0x6000000;
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += 7;
        g_nextPacket = packet;
    }
}

/* 0x800E9298 */
uint32_t *DrawMinimapBlips(void *unused, MinimapLayout *room, uint32_t *packet)
{
    Model *model;
    uint32_t i;
    uint32_t color;
    EntityPosition *position;
    color = g_frameCounter & 0x1f;
    color = (color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8) | 0x60000000;
    i = 0;
    model = g_models;
    while (i < 64) {
        if ((model->flags & ENTITY_ACTIVE) != 0 && model->type == 0x62) {
            position = &model->position.coordinates;
            g_mapSpriteX = g_mapOriginX + room->ox + (position->x.parts.units >> 9) - 1;
            g_mapSpriteY = g_mapOriginY + room->oz - (position->z.parts.units >> 9) - 1;
            packet[1] = color;
            packet[3] = 0x20002;
            packet[2] = g_mapSpritePositionWord;
            *packet = PACKET_TAG(packet + 4, 3);
            packet += 4;
        }
        i++;
        model++;
    }
    return packet;
}
