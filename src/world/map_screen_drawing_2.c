#include "ps1_libgpu.h"
#include "game_globals.h"
#include "elysium_map.h"
#include "gameplay_state.h"
#include "manda_island_map.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "menu_drawing_data.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "world_functions.h"
#include "draw_env.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "nino_island_minimap.h"
#include "minimap_tiles.h"
#include "map_cell_grid.h"
#include "world_map_marker_data.h"
#include "pokte_caverns_map.h"
#include "map_page_menu.h"
#include "minimap_markers.h"
#include "map_streams.h"
#include "save_state_views.h"
#include "render_functions.h"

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
