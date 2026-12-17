#include "ps1_libgpu.h"
#include "callbacks_entity.h"
#include "controller.h"
#include "dialogue_event.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "message_window.h"
#include "model_animation.h"
#include "nino_island_map_sprite_data.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "world_functions.h"
#include "world_map_marker_data.h"
#include "calbania_island_map.h"
#include "flutter_map.h"
#include "render_functions.h"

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
