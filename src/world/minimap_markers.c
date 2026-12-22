#include "angles.h"
#include "auto_nav.h"
#include "auto_nav_functions.h"
#include "entity.h"
#include "fixed_point.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgte.h"
#include "map_trigger_search.h"
#include "map_window_constants.h"
#include "minimap_markers.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "ps1_libgpu.h"
#include "ps1_libgte.h"
#include "sulphur_bottom_deck_effect_data.h"
#include "world_functions.h"
#include <INLINE_C.H>

/* 0x800BB4E8 */
uint32_t *DrawMapPlayerArrow(uint32_t *packet, int x, int y)
{
    struct {
        int32_t matrix[8];
        VECTOR transformed;
        SVECTOR vertices[3];
        uint32_t packed[3];
    } work;
    uint32_t i;
    int ix;
    int iy;
    SVECTOR *vertices;
    uint32_t *packed;
    VECTOR *transformed;
    POLY_G3 *arrow;
    LINE_F4 *outline;
    Player *player = &g_player;
    uint32_t *drawn; /* native UI */

    work.matrix[0] = 4096;
    work.matrix[1] = 0;
    work.matrix[2] = 4096;
    work.matrix[3] = 0;
    work.matrix[4] = 4096;
    work.matrix[5] = 0;
    work.matrix[6] = 0;
    work.matrix[7] = 0;
    RotMatrixY(player->rotationOffset.heading - player->rotation.heading, (MATRIX *)work.matrix);
    gte_SetRotMatrix(work.matrix);
    gte_SetTransMatrix(work.matrix);
    work.vertices[0].x = 0;
    work.vertices[0].y = 0;
    work.vertices[0].z = 192;
    work.vertices[1].x = -96;
    work.vertices[1].y = 0;
    work.vertices[1].z = -160;
    work.vertices[2].x = 96;
    work.vertices[2].y = 0;
    work.vertices[2].z = -160;
    i = 0;
    transformed = &work.transformed;
    ix = (int16_t)x;
    iy = (int16_t)y;
    vertices = work.vertices;
    packed = work.packed;
    while (i < 3) {
        gte_ldv0(&vertices[i]);
        gte_rt();
        gte_stlvnl(transformed);
        packed[i] = (((work.transformed.x >> 5) + ix) & 0xFFFF) | ((uint32_t)((work.transformed.z >> 5) + iy) << 16);
        i++;
    }
    drawn = DrawMinimapArrowUI(packet, x, y, player->rotationOffset.heading - player->rotation.heading); /* native UI */
    if (drawn) /* native UI */
        return drawn; /* native UI */
    arrow = (POLY_G3 *)packet;
    PRIM_RGBC(arrow) = 0x30FFFF3Fu;
    PRIM_XY(arrow, 0) = work.packed[0];
    PRIM_VERTEX_COLOR(arrow, 1) = 0x00FF3F00u;
    PRIM_XY(arrow, 1) = work.packed[1];
    PRIM_VERTEX_COLOR(arrow, 2) = 0x00FF3F00u;
    PRIM_XY(arrow, 2) = work.packed[2];
    arrow->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G3), 6);
    packet += GPU_PACKET_WORDS(POLY_G3);
    outline = (LINE_F4 *)packet;
    PRIM_RGBC(outline) = 0x4C804040u;
    PRIM_XY(outline, 0) = work.packed[0];
    PRIM_XY(outline, 1) = work.packed[1];
    PRIM_XY(outline, 2) = work.packed[2];
    PRIM_XY(outline, 3) = work.packed[0];
    outline->pad = 0x55555555u;
    outline->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(LINE_F4), 6);
    return packet + GPU_PACKET_WORDS(LINE_F4);
}

/* 0x800BB0A8 */
void InitializeInteractionRenderState(void)
{
    g_minimapRuntimeState.flags.word = 0;
    g_minimapRuntimeState.startup.word = 0;
    g_minimapRuntimeState.position.word = 0;
    g_minimapRuntimeState.entrance.word = 0;
    g_minimapRuntimeState.areaEntranceHeading.word = 0;
    g_minimapRuntimeState.unusedAreaEntranceValue = 0;
    g_minimapRuntimeState.stage.word = 0;
    g_mapScreenRuntimeState.state = 0;
    g_mapScreenRuntimeState.initialized = 0;
    g_mapScreenRuntimeState.floor.word = 0;
    g_mapScreenRuntimeState.scroll = 0;
    g_mapScreenRuntimeState.scrollMinX = 0;
    g_mapScreenRuntimeState.scrollMaxX = 0x1000100;
    g_mapScreenRuntimeState.windowRect = 0x240058;
    g_mapScreenRuntimeState.windowW = MAP_WINDOW_DEFAULT_SIZE;
    g_mapScreenRuntimeState.selectedMarker = 0;
    g_mapScreenRuntimeState.autoNavMarker = 0;
    g_mapScreenRuntimeState.unusedMapMarkerValue = 0;
}

/* 0x800BBB34 */
uint32_t *DrawAutoNavMarker(uint32_t *packet, int x, int y, int alternate)
{
    uint32_t frame;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0xd, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    if (alternate == 0) {
        packet[1] = 0x7c808080;
        packet[2] = (x & 0xffff) | ((uint32_t)y << 16);
        packet[3] = 0x7fd3a8b0;
        *packet = PACKET_TAG(packet + 4, 3);
        packet += 4;
    } else {
        packet[1] = 0x64808080;
        packet[2] = (x & 0xffff) | (((uint32_t)y << 16) - 0xc0000);
        if (g_ticksPerFrame == 1)
            frame = (((uint32_t)g_frameCounter >> 1) / 3) & 3;
        else
            frame = ((uint32_t)g_frameCounter / 3) & 3;
        switch (frame) {
            case 0:
                packet[3] = 0x7fd39088;
                packet[4] = 0x100010;
                break;
            case 1:
                packet[3] = 0x7fd39098;
                packet[4] = 0x100010;
                break;
            case 2:
                packet[3] = 0x7fd390a8;
                packet[4] = 0x100008;
                break;
            default:
                packet[3] = 0x7fd390b0;
                packet[4] = 0x100008;
                break;
        }
        *packet = PACKET_TAG(packet + 5, 4);
        packet += 5;
    }
    return packet;
}

/* 0x800BB8E4 */
uint32_t *DrawMapIcon(uint32_t *packet, short centerX, short centerY, uint32_t icon)
{
    if ((icon & 4) != 0) {
        SetDrawMode((DR_MODE *)packet, 1, 1, 0xd, 0);
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet += 3;
        packet[1] = (icon & 8) != 0 ? 0x76808080 : 0x74808080;
        packet[2] = ((centerX - 4) & 0xffff) | ((uint32_t)(centerY - 4) << 16 & 0xffff0000);
        packet[3] = ((icon & 3) * 8 + 0xb0) | 0x7fd3a000;
        packet[0] = PACKET_TAG(packet + 4, 3);
        packet += 4;
    } else {
        packet[1] = (icon & 8) != 0 ? 0x2e808080 : 0x2c808080;
        packet[2] = ((centerX - 12) & 0xffff) | ((uint32_t)(centerY - 12) << 16 & 0xffff0000);
        packet[4] = ((centerX + 12) & 0xffff) | ((uint32_t)(centerY - 12) << 16 & 0xffff0000);
        packet[6] = ((centerX - 12) & 0xffff) | ((uint32_t)(centerY + 12) << 16 & 0xffff0000);
        packet[8] = ((centerX + 12) & 0xffff) | ((uint32_t)(centerY + 12) << 16 & 0xffff0000);
        switch (icon & 3) {
            case 0:
                packet[3] = 0x7fd388b8;
                packet[5] = 0xd88cf;
                packet[7] = 0x9fb8;
                packet[9] = 0x9fcf;
                break;
            case 1:
                packet[5] = 0xd88b8;
                packet[9] = 0x88cf;
                packet[3] = 0x7fd39fb8;
                packet[7] = 0x9fcf;
                break;
            case 2:
                packet[9] = 0x88b8;
                packet[7] = 0x88cf;
                packet[5] = 0xd9fb8;
                packet[3] = 0x7fd39fcf;
                break;
            default:
                packet[7] = 0x88b8;
                packet[3] = 0x7fd388cf;
                packet[9] = 0x9fb8;
                packet[5] = 0xd9fcf;
                break;
        }
        packet[0] = PACKET_TAG(packet + 10, 9);
        packet += 10;
    }
    return packet;
}

/* 0x800BB6F4 */
uint32_t *DrawEntranceMarker(uint32_t *packet, short x, short y)
{
    uint32_t tip;
    uint32_t corner1;
    uint32_t corner2;
    uint32_t color;
    switch (g_minimapRuntimeState.areaEntranceHeading.heading) {
        case 0:
            tip = ((y + 6) << 16) | (x & 0xffff);
            corner1 = ((y - 5) << 16) | ((x - 3) & 0xffff);
            corner2 = ((y - 5) << 16) | ((x + 3) & 0xffff);
            break;
        case ANGLE_90:
            tip = (y << 16) | ((x - 6) & 0xffff);
            corner1 = ((y - 3) << 16) | ((x + 5) & 0xffff);
            corner2 = ((y + 3) << 16) | ((x + 5) & 0xffff);
            break;
        case ANGLE_180:
            tip = ((y - 6) << 16) | (x & 0xffff);
            corner1 = ((y + 5) << 16) | ((x + 3) & 0xffff);
            corner2 = ((y + 5) << 16) | ((x - 3) & 0xffff);
            break;
        default:
            tip = (y << 16) | ((x + 6) & 0xffff);
            corner1 = ((y + 3) << 16) | ((x - 5) & 0xffff);
            corner2 = ((y - 3) << 16) | ((x - 5) & 0xffff);
            break;
    }
    color = (g_ticksPerFrame == 1 ? g_frameCounter >> 1 : g_frameCounter) & 0x1f;
    color = color <= 16 ? color * 8 + 0x7f : 255 - (color - 16) * 8;
    color |= ((color << 6) & 0xff00) | ((color << 15) & 0xff0000);
    packet[1] = color | 0x30000000;
    packet[2] = tip;
    packet[3] = color;
    packet[4] = corner1;
    packet[5] = color;
    packet[6] = corner2;
    packet[0] = PACKET_TAG(packet + 7, 6);
    return packet + 7;
}

typedef union MapScreenRuntimeData {
    MapScreenRuntimeState state;
    struct {
        uint8_t _00[3];
        uint8_t autoNavMarkerShown;
    } bytes;
} MapScreenRuntimeData;

#define MAP_SCREEN_DATA ((MapScreenRuntimeData *)&g_mapScreenRuntimeState)

/* 0x800BB11C */
void ResetMapMarkers(void)
{
    MapScreenRuntimeData *map;
    AutoNav *autoNav;
    int state;

    map = MAP_SCREEN_DATA;
    autoNav = &g_autoNav;
    g_minimapRuntimeState.flags.word = 0;
    g_minimapRuntimeState.position.word = 0;
    g_minimapRuntimeState.position.halves.x = -136;
    g_minimapRuntimeState.startup.word = 0;
    g_minimapRuntimeState.unusedAreaEntranceValue = 0;
    g_minimapRuntimeState.stage.word = 0;
    g_minimapRuntimeState.areaEntranceHeading.heading = g_player.rotation.heading & 0xc00;
    g_minimapRuntimeState.entrance.halves.x = g_player.position.components.x.parts.units;
    g_minimapRuntimeState.entrance.halves.z = g_player.position.components.z.parts.units;
    state = GetAutoNavState();
    if (state == 1) {
        map->state.autoNavMarker = FindAutoNavMarker(autoNav->routeState.bytes.stage, autoNav->routeState.bytes.area);
        map->bytes.autoNavMarkerShown = state;
        return;
    }
    map->state.autoNavMarker = 0;
    map->bytes.autoNavMarkerShown = 0;
}

/* 0x800BB1D8 */
void UpdateAutoNavMarker(void)
{
    MapScreenRuntimeData *map;
    AutoNav *autoNav;
    int state;

    map = MAP_SCREEN_DATA;
    autoNav = &g_autoNav;
    state = GetAutoNavState();
    if (state == 1) {
        map->state.autoNavMarker = FindAutoNavMarker(autoNav->routeState.bytes.stage, autoNav->routeState.bytes.area);
        map->bytes.autoNavMarkerShown = state;
        return;
    }
    map->state.autoNavMarker = 0;
    map->bytes.autoNavMarkerShown = 0;
}
