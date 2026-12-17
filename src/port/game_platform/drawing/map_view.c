/* The map's fog steps, the square of cells looked at, the view's edges on a wide screen, repeated maps, and the most
   packets the map can write */

#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "area_door.h"
#include "camera_orbit.h"
#include "gameplay_state.h"
#include "map_cell_grid.h"
#include "map_drawing.h"
#include "map_piece_drawing.h"
#include "scene_data.h"
#include <INLINE_C.H>

/* The step MapFogPaletteStep gave the polygon the drawer writes next, or -1 */
static int s_mapPolygonFogStep = -1;

/* As the PS1's map drawers take it, from the area's fog table of 32 levels, by the depth shifted down by 7 plus the
   map's scale. The farther view takes the table's last level past its end. */
int MapFogPaletteStep(int depth)
{
    int index = depth >> (g_mapScaleShift + 7);
    if (g_fartherView && index > 31) {
        index = 31;
    }
    s_mapPolygonFogStep = (uint16_t)g_mapFogLevels[index];
    return s_mapPolygonFogStep;
}

void HookMapPolygonFog(const void *first, const void *end)
{
    if (s_mapPolygonFogStep >= 0) {
        HookFoggedMapPackets(first, end, s_mapPolygonFogStep);
        s_mapPolygonFogStep = -1;
    }
}

/* The square of map cells looked at is lined up with the map but the view turns, so along a diagonal the farther view's
   far corners reach past it unless it is 1.41 times as wide. A wide screen widens it too. */
int MapCellWindowRadius(int radius, int distance)
{
    const int scale = ViewScale256(distance);
    radius = radius * scale >> 8;
    if (scale > 256) {
        radius = radius * 362 >> 8;
    }
    return radius * (160 + g_screenExtraWidth) / 160;
}

/* The game covers the ground at the screen's bottom with a square of cells around the camera, reaching 3 cells past
   this radius on each side. A wide screen sees past it, so the radius grows with the screen. */
int MapNearRadius(int radius)
{
    return (radius + 3) * (160 + g_screenExtraWidth) / 160 - 3;
}

int16_t ViewEdgeSlope(int across, int along)
{
    const int slope = -across * 0x1000 / along;
    return (int16_t)(slope > 0x7fff ? 0x7fff : slope < -0x7fff ? -0x7fff : slope);
}

int ViewEdgeBound(int rows, int slope, int middle)
{
    if (g_mapViewEdgeAngle >= 0x200 || slope >= 0x7fff || slope <= -0x7fff) {
        return -1;
    }
    return rows * slope / 0x1000 + middle;
}

/* In 64 bits and held at the largest int, which a view a right angle wide to each side gives */
static int side_limit(int depth, const short *spot)
{
    const int64_t limit = ((int64_t)depth * g_mapViewSlope >> 6) +
                          ((int64_t)(spot[3] + g_mapViewCameraMove) * g_mapViewMargin256 >> 8);
    return limit < INT_MAX ? (int)limit : INT_MAX;
}

/* The cell's test again on a wide screen, at the middle of its 4 corner heights */
static int MapCellVisibleAtGroundHeight(const short *spot, uint32_t cornerHeights)
{
    int16_t ground[4];
    WorldPoint view;
    int depth, limit;
    if (g_screenExtraWidth == 0) {
        return 0;
    }
    ground[0] = spot[0];
    ground[1] = (int16_t)-(int)(((cornerHeights & 0xff) + (cornerHeights >> 8 & 0xff) + (cornerHeights >> 16 & 0xff) +
                                 (cornerHeights >> 24))
                                << 2);
    ground[2] = spot[2];
    ground[3] = spot[3];
    gte_ldv0(ground);
    gte_rt();
    gte_stlvnl(&view);
    depth = view.z >> 2;
    if (depth < 0) {
        depth = 0;
    }
    limit = side_limit(depth, spot);
    return view.x >= -limit && view.x <= limit;
}

int MapCellSideLimit(int depth, const short *spot, int x, uint32_t cornerHeights)
{
    const int limit = side_limit(depth, spot);
    return (x < -limit || x > limit) && MapCellVisibleAtGroundHeight(spot, cornerHeights) ? INT_MAX : limit;
}

/* A map can be one stretch laid out a few times over. The farther view reaches the map's ends, so the last stretch is
   drawn again past the far end and the first before the near end, only with the farther view on. */
static struct {
    const MapCell *cells;
    const AreaDoor *doors;
    uint8_t stage, area;
    int axis;   /* 0 along x, 1 along z, -1 when the area doesn't repeat */
    int period; /* in cells */
} s_repeat = {0, 0, 0, 0, -1, 0};
static MapCell *s_stretchCells;
static int s_stretchCellsSize;
/* The most bytes of packets the cell walks and the piece drawers write for the whole map, and for the copy of the last
   stretch past the far end and of the first before the near end */
static int s_mapBytes;
static int s_stretchBytes[2];

/* Each stretch has its own map piece numbers, which the comparison leaves out */
static int repeated_cell_value(const MapCell *cell)
{
    const int value = cell->attribute & 0xFFFF;
    return (value & (MAP_ATTR_PIECE | MAP_ATTR_NOT_PIECE)) == MAP_ATTR_PIECE ? value & 0xF800 : value;
}

static int map_repeats(const MapCell *cells, int count_x, int count_z, int axis, int period)
{
    const int step = axis ? period * count_x : period;
    int x, z;
    for (z = 0; z < count_z - (axis ? period : 0); z++) {
        for (x = 0; x < count_x - (axis ? 0 : period); x++) {
            const MapCell *cell = cells + z * count_x + x;
            if (repeated_cell_value(cell) != repeated_cell_value(cell + step) ||
                memcmp(&cell->corners, &cell[step].corners, sizeof(MapCell) - offsetof(MapCell, corners)) != 0) {
                return 0;
            }
        }
    }
    return 1;
}

/* The map repeats along an axis when all of it is at least 3 stretches of the same cells.
   A map that is the same from one cell to the next doesn't count. */
static int repeat_period(const MapCell *cells, int count_x, int count_z, int axis)
{
    const int count = axis ? count_z : count_x;
    int period;
    for (period = 1; period * 3 <= count; period++) {
        if (map_repeats(cells, count_x, count_z, axis, period)) {
            return period > 1 ? period : 0;
        }
    }
    return 0;
}

/* A ground tile near the camera that is big on the screen is split into 4 quads and up to 4 triangles
   (SplitNearMapTile), and so is a polygon of a map piece's most detailed mesh, which is drawn as a list */
enum { kSplitPolygonBytes = 4 * sizeof(MapTileQuadPacket) + 4 * sizeof(MapTileTrianglePacket) };

/* The piece drawers count a mesh's groups down in a byte after drawing the first */
static int mesh_polygons(const uint32_t *mesh)
{
    MeshHeader header;
    const uint32_t *strips;
    int groups, polygons = 0;
    header.w = mesh[0];
    strips = mesh + 1 + header.counts.texturePageCount;
    groups = header.counts.groupCount;
    do {
        polygons += (int)(strips[0] >> 16);
        strips += 2;
    } while ((uint8_t)--groups != 0);
    return polygons;
}

/* A map piece's largest mesh over the states it can take, which SetMapPieceState stops at its definition's count */
static int piece_bytes(const MapPiece *piece)
{
    const uint32_t *const definition = &g_mapPieceDefs[piece->def * 3 + 1];
    const int states = (int)(definition[1] >> 24 & 3);
    const int last = (piece->state & 3) > states ? piece->state & 3 : states;
    int most = 0, state, detail;
    for (state = 0; state <= last; state++) {
        const uint32_t *const meshes = g_mapPieceDefs + (definition[2] & 0xffff) + state * 3;
        for (detail = 0; detail < 3; detail++) {
            const int bytes = mesh_polygons(g_mapPieceDefs + (meshes[detail] & 0xffff)) *
                              (detail == 0 ? (int)kSplitPolygonBytes : (int)sizeof(MapTileQuadPacket));
            most = bytes > most ? bytes : most;
        }
    }
    return most;
}

/* Each ground tile, tile under a map piece and map piece (once) of the cells from `first` to `last` along `axis` */
static int cells_bytes(const MapCell *cells, int axis, int first, int last)
{
    static uint8_t counted[MAP_ATTR_PIECE_MASK + 1];
    const int count_x = g_mapCellCountX, count_z = g_mapCellCountZ;
    int x, z, bytes = 0;
    memset(counted, 0, sizeof(counted));
    for (z = 0; z < count_z; z++) {
        for (x = 0; x < count_x; x++) {
            const int attribute = (int16_t)(cells[z * count_x + x].attribute & 0xffff);
            const int along = axis ? z : x;
            const MapPiece *piece;
            if (attribute >= 0 || along < first || along > last) {
                continue;
            }
            if (attribute & MAP_ATTR_NOT_PIECE) {
                bytes += kSplitPolygonBytes;
                continue;
            }
            piece = &g_mapPieces->pieces[attribute & MAP_ATTR_PIECE_MASK];
            if (piece->drawTile < 0) {
                bytes += kSplitPolygonBytes;
            }
            if (!counted[attribute & MAP_ATTR_PIECE_MASK]) {
                counted[attribute & MAP_ATTR_PIECE_MASK] = 1;
                bytes += piece_bytes(piece);
            }
        }
    }
    return bytes;
}

/* Whether the map repeats and the most packets it writes, found again when the area's map changes */
static void read_map(void)
{
    const MapCell *const cells = g_mapCells;
    const int count_x = g_mapCellCountX, count_z = g_mapCellCountZ;
    int axis;
    if (g_mapCells == s_repeat.cells && g_areaDoors == s_repeat.doors &&
        g_gameplayState.location.bytes.stage == s_repeat.stage && g_gameplayState.location.bytes.area == s_repeat.area) {
        return;
    }
    s_repeat.cells = g_mapCells;
    s_repeat.doors = g_areaDoors;
    s_repeat.stage = g_gameplayState.location.bytes.stage;
    s_repeat.area = g_gameplayState.location.bytes.area;
    s_repeat.axis = -1;
    for (axis = 0; cells != 0 && axis < 2 && s_repeat.axis < 0; axis++) {
        const int period = repeat_period(cells, count_x, count_z, axis);
        if (period != 0) {
            s_repeat.axis = axis;
            s_repeat.period = period;
        }
    }
    s_mapBytes = 0;
    if (cells == 0 || g_mapPieces == 0 || g_mapPieceDefs == 0) {
        return;
    }
    s_mapBytes = cells_bytes(cells, 0, 0, count_x - 1);
    if (s_repeat.axis >= 0) {
        const int count = s_repeat.axis ? count_z : count_x;
        s_stretchBytes[0] = cells_bytes(cells, s_repeat.axis, count - s_repeat.period, count - 1);
        s_stretchBytes[1] = cells_bytes(cells, s_repeat.axis, 0, s_repeat.period - 1);
    }
}

/* How many copies of a stretch go past the map's far end (side 0) or before its near end (side 1), as far as `reach`
   from the camera and while the 16-bit camera can be moved by them */
static int copies_on_side(int side, int reach)
{
    const int axis = s_repeat.axis;
    const int stretch = s_repeat.period * 0x200;
    const int low = ((axis ? g_mapCellMinZ : g_mapCellMinX) - 0x40) * 0x200;
    const int high = low + (axis ? g_mapCellCountZ : g_mapCellCountX) * 0x200;
    const int camera = axis ? g_cameraPosition.z : g_cameraPosition.x;
    int copy;
    for (copy = 1;; copy++) {
        const int move = side == 0 ? copy * stretch : -copy * stretch;
        const int gap = side == 0 ? high + move - stretch - camera : camera - (low + move + stretch);
        const int moved_camera = camera - move;
        if (gap > reach || moved_camera < -0x8000 || moved_camera > 0x7FFF) {
            return copy - 1;
        }
    }
}

int MostMapPacketBytes(void)
{
    int bytes, side;
    read_map();
    bytes = s_mapBytes;
    if (g_fartherView && s_repeat.axis >= 0) {
        for (side = 0; side < 2; side++) {
            bytes += copies_on_side(side, FarthestViewDistance(g_drawDistance) * 4) * s_stretchBytes[side];
        }
    }
    return bytes;
}

/* A copy of the map's cells with every cell outside one stretch emptied, so the walks skip them. Their corner heights
   stay, for the map pieces standing on them. */
static MapCell *one_stretch(int axis, int first, int last)
{
    const MapCell *const cells = g_mapCells;
    const int count_x = g_mapCellCountX, count_z = g_mapCellCountZ;
    const int size = count_x * count_z * (int)sizeof(MapCell);
    int x, z;
    if (size > s_stretchCellsSize) {
        free(s_stretchCells);
        s_stretchCells = malloc(size);
        s_stretchCellsSize = s_stretchCells ? size : 0;
        if (s_stretchCells == 0) {
            return 0;
        }
    }
    memcpy(s_stretchCells, cells, size);
    for (z = 0; z < count_z; z++) {
        for (x = 0; x < count_x; x++) {
            const int along = axis ? z : x;
            if (along < first || along > last) {
                s_stretchCells[z * count_x + x].attribute &= ~0xFFFFu;
            }
        }
    }
    return s_stretchCells;
}

/* Draws the map as DrawMapGeometry does, moved by (move_x, 0, move_z). The camera the cell walks start from moves the
   other way, and the view's translations get the move turned with the view. */
static void draw_map_moved(MapCell *cells, int move_x, int move_z)
{
    int32_t *const translation = g_viewMatrix.translation;
    MapPiece *pieces = (MapPiece *)((uint32_t *)g_mapPieces + 1);
    const int scale = g_mapScaleShift;
    MapCell *const saved_cells = g_mapCells;
    const int16_t saved_x = g_cameraPosition.x, saved_z = g_cameraPosition.z;
    const int32_t saved_player_depth = g_mapPlayerProjection.depth;
    const WorldPoint saved_map_translation = *g_mapViewTranslation;
    int32_t saved_translation[3], map_move[3];
    int i, amount;
    memcpy(saved_translation, translation, sizeof(saved_translation));
    for (i = 0; i < 3; i++) {
        const int64_t moved =
            (int64_t)g_viewMatrix.rotation[i][0] * move_x + (int64_t)g_viewMatrix.rotation[i][2] * move_z;
        map_move[i] = (int32_t)((moved + 0x800) >> 12);
        translation[i] += (int32_t)((moved * (1 << scale) + 0x800) >> 12);
    }
    g_mapViewTranslation->x += map_move[0];
    g_mapViewTranslation->y += map_move[1];
    g_mapViewTranslation->z += map_move[2];
    g_cameraPosition.x = (int16_t)(saved_x - move_x);
    g_cameraPosition.z = (int16_t)(saved_z - move_z);
    g_mapCells = cells;
    for (amount = *(uint32_t *)g_mapPieces & 0xffff; amount > 0; amount--, pieces++) {
        pieces->state &= 0x1f;
    }
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_SetTransVector(g_mapViewTranslation);
    g_polygonTpage = 0x1e;
    g_mapGeometryDrawers[g_mapFlags & 3]();
    gte_SetTransVector(g_viewMatrix.translation);
    /* Map pieces nearer than MegaMan that cover him are drawn see-through. DrawMapGeometry works out his depth here,
       and a copy never lies in front of him. */
    g_mapPlayerProjection.depth = 0;
    g_mapPieceDrawers[g_mapFlags & 3]();
    g_mapCells = saved_cells;
    g_mapPlayerProjection.depth = saved_player_depth;
    g_cameraPosition.x = saved_x;
    g_cameraPosition.z = saved_z;
    memcpy(translation, saved_translation, sizeof(saved_translation));
    *g_mapViewTranslation = saved_map_translation;
}

void DrawRepeatedMap(void)
{
    int axis, count, period, stretch, reach, side, copy;
    if (!g_fartherView) {
        return;
    }
    read_map();
    axis = s_repeat.axis;
    if (axis < 0) {
        return;
    }
    count = axis ? g_mapCellCountZ : g_mapCellCountX;
    period = s_repeat.period;
    stretch = period * 0x200;
    reach = ViewDistance(g_drawDistance) * 4;
    for (side = 0; side < 2; side++) {
        const int copies = copies_on_side(side, reach);
        MapCell *cells = 0;
        if (copies > 0) {
            cells = side == 0 ? one_stretch(axis, count - period, count - 1) : one_stretch(axis, 0, period - 1);
            if (cells == 0) {
                return;
            }
        }
        for (copy = 1; copy <= copies; copy++) {
            const int move = side == 0 ? copy * stretch : -copy * stretch;
            draw_map_moved(cells, axis ? 0 : move, axis ? move : 0);
        }
    }
}
