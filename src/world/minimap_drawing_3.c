#include "ps1_libgpu.h"
#include "entity.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "map_page_menu.h"
#include "menu_backdrop.h"
#include "menu_drawing_data.h"
#include "packet_tags.h"
#include "render_functions.h"
#include "sulphur_bottom_map.h"
#include "world_functions.h"
#include "draw_env.h"
#include "game_functions.h"
#include "gameplay_state.h"
#include "map_render_state.h"
#include "map_rooms.h"
#include "minimap_markers.h"
#include "minimap_runtime_state.h"
#include "minimap_tiles.h"
#include "kito_caverns_map.h"
#include "save_state_views.h"
#include "world_map_marker_data.h"
#include "pokte_caverns_map.h"

/* 0x800EB530 */
SulphurBottomRoomOffset g_sulphurBottomMapRooms[12] = {
    { 0, 44, 0 },   { -28, 28, 1 }, { -28, 52, 1 }, { 28, 60, 1 }, { 0, 44, 0 },   { 16, -20, 0 },
    { 10, -76, 0 }, { -28, 28, 1 }, { -28, 52, 1 }, { 28, 60, 1 }, { -12, 28, 0 }, { -77, -36, 1 },
};

/* 0x800EA388 */
void DrawMapSulphurBottom(void)
{
    int y;
    int x;
    SulphurBottomRoomOffset *room;
    ScreenRect *screenArea;
    uint32_t *ot;
    uint32_t *packet;
    ScreenRect mapArea;
    struct {
        uint16_t x, y;
    } origin;
    MapScreen *mapScreen = &g_mapScreenState;
    if (mapScreen->initialized == 0) {
        switch (g_gameplayState.location.bytes.stage) {
            case 0x3d:
                mapScreen->room = g_gameplayState.location.bytes.area;
                break;
            case 0x3e:
                mapScreen->room = g_gameplayState.location.bytes.area + 4;
                break;
            default:
                mapScreen->room = g_gameplayState.location.bytes.area + 10;
                break;
        }
        room = &g_sulphurBottomMapRooms[mapScreen->room];
        mapScreen->floor = g_gameplayState.location.bytes.stage - 0x3d;
        mapScreen->floorCount = 3;
        mapScreen->lastFloor = 0xff;
        mapScreen->roomNameStyle = 0x30;
        mapScreen->scrollMinX = -96;
        mapScreen->scrollMinY = -112;
        mapScreen->scrollMaxX = 96;
        mapScreen->scrollMaxY = 112;
        if (room->flag != 0) {
            x = room->x;
            y = room->y;
        } else {
            x = (g_playerEntity.position.components.x.parts.units >> 5) + room->x;
            y = room->y - (g_playerEntity.position.components.z.parts.units >> 5);
        }
        mapScreen->scrollX = x;
        mapScreen->scrollY = y;
        mapScreen->initialized++;
    } else {
        room = &g_sulphurBottomMapRooms[mapScreen->room];
        if (room->flag != 0) {
            x = room->x;
            y = room->y;
        } else {
            x = (g_playerEntity.position.components.x.parts.units >> 5) + room->x;
            y = room->y - (g_playerEntity.position.components.z.parts.units >> 5);
        }
    }
    ClampMapScroll();
    mapScreen->lastFloor = mapScreen->floor;
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    screenArea = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
    mapArea.x = mapScreen->windowX;
    mapArea.y = mapScreen->windowY + screenArea->y;
    mapArea.w = mapScreen->windowW;
    mapArea.h = mapScreen->windowH;
    SetDrawArea((DR_AREA *)packet, &mapArea);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x9c, 0);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    origin.x = -mapScreen->scrollX + mapScreen->windowX + (mapScreen->windowW >> 1);
    origin.y = -mapScreen->scrollY + mapScreen->windowY + (mapScreen->windowH >> 1) + screenArea->y;
    /* The GPU draw offset positions every map sprite. */
    SetDrawOffset((DR_OFFSET *)packet, &origin.x);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    ((MenuBackdropTile *)packet)->color = 0x60686038;
    ((MenuBackdropTile *)packet)->xy = 0xff80ff80;
    ((MenuBackdropTile *)packet)->wh = 0x1000100;
    ((MenuBackdropTile *)packet)->tag = PACKET_TAG(packet + 4, 3);
    packet = AddSulphurBottomMapSprites(packet + 4, g_sulphurBottomMapFloorSprites[mapScreen->floor], 0x808080);
    if (mapScreen->floor == 2) {
        PRIM_RGBC((POLY_FT4 *)packet) = 0x2c808080;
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
    if (mapScreen->floor == g_gameplayState.location.bytes.stage - 0x3d) {
        packet = DrawMapPlayerArrow(packet, (int16_t)x, (int16_t)y);
    }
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
