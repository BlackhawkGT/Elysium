#include "abandoned_mine_map.h"
#include "auto_nav.h"
#include "auto_nav_functions.h"
#include "calbania_island_map.h"
#include "calinca_minimap.h"
#include "calinca_ruins_map.h"
#include "callbacks_entity.h"
#include "colors.h"
#include "common_map.h"
#include "controller.h"
#include "defense_area_map.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "elysium_map.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_map.h"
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
#include "map_page_menu.h"
#include "map_render_state.h"
#include "map_rooms.h"
#include "map_streams.h"
#include "menu_backdrop.h"
#include "menu_drawing_data.h"
#include "message_window.h"
#include "minimap_markers.h"
#include "minimap_runtime_state.h"
#include "minimap_tiles.h"
#include "model_animation.h"
#include "mother_zone_map.h"
#include "nino_island_map_sprite_data.h"
#include "nino_island_minimap.h"
#include "nino_ruins_map.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "pokte_caverns_map.h"
#include "render_functions.h"
#include "saul_kada_island_map.h"
#include "saul_kada_ruins_map.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "ps1_libgpu.h"
#include "state_tables.h"
#include "sulphur_bottom_map.h"
#include "world_functions.h"
#include "world_map_marker_data.h"

/* 0x80108F3C */
MapScreenRoom g_calbaniaIslandMapRooms[11] = {
    /* 0 */ { 0, 0, 0, 0, 112, 91 },
    /* 1 */ { 0, 0, 0, 0, 116, 184 },
    /* 2 */ { 0, 0, 0, 0, 48, 168 },
    /* 3 */ { 0, 0, 0, 0, 154, 210 },
    /* 4 */ { 0, 0, 0, 0, 126, 195 },
    /* 5 */ { 0, 0, 1, 0, 138, 190 },
    /* 6 */ { 0, 0, 1, 0, 144, 74 },
    /* 7 */ { 0, 0, 1, 0, 140, 74 },
    /* 8 */ { 0, 0, 1, 0, 140, 79 },
    /* 9 */ { 0, 0, 1, 0, 144, 79 },
    /* 10 */ { 0, 0, 1, 0, 142, 76 },
};

/* 0x801056BC */
MapSpriteEntry g_ninoIslandRoom2MapSprites[16] = {
    { -48, -48, 0x6080, 32 }, { -48, -16, 0x8080, 32 }, { -48, 16, 0x80E0, 32 }, { -16, -48, 0x60A0, 32 },
    { -16, -16, 0x80A0, 32 }, { 0, 32, 0xB0F0, 16 },    { 16, -48, 0x60C0, 16 }, { 16, -32, 0x70C0, 16 },
    { 32, -48, 0x60D0, 16 },  { 32, -32, 0x70D0, 16 },  { 16, -16, 0x80C0, 32 }, { 16, 16, 0x00C0, 16 },
    { 16, 32, 0x10C0, 16 },   { 32, 16, 0x20C0, 16 },   { 32, 32, 0x30C0, 16 },  { MAP_SPRITES_END }
};

/* 0x800FC3B4 */
void SetNinoIslandMapTiles(void)
{
    g_ninoMapDockUpperLeftPieceTile =
        IsGameFlagSet(FLAG_NINO_SHIP_DOCK_UPPER_LEFT_PIECE_DESTROYED) != 0 ? 0x40a0 : 0x60a0;
    g_ninoMapDockLowerPieceTile = IsGameFlagSet(FLAG_NINO_SHIP_DOCK_LOWER_PIECE_DESTROYED) != 0 ? 0xa0f0u : 0xb0f0u;
    if (IsGameFlagSet(FLAG_NINO_SHIP_DOCK_UPPER_RIGHT_PIECE_DESTROYED) != 0) {
        g_ninoMapDockUpperRightPieceLeftTile = 0xd0e0;
        g_ninoMapDockUpperRightPieceRightTile = 0xd0f0;
        return;
    }
    g_ninoMapDockUpperRightPieceLeftTile = 0x60c0;
    g_ninoMapDockUpperRightPieceRightTile = 0x60d0;
}

/* 0x801057CC */
uint8_t GetMandaRuinsMapTile(uint8_t tile, int room)
{
    uint8_t result = tile;
    switch ((unsigned int)room) {
        case 0:
            if ((IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED) != 0 || g_storyProgress >= 5) &&
                (uint8_t)(tile - 0x11) < 5) {
                result = tile + 0x3f;
            }
            break;
        case 8:
            if (IsGameFlagSet(FLAG_MANDA_RUINS_B_AREA2_BLOCK_DESTROYED) != 0 && tile == 0x3d) {
                result = 0x5e;
            }
            break;
        case 12:
            if (IsGameFlagSet(FLAG_MANDA_RUINS_B_AREA6_BLOCK_DESTROYED) != 0 && tile == 0x41) {
                result = 0x5f;
            }
            break;
    }
    return result;
}

/* 0x800FC434 */
uint32_t *AddNinoIslandMapSprites(uint32_t *packet, MapSpriteEntry *sprites, uint32_t color)
{
    uint32_t *next;
    uint16_t x;
    uint16_t y;
    uint32_t packed;
    while (sprites->x != MAP_SPRITES_END) {
        MapPointWord *point = &g_mapSpritePosition;
        int16_t *yPosition;
        x = g_mapOriginX + sprites->x;
        yPosition = &g_mapSpritePosition.point.y;
        y = g_mapOriginY + sprites->y;
        point->point.x = x;
        *yPosition = y;
        packed = point->word;
        packet[1] = color;
        packet[2] = packed;
        packet[3] = (uint32_t)((uint16_t *)&g_mapSpriteTexture.word)[1] << 16 | (uint32_t)sprites->uv;
        packet[4] = (uint32_t)sprites->size << 16 | (uint32_t)sprites->size;
        next = packet + 5;
        packet[0] = PACKET_TAG(next, 4);
        packet = next;
        sprites++;
    }
    return packet;
}

/* 0x800EF6BC */
void DrawMapFlutter_ScrollToPlayerOnFloor0(int *outX, int *outY)
{
    int cellZ;
    cellZ = g_playerPosZ.parts.units + 0x8000 >> 9;
    switch (cellZ) {
        case 63:
            *outY = 12;
            return;
        case 64:
            *outY = -12;
            break;
        default:
            *outY = -44;
            return;
    }
}

/* 0x800EF70C */
void DrawMapFlutter_ScrollToPlayerOnFloor1(int *outX, int *outY)
{
    switch (g_playerPosZ.parts.units + 0x8000 >> 9) {
        case 63:
            *outY = -8;
            return;
        case 64:
            *outY = -24;
            return;
    }
    switch (g_playerPosX.parts.units + 0x8000 >> 9) {
        case 62:
            *outX = -24;
            break;
        case 63:
            *outX = -8;
            break;
        case 64:
            *outX = 8;
            break;
        default:
            *outX = 24;
            break;
    }
    *outY = -40;
}

/* 0x800EF7C0 */
void DrawMapFlutter_ScrollToPlayerOnFloor2(int *outX, int *outY)
{
    int cellX;
    switch (g_player.position.components.z.parts.units + 0x8000 >> 9) {
        case 63:
            *outY = -24;
            return;
    }
    cellX = g_player.position.components.x.parts.units + 0x8000 >> 9;
    switch (cellX) {
        case 62:
            *outX = -24;
            break;
        case 63:
            *outX = -8;
            break;
        case 64:
            *outX = 8;
            break;
        default:
            *outX = 24;
            break;
    }
    *outY = -40;
}

/* 0x80100170 */
void DrawMapCalbaniaIsland(void)
{
    int x;
    int y;
    MapScreenRoom *room;
    DrawArea *drawArea;
    uint32_t *ot;
    uint32_t *packet;
    MapPointWord *mapOrigin;
    ScreenRect clipRect;
    struct {
        uint16_t x, y;
    } origin;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;

    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x1f:
                map->screen.room = 0;
                break;
            case 0x21:
                map->screen.room = 1;
                break;
            case 0x22:
                map->screen.room = 2;
                break;
            case 0x23:
                map->screen.room = 3;
                break;
            case 0x20:
                map->screen.room = g_gameplayState.location.bytes.area + 4;
                break;
            case 0x30:
                map->screen.room = g_gameplayState.location.bytes.area + 6;
                break;
            default:
                map->screen.room = g_gameplayState.location.bytes.area + 9;
                break;
        }
        map->screen.floorCount = 1;
        map->screen.lastFloor = 0xff;
        map->screen.scrollMaxY = 256;
        map->screen.scrollMaxX = 256;
        map->screen.floor = 0;
        map->screen.roomNameStyle = 0;
        map->screen.scrollMinY = 0;
        map->screen.scrollMinX = 0;
        room = &g_calbaniaIslandMapRooms[map->screen.room];
        if (room->width != 0) {
            x = room->mapX;
            y = room->mapY;
        } else {
            x = room->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
            y = room->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
        }
        map->screen.scrollX = x;
        map->screen.scrollY = y;
        map->screen.initialized++;
    } else {
        room = &g_calbaniaIslandMapRooms[map->screen.room];
        if (room->width != 0) {
            x = room->mapX;
            y = room->mapY;
        } else {
            x = room->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
            y = room->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
        }
    }
    if (map->runtime.selectedMarker != 0) {
        map->screen.scrollX = map->runtime.selectedMarker[2];
        map->screen.scrollY = map->runtime.selectedMarker[3];
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    drawArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex];
    clipRect.x = map->screen.windowX;
    clipRect.y = map->screen.windowY + drawArea->rectangle.y;
    clipRect.w = map->screen.windowW;
    clipRect.h = map->screen.windowH;
    SetDrawArea((DR_AREA *)packet, &clipRect);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x88, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin.y = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + drawArea->rectangle.y;
    /* The GPU draw offset positions every marker. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    mapOrigin = &g_mapOrigin;
    mapOrigin->point.x = 0;
    PRIM_RGBC((SPRT *)packet) = 0x64808080;
    PRIM_UV((SPRT *)packet) = 0x7fc00000;
    g_mapOriginY = 0;
    PRIM_WH((SPRT *)packet) = 0x1000100;
    PRIM_XY((SPRT *)packet, 0) = mapOrigin->word;
    *packet = PACKET_TAG(packet + 5, 4);
    packet += 5;
    if (g_gameplayState.storyProgress < 17) {
        packet = DrawMapIcon(packet, 179, 183, 6);
    } else {
        packet = DrawMapIcon(packet, 132, 75, 6);
    }
    packet = DrawMapPlayerArrow(packet, (int16_t)x, (int16_t)y);
    if (GetAutoNavState() == 1 && map->runtime.autoNavMarker != 0) {
        packet = DrawAutoNavMarker(packet, map->runtime.autoNavMarker[2], map->runtime.autoNavMarker[3], 1);
    }
    if (map->runtime.selectedMarker != 0) {
        packet = DrawAutoNavMarker(packet, map->runtime.selectedMarker[2], map->runtime.selectedMarker[3], 0);
    }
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

/* 0x800F8570 */
MapScreenRoom g_mandaIslandMapRooms[11] = {
    /* 0 */ { 0, 0, 0, 0, 113, 188 },
    /* 1 */ { 0, 0, 0, 0, 113, 100 },
    /* 2 */ { 0, 0, 1, 0, 135, 87 },
    /* 3 */ { 0, 0, 0, 0, 97, 142 },
    /* 4 */ { 0, 0, 1, 0, 105, 124 },
    /* 5 */ { 0, 0, 1, 0, 116, 119 },
    /* 6 */ { 0, 0, 1, 0, 105, 116 },
    /* 7 */ { 0, 0, 1, 0, 116, 124 },
    /* 8 */ { 0, 0, 1, 0, 0, 0 },
    /* 9 */ { 0, 0, 0, 0, 97, 142 },
    /* 10 */ { 0, 0, 1, 0, 125, 81 },
};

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

/* 0x800F790C */
void DrawMapElysium(void)
{
    MapScreen *mapScreen = &g_mapScreenState;
    int room;

    if (mapScreen->initialized == 0) {
        GameplayState *gameplay = &g_gameplayState;
        if (gameplay->location.bytes.stage == 0x40) {
            room = gameplay->location.bytes.area;
        } else {
            room = 14;
        }
        mapScreen->room = room;
        mapScreen->initialized++;
    }
    if (mapScreen->room != 1) {
        DrawElysiumMapByCell(mapScreen);
    } else {
        DrawElysiumMapByPosition(mapScreen);
    }
}

/* 0x800F1048 */
void DrawMapMandaIsland(void)
{
    int x;
    int y;
    MapScreenRoom *room;
    DrawArea *drawArea;
    uint32_t *ot;
    uint32_t *packet;
    MapPointWord *mapOrigin;
    ScreenRect mapArea;
    struct {
        uint16_t x, y;
    } origin;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;

    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x24:
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x25:
                map->screen.room = g_gameplayState.location.bytes.area + 3;
                break;
            default:
                map->screen.room = 10;
                break;
        }
        map->screen.floorCount = 1;
        map->screen.lastFloor = 0xff;
        map->screen.scrollMaxY = 256;
        map->screen.scrollMaxX = 256;
        room = &g_mandaIslandMapRooms[map->screen.room];
        map->screen.floor = 0;
        map->screen.scrollMinY = 0;
        map->screen.scrollMinX = 0;
        if (room->width != 0) {
            x = room->mapX;
            y = room->mapY;
        } else {
            x = room->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
            y = room->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
        }
        map->screen.scrollX = x;
        map->screen.scrollY = y;
        map->screen.initialized++;
    } else {
        room = &g_mandaIslandMapRooms[map->screen.room];
        if (room->width != 0) {
            x = room->mapX;
            y = room->mapY;
        } else {
            x = room->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
            y = room->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
        }
    }
    if (map->runtime.selectedMarker != 0) {
        map->screen.scrollX = map->runtime.selectedMarker[2];
        map->screen.scrollY = map->runtime.selectedMarker[3];
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    drawArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex];
    mapArea.x = map->screen.windowX;
    mapArea.y = map->screen.windowY + drawArea->rectangle.y;
    mapArea.w = map->screen.windowW;
    mapArea.h = map->screen.windowH;
    SetDrawArea((DR_AREA *)packet, &mapArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x88, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin.y = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + drawArea->rectangle.y;
    /* The GPU draw offset positions every marker. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    mapOrigin = &g_mapOrigin;
    mapOrigin->point.x = 0;
    PRIM_RGBC((SPRT *)packet) = 0x64808080;
    PRIM_UV((SPRT *)packet) = 0x7fc00000;
    PRIM_WH((SPRT *)packet) = 0x1000100;
    g_mapOriginY = 0;
    PRIM_XY((SPRT *)packet, 0) = mapOrigin->word;
    *packet = PACKET_TAG(packet + 5, 4);
    packet += 5;
    packet = DrawMapIcon(packet, 149, 156, 6);
    packet = DrawMapPlayerArrow(packet, (int16_t)x, (int16_t)y);
    if (GetAutoNavState() == 1 && map->runtime.autoNavMarker != 0) {
        packet = DrawAutoNavMarker(packet, map->runtime.autoNavMarker[2], map->runtime.autoNavMarker[3], 1);
    }
    if (map->runtime.selectedMarker != 0) {
        packet = DrawAutoNavMarker(packet, map->runtime.selectedMarker[2], map->runtime.selectedMarker[3], 0);
    }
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

/* 0x800F7988 */
void DrawElysiumMapByCell(MapScreen *mapScreen)
{
    int x;
    int y;
    MapScreenRoom *cell;
    DrawArea *drawArea;
    uint32_t *ot;
    uint32_t *packet;
    ScreenRect mapArea;
    int16_t origin[2];

    if (mapScreen->scrollPlaced == 0) {
        mapScreen->floorCount = 1;
        mapScreen->lastFloor = 0xFF;
        mapScreen->scrollMaxY = 256;
        mapScreen->scrollMaxX = 256;
        cell = &g_elysiumMapCells[mapScreen->room];
        mapScreen->floor = 0;
        mapScreen->roomNameStyle = 0;
        mapScreen->scrollMinY = 0;
        mapScreen->scrollMinX = 0;
        if (cell->width != 0) {
            x = cell->mapX;
            y = cell->mapY;
        } else {
            x = cell->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
            y = cell->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
        }
        mapScreen->scrollX = x;
        mapScreen->scrollY = y;
        mapScreen->scrollPlaced++;
    } else {
        cell = &g_elysiumMapCells[mapScreen->room];
        if (cell->width != 0) {
            x = cell->mapX;
            y = cell->mapY;
        } else {
            x = cell->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
            y = cell->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
        }
    }
    ClampMapScroll();
    mapScreen->lastFloor = mapScreen->floor;
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    drawArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex];
    mapArea.x = mapScreen->windowX;
    mapArea.y = mapScreen->windowY + drawArea->rectangle.y;
    mapArea.w = mapScreen->windowW;
    mapArea.h = mapScreen->windowH;
    SetDrawArea((DR_AREA *)packet, &mapArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x88, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -mapScreen->scrollX + mapScreen->windowX + (mapScreen->windowW >> 1);
    origin[1] = -mapScreen->scrollY + mapScreen->windowY + (mapScreen->windowH >> 1) + drawArea->rectangle.y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    g_mapOriginX = 0;
    g_mapOriginY = 0;
    PRIM_RGBC((SPRT *)packet) = 0x64808080;
    PRIM_XY((SPRT *)packet, 0) = g_mapOriginWord;
    PRIM_UV((SPRT *)packet) = 0x7fc00000;
    PRIM_WH((SPRT *)packet) = 0x1000100;
    *packet = PACKET_TAG(packet + 5, 4);
    packet += 5;
    packet = DrawMapPlayerArrow(packet, (int16_t)x, (int16_t)y);
    SetDrawArea((DR_AREA *)packet, &drawArea->rectangle);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = drawArea->rectangle.x;
    origin[1] = drawArea->rectangle.y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 3;
    g_nextPacket = packet;
}

/* 0x800EA040 */
void DrawElysiumMinimapByCell(Minimap *minimap)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    uint32_t *ot;
    MapScreenRoom *cell;
    ScreenRect *screenArea;
    uint32_t *packet;
    int tileX, tileY;
    int x, y;
    TileSpritePacket *sprite;
    cell = &g_elysiumMapCells[minimap->flags.bytes.room];
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = minimap->position.halves.x;
    mapArea.y = screenArea->y + 24;
    mapArea.w = mapArea.h = 72;
    SetDrawArea((DR_AREA *)packet, &mapArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1a, 0);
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
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    BeginMinimapPart(packet, 0); /* frame interpolation */
    g_mapOriginX = -(cell->mapX + (g_mapCellCountX >> 1));
    g_mapOriginY = (g_mapCellCountZ >> 1) - cell->mapY;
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

/* 0x800FEC1C */
void DrawMapPokteCaverns(void)
{
    ScreenRect mapArea;
    int16_t origin[2];
    uint32_t *ot;
    ScreenRect *screenArea;
    int roomHeight;
    uint8_t *visited;
    int offsetX;
    int offsetY;
    uint8_t *tiles;
    int roomWidth;
    int row;
    int col;
    int roomIndex;
    int firstRoom;
    int endRoom;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x4e:
                map->screen.layoutNumber = 10;
                map->screen.floor = 0;
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x51:
                map->screen.layoutNumber = 3;
                map->screen.floor = 1;
                map->screen.room = g_gameplayState.location.bytes.area + 10;
                break;
            default:
                return;
        }
        map->screen.floorCount = 2;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.scrollMinX = -208;
        map->screen.scrollMinY = -248;
        map->screen.scrollMaxX = 208;
        map->screen.scrollMaxY = 248;
        room = &g_pokteCavernsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_pokteCavernsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    if (map->screen.floor == 0) {
        firstRoom = 0;
        endRoom = 10;
    } else {
        firstRoom = 10;
        endRoom = 13;
    }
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    g_mapSpriteTexture.components.clut = 0x7fc0;
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_pokteCavernsMapRooms[roomIndex];
        firstCell = g_pokteCavernsRoomVisitStarts[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - 0x238) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (row = 0; row < roomHeight; row++) {
            for (col = 0; col < roomWidth; col++) {
                tileIndex = row * roomWidth + col;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff && ((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) {
                    g_mapSpriteX = col * 16 + g_mapOriginX;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    next = packet + 4;
                    g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = 0x7c808080;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    packet[0] = PACKET_TAG(next, 3);
                    packet = next;
                }
            }
        }
    }
    if ((map->screen.room < 10 && map->screen.floor == 0) || (map->screen.room > 9 && map->screen.floor == 1)) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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

void DrawMapPokteCaverns_PokteCavernsB(void)
{
    ScreenRect mapArea;
    int16_t origin[2];
    uint32_t *ot;
    ScreenRect *screenArea;
    int roomHeight;
    uint8_t *visited;
    int offsetX;
    int offsetY;
    uint8_t *tiles;
    int roomWidth;
    int row;
    int col;
    int roomIndex;
    int firstRoom;
    int endRoom;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x4e:
                map->screen.layoutNumber = 10;
                map->screen.floor = 0;
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x51:
                map->screen.layoutNumber = 3;
                map->screen.floor = 1;
                map->screen.room = g_gameplayState.location.bytes.area + 10;
                break;
            default:
                return;
        }
        map->screen.floorCount = 2;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.scrollMinX = -208;
        map->screen.scrollMinY = -248;
        map->screen.scrollMaxX = 208;
        map->screen.scrollMaxY = 248;
        room = &g_pokteCavernsBPokteCavernsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_pokteCavernsBPokteCavernsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    if (map->screen.floor == 0) {
        firstRoom = 0;
        endRoom = 10;
    } else {
        firstRoom = 10;
        endRoom = 13;
    }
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    g_mapSpriteTexture.components.clut = 0x7fc0;
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_pokteCavernsBPokteCavernsMapRooms[roomIndex];
        firstCell = g_pokteCavernsRoomVisitStarts[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - 0x238) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (row = 0; row < roomHeight; row++) {
            for (col = 0; col < roomWidth; col++) {
                tileIndex = row * roomWidth + col;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff && ((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) {
                    g_mapSpriteX = col * 16 + g_mapOriginX;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    next = packet + 4;
                    g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = 0x7c808080;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    packet[0] = PACKET_TAG(next, 3);
                    packet = next;
                }
            }
        }
    }
    if ((map->screen.room < 10 && map->screen.floor == 0) || (map->screen.room > 9 && map->screen.floor == 1)) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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

/* 0x800F7D28 */
void DrawElysiumMapByPosition(MapScreen *mapScreen)
{
    ScreenRect *screenArea;
    ScreenRect mapArea;
    struct {
        uint16_t x, y;
    } origin;
    int playerX;
    int playerZ;
    uint32_t *packet;
    uint32_t *ot;
    if (mapScreen->scrollPlaced == 0) {
        mapScreen->floorCount = 1;
        mapScreen->lastFloor = 0xff;
        mapScreen->roomNameStyle = 0x12;
        mapScreen->scrollMinX = -96;
        mapScreen->scrollMinY = -96;
        mapScreen->floor = 0;
        mapScreen->scrollMaxX = 96;
        mapScreen->scrollMaxY = 96;
        playerX = g_playerEntity.position.components.x.parts.units >> 6;
        playerZ = -(g_playerEntity.position.components.z.parts.units >> 6);
        mapScreen->scrollX = playerX;
        mapScreen->scrollY = playerZ;
        mapScreen->scrollPlaced++;
    } else {
        playerX = g_playerEntity.position.components.x.parts.units >> 6;
        playerZ = -(g_playerEntity.position.components.z.parts.units >> 6);
    }
    ClampMapScroll();
    mapScreen->lastFloor = mapScreen->floor;
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[2];
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = mapScreen->windowX;
    mapArea.y = mapScreen->windowY + screenArea->y;
    mapArea.w = mapScreen->windowW;
    mapArea.h = mapScreen->windowH;
    SetDrawArea((DR_AREA *)packet, &mapArea);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1b, 0);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = -mapScreen->scrollX + mapScreen->windowX + (mapScreen->windowW >> 1);
    origin.y = -mapScreen->scrollY + mapScreen->windowY + (mapScreen->windowH >> 1) + screenArea->y;
    /* The GPU draw offset positions each sprite. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    PRIM_RGBC((SPRT *)packet) = 0x64808080;
    PRIM_XY((SPRT *)packet, 0) = 0xff80ff80;
    PRIM_UV((SPRT *)packet) = 0x7f800000;
    PRIM_WH((SPRT *)packet) = 0x1000100;
    ((SPRT *)packet)->tag = PACKET_TAG(packet + 5, 4);
    packet = DrawMapPlayerArrow(packet + 5, playerX, playerZ);
    SetDrawArea((DR_AREA *)packet, screenArea);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = screenArea->x;
    origin.y = screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    packet[0] = *ot | 0x2000000;
    packet += 3;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x800C2524 */
void SetAreaAutoNav(unsigned id, uint32_t *records, void *data)
{
    AutoNav *autoNav = &g_autoNav;
    uint32_t *area;
    int replan;
    id &= 0xFF;
    replan = 0;
    autoNav->routeState.bytes.flags &= ~(AUTO_NAV_ARRIVED | AUTO_NAV_NO_AREA_ROUTE);
    if ((autoNav->routeState.bytes.flags & AUTO_NAV_ROUTE_SET) != 0) {
        if (autoNav->routeState.bytes.stage == g_gameplayState.location.bytes.stage &&
            autoNav->routeState.bytes.area == g_gameplayState.location.bytes.area) {
            autoNav->routeState.bytes.flags = 2;
            autoNav->routeState.bytes.route = id;
            autoNav->routeState.bytes.stage = 0xFF;
            autoNav->routeState.bytes.area = 0xFF;
            autoNav->nextMarker = 0xFF;
        } else if (id == 0xFF) {
            autoNav->routeState.bytes.flags |= AUTO_NAV_NO_AREA_ROUTE;
        } else if (autoNav->routeState.bytes.route != id) {
            autoNav->routeState.bytes.flags = 0;
            autoNav->routeState.bytes.route = id;
            autoNav->routeState.bytes.stage = 0xFF;
            autoNav->routeState.bytes.area = 0xFF;
            autoNav->nextMarker = 0xFF;
        } else {
            replan = 1;
        }
    } else {
        autoNav->routeState.bytes.flags = 0;
        autoNav->routeState.bytes.route = id;
        autoNav->routeState.bytes.stage = 0xFF;
        autoNav->routeState.bytes.area = 0xFF;
        autoNav->nextMarker = 0xFF;
    }
    autoNav->areaCount = 0;
    autoNav->markerCount = 0;
    autoNav->firstVisitedFlag = FLAG_AREA_VISITED_BASE;
    autoNav->areas = records;
    autoNav->markers = data;
    if (id != 0xFF) {
        area = autoNav->areas;
        while ((*area & 0xFFFF) != 0xFFFF) {
            autoNav->areaCount++;
            autoNav->markerCount += (*area++ & 0xFF000000) >> 24;
        }
        autoNav->firstVisitedFlag = *area >> 16;
        MarkAreaVisited(g_gameplayState.location.bytes.stage, g_gameplayState.location.bytes.area);
        if (replan)
            SetAutoNavDestination(autoNav->routeState.bytes.stage, autoNav->routeState.bytes.area);
    }
}

/* 0x800FC58C */
void DrawMapKitoCaverns(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    int roomHeight;
    uint8_t *visited;
    int offsetX;
    int offsetY;
    uint8_t *tiles;
    int roomWidth;
    int row;
    int col;
    int roomIndex;
    int firstRoom;
    int endRoom;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        map->screen.floorCount = 2;
        map->screen.floor = g_gameplayState.location.bytes.area >= 0xd;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.scrollMinX = -352;
        map->screen.scrollMinY = -176;
        map->screen.scrollMaxX = 352;
        map->screen.scrollMaxY = 176;
        room = &g_kitoCavernsMapRooms[g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_kitoCavernsMapRooms[g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    if (map->screen.floor == 0) {
        firstRoom = 0;
        endRoom = 13;
    } else {
        firstRoom = 13;
        endRoom = 14;
    }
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + 14]);
    g_mapSpriteTexture.components.clut = 0x7fc0;
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_kitoCavernsMapRooms[roomIndex];
        firstCell = g_kitoCavernsRoomCells[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - 0x274) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (row = 0; row < roomHeight; row++) {
            for (col = 0; col < roomWidth; col++) {
                tileIndex = row * roomWidth + col;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff && ((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) {
                    g_mapSpriteX = col * 16 + g_mapOriginX;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    next = packet + 4;
                    g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = 0x7c808080;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    packet[0] = PACKET_TAG(next, 3);
                    packet = next;
                }
            }
        }
    }
    if ((g_gameplayState.location.bytes.area < 0xd && map->screen.floor == 0) ||
        (g_gameplayState.location.bytes.area >= 0xd && map->screen.floor == 1)) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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

/* 0x80101174 */
void DrawMapCalincaRuins(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    int roomHeight;
    uint8_t *visited;
    uint32_t unvisitedColor;
    uint32_t roomMask;
    int offsetX;
    int offsetY;
    uint8_t *tiles;
    int roomWidth;
    int y;
    int x;
    int roomIndex;
    uint32_t color;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapItemMarker *marker;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (g_gameplayState.location.halfword == 0x092d) {
        return;
    }
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x2d:
                map->screen.layoutNumber = 10;
                map->screen.room = g_gameplayState.location.bytes.area;
                map->screen.floor = 0;
                break;
            case 0x2e:
                map->screen.layoutNumber = 12;
                map->screen.room = g_gameplayState.location.bytes.area + 9;
                map->screen.floor = g_gameplayState.location.bytes.area == 0xb ? 2 : 1;
                break;
            default:
                map->screen.layoutNumber = 9;
                map->screen.room = g_gameplayState.location.bytes.area + 21;
                map->screen.floor = g_gameplayState.location.bytes.area < 6 ? 3 : 4;
                break;
        }
        map->screen.floorCount = 5;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.scrollMinX = -264;
        map->screen.scrollMinY = -256;
        map->screen.scrollMaxX = 264;
        map->screen.scrollMaxY = 256;
        room = &g_calincaRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_calincaRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    switch (map->screen.floor) {
        case 0:
            roomMask = 0x1ff;
            break;
        case 1:
            roomMask = 0xffe00;
            break;
        case 2:
            roomMask = 0x100000;
            break;
        case 3:
            roomMask = 0x7e00000;
            break;
        default:
            roomMask = 0x38000000;
            break;
    }
    unvisitedColor = IsGameFlagSet(FLAG_CALINCA_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    g_mapSpriteTexture.components.clut = 0x7fc0;
    for (roomIndex = 0; roomIndex < 30; roomIndex++) {
        if ((1 << roomIndex) & roomMask) {
            room = &g_calincaRuinsMapRooms[roomIndex];
            firstCell = g_calincaRuinsRoomVisitStarts[roomIndex];
            visited = &g_collisionWorkspace[firstCell];
            firstCell = (firstCell - 0x12b) * 8;
            roomWidth = room->width;
            roomHeight = room->height;
            g_mapOriginX = room->mapX - roomWidth * 8;
            g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
            for (y = 0; y < roomHeight; y++) {
                for (x = 0; x < roomWidth; x++) {
                    tileIndex = y * roomWidth + x;
                    tile = (tiles + (uint16_t)firstCell)[tileIndex];
                    if (tile != 0xff) {
                        color =
                            (((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) ? COLOR_NEUTRAL : unvisitedColor;
                        if (color != 0) {
                            g_mapSpriteX = x * 16 + g_mapOriginX;
                            g_mapSpriteY = g_mapOriginY - y * 16;
                            next = packet + 4;
                            g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                            g_mapSpriteV = tile & 0xf0;
                            packet[1] = color | 0x7c000000;
                            packet[3] = g_mapSpriteTexture.word;
                            packet[2] = g_mapSpritePositionWord;
                            packet[0] = PACKET_TAG(next, 3);
                            packet = next;
                        }
                    }
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_CALINCA_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = (g_frameCounter >> 1) & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        color |= (color << 8) & 0xff00;
        for (roomIndex = 0; roomIndex < 30; roomIndex++) {
            if ((1 << roomIndex) & roomMask) {
                room = &g_calincaRuinsMapRooms[roomIndex];
                marker = g_calincaRuinsMapMarkers[roomIndex];
                x = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
                y = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
                while (marker->flag != MAP_MARKERS_END) {
                    packet[1] = IsGameFlagSet(marker->flag) == 0 ? color | 0x60000000 : 0x60008080;
                    packet[2] = (((marker->x >> 6) - x - 2) & 0xffff) | ((y - (marker->z >> 6) - 2) << 16);
                    packet[3] = 0x40004;
                    packet[0] = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                    marker++;
                }
            }
        }
    }
    if (map->screen.floor == g_calincaRuinsRoomFloors[map->screen.room]) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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

/* 0x800FB91C */
void DrawMapNinoIsland(void)
{
    uint32_t mask;
    uint32_t color;
    uint32_t *ot;
    int x;
    int y;
    int i;
    ScreenRect *screenArea;
    ScreenRect mapArea;
    uint16_t origin[2];
    uint32_t *packet;
    int dx;
    int dy;
    int playerFloor;
    NinoIslandMapRoom *room;
    int showMarker;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x15:
                map->screen.room = 0;
                break;
            case 0x16:
                map->screen.room = 1;
                break;
            case 0x17:
                map->screen.room = 2;
                break;
            case 0x18:
                map->screen.room = g_gameplayState.location.bytes.area + 3;
                break;
            case 0x19:
                map->screen.room = g_gameplayState.location.bytes.area + 6;
                break;
            case 0x1a:
                map->screen.room = g_gameplayState.location.bytes.area + 8;
                break;
            case 0x1b:
                map->screen.room = g_gameplayState.location.bytes.area + 10;
                break;
            default:
                map->screen.room = 0;
                break;
        }
        if (g_gameplayState.storyProgress >= 10) {
            switch (g_gameplayState.location.bytes.stage) {
                case 0x15:
                case 0x16:
                case 0x17:
                    map->screen.floor = 0;
                    break;
                case 0x19:
                    map->screen.floor = g_gameplayState.location.bytes.area != 0;
                    break;
                case 0x1a:
                case 0x1b:
                    map->screen.floor = 1;
                    break;
                default:
                    return;
            }
            map->screen.floorCount = 2;
            map->screen.roomNameStyle = 0x22;
        } else {
            switch (g_gameplayState.location.bytes.stage) {
                case 0x15:
                case 0x16:
                case 0x17:
                    map->screen.floor = 2;
                    break;
                case 0x18:
                    map->screen.floor = g_gameplayState.location.bytes.area == 2;
                    break;
                case 0x19:
                    playerFloor = 3;
                    if (g_gameplayState.location.bytes.area == 0) {
                        playerFloor = 2;
                    }
                    map->screen.floor = playerFloor;
                    break;
                case 0x1a:
                case 0x1b:
                    map->screen.floor = 3;
                    break;
                default:
                    return;
            }
            map->screen.floorCount = 4;
            map->screen.roomNameStyle = 0x24;
        }
        map->screen.lastFloor = 0xff;
        map->screen.scrollMinX = -160;
        map->screen.scrollMinY = -80;
        map->screen.scrollMaxX = 160;
        map->screen.scrollMaxY = 176;
        room = &g_ninoIslandMapRooms[map->screen.room];
        if (room->fixedPosition != 0) {
            x = room->offsetX + room->originX;
            y = room->offsetY + room->originY;
        } else {
            x = (g_player.position.components.x.parts.units >> 6) + room->originX;
            y = room->originY - (g_player.position.components.z.parts.units >> 6);
        }
        map->screen.scrollX = x;
        map->screen.scrollY = y;
        map->screen.initialized++;
    } else {
        room = &g_ninoIslandMapRooms[map->screen.room];
        if (room->fixedPosition != 0) {
            x = room->offsetX + room->originX;
            y = room->offsetY + room->originY;
        } else {
            x = (g_player.position.components.x.parts.units >> 6) + room->originX;
            y = room->originY - (g_player.position.components.z.parts.units >> 6);
        }
    }
    if (map->screen.room == 2) {
        SetNinoIslandMapTiles();
    }
    if (map->runtime.selectedMarker != 0) {
        map->screen.scrollX = (signed char)map->runtime.selectedMarker[2];
        map->screen.scrollY = (signed char)map->runtime.selectedMarker[3];
        if (map->runtime.selectedMarker == g_autoNav.markers) {
            map->screen.floor = g_gameplayState.storyProgress < 10 ? 2 : 0;
        } else if (map->runtime.selectedMarker == g_autoNav.markers + 0x48) {
            map->screen.floor = 1;
        } else {
            playerFloor = 3;
            if (g_gameplayState.storyProgress >= 10)
                playerFloor = 1;
            map->screen.floor = playerFloor;
        }
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    if (g_gameplayState.storyProgress >= 10) {
        mask = 0x80;
        if (map->screen.floor == 0)
            mask = 0x47;
    } else {
        switch (map->screen.floor) {
            case 0:
                mask = 8;
                break;
            case 1:
                mask = 0x20;
                break;
            case 2:
                mask = 0x47;
                break;
            default:
                mask = 0x80;
                break;
        }
    }
    packet = g_nextPacket;
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = map->screen.windowX;
    mapArea.y = map->screen.windowY + screenArea->y;
    mapArea.w = map->screen.windowW;
    mapArea.h = map->screen.windowH;
    ot = &g_currentDrawBuffer->orderingTable[2];
    SetDrawArea((DR_AREA *)packet, &mapArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x88, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = screenArea->y + (-map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1));
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    color = 0x64808080;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    g_mapOriginX = 0;
    g_mapOriginY = 0;
    for (dy = -80; dy < 176; dy += 16) {
        for (dx = -160; dx < 160; dx += 32) {
            g_mapSpriteX = g_mapOriginX + dx;
            g_mapSpriteY = g_mapOriginY + dy;
            packet[1] = 0x64808080;
            packet[3] = (uint32_t)((uint16_t *)&g_mapSpriteTexture.components)[1] << 16 | 0xc0e0;
            packet[4] = 0x100020;
            packet[2] = g_mapSpritePositionWord;
            *packet = PACKET_TAG(packet + 5, 4);
            packet += 5;
        }
    }
    if (g_gameplayState.storyProgress >= 10) {
        packet = AddNinoIslandMapSprites(packet, g_ninoIslandMapSpritesA, color);
        if (map->screen.floor == 0) {
            packet = AddNinoIslandMapSprites(packet, g_ninoIslandMapSpritesB, color);
        }
    } else if (map->screen.floor != 0) {
        packet = AddNinoIslandMapSprites(packet, g_ninoIslandMapSpritesA, color);
        if (map->screen.floor == 2) {
            packet = AddNinoIslandMapSprites(packet, g_ninoIslandMapSpritesB, color);
        }
    }
    for (i = 0; i < 8; i++) {
        if ((1 << i) & mask) {
            room = &g_ninoIslandMapRooms[i];
            g_mapOriginX = room->originX;
            g_mapOriginY = room->originY;
            packet = AddNinoIslandMapSprites(packet, g_ninoIslandMapSprites[i], color);
        }
    }
    if (g_gameplayState.storyProgress >= 10 && map->screen.floor == 0) {
        packet = DrawMapIcon(packet, -19, 122, 2);
    } else if (g_gameplayState.storyProgress >= 7) {
        if (map->screen.floor == 2) {
            packet = DrawMapIcon(packet, -19, 122, 2);
        }
    } else if (map->screen.floor == 2) {
        packet = DrawMapIcon(packet, -60, 144, 2);
    }
    switch (g_gameplayState.location.bytes.stage) {
        case 0x15:
        case 0x16:
        case 0x17:
            playerFloor = g_gameplayState.storyProgress < 10 ? 2 : 0;
            break;
        case 0x18:
            playerFloor = g_gameplayState.location.bytes.area == 2;
            break;
        case 0x19:
            if (g_gameplayState.storyProgress >= 10)
                playerFloor = g_gameplayState.location.bytes.area != 0;
            else {
                playerFloor = 3;
                if (g_gameplayState.location.bytes.area == 0)
                    playerFloor = 2;
            }
            break;
        default:
            playerFloor = 3;
            if (g_gameplayState.storyProgress >= 10)
                playerFloor = 1;
            break;
    }
    /* Dead code - this has no effect. */
    room = &g_ninoIslandMapRooms[map->screen.room];
    if (map->screen.floor == playerFloor) {
        packet = DrawMapPlayerArrow(packet, (int16_t)x, (int16_t)y);
    }
    showMarker = 0;
    if (GetAutoNavState() == 1 && map->runtime.autoNavMarker != 0) {
        if (map->runtime.autoNavMarker == g_autoNav.markers) {
            if (g_gameplayState.storyProgress >= 10) {
                showMarker = map->screen.floor == 0;
            } else if (map->screen.floor == 2) {
                showMarker = 1;
            }
        } else if (map->runtime.autoNavMarker == g_autoNav.markers + 0x48) {
            if (map->screen.floor == 1)
                showMarker = 1;
        } else if (g_gameplayState.storyProgress >= 10) {
            if (map->screen.floor == 1)
                showMarker = 1;
        } else if (map->screen.floor == 3) {
            showMarker = 1;
        }
    }
    if (showMarker) {
        packet = DrawAutoNavMarker(packet, (signed char)map->runtime.autoNavMarker[2],
                                   (signed char)map->runtime.autoNavMarker[3], 1);
    }
    if (map->runtime.selectedMarker != 0) {
        packet = DrawAutoNavMarker(packet, (signed char)map->runtime.selectedMarker[2],
                                   (signed char)map->runtime.selectedMarker[3], 0);
    }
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

/* 0x80102A04 */
void DrawMapMandaRuins(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    uint32_t unvisitedColor;
    int offsetX;
    int offsetY;
    int firstRoom;
    int endRoom;
    uint8_t *tiles;
    uint8_t textureV;
    int roomHeight;
    uint8_t *visited;
    int roomWidth;
    int y;
    int x;
    int roomIndex;
    uint32_t color;
    uint32_t *packet;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapItemMarker *marker;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;

    if (g_gameplayState.location.halfword == 0x0612) {
        return;
    }
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x12:
                map->screen.layoutNumber = 7;
                map->screen.floor = 2;
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x13:
                map->screen.layoutNumber = 11;
                map->screen.floor = 1;
                map->screen.room = g_gameplayState.location.bytes.area + 6;
                break;
            default:
                map->screen.layoutNumber = 5;
                map->screen.floor = 0;
                map->screen.room = g_gameplayState.location.bytes.area + 17;
                break;
        }
        map->screen.floorCount = 3;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.scrollMinX = -176;
        map->screen.scrollMinY = -176;
        map->screen.scrollMaxX = 192;
        map->screen.scrollMaxY = 192;
        room = &g_mandaRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_mandaRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    switch (map->screen.floor) {
        case 2:
            firstRoom = 0;
            endRoom = 6;
            textureV = 0;
            g_mapSpriteTexture.components.clut = 0x7dc0;
            break;
        case 1:
            firstRoom = 6;
            endRoom = 17;
            textureV = 0x60;
            g_mapSpriteTexture.components.clut = 0x7dc1;
            break;
        default:
            firstRoom = 17;
            endRoom = 22;
            textureV = 0xc0;
            g_mapSpriteTexture.components.clut = 0x7dcd;
            break;
    }
    unvisitedColor = IsGameFlagSet(FLAG_MANDA_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
    packet = g_nextPacket;
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = map->screen.windowX;
    mapArea.y = map->screen.windowY + screenArea->y;
    mapArea.w = map->screen.windowW;
    mapArea.h = map->screen.windowH;
    ot = &g_currentDrawBuffer->orderingTable[2];
    SetDrawArea((DR_AREA *)packet, &mapArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_mandaRuinsMapRooms[roomIndex];
        firstCell = g_mandaRuinsRoomVisitStarts[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell *= 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (y = 0; y < roomHeight; y++) {
            for (x = 0; x < roomWidth; x++) {
                tileIndex = y * roomWidth + x;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff) {
                    color = (((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) ? COLOR_NEUTRAL : unvisitedColor;
                    if (color != 0) {
                        g_mapSpriteX = x * 16 + g_mapOriginX;
                        g_mapSpriteY = g_mapOriginY - y * 16;
                        tile = GetMandaRuinsMapTile(tile, roomIndex);
                        g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                        g_mapSpriteV = textureV + (tile & 0xf0);
                        packet[1] = color | 0x7c000000;
                        packet[2] = g_mapSpritePositionWord;
                        packet[3] = *(uint32_t *)&g_mapSpriteTexture.components;
                        *packet = PACKET_TAG(packet + 4, 3);
                        packet += 4;
                    }
                }
            }
        }
    }
    if (map->screen.floor == 1) {
        g_mapSpriteTexture.components.clut = 0x7dc0;
        textureV = 0;
        room = &g_mandaRuinsMapRooms[0];
        firstCell = g_mandaRuinsRoomVisitStarts[0];
        visited = &g_collisionWorkspace[firstCell];
        firstCell *= 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (y = 0; y < roomHeight; y++) {
            for (x = 0; x < roomWidth; x++) {
                tileIndex = y * roomWidth + x;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff) {
                    color = (((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) ? COLOR_NEUTRAL : unvisitedColor;
                    if (color != 0) {
                        g_mapSpriteX = x * 16 + g_mapOriginX;
                        g_mapSpriteY = g_mapOriginY - y * 16;
                        tile = GetMandaRuinsMapTile(tile, 0);
                        g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                        g_mapSpriteV = textureV + (tile & 0xf0);
                        packet[1] = color | 0x7c000000;
                        packet[2] = g_mapSpritePositionWord;
                        packet[3] = *(uint32_t *)&g_mapSpriteTexture.components;
                        *packet = PACKET_TAG(packet + 4, 3);
                        packet += 4;
                    }
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_MANDA_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = (g_frameCounter >> 1) & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        color |= (color << 8) & 0xff00;
        for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
            room = &g_mandaRuinsMapRooms[roomIndex];
            marker = g_mandaRuinsMapMarkers[roomIndex];
            x = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
            y = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
            while (marker->flag != MAP_MARKERS_END) {
                packet[1] = IsGameFlagSet(marker->flag) == 0 ? color | 0x60000000 : 0x60008080;
                packet[2] = (((marker->x >> 6) - x - 2) & 0xffff) | ((y - (marker->z >> 6) - 2) << 16);
                packet[3] = 0x40004;
                packet[0] = PACKET_TAG(packet + 4, 3);
                packet += 4;
                marker++;
            }
        }
    }
    if (g_gameplayState.location.bytes.stage == 0x14 - map->screen.floor) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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

/* 0x800F5288 */
void DrawMapSaulKadaRuins(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    int roomHeight;
    uint8_t *visited;
    uint32_t unvisitedColor;
    uint32_t roomMask;
    int offsetX;
    int offsetY;
    uint8_t *tiles;
    int roomWidth;
    int y;
    int x;
    int roomIndex;
    uint32_t color;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapItemMarker *marker;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x26:
                map->screen.layoutNumber = 7;
                map->screen.room = g_gameplayState.location.bytes.area;
                switch (g_gameplayState.location.bytes.area) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                        map->screen.floor = 0;
                        break;
                    case 5:
                        map->screen.floor = 1;
                        break;
                    case 6:
                        map->screen.floor = 2;
                        break;
                }
                break;
            case 0x27:
                map->screen.layoutNumber = 9;
                map->screen.room = g_gameplayState.location.bytes.area + 7;
                map->screen.floor = 2;
                break;
            case 0x28:
                map->screen.layoutNumber = 6;
                map->screen.room = g_gameplayState.location.bytes.area + 16;
                map->screen.floor = 0;
                break;
            case 0x33:
                map->screen.layoutNumber = 1;
                map->screen.room = g_gameplayState.location.bytes.area + 22;
                map->screen.floor = 2;
                break;
            default:
                map->screen.layoutNumber = 6;
                map->screen.room = g_gameplayState.location.bytes.area + 23;
                map->screen.floor = 2;
                break;
        }
        map->screen.floorCount = 3;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.scrollMinX = -360;
        map->screen.scrollMinY = -432;
        map->screen.scrollMaxX = 360;
        map->screen.scrollMaxY = 432;
        room = &g_saulKadaRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_saulKadaRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    switch (map->screen.floor) {
        case 0:
            roomMask = 0x3f001f;
            break;
        case 1:
            roomMask = 0x20;
            break;
        default:
            roomMask = 0x1fc0ffc0;
            break;
    }
    unvisitedColor = IsGameFlagSet(FLAG_SAUL_KADA_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    g_mapSpriteTexture.components.clut = 0x7fc0;
    for (roomIndex = 0; roomIndex < 29; roomIndex++) {
        if ((1 << roomIndex) & roomMask) {
            room = &g_saulKadaRuinsMapRooms[roomIndex];
            firstCell = g_saulKadaRuinsRoomVisitStarts[roomIndex];
            visited = &g_collisionWorkspace[firstCell];
            firstCell = (firstCell - 0x68) * 8;
            roomWidth = room->width;
            roomHeight = room->height;
            g_mapOriginX = room->mapX - roomWidth * 8;
            g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
            for (y = 0; y < roomHeight; y++) {
                for (x = 0; x < roomWidth; x++) {
                    tileIndex = y * roomWidth + x;
                    tile = (tiles + (uint16_t)firstCell)[tileIndex];
                    if (tile != 0xff) {
                        color =
                            (((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) ? COLOR_NEUTRAL : unvisitedColor;
                        if (color != 0) {
                            g_mapSpriteX = x * 16 + g_mapOriginX;
                            g_mapSpriteY = g_mapOriginY - y * 16;
                            next = packet + 4;
                            g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                            g_mapSpriteV = tile & 0xf0;
                            packet[1] = color | 0x7c000000;
                            packet[3] = g_mapSpriteTexture.word;
                            packet[2] = g_mapSpritePositionWord;
                            packet[0] = PACKET_TAG(next, 3);
                            packet = next;
                        }
                    }
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = (g_frameCounter >> 1) & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        color |= (color << 8) & 0xff00;
        for (roomIndex = 0; roomIndex < 29; roomIndex++) {
            if ((1 << roomIndex) & roomMask) {
                room = &g_saulKadaRuinsMapRooms[roomIndex];
                marker = g_saulKadaRuinsMapMarkers[roomIndex];
                x = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
                y = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
                while (marker->flag != MAP_MARKERS_END) {
                    packet[1] = IsGameFlagSet(marker->flag) == 0 ? color | 0x60000000 : 0x60008080;
                    packet[2] = (((marker->x >> 6) - x - 2) & 0xffff) | ((y - (marker->z >> 6) - 2) << 16);
                    packet[3] = 0x40004;
                    packet[0] = PACKET_TAG(packet + 4, 3);
                    packet += 4;
                    marker++;
                }
            }
        }
    }
    if (map->screen.floor == g_saulKadaRuinsRoomFloors[map->screen.room]) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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

/* 0x800F3BE4 */
FlutterMapPlacement g_flutterMapPlacers[3] = {
    DrawMapFlutter_ScrollToPlayerOnFloor0,
    DrawMapFlutter_ScrollToPlayerOnFloor1,
    DrawMapFlutter_ScrollToPlayerOnFloor2,
};

/* 0x800F3BF0 */
MapSpriteEntry g_flutterFloor0MapSprites[3] = {
    { -72, -80, 0xC020, 0x3090 },
    { -32, -80, 0x0000, 0xA040 },
    { MAP_SPRITES_END },
};

/* 0x800F3C08 */
MapSpriteEntry g_flutterFloor1MapSprites[3] = {
    { -72, -80, 0xC020, 0x3090 },
    { -32, -80, 0x0050, 0xA040 },
    { MAP_SPRITES_END },
};

/* 0x800F3C20 */
MapSpriteEntry g_flutterFloor2MapSprites[3] = {
    { -72, -80, 0xC020, 0x3090 },
    { -32, -80, 0x00A0, 0xA040 },
    { MAP_SPRITES_END },
};

/* 0x800F3C38 */
MapSpriteEntry *g_flutterMapFloorSprites[3] = {
    g_flutterFloor0MapSprites,
    g_flutterFloor1MapSprites,
    g_flutterFloor2MapSprites,
};

/* 0x800F3C44 */
FlutterMapRoom g_flutterMapRooms[18] = {
    { 0, 48, 0, 3, 255, 0 },    { 24, 0, 0, 3, 0, 0 },    { 0, 38, 2, 3, 255, 0 },  { 6, 12, 0, 3, 255, 0 },
    { 6, -12, 0, 3, 255, 0 },   { 6, -44, 0, 3, 255, 0 }, { -8, 0, 1, 3, 1, 0 },    { -8, -52, 1, 3, 255, 0 },
    { -20, -18, 1, 3, 255, 0 }, { 0, 15, 1, 3, 255, 0 },  { -4, 46, 1, 3, 255, 0 }, { 10, 39, 1, 3, 255, 0 },
    { 8, 0, 2, 3, 2, 0 },       { 0, 2, 2, 3, 255, 0 },   { 8, -57, 2, 3, 255, 0 }, { 0, 0, 0, 1, 1, 1 },
    { 0, 15, 0, 1, 255, 1 },    { -4, 46, 0, 1, 255, 1 },
};

/* 0x800EF284 */
void DrawMapFlutter(void)
{
    int y;
    int x;
    uint32_t *ot;
    ScreenRect mapArea;
    struct {
        uint16_t x, y;
    } origin;
    FlutterMapRoom *room;
    ScreenRect *screenArea;
    uint32_t *packet;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 4:
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 5:
                map->screen.room = g_gameplayState.location.bytes.area + 3;
                break;
            case 6:
                map->screen.room = g_gameplayState.location.bytes.area + 6;
                break;
            case 7:
                map->screen.room = g_gameplayState.location.bytes.area + 12;
                break;
            default:
                map->screen.room = g_gameplayState.location.bytes.area + 15;
                break;
        }
        room = &g_flutterMapRooms[map->screen.room];
        map->screen.floor = room->floor;
        map->screen.floorCount = room->floorCount;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = !room->roomNameStyle ? 0x30 : 0x31;
        map->screen.scrollMinX = -96;
        map->screen.scrollMinY = -96;
        map->screen.scrollMaxX = 96;
        map->screen.scrollMaxY = 96;
        x = room->x;
        y = room->y;
        if (room->placer != 0xff) {
            g_flutterMapPlacers[room->placer](&x, &y);
        }
        map->screen.scrollX = x;
        map->screen.scrollY = y;
        map->screen.initialized++;
    } else {
        room = &g_flutterMapRooms[map->screen.room];
        x = room->x;
        y = room->y;
        if (room->placer != 0xff) {
            g_flutterMapPlacers[room->placer](&x, &y);
        }
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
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
    origin.x = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin.y = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    /* Map sprites are positioned with the GPU draw offset. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    ((MenuBackdropTile *)packet)->color = 0x60e0c0a0;
    ((MenuBackdropTile *)packet)->xy = 0xff80ff80;
    ((MenuBackdropTile *)packet)->wh = 0x1000100;
    *packet = PACKET_TAG(packet + 4, 3);
    packet += 4;
    packet = AddMapSpriteList(packet, g_flutterMapFloorSprites[map->screen.floor + room->roomNameStyle]);
    if (map->screen.floor == room->floor) {
        packet = DrawMapPlayerArrow(packet, (int16_t)x, (int16_t)y);
    }
    SetDrawArea((DR_AREA *)packet, screenArea);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = screenArea->x;
    origin.y = screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 3;
    g_nextPacket = packet;
}

/* 0x800FFFD0 */
void DrawMapCommon(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    int roomHeight;
    uint8_t *visited;
    int offsetX;
    int offsetY;
    uint8_t *tiles;
    int roomWidth;
    int row;
    int col;
    int roomIndex;
    uint32_t unvisitedColor;
    uint32_t color;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x4a:
            case 0x55:
                map->screen.room = 0;
                map->screen.scrollMinX = -160;
                map->screen.scrollMinY = -88;
                map->screen.scrollMaxX = 160;
                map->screen.scrollMaxY = 88;
                map->screen.layoutNumber = 7;
                break;
            case 0x4d:
                map->screen.room = 1;
                map->screen.scrollMinX = -184;
                map->screen.scrollMinY = -160;
                map->screen.scrollMaxX = 184;
                map->screen.scrollMaxY = 160;
                map->screen.layoutNumber = 9;
                break;
            case 0x50:
                map->screen.room = 2;
                map->screen.scrollMinX = -208;
                map->screen.scrollMinY = -240;
                map->screen.scrollMaxX = 208;
                map->screen.scrollMaxY = 240;
                map->screen.layoutNumber = 11;
                break;
            default:
                return;
        }
        map->screen.floorCount = 1;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.floor = 0;
        room = &g_commonMapRooms[map->screen.room][g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_commonMapRooms[map->screen.room][g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    g_mapSpriteTexture.components.clut = 0x7fc0;
    unvisitedColor = map->screen.room != 2 ? 0x303030 : 0;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    for (roomIndex = 0; roomIndex < map->screen.layoutNumber; roomIndex++) {
        room = &g_commonMapRooms[map->screen.room][roomIndex];
        firstCell = g_commonMapRoomCells[map->screen.room][roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - g_commonMapFirstCells[map->screen.room]) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (row = 0; row < roomHeight; row++) {
            for (col = 0; col < roomWidth; col++) {
                tileIndex = row * roomWidth + col;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff) {
                    color = (((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) ? COLOR_NEUTRAL : unvisitedColor;
                    if (color != 0) {
                        g_mapSpriteX = col * 16 + g_mapOriginX;
                        g_mapSpriteY = g_mapOriginY - row * 16;
                        next = packet + 4;
                        g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                        g_mapSpriteV = tile & 0xf0;
                        packet[1] = color | 0x7c000000;
                        packet[3] = g_mapSpriteTexture.word;
                        packet[2] = g_mapSpritePositionWord;
                        packet[0] = PACKET_TAG(next, 3);
                        packet = next;
                    }
                }
            }
        }
    }
    packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
    packet = DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                                (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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

/* 0x800F83AC */
void DrawMapNinoRuins(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    int roomHeight;
    uint8_t *visited;
    int offsetX;
    int offsetY;
    int firstRoom;
    int endRoom;
    uint8_t *tiles;
    int roomWidth;
    int y;
    int x;
    int roomIndex;
    uint32_t unvisitedColor;
    uint32_t color;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapItemMarker *marker;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x35:
                map->screen.layoutNumber = 6;
                map->screen.floor = g_gameplayState.location.bytes.area > 2 ? 4 : 0;
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x36:
                map->screen.layoutNumber = 14;
                map->screen.floor = 1;
                map->screen.room = g_gameplayState.location.bytes.area + 6;
                break;
            case 0x37:
                map->screen.layoutNumber = 16;
                map->screen.floor = 2;
                map->screen.room = g_gameplayState.location.bytes.area + 20;
                break;
            default:
                map->screen.layoutNumber = 13;
                map->screen.floor = 3;
                map->screen.room = g_gameplayState.location.bytes.area + 36;
                break;
        }
        map->screen.floorCount = 5;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.scrollMinX = -264;
        map->screen.scrollMinY = -256;
        map->screen.scrollMaxX = 264;
        map->screen.scrollMaxY = 256;
        room = &g_ninoRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_ninoRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    switch (map->screen.floor) {
        case 0:
            firstRoom = 0;
            endRoom = 3;
            break;
        case 1:
            firstRoom = 6;
            endRoom = 20;
            break;
        case 2:
            firstRoom = 20;
            endRoom = 36;
            break;
        case 3:
            firstRoom = 36;
            endRoom = 49;
            break;
        default:
            firstRoom = 3;
            endRoom = 6;
            break;
    }
    unvisitedColor = IsGameFlagSet(FLAG_NINO_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    g_mapSpriteTexture.components.clut = 0x7dc8;
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_ninoRuinsMapRooms[roomIndex];
        firstCell = g_ninoRuinsRoomCells[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - 0x2f1) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (y = 0; y < roomHeight; y++) {
            for (x = 0; x < roomWidth; x++) {
                tileIndex = y * roomWidth + x;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff) {
                    color = (((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) ? COLOR_NEUTRAL : unvisitedColor;
                    if (color != 0) {
                        g_mapSpriteX = x * 16 + g_mapOriginX;
                        g_mapSpriteY = g_mapOriginY - y * 16;
                        next = packet + 4;
                        g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                        g_mapSpriteV = tile & 0xf0;
                        packet[1] = color | 0x7c000000;
                        packet[3] = g_mapSpriteTexture.word;
                        packet[2] = g_mapSpritePositionWord;
                        packet[0] = PACKET_TAG(next, 3);
                        packet = next;
                    }
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = (g_frameCounter >> 1) & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        color |= (color << 8) & 0xff00;
        for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
            room = &g_ninoRuinsMapRooms[roomIndex];
            marker = g_ninoRuinsMapMarkers[roomIndex];
            x = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
            y = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
            while (marker->flag != MAP_MARKERS_END) {
                packet[1] = IsGameFlagSet(marker->flag) == 0 ? color | 0x60000000 : 0x60008080;
                packet[2] = (((marker->x >> 6) - x - 2) & 0xffff) | ((y - (marker->z >> 6) - 2) << 16);
                packet[3] = 0x40004;
                packet[0] = PACKET_TAG(packet + 4, 3);
                packet += 4;
                marker++;
            }
        }
    }
    if (map->screen.room >= firstRoom && map->screen.room < endRoom) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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

void DrawMapNinoRuins_NinoRuinsB(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    int roomHeight;
    uint8_t *visited;
    int offsetX;
    int offsetY;
    int firstRoom;
    int endRoom;
    uint8_t *tiles;
    int roomWidth;
    int y;
    int x;
    int roomIndex;
    uint32_t unvisitedColor;
    uint32_t color;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapItemMarker *marker;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x35:
                map->screen.layoutNumber = 6;
                map->screen.floor = g_gameplayState.location.bytes.area > 2 ? 4 : 0;
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x36:
                map->screen.layoutNumber = 14;
                map->screen.floor = 1;
                map->screen.room = g_gameplayState.location.bytes.area + 6;
                break;
            case 0x37:
                map->screen.layoutNumber = 16;
                map->screen.floor = 2;
                map->screen.room = g_gameplayState.location.bytes.area + 20;
                break;
            default:
                map->screen.layoutNumber = 13;
                map->screen.floor = 3;
                map->screen.room = g_gameplayState.location.bytes.area + 36;
                break;
        }
        map->screen.floorCount = 5;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.scrollMinX = -264;
        map->screen.scrollMinY = -256;
        map->screen.scrollMaxX = 264;
        map->screen.scrollMaxY = 256;
        room = &g_ninoRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_ninoRuinsMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    switch (map->screen.floor) {
        case 0:
            firstRoom = 0;
            endRoom = 3;
            break;
        case 1:
            firstRoom = 6;
            endRoom = 20;
            break;
        case 2:
            firstRoom = 20;
            endRoom = 36;
            break;
        case 3:
            firstRoom = 36;
            endRoom = 49;
            break;
        default:
            firstRoom = 3;
            endRoom = 6;
            break;
    }
    unvisitedColor = IsGameFlagSet(FLAG_NINO_RUINS_FULL_MAP) != 0 ? 0x303030 : 0;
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    g_mapSpriteTexture.components.clut = 0x7dc8;
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_ninoRuinsMapRooms[roomIndex];
        firstCell = g_ninoRuinsRoomCells[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - 0x2f1) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (y = 0; y < roomHeight; y++) {
            for (x = 0; x < roomWidth; x++) {
                tileIndex = y * roomWidth + x;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff) {
                    color = (((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) ? COLOR_NEUTRAL : unvisitedColor;
                    if (color != 0) {
                        g_mapSpriteX = x * 16 + g_mapOriginX;
                        g_mapSpriteY = g_mapOriginY - y * 16;
                        next = packet + 4;
                        g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                        g_mapSpriteV = tile & 0xf0;
                        packet[1] = color | 0x7c000000;
                        packet[3] = g_mapSpriteTexture.word;
                        packet[2] = g_mapSpritePositionWord;
                        packet[0] = PACKET_TAG(next, 3);
                        packet = next;
                    }
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_MAP_ITEM_MARKERS) != 0) {
        color = (g_frameCounter >> 1) & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        color |= (color << 8) & 0xff00;
        for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
            room = &g_ninoRuinsMapRooms[roomIndex];
            marker = g_ninoRuinsBNinoRuinsMapMarkers[roomIndex];
            x = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
            y = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
            while (marker->flag != MAP_MARKERS_END) {
                packet[1] = IsGameFlagSet(marker->flag) == 0 ? color | 0x60000000 : 0x60008080;
                packet[2] = (((marker->x >> 6) - x - 2) & 0xffff) | ((y - (marker->z >> 6) - 2) << 16);
                packet[3] = 0x40004;
                packet[0] = PACKET_TAG(packet + 4, 3);
                packet += 4;
                marker++;
            }
        }
    }
    if (map->screen.room >= firstRoom && map->screen.room < endRoom) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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

/* 0x800FB008 */
MapScreenRoom g_saulKadaMapRooms[21] = {
    /* 0 */ { 0, 0, 0, 0, 153, 203 },
    /* 1 */ { 0, 0, 0, 0, 98, 203 },
    /* 2 */ { 0, 0, 0, 0, 114, 154 },
    /* 3 */ { 0, 0, 0, 0, 114, 138 },
    /* 4 */ { 0, 0, 0, 0, 91, 107 },
    /* 5 */ { 0, 0, 0, 0, 90, 102 },
    /* 6 */ { 0, 0, 1, 0, 96, 100 },
    /* 7 */ { 0, 0, 1, 0, 94, 104 },
    /* 8 */ { 0, 0, 1, 0, 95, 97 },
    /* 9 */ { 0, 0, 0, 0, 121, 121 },
    /* 10 */ { 0, 0, 0, 0, 122, 118 },
    /* 11 */ { 0, 0, 1, 0, 129, 113 },
    /* 12 */ { 0, 0, 1, 0, 132, 113 },
    /* 13 */ { 0, 0, 1, 0, 142, 117 },
    /* 14 */ { 0, 0, 0, 0, 86, 83 },
    /* 15 */ { 0, 0, 0, 0, 84, 65 },
    /* 16 */ { 0, 0, 0, 0, 93, 69 },
    /* 17 */ { 0, 0, 0, 0, 107, 75 },
    /* 18 */ { 0, 0, 0, 0, 115, 92 },
    /* 19 */ { 0, 0, 0, 0, 116, 108 },
    /* 20 */ { 0, 0, 0, 0, 117, 120 },
};

/* 0x800F5E28 */
void DrawMapSaulKadaIsland(void)
{
    int x;
    int y;
    MapScreenRoom *room;
    ScreenRect *screenArea;
    uint32_t *ot;
    uint32_t *packet;
    MapPointWord *mapOrigin;
    ScreenRect mapArea;
    struct {
        uint16_t x, y;
    } origin;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;

    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x48:
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x29:
                map->screen.room = g_gameplayState.location.bytes.area + 2;
                break;
            case 0x2a:
                map->screen.room = g_gameplayState.location.bytes.area + 4;
                break;
            case 0x2b:
                map->screen.room = g_gameplayState.location.bytes.area + 9;
                break;
            case 0x2c:
                map->screen.room = 13;
                break;
            case 0x3b:
                map->screen.room = g_gameplayState.location.bytes.area + 14;
                break;
            case 0x3c:
                map->screen.room = g_gameplayState.location.bytes.area + 16;
                break;
            default:
                return;
        }
        map->screen.floorCount = 1;
        map->screen.lastFloor = 0xff;
        map->screen.scrollMaxY = 256;
        map->screen.scrollMaxX = 256;
        map->screen.floor = 0;
        map->screen.roomNameStyle = 0;
        map->screen.scrollMinY = 0;
        map->screen.scrollMinX = 0;
        room = &g_saulKadaMapRooms[map->screen.room];
        if (room->width != 0) {
            x = room->mapX;
            y = room->mapY;
        } else {
            x = room->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
            y = room->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
        }
        map->screen.scrollX = x;
        map->screen.scrollY = y;
        map->screen.initialized++;
    } else {
        room = &g_saulKadaMapRooms[map->screen.room];
        if (room->width != 0) {
            x = room->mapX;
            y = room->mapY;
        } else {
            x = room->mapX + (((g_player.position.components.x.parts.units + 0x8000) >> 9) - g_mapCellMinX);
            y = room->mapY - (((g_player.position.components.z.parts.units + 0x8000) >> 9) - g_mapCellMinZ);
        }
    }
    if (map->runtime.selectedMarker != 0) {
        map->screen.scrollX = map->runtime.selectedMarker[2];
        map->screen.scrollY = map->runtime.selectedMarker[3];
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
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
    origin.x = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin.y = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    /* The GPU draw offset positions every marker. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    mapOrigin = &g_mapOrigin;
    mapOrigin->point.x = 0;
    PRIM_RGBC((SPRT *)packet) = 0x64808080;
    PRIM_UV((SPRT *)packet) = 0x7fc00000;
    g_mapOriginY = 0;
    PRIM_WH((SPRT *)packet) = 0x1000100;
    PRIM_XY((SPRT *)packet, 0) = mapOrigin->word;
    *packet = PACKET_TAG(packet + 5, 4);
    packet += 5;
    if (g_gameplayState.storyProgress < 13) {
        packet = DrawMapIcon(packet, 172, 190, 7);
    } else {
        packet = DrawMapIcon(packet, 125, 99, 6);
    }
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
    origin.x = screenArea->x;
    origin.y = screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 3;
    g_nextPacket = packet;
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

/* 0x800FCDC8 */
void DrawMapAbandonedMine(void)
{
    ScreenRect mapArea;
    int16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    int roomHeight;
    uint8_t *visited;
    uint32_t unvisitedColor;
    uint32_t firstRoom;
    uint32_t endRoom;
    int offsetX;
    int offsetY;
    uint8_t *tiles;
    int roomWidth;
    int y;
    int x;
    uint32_t roomIndex;
    uint32_t color;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        if (g_gameplayState.location.bytes.area < 5) {
            map->screen.floor = 0;
        } else if (g_gameplayState.location.bytes.area < 10) {
            map->screen.floor = 1;
        } else {
            map->screen.floor = 2;
        }
        map->screen.floorCount = 3;
        map->screen.lastFloor = 0xff;
        map->screen.scrollMinX = -224;
        map->screen.scrollMinY = -160;
        map->screen.scrollMaxX = 224;
        map->screen.scrollMaxY = 160;
        room = &g_abandonedMineMapRooms[g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_abandonedMineMapRooms[g_gameplayState.location.bytes.area];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    switch (map->screen.floor) {
        case 0:
            firstRoom = 0;
            endRoom = 5;
            break;
        case 1:
            firstRoom = 5;
            endRoom = 10;
            break;
        default:
            firstRoom = 10;
            endRoom = 13;
            break;
    }
    unvisitedColor = map->screen.floor == 0 ? 0x303030 : 0;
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + 13]);
    g_mapSpriteTexture.components.clut = 0x7fc0;
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_abandonedMineMapRooms[roomIndex];
        firstCell = g_abandonedMineRoomVisitStarts[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - 0x1bc) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (y = 0; y < roomHeight; y++) {
            for (x = 0; x < roomWidth; x++) {
                tileIndex = y * roomWidth + x;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff) {
                    color = (((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) ? COLOR_NEUTRAL : unvisitedColor;
                    if (color != 0) {
                        g_mapSpriteX = x * 16 + g_mapOriginX;
                        g_mapSpriteY = g_mapOriginY - y * 16;
                        next = packet + 4;
                        g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                        g_mapSpriteV = tile & 0xf0;
                        packet[1] = color | 0x7c000000;
                        packet[3] = g_mapSpriteTexture.word;
                        packet[2] = g_mapSpritePositionWord;
                        packet[0] = PACKET_TAG(next, 3);
                        packet = next;
                    }
                }
            }
        }
    }
    if (map->screen.floor == g_abandonedMineAreaFloors[g_gameplayState.location.bytes.area]) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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

/* 0x800FE9FC */
void DrawMapDefenseArea(void)
{
    ScreenRect mapArea;
    int16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    int roomHeight;
    uint8_t *visited;
    int offsetX;
    int offsetY;
    int firstRoom;
    int endRoom;
    uint8_t *tiles;
    int roomWidth;
    int y;
    int x;
    int roomIndex;
    uint32_t unvisitedColor;
    uint32_t color;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapItemMarker *marker;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        if (g_gameplayState.location.bytes.stage == 0x41) {
            map->screen.layoutNumber = 15;
            map->screen.floor = 1;
            map->screen.room = g_gameplayState.location.bytes.area;
        } else {
            map->screen.layoutNumber = 16;
            map->screen.floor = 0;
            map->screen.room = g_gameplayState.location.bytes.area + 15;
        }
        map->screen.floorCount = 2;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x10;
        map->screen.scrollMinX = -312;
        map->screen.scrollMinY = -288;
        map->screen.scrollMaxX = 312;
        map->screen.scrollMaxY = 288;
        room = &g_defenseAreaMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_defenseAreaMapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    if (map->screen.floor == 1) {
        firstRoom = 0;
        endRoom = 15;
    } else {
        firstRoom = 15;
        endRoom = 31;
    }
    unvisitedColor = IsGameFlagSet(FLAG_DEFENSE_AREA_FULL_MAP) != 0 ? 0x303030 : 0;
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1d, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    g_mapSpriteTexture.components.clut = 0x7fc0;
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_defenseAreaMapRooms[roomIndex];
        firstCell = g_defenseAreaRoomCells[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - 0x3a7) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (y = 0; y < roomHeight; y++) {
            for (x = 0; x < roomWidth; x++) {
                tileIndex = y * roomWidth + x;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff) {
                    color = (((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) ? COLOR_NEUTRAL : unvisitedColor;
                    if (color != 0) {
                        g_mapSpriteX = x * 16 + g_mapOriginX;
                        g_mapSpriteY = g_mapOriginY - y * 16;
                        next = packet + 4;
                        g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                        g_mapSpriteV = tile & 0xf0;
                        packet[1] = color | 0x7c000000;
                        packet[3] = g_mapSpriteTexture.word;
                        packet[2] = g_mapSpritePositionWord;
                        packet[0] = PACKET_TAG(next, 3);
                        packet = next;
                    }
                }
            }
        }
    }
    if (IsGameFlagSet(FLAG_DEFENSE_AREA_MAP_ITEM_MARKERS) != 0) {
        color = (g_frameCounter >> 1) & 0x1f;
        color = color <= 16 ? color * 8 + 0x7f : 0xff - (color - 16) * 8;
        color |= (color << 8) & 0xff00;
        for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
            room = &g_defenseAreaMapRooms[roomIndex];
            marker = g_defenseAreaMapMarkers[roomIndex];
            x = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
            y = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
            while (marker->flag != MAP_MARKERS_END) {
                packet[1] = IsGameFlagSet(marker->flag) == 0 ? color | 0x60000000 : 0x60008080;
                packet[2] = (((marker->x >> 6) - x - 2) & 0xffff) | ((y - (marker->z >> 6) - 2) << 16);
                packet[3] = 0x40004;
                packet[0] = PACKET_TAG(packet + 4, 3);
                packet += 4;
                marker++;
            }
        }
    }
    if (map->screen.room >= firstRoom && map->screen.room < endRoom) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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

/* 0x800F7614 */
void DrawElysiumMinimapByPosition(Minimap *minimap)
{
    ScreenRect *screenArea;
    uint32_t *ot;
    ScreenRect mapArea;
    struct {
        uint16_t x, y;
    } origin;
    uint32_t *packet;
    int playerX;
    int playerY;
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[2];
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = minimap->position.halves.x;
    mapArea.y = screenArea->y + 24;
    mapArea.w = mapArea.h = 72;
    SetDrawArea((DR_AREA *)packet, &mapArea);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1b, 0);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    ((MenuBackdropTile *)packet)->color = 0x62808080;
    ((MenuBackdropTile *)packet)->xy = (minimap->position.halves.x & 0xffff) | 0x180000;
    ((MenuBackdropTile *)packet)->wh = 0x480048;
    ((MenuBackdropTile *)packet)->tag = PACKET_TAG(packet + 4, 3);
    packet += 4;
    playerX = g_playerEntity.position.components.x.parts.units >> 6;
    playerY = -(g_playerEntity.position.components.z.parts.units >> 6);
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
    MinimapScroll(6, 0, 0, -0x5c, 0x5c, -0x5c, 0x5c); /* frame interpolation */
    origin.x = -g_mapOriginX + minimap->position.halves.x + 36;
    origin.y = -g_mapOriginY + 60 + screenArea->y;
    /* Sprite and arrow positions are relative to the GPU draw offset. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    BeginMinimapPart(packet, 0); /* frame interpolation */
    PRIM_RGBC((SPRT *)packet) = 0x66a0a0a0;
    PRIM_XY((SPRT *)packet, 0) = 0xff80ff80;
    PRIM_UV((SPRT *)packet) = 0x7f800000;
    PRIM_WH((SPRT *)packet) = 0x1000100;
    ((SPRT *)packet)->tag = PACKET_TAG(packet + 5, 4);
    BeginMinimapPart(packet + 5, 1); /* frame interpolation */
    packet = DrawMapPlayerArrow(packet + 5, playerX, playerY);
    EndMinimapPart(packet); /* frame interpolation */
    SetDrawArea((DR_AREA *)packet, screenArea);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = screenArea->x;
    origin.y = screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    packet[0] = *ot | 0x2000000;
    packet += 3;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x800F2DB4 */
void DrawMapMotherZone(void)
{
    ScreenRect mapArea;
    uint16_t origin[2];
    ScreenRect *screenArea;
    uint32_t *ot;
    int roomHeight;
    uint8_t *visited;
    int offsetX;
    int offsetY;
    uint8_t *tiles;
    int roomWidth;
    int row;
    int col;
    int roomIndex;
    int firstRoom;
    int endRoom;
    uint32_t *packet;
    uint32_t *next;
    int firstCell;
    uint8_t tile;
    int tileIndex;
    MapScreenRoom *room;
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (map->screen.initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x43:
                map->screen.layoutNumber = 5;
                map->screen.floor = 0;
                map->screen.room = g_gameplayState.location.bytes.area;
                break;
            case 0x58:
                map->screen.layoutNumber = 5;
                map->screen.floor = 1;
                map->screen.room = g_gameplayState.location.bytes.area + 5;
                break;
            case 0x44:
                map->screen.layoutNumber = 5;
                map->screen.floor = 2;
                map->screen.room = g_gameplayState.location.bytes.area + 10;
                break;
            case 0x45:
                map->screen.layoutNumber = 6;
                map->screen.floor = 3;
                map->screen.room = g_gameplayState.location.bytes.area + 15;
                break;
            default:
                map->screen.layoutNumber = 5;
                map->screen.floor = 4;
                map->screen.room = g_currentArea + 21;
                break;
        }
        map->screen.floorCount = 5;
        map->screen.lastFloor = 0xff;
        map->screen.roomNameStyle = 0x13;
        map->screen.scrollMinX = -256;
        map->screen.scrollMinY = -208;
        map->screen.scrollMaxX = 256;
        map->screen.scrollMaxY = 208;
        room = &g_motherZoneMinimapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
        map->screen.initialized++;
        map->screen.scrollX = (g_playerEntity.position.components.x.parts.units >> 6) - offsetX;
        map->screen.scrollY = offsetY - (g_playerEntity.position.components.z.parts.units >> 6);
    } else {
        room = &g_motherZoneMinimapRooms[map->screen.room];
        offsetX = (((room->cellX + 1 + room->width) * 512 - 32768) >> 6) - room->mapX;
        offsetY = (((room->cellZ + 1 + room->height) * 512 - 32768) >> 6) + room->mapY;
    }
    ClampMapScroll();
    map->screen.lastFloor = map->screen.floor;
    switch (map->screen.floor) {
        case 0:
            firstRoom = 0;
            endRoom = 5;
            break;
        case 1:
            firstRoom = 5;
            endRoom = 10;
            break;
        case 2:
            firstRoom = 10;
            endRoom = 15;
            break;
        case 3:
            firstRoom = 15;
            endRoom = 21;
            break;
        default:
            firstRoom = 21;
            endRoom = 26;
            break;
    }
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
    SetDrawMode((DR_MODE *)packet, 1, 1, 0xc, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin[0] = -map->screen.scrollX + map->screen.windowX + (map->screen.windowW >> 1);
    origin[1] = -map->screen.scrollY + map->screen.windowY + (map->screen.windowH >> 1) + screenArea->y;
    SetDrawOffset((DR_OFFSET *)packet, origin);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    tiles = (uint8_t *)(g_mapData + g_mapData[2 + map->screen.layoutNumber]);
    g_mapSpriteTexture.components.clut = 0x7fc0;
    for (roomIndex = firstRoom; roomIndex < endRoom; roomIndex++) {
        room = &g_motherZoneMinimapRooms[roomIndex];
        firstCell = g_motherZoneRoomCells[roomIndex];
        visited = &g_collisionWorkspace[firstCell];
        firstCell = (firstCell - 0x431) * 8;
        roomWidth = room->width;
        roomHeight = room->height;
        g_mapOriginX = room->mapX - roomWidth * 8;
        g_mapOriginY = room->mapY + (roomHeight * 8 - 16);
        for (row = 0; row < roomHeight; row++) {
            for (col = 0; col < roomWidth; col++) {
                tileIndex = row * roomWidth + col;
                tile = (tiles + (uint16_t)firstCell)[tileIndex];
                if (tile != 0xff && ((visited[tileIndex >> 3] >> (tileIndex & 7)) & 1) != 0) {
                    g_mapSpriteX = col * 16 + g_mapOriginX;
                    g_mapSpriteY = g_mapOriginY - row * 16;
                    next = packet + 4;
                    g_mapSpriteTexture.components.u = (tile & 0xf) * 16;
                    g_mapSpriteV = tile & 0xf0;
                    packet[1] = 0x7c808080;
                    packet[3] = g_mapSpriteTexture.word;
                    packet[2] = g_mapSpritePositionWord;
                    packet[0] = PACKET_TAG(next, 3);
                    packet = next;
                }
            }
        }
    }
    if (map->screen.room >= firstRoom && map->screen.room < endRoom) {
        packet = DrawEntranceMarker(packet, (g_minimapRuntimeState.entrance.halves.x >> 6) - offsetX,
                                    offsetY - (g_minimapRuntimeState.entrance.halves.z >> 6));
        packet =
            DrawMapPlayerArrow(packet, (int16_t)((g_playerEntity.position.components.x.parts.units >> 6) - offsetX),
                               (int16_t)(offsetY - (g_playerEntity.position.components.z.parts.units >> 6)));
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
