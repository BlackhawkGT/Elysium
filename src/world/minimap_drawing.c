#include "abandoned_mine_map.h"
#include "calbania_minimap.h"
#include "calinca_minimap.h"
#include "calinca_ruins_map.h"
#include "callbacks_entity.h"
#include "colors.h"
#include "common_map.h"
#include "defense_area_map.h"
#include "draw_env.h"
#include "elysium_map.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "forbidden_island_map.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gameplay_state_views.h"
#include "gpu_primitives.h"
#include "kito_caverns_map.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "manda_island_map.h"
#include "manda_ruins_map.h"
#include "map_cell_grid.h"
#include "map_render_state.h"
#include "map_rooms.h"
#include "map_window_drawing.h"
#include "menu_backdrop.h"
#include "menu_drawing_data.h"
#include "message_window.h"
#include "minimap_cell_state.h"
#include "minimap_markers.h"
#include "minimap_runtime_state.h"
#include "minimap_tiles.h"
#include "mother_zone_map.h"
#include "nino_island_minimap.h"
#include "nino_ruins_map.h"
#include "outdoor_minimap.h"
#include "packet_tags.h"
#include "player.h"
#include "player_struct.h"
#include "pokte_caverns_map.h"
#include "random.h"
#include "render_functions.h"
#include "saul_kada_island_map.h"
#include "saul_kada_ruins_map.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "ps1_libgpu.h"
#include "world_functions.h"
#include "world_map_marker_data.h"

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

/* 0x800FBF9C */
void DrawMinimapKitoCaverns(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    Minimap *minimap = &g_minimapRuntimeState;
    uint32_t *ot;
    ScreenRect *screenArea;
    MapScreenRoom *room;
    uint8_t *visited;
    uint8_t *tiles;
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
    int tile;
    uint32_t *packet;

    if (minimap->startup.bytes.initialized == 0) {
        minimap->position.halves.visitStart = g_kitoCavernsRoomCells[g_gameplayState.location.bytes.area];
        minimap->startup.bytes.initialized++;
    }
    room = &g_kitoCavernsMapRooms[g_gameplayState.location.bytes.area];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    if (minimap->startup.bytes.state == 0) {
        return;
    }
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
    bits = (bits - 0x274) * 8;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + 14]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if (tile >= 0x5c && tile <= 0x5f) {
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

/* 0x800FE5D4 */
void DrawMinimapPokteCaverns(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    Minimap *minimap = &g_minimapRuntimeState;
    uint32_t *ot;
    ScreenRect *screenArea;
    MapScreenRoom *room;
    uint8_t *visited;
    uint8_t *tiles;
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
    int tile;
    uint32_t *packet;

    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x4e:
                minimap->flags.bytes.layoutNumber = 10;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                break;
            case 0x51:
                minimap->flags.bytes.layoutNumber = 3;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 10;
                break;
            default:
                return;
        }
        minimap->position.halves.visitStart = g_pokteCavernsRoomVisitStarts[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_pokteCavernsMapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    if (minimap->startup.bytes.state == 0) {
        return;
    }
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
    bits = (bits - 0x238) * 8;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if (tile >= 0x5c && tile <= 0x5f) {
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

void DrawMinimapPokteCaverns_PokteCavernsB(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    Minimap *minimap = &g_minimapRuntimeState;
    uint32_t *ot;
    ScreenRect *screenArea;
    MapScreenRoom *room;
    uint8_t *visited;
    uint8_t *tiles;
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
    int tile;
    uint32_t *packet;

    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x4e:
                minimap->flags.bytes.layoutNumber = 10;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                break;
            case 0x51:
                minimap->flags.bytes.layoutNumber = 3;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 10;
                break;
            default:
                return;
        }
        minimap->position.halves.visitStart = g_pokteCavernsRoomVisitStarts[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_pokteCavernsBPokteCavernsMapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    if (minimap->startup.bytes.state == 0) {
        return;
    }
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
    bits = (bits - 0x238) * 8;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if (tile >= 0x5c && tile <= 0x5f) {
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

/* 0x800FFA54 */
void DrawMinimapCalincaRuins(void)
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

    if (g_gameplayState.location.halfword == 0x092d) {
        return;
    }
    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x2d:
                minimap->flags.bytes.layoutNumber = 10;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                break;
            case 0x2e:
                minimap->flags.bytes.layoutNumber = 12;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 9;
                break;
            default:
                minimap->flags.bytes.layoutNumber = 9;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 21;
                break;
        }
        minimap->position.halves.visitStart = g_calincaRuinsRoomVisitStarts[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_calincaRuinsMapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    if (minimap->startup.bytes.state == 0) {
        return;
    }
    unvisitedColor = IsGameFlagSet(FLAG_CALINCA_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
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
    bits = (bits - 0x12b) * 8;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if (tile >= 0xa8 && tile <= 0xaf) {
                tile = 0xff;
            }
            if (tile != 0xff) {
                color = ((visited[cellIndex >> 3] >> (cellIndex & 7)) & 1) ? COLOR_NEUTRAL : unvisitedColor;
                if (color != 0) {
                    g_mapSpriteX = g_mapOriginX + col * 16;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    g_mapSpriteTexture.components.u = (tile & 0xf) << 4;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = color | 0x7e000000;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    *packet = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_CALINCA_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = g_frameCounter & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        markers = g_calincaRuinsMapMarkers[minimap->flags.bytes.room];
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

/* 0x800F49D4 */
void DrawMinimapSaulKadaRuins(void)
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

    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x26:
                minimap->flags.bytes.layoutNumber = 7;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                break;
            case 0x27:
                minimap->flags.bytes.layoutNumber = 9;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 7;
                break;
            case 0x28:
                minimap->flags.bytes.layoutNumber = 6;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 16;
                break;
            case 0x33:
                minimap->flags.bytes.layoutNumber = 1;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 22;
                break;
            default:
                minimap->flags.bytes.layoutNumber = 6;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 23;
                break;
        }
        minimap->position.halves.visitStart = g_saulKadaRuinsRoomVisitStarts[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_saulKadaRuinsMapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    switch (minimap->flags.bytes.room) {
        case 15:
            if (cellIndex == 44) {
                visited[6] |= 8;
            }
            break;
        case 19:
            if (cellIndex == 12) {
                visited[0] |= 0x10;
            } else if (cellIndex == 68) {
                visited[9] |= 0x10;
            }
            break;
        case 21:
            if (cellIndex == 13) {
                visited[1] |= 0x10;
            }
            break;
    }
    if (minimap->startup.bytes.state == 0) {
        return;
    }
    unvisitedColor = IsGameFlagSet(FLAG_SAUL_KADA_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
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
    bits = (bits - 0x68) * 8;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if (tile >= 0x8d && tile <= 0x9c) {
                tile = 0xff;
            }
            if (tile != 0xff) {
                color = ((visited[cellIndex >> 3] >> (cellIndex & 7)) & 1) ? COLOR_NEUTRAL : unvisitedColor;
                if (color != 0) {
                    g_mapSpriteX = g_mapOriginX + col * 16;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    g_mapSpriteTexture.components.u = (tile & 0xf) << 4;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = color | 0x7e000000;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    *packet = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = g_frameCounter & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        markers = g_saulKadaRuinsMapMarkers[minimap->flags.bytes.room];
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

/* 0x800FC750 */
void DrawMinimapAbandonedMine(void)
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
    uint32_t color;
    uint32_t *packet;

    if (minimap->startup.bytes.initialized == 0) {
        minimap->flags.bytes.layoutNumber = 13;
        minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
        minimap->position.halves.visitStart = g_abandonedMineRoomVisitStarts[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_abandonedMineMapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    if (g_gameplayState.location.bytes.area == 0 && cellIndex == 47) {
        visited[5] |= 0x70;
    }
    if (minimap->startup.bytes.state == 0) {
        return;
    }
    unvisitedColor = g_gameplayState.location.bytes.area < 5 ? 0x303030 : 0;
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
    bits = (bits - 0x1bc) * 8;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if (tile >= 0x5c && tile <= 0x5f) {
                tile = 0xff;
            }
            if (tile != 0xff) {
                color = ((visited[cellIndex >> 3] >> (cellIndex & 7)) & 1) ? COLOR_NEUTRAL : unvisitedColor;
                if (color != 0) {
                    g_mapSpriteX = g_mapOriginX + col * 16;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    g_mapSpriteTexture.components.u = (tile & 0xf) << 4;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = color | 0x7e000000;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    *packet = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                }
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

extern MapSpriteEntry g_ninoIslandRoom0MapSprites[13];

extern MapSpriteEntry g_ninoIslandRoom1MapSprites[9];

extern MapSpriteEntry g_ninoIslandRoom3And4MapSprites[17];

extern MapSpriteEntry g_ninoIslandRoom5MapSprites[2];

extern MapSpriteEntry g_ninoIslandRoom6MapSprites[5];

extern MapSpriteEntry g_ninoIslandRoom7To14MapSprites[5];

/* 0x80105824 */
MapSpriteEntry g_ninoIslandMinimapRoom2Sprites[3] = {
    { -48, -80, 0x4080, 32 },
    { 16, -80, 0x40C0, 32 },
    { MAP_SPRITES_END },
};

/* 0x8010590C */
MapSpriteEntry *g_ninoIslandMapSprites[15] = {
    g_ninoIslandRoom0MapSprites,     g_ninoIslandRoom1MapSprites,     g_ninoIslandRoom2MapSprites,
    g_ninoIslandRoom3And4MapSprites, g_ninoIslandRoom3And4MapSprites, g_ninoIslandRoom5MapSprites,
    g_ninoIslandRoom6MapSprites,     g_ninoIslandRoom7To14MapSprites, g_ninoIslandRoom7To14MapSprites,
    g_ninoIslandRoom7To14MapSprites, g_ninoIslandRoom7To14MapSprites, g_ninoIslandRoom7To14MapSprites,
    g_ninoIslandRoom7To14MapSprites, g_ninoIslandRoom7To14MapSprites, g_ninoIslandRoom7To14MapSprites,
};

/* 0x801059FC */
uint16_t g_ninoIslandMinimapCluts[8][2] = {
    { 0x7FC0, 0 }, { 0x7FC1, 0 }, { 0x7FC2, 0 }, { 0x7FC3, 0 },
    { 0x7FC3, 0 }, { 0x7FC4, 0 }, { 0x7FC5, 0 }, { 0x7FC6, 0 },
};

/* 0x800FB4C4 */
void DrawMinimapNinoIsland(void)
{
    ScreenRect *screenRect;
    uint32_t *ot;
    ScreenRect rect;
    uint16_t pos[2];
    uint32_t *packet;
    MapSpriteEntry *sprites;
    int playerMapY;
    int playerMapX;
    NinoIslandMinimapData *map = &g_ninoIslandMinimapState;

    if (map->map.show != 0) {
        switch (map->map.initialized) {
            case 0:
                switch (g_gameplayState.location.bytes.stage) {
                    case 0x15:
                        map->map.room = 0;
                        break;
                    case 0x16:
                        map->map.room = 1;
                        break;
                    case 0x17:
                        if (g_gameplayState.location.bytes.area >= 1) {
                            return;
                        }
                        map->map.room = 2;
                        break;
                    case 0x18:
                        if (g_gameplayState.location.bytes.area >= 3) {
                            return;
                        }
                        map->map.room = g_gameplayState.location.bytes.area + 3;
                        break;
                    case 0x19:
                        if (g_gameplayState.location.bytes.area >= 2) {
                            return;
                        }
                        map->map.room = g_gameplayState.location.bytes.area + 6;
                        break;
                    default:
                        return;
                }
                map->map.initialized++;
                break;
        }
        g_mapSpriteTexture.components.clut = g_ninoIslandMinimapCluts[map->map.room][0];
        if (map->map.room == 2) {
            SetNinoIslandMapTiles();
        }
        ot = &g_currentDrawBuffer->orderingTable[2];
        packet = g_nextPacket;
        screenRect = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
        rect.x = map->map.x;
        rect.y = screenRect->y + 24;
        rect.w = rect.h = 72;
        SetDrawArea((DR_AREA *)packet, &rect);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        SetDrawMode((DR_MODE *)packet, 1, 1, 0x1e, 0);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        ((MenuBackdropTile *)packet)->color = 0x62808080;
        ((MenuBackdropTile *)packet)->xy = map->map.x | 0x180000;
        ((MenuBackdropTile *)packet)->wh = GPU_WH(72, 72);
        *packet = PACKET_TAG(packet + 4, 3);
        packet += 4;
        playerMapX = g_player.position.components.x.parts.units >> 6;
        playerMapY = -(g_player.position.components.z.parts.units >> 6);
        g_mapOriginX = playerMapX;
        g_mapOriginY = playerMapY;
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
        MinimapScroll(6, 0, 0, -0x5c, 0x5c, -0x5c, 0x5c); /* frame interpolation */
        pos[0] = -g_mapOriginX + map->map.x + 36;
        pos[1] = -g_mapOriginY + 60 + screenRect->y;
        /* The GPU draw offset positions every sprite and marker. */
        SetDrawOffset((DR_OFFSET *)packet, pos);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        BeginMinimapPart(packet, 0); /* frame interpolation */
        sprites = g_ninoIslandMapSprites[map->map.room];
        g_mapOriginWord = 0;
        packet = AddNinoIslandMapSprites(packet, sprites, 0x66a0a0a0);
        if (map->map.room == 2) {
            packet = AddNinoIslandMapSprites(packet, g_ninoIslandMinimapRoom2Sprites, 0x66a0a0a0);
        }
        if (map->map.room == 2) {
            if (g_gameplayState.storyProgress >= 7) {
                packet = DrawMapIcon(packet, -19, 18, 0xa);
            } else {
                packet = DrawMapIcon(packet, -60, 40, 0xa);
            }
        }
        BeginMinimapPart(packet, 1); /* frame interpolation */
        packet = DrawMapPlayerArrow(packet, playerMapX, playerMapY);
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

/* 0x800F881C */
void DrawMinimapNinoRuins(void)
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
    int tile;
    int markerColor;
    uint32_t color;
    uint32_t *packet;

    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x35:
                minimap->flags.bytes.layoutNumber = 6;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                break;
            case 0x36:
                minimap->flags.bytes.layoutNumber = 14;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 6;
                break;
            case 0x37:
                minimap->flags.bytes.layoutNumber = 16;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 20;
                break;
            default:
                minimap->flags.bytes.layoutNumber = 13;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 36;
                break;
        }
        minimap->position.halves.visitStart = g_ninoRuinsRoomCells[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_ninoRuinsMapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    if (minimap->startup.bytes.state == 0) {
        return;
    }
    unvisitedColor = IsGameFlagSet(FLAG_NINO_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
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
    bits = (bits - 0x2f1) * 8;
    g_mapSpriteTexture.components.clut = 0x7dc8;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if (tile >= 0x70 && tile <= 0x77) {
                tile = 0xff;
            }
            if (tile != 0xff) {
                color = ((visited[cellIndex >> 3] >> (cellIndex & 7)) & 1) ? COLOR_NEUTRAL : unvisitedColor;
                if (color != 0) {
                    g_mapSpriteX = g_mapOriginX + col * 16;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    g_mapSpriteTexture.components.u = (tile & 0xf) << 4;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = color | 0x7e000000;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    *packet = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = (g_ticksPerFrame == 3 ? g_frameCounter * 2 : g_frameCounter) & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        markers = g_ninoRuinsMapMarkers[minimap->flags.bytes.room];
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

void DrawMinimapNinoRuins_NinoRuinsB(void)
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
    int tile;
    int markerColor;
    uint32_t color;
    uint32_t *packet;

    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x35:
                minimap->flags.bytes.layoutNumber = 6;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
                break;
            case 0x36:
                minimap->flags.bytes.layoutNumber = 14;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 6;
                break;
            case 0x37:
                minimap->flags.bytes.layoutNumber = 16;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 20;
                break;
            default:
                minimap->flags.bytes.layoutNumber = 13;
                minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 36;
                break;
        }
        minimap->position.halves.visitStart = g_ninoRuinsRoomCells[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_ninoRuinsMapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    if (minimap->startup.bytes.state == 0) {
        return;
    }
    unvisitedColor = IsGameFlagSet(FLAG_NINO_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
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
    bits = (bits - 0x2f1) * 8;
    g_mapSpriteTexture.components.clut = 0x7dc8;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if (tile >= 0x70 && tile <= 0x77) {
                tile = 0xff;
            }
            if (tile != 0xff) {
                color = ((visited[cellIndex >> 3] >> (cellIndex & 7)) & 1) ? COLOR_NEUTRAL : unvisitedColor;
                if (color != 0) {
                    g_mapSpriteX = g_mapOriginX + col * 16;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    g_mapSpriteTexture.components.u = (tile & 0xf) << 4;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = color | 0x7e000000;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    *packet = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = (g_ticksPerFrame == 3 ? g_frameCounter * 2 : g_frameCounter) & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        markers = g_ninoRuinsBNinoRuinsMapMarkers[minimap->flags.bytes.room];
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

/* 0x800EE54C */
void DrawMinimapGuildAndTutorialRuins(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    Minimap *minimap = &g_minimapRuntimeState;
    ScreenRect *screenArea;
    uint32_t *ot;
    uint8_t *visited;
    MapScreenRoom *room;
    uint8_t *tiles;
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
    int tile;
    int unvisitedColor;
    int color;
    uint32_t *packet;

    if (minimap->startup.bytes.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x4d:
                minimap->stage.mapGroup = 1;
                minimap->flags.bytes.layoutNumber = 9;
                break;
            case 0x50:
                minimap->stage.mapGroup = 2;
                minimap->flags.bytes.layoutNumber = 11;
                break;
            case 0x4a:
            case 0x55:
                minimap->stage.mapGroup = 0;
                minimap->flags.bytes.layoutNumber = 7;
                break;
            default:
                return;
        }
        minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
        minimap->position.halves.visitStart = g_commonMapRoomCells[minimap->stage.mapGroup][minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_commonMapRooms[minimap->stage.mapGroup][minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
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
    bits = (bits - g_commonMapFirstCells[minimap->stage.mapGroup]) * 8;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    unvisitedColor = minimap->stage.mapGroup != 2 ? 0x303030 : 0;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if ((tile >= 0x5c && tile <= 0x5f) || tile == 0x81) {
                tile = 0xff;
            }
            if (tile != 0xff) {
                color = ((visited[cellIndex >> 3] >> (cellIndex & 7)) & 1) ? COLOR_NEUTRAL : unvisitedColor;
                if (color != 0) {
                    g_mapSpriteX = g_mapOriginX + col * 16;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    g_mapSpriteTexture.components.u = (tile & 0xf) << 4;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = color | 0x7e000000;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    *packet = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                }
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

/* 0x800F71F0 */
void DrawMinimapElysium(void)
{
    Minimap *minimap = &g_minimapRuntimeState;
    if (minimap->startup.bytes.state != 0) {
        if (minimap->startup.bytes.initialized == 0) {
            minimap->flags.bytes.room = g_currentArea;
            minimap->startup.bytes.initialized++;
        }
        if (minimap->flags.bytes.room != 1) {
            DrawElysiumMinimapByCell(minimap);
        } else {
            DrawElysiumMinimapByPosition(minimap);
        }
    }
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

/* 0x800FE278 */
void DrawMinimapDefenseArea(void)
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

    if (minimap->startup.bytes.initialized == 0) {
        if (g_gameplayState.location.bytes.stage == 0x41) {
            minimap->flags.bytes.layoutNumber = 15;
            minimap->flags.bytes.room = g_gameplayState.location.bytes.area;
        } else {
            minimap->flags.bytes.layoutNumber = 16;
            minimap->flags.bytes.room = g_gameplayState.location.bytes.area + 15;
        }
        minimap->position.halves.visitStart = g_defenseAreaRoomCells[minimap->flags.bytes.room];
        minimap->startup.bytes.initialized++;
    }
    room = &g_defenseAreaMapRooms[minimap->flags.bytes.room];
    bits = minimap->position.halves.visitStart;
    cellIndex =
        ((((g_playerEntity.position.components.z.parts.units + 0x8000) >> 9) - (room->cellZ + 1)) >> 1) * room->width +
        ((((g_playerEntity.position.components.x.parts.units + 0x8000) >> 9) - (room->cellX + 1)) >> 1);
    visited = &g_collisionWorkspace[bits];
    visited[cellIndex >> 3] |= 1 << (cellIndex & 7);
    if (minimap->startup.bytes.state == 0) {
        return;
    }
    unvisitedColor = IsGameFlagSet(FLAG_DEFENSE_AREA_FULL_MAP) != 0 ? 0x303030 : 0;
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
    bits = (bits - 0x3a7) * 8;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    w = room->width;
    h = room->height;
    g_mapOriginX = roomX - w * 8;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + minimap->flags.bytes.layoutNumber]);
    g_mapOriginY = roomZ + (h * 8 - 16);
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            cellIndex = row * w + col;
            tile = *(tiles + (uint16_t)bits + cellIndex);
            if (tile >= 0x60) {
                tile = 0xff;
            }
            if (tile != 0xff) {
                color = ((visited[cellIndex >> 3] >> (cellIndex & 7)) & 1) ? COLOR_NEUTRAL : unvisitedColor;
                if (color != 0) {
                    g_mapSpriteX = g_mapOriginX + col * 16;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    g_mapSpriteTexture.components.u = (tile & 0xf) << 4;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = color | 0x7e000000;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    *packet = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_DEFENSE_AREA_MAP_ITEM_MARKERS) != 0) {
        color = g_frameCounter & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        markers = g_defenseAreaMapMarkers[minimap->flags.bytes.room];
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
