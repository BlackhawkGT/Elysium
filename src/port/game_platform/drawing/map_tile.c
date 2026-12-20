#include "game_platform/drawing/map_tile.h"
#include "renderer/ps1_frame.h"

#include <math.h>
#include <string.h>

#include "game_platform/drawing/ps1_gpu.h"
#include "game_platform/prefix/drawing_hooks.h"
#include "game_platform/prefix/game_library.h"
#include "game_platform/prefix/widescreen.h"
#include "ps1_library/library_math.h"

#include "map_tile_work.h"
#include "ps1_libgte.h"

/* 256 bytes of ripples, read as signed bytes */
extern uint32_t g_lightPattern[64];

/* The ways to split a polygon, each with the new points halfway between others, then the 4 pieces, then a thin
   triangle along each edge for the cracks. Quarters serve tiles and pieces, rows and columns only pieces. */
typedef struct PolygonCut {
    int middleCount;
    uint8_t middles[6][3]; /* a point, then the two it lies between */
    uint8_t pieces[4][4];
    uint8_t cracks[4][3];
} PolygonCut;

static const PolygonCut g_cuts[3] = {
    {5,
     {{4, 0, 1}, {5, 1, 2}, {6, 2, 3}, {7, 0, 2}, {8, 1, 3}},
     {{0, 4, 7, 5}, {4, 1, 5, 8}, {7, 5, 2, 6}, {5, 8, 6, 3}},
     {{0, 1, 4}, {1, 3, 8}, {3, 2, 6}, {2, 0, 7}}},
    {6,
     {{6, 0, 2}, {4, 0, 6}, {8, 2, 6}, {7, 1, 3}, {5, 1, 7}, {9, 3, 7}},
     {{0, 1, 4, 5}, {4, 5, 6, 7}, {6, 7, 8, 9}, {8, 9, 2, 3}},
     {{0, 4, 6}, {1, 7, 5}, {2, 6, 8}, {3, 9, 7}}},
    {6,
     {{6, 0, 1}, {4, 0, 6}, {8, 1, 6}, {7, 2, 3}, {5, 2, 7}, {9, 3, 7}},
     {{0, 4, 2, 5}, {4, 6, 5, 7}, {6, 8, 7, 9}, {8, 1, 9, 3}},
     {{0, 6, 4}, {1, 8, 6}, {2, 5, 7}, {3, 7, 9}}},
};
static const uint8_t g_corners[4] = {0, 1, 2, 3};
/* How a tile's quarter's texture is turned (g_subtileCornerOrders) */
static const uint8_t g_quarterTurns[4][4] = {{0, 1, 2, 3}, {1, 3, 0, 2}, {3, 2, 1, 0}, {2, 0, 3, 1}};

/* As floorf, which is a library call on 32-bit x86 */
static int RoundDown(float value)
{
    const int truncated = (int)value;
    return value < (float)truncated ? truncated - 1 : truncated;
}

static int Whole(float value)
{
    return value < -1e9f ? -1000000000 : value > 1e9f ? 1000000000 : RoundDown(value);
}

static int16_t ScreenX(uint32_t point)
{
    return (int16_t)point;
}

static int16_t ScreenY(uint32_t point)
{
    return (int16_t)(point >> 16);
}

/* The chip's NCLIP, on whole pixels */
static int32_t Winding(uint32_t a, uint32_t b, uint32_t c)
{
    const int64_t ax = ScreenX(a), ay = ScreenY(a), bx = ScreenX(b), by = ScreenY(b);
    const int64_t cx = ScreenX(c), cy = ScreenY(c);
    return (int32_t)(ax * by + bx * cy + cx * ay - ax * cy - bx * ay - cx * by);
}

/* A point on the screen as seen from the given distance */
static MapTileCorner CornerAt(const MapTile *tile, const float view[3], float distance, uint32_t color, uint16_t texel)
{
    MapTileCorner corner;
    const float h = (float)tile->h;
    corner.x = view[0] * h / distance + (float)tile->center_x;
    corner.y = view[1] * h / distance + (float)tile->center_y;
    corner.z = distance;
    corner.color = color;
    corner.texel = texel;
    return corner;
}

static MapTileCorner Corner(const MapTile *tile, const float view[3], uint32_t color, uint16_t texel)
{
    return CornerAt(tile, view, view[2], color, texel);
}

/* The chip divides only down to half the projection distance, so a nearer point, or one behind the camera,
   lies on the screen where it would at that distance */
static float GteDistance(const MapTile *tile, const float view[3])
{
    const float half = (float)tile->h * 0.5f;
    return view[2] > half ? view[2] : half;
}

/* With the PS1's corners, a corner lies at the chip's whole pixels, at the distance it divided by */
static MapTileCorner GteCorner(const MapTile *tile, const TilePoint *point)
{
    MapTileCorner corner = CornerAt(tile, point->view, GteDistance(tile, point->view), point->color, point->texel);
    corner.x = (float)ScreenX(point->screen);
    corner.y = (float)ScreenY(point->screen);
    return corner;
}

static int16_t Pixel(float value)
{
    return value < -1024.0f ? -1024 : value > 1023.0f ? 1023 : (int16_t)RoundDown(value);
}

/* Puts a point in front of the camera and on the screen, and returns the chip's flag for it. A point beyond the
   chip's numbers is placed by plain division instead. */
static uint32_t ProjectPoint(MapTile *tile, int point)
{
    float *v = tile->in_view[point];
    int x, y, z;
    uint32_t chip, flags;
    tile->to_view(tile->view, tile->world[point], v);
    x = Whole(v[0]);
    y = Whole(v[1]);
    z = Whole(v[2]);
    flags = ProjectScreenPoint(x, y, z, tile->h, tile->center_x, tile->center_y, &chip);
    if (x >= -0x8000 && x <= 0x7FFF && y >= -0x8000 && y <= 0x7FFF && z <= 0xFFFF) {
        tile->screen[point] = chip;
    } else {
        const MapTileCorner corner = CornerAt(tile, v, GteDistance(tile, v), 0, 0);
        tile->screen[point] = (uint16_t)Pixel(corner.x) | (uint32_t)(uint16_t)Pixel(corner.y) << 16;
    }
    return flags;
}

/* Without the PS1's corners, what lies nearer than this (16 units) is cut away, since squashing it as the chip does
   would lift the ground under a low camera into the frame. */
static float NearCut(const MapTile *tile)
{
    return NearCutDistance((float)tile->h);
}

/* Which way a triangle faces, with NCLIP's sign, from the points' exact places */
static double Facing(const MapTile *tile, const float a[3], const float b[3], const float c[3])
{
    const float cut = NearCut(tile);
    if (a[2] < cut || b[2] < cut || c[2] < cut) {
        return (double)a[0] * ((double)b[1] * c[2] - (double)b[2] * c[1]) -
               (double)a[1] * ((double)b[0] * c[2] - (double)b[2] * c[0]) +
               (double)a[2] * ((double)b[0] * c[1] - (double)b[1] * c[0]);
    } else {
        const MapTileCorner p = Corner(tile, a, 0, 0), q = Corner(tile, b, 0, 0), r = Corner(tile, c, 0, 0);
        return ((double)q.x - p.x) * ((double)r.y - p.y) - ((double)r.x - p.x) * ((double)q.y - p.y);
    }
}

/* With precise corners a triangle faces by its exact places, but one with a corner behind the camera takes the chip's
   winding as on the PS1, which leaves out the walls the camera stands in. */
static double FacingBy(const MapTile *tile, int32_t winding, const float a[3], const float b[3], const float c[3])
{
    return g_chipCorners || a[2] <= 0 || b[2] <= 0 || c[2] <= 0 ? (double)winding : Facing(tile, a, b, c);
}

/* The windings of the polygon's two halves on whole pixels, and the ones that say which way it faces */
static void FindWindings(MapTile *tile)
{
    tile->first_winding = Winding(tile->screen[0], tile->screen[1], tile->screen[2]);
    tile->second_winding = Winding(tile->screen[1], tile->screen[2], tile->screen[3]);
    tile->facing[0] = FacingBy(tile, tile->first_winding, tile->in_view[0], tile->in_view[1], tile->in_view[2]);
    tile->facing[1] = FacingBy(tile, tile->second_winding, tile->in_view[1], tile->in_view[2], tile->in_view[3]);
}

/* Every corner below the screen or above it, and their middle too. The drawers compare without the sign. */
static int OffScreenVertically(const MapTile *tile)
{
    int i, sumY = 0, off = 1;
    for (i = 0; i < 4; ++i) {
        const int16_t y = ScreenY(tile->screen[i]);
        off = off && (uint16_t)y >= PS1_FRAME_HEIGHT;
        sumY += y;
    }
    return off && (uint16_t)(sumY >> 2) >= PS1_FRAME_HEIGHT;
}

/* Every corner past the screen's sides, and their middle too */
static int OffScreenSideways(const MapTile *tile)
{
    int i, sumX = 0, off = 1;
    for (i = 0; i < 4; ++i) {
        const int16_t x = ScreenX(tile->screen[i]);
        off = off && PAST_SCREEN_SIDES(x);
        sumX += x;
    }
    return off && PAST_SCREEN_SIDES((int16_t)(sumX >> 2));
}

/* The chip's distances, and the place in the 3D ordering table by the farthest corner */
static void FindPlace(MapTile *tile)
{
    int i, farthest = 0;
    for (i = 0; i < 4; ++i) {
        const int depth = Whole(tile->in_view[i][2]);
        tile->depth[i] = depth < 0 ? 0 : depth > 0xFFFF ? 0xFFFF : depth;
        farthest = tile->depth[i] > farthest ? tile->depth[i] : farthest;
    }
    tile->place = farthest >> 2;
}

static uint32_t ColorBetween(uint32_t a, uint32_t b)
{
    uint32_t middle = ((a & 0xFF) + (b & 0xFF)) >> 1;
    middle |= (((a & 0xFF00) + (b & 0xFF00)) >> 1) & 0xFF00;
    return middle | ((((a & 0xFF0000) + (b & 0xFF0000)) >> 1) & 0xFF0000);
}

static uint16_t TexelBetween(uint16_t a, uint16_t b)
{
    return (uint16_t)((((a & 0xFFu) + (b & 0xFFu)) >> 1) | ((((a & 0xFF00u) + (b & 0xFF00u)) >> 1) & 0xFF00u));
}

/* The point at t of the way from a to b, every byte of its color and texture place rounded */
static TilePoint PointAlong(const TilePoint *a, const TilePoint *b, float t)
{
    TilePoint point;
    int k;
    point.screen = 0;
    point.color = 0;
    point.texel = 0;
    for (k = 0; k < 3; ++k) {
        point.view[k] = a->view[k] + (b->view[k] - a->view[k]) * t;
    }
    for (k = 0; k < 24; k += 8) {
        const float from = (float)((a->color >> k) & 0xFF), to = (float)((b->color >> k) & 0xFF);
        point.color |= (uint32_t)(int)(from + (to - from) * t + 0.5f) << k;
    }
    for (k = 0; k < 16; k += 8) {
        const float from = (float)((a->texel >> k) & 0xFF), to = (float)((b->texel >> k) & 0xFF);
        point.texel |= (uint16_t)((int)(from + (to - from) * t + 0.5f) << k);
    }
    return point;
}

int CutAtNear(const TilePoint *around, int count, float cut, TilePoint out[5])
{
    int k, left = 0, crossings = 0;
    for (k = 0; k < count; ++k) {
        crossings += (around[k].view[2] >= cut) != (around[(k + 1) % count].view[2] >= cut);
    }
    if (crossings > 2) {
        return 0;
    }
    for (k = 0; k < count; ++k) {
        const TilePoint *a = &around[k], *b = &around[(k + 1) % count];
        const int aInFront = a->view[2] >= cut, bInFront = b->view[2] >= cut;
        if (aInFront) {
            out[left++] = *a;
        }
        if (aInFront != bInFront) {
            out[left++] = PointAlong(a, b, (cut - a->view[2]) / (b->view[2] - a->view[2]));
        }
    }
    return left;
}

/* The triangles the PS1 leaves out of a polygon by the chip's corners */
static uint32_t LeftOut(const TilePoint *points, int count)
{
    uint32_t screen[4];
    int k;
    for (k = 0; k < count; ++k) {
        screen[k] = points[k].screen;
    }
    return TrianglesLeftOut(screen, (size_t)count, 1);
}

static void SetPlanes(MapTilePolygon *polygon, uint16_t first, uint16_t second)
{
    polygon->shared_plane[0] = first;
    polygon->shared_plane[1] = polygon->count == 4 ? second : 0;
}

static void Add(const MapTile *tile, MapTilePolygon *polygons, int count)
{
    int k;
    for (k = 0; k < count; ++k) {
        polygons[k].cut_further = tile->cut_further;
        tile->add(tile->shapes, &polygons[k]);
    }
}

/* Adds a polygon (3 points, or 4 in the PS1's order). Without the PS1's corners the part nearer than NearCut is cut
   away first, which can leave 5 corners as 2 polygons. planes are the shared planes of its two triangles. */
static void AddPolygon(const MapTile *tile, const TilePoint *points, int count, const uint16_t *planes)
{
    static const uint8_t outline[4] = {0, 1, 3, 2};
    const float cut = NearCut(tile);
    MapTilePolygon out[2];
    TilePoint around[4], ring[5];
    int n, k, behind = 0;
    uint16_t plane;
    if (g_chipCorners) {
        out->count = count;
        for (k = 0; k < count; ++k) {
            out->corners[k] = GteCorner(tile, &points[k]);
        }
        SetPlanes(out, planes[0], planes[1]);
        Add(tile, out, 1);
        return;
    }
    for (k = 0; k < count; ++k) {
        behind |= points[k].view[2] < cut;
    }
    if (!behind) {
        out->count = count;
        for (k = 0; k < count; ++k) {
            out->corners[k] = Corner(tile, points[k].view, points[k].color, points[k].texel);
        }
        SetPlanes(out, planes[0], planes[1]);
        Add(tile, out, 1);
        return;
    }
    for (k = 0; k < count; ++k) {
        around[k] = points[count == 4 ? outline[k] : k];
    }
    n = CutAtNear(around, count, cut, ring);
    if (n < 3) {
        return;
    }
    /* What is left of a cut polygon lies in its plane when the whole polygon does */
    plane = count == 3 || planes[0] == planes[1] ? planes[0] : 0;
    if (n == 3) {
        out->count = 3;
        for (k = 0; k < 3; ++k) {
            out->corners[k] = Corner(tile, ring[k].view, ring[k].color, ring[k].texel);
        }
        SetPlanes(out, plane, plane);
        Add(tile, out, 1);
        return;
    }
    out->count = 4;
    for (k = 0; k < 4; ++k) {
        out->corners[k] = Corner(tile, ring[outline[k]].view, ring[outline[k]].color, ring[outline[k]].texel);
    }
    SetPlanes(out, plane, plane);
    if (n == 4) {
        Add(tile, out, 1);
        return;
    }
    out[1].count = 3;
    SetPlanes(&out[1], plane, plane);
    out[1].corners[0] = out->corners[0];
    out[1].corners[1] = Corner(tile, ring[3].view, ring[3].color, ring[3].texel);
    out[1].corners[2] = Corner(tile, ring[4].view, ring[4].color, ring[4].texel);
    Add(tile, out, 2);
}

/* The points of a split polygon between its corners, each with the color and texture place between its two */
static void FindMiddles(MapTile *tile, const PolygonCut *cut, TilePoint point[10])
{
    int i, k;
    for (i = 0; i < cut->middleCount; ++i) {
        const int at = cut->middles[i][0], a = cut->middles[i][1], b = cut->middles[i][2];
        for (k = 0; k < 3; ++k) {
            tile->world[at][k] = (int16_t)((tile->world[a][k] + tile->world[b][k]) >> 1);
        }
        ProjectPoint(tile, at);
        memcpy(point[at].view, tile->in_view[at], sizeof(point[at].view));
        point[at].screen = tile->screen[at];
        point[at].color = ColorBetween(point[a].color, point[b].color);
        point[at].texel = TexelBetween(point[a].texel, point[b].texel);
    }
}

static void TakeCorners(const MapTile *tile, const uint32_t colors[4], const uint16_t texels[4], TilePoint point[10])
{
    int k;
    for (k = 0; k < 4; ++k) {
        memcpy(point[k].view, tile->in_view[k], sizeof(point[k].view));
        point[k].screen = tile->screen[k];
        point[k].color = colors[k];
        point[k].texel = texels[k];
    }
}

/* Whether a flat polygon's points between its corners lie in its plane too, which rounding can take them out of */
static int MiddlesInPlane(const MapTile *tile, const PolygonCut *cut)
{
    int64_t side[2][3], facing[3];
    int i, k;
    for (k = 0; k < 3; ++k) {
        side[0][k] = tile->world[1][k] - tile->world[0][k];
        side[1][k] = tile->world[2][k] - tile->world[0][k];
    }
    for (k = 0; k < 3; ++k) {
        const int a = (k + 1) % 3, b = (k + 2) % 3;
        facing[k] = side[0][a] * side[1][b] - side[0][b] * side[1][a];
    }
    for (i = 0; i < cut->middleCount; ++i) {
        const int16_t *middle = tile->world[cut->middles[i][0]];
        int64_t off = 0;
        for (k = 0; k < 3; ++k) {
            off += facing[k] * (middle[k] - tile->world[0][k]);
        }
        if (off != 0) {
            return 0;
        }
    }
    return 1;
}

/* Whether nothing of a polygon can show, with every corner past the same side of the screen, or with precise corners
   past the same side of the view or nearer than NearCut */
static int OutOfSight(const MapTile *tile, const TilePoint point[4])
{
    const int left = -g_screenExtraWidth, right = PS1_FRAME_WIDTH + g_screenExtraWidth;
    const double h = tile->h, cut = NearCut(tile);
    int k, pastLeft = 1, pastRight = 1, above = 1, below = 1, nearer = !g_chipCorners;
    for (k = 0; k < 4; ++k) {
        if (g_chipCorners) {
            const int x = ScreenX(point[k].screen), y = ScreenY(point[k].screen);
            pastLeft &= x < left;
            pastRight &= x >= right;
            above &= y < 0;
            below &= y >= PS1_FRAME_HEIGHT;
        } else {
            /* The corner's place on the screen times its distance, which still tells the side for a corner behind the
               camera */
            const double z = point[k].view[2];
            const double x = point[k].view[0] * h + tile->center_x * z, y = point[k].view[1] * h + tile->center_y * z;
            pastLeft &= x < left * z;
            pastRight &= x > right * z;
            above &= y < 0;
            below &= y > PS1_FRAME_HEIGHT * z;
            nearer &= z < cut;
        }
    }
    return pastLeft || pastRight || above || below || nearer;
}

static void AddFitting(const MapTile *tile, const uint8_t corner[4], TilePoint point[10], const uint16_t *planes);

/* The 4 pieces of a split polygon, each followed by its thin crack-closing triangle when that faces the camera and the
   chip takes it */
static void AddPieces(const MapTile *tile, const PolygonCut *cut, const TilePoint point[10],
                      const uint16_t *pieceTexels, const uint16_t *planes)
{
    static const uint16_t none[2] = {0, 0};
    const uint16_t *kept = planes[0] != 0 && planes[0] == planes[1] && MiddlesInPlane(tile, cut) ? planes : none;
    int i, k;
    for (i = 0; i < 4; ++i) {
        const uint8_t *crack = cut->cracks[i];
        TilePoint piece[10], triangle[3];
        double gap;
        for (k = 0; k < 4; ++k) {
            piece[k] = point[cut->pieces[i][k]];
            if (pieceTexels) {
                piece[k].texel = pieceTexels[i * 4 + k];
            }
        }
        AddFitting(tile, cut->pieces[i], piece, kept);
        gap = FacingBy(tile, Winding(tile->screen[crack[0]], tile->screen[crack[1]], tile->screen[crack[2]]),
                       point[crack[0]].view, point[crack[1]].view, point[crack[2]].view);
        for (k = 0; k < 3; ++k) {
            triangle[k] = point[crack[k]];
        }
        if (gap >= 0 && !LeftOut(triangle, 3)) {
            AddPolygon(tile, triangle, 3, kept);
        }
    }
}

/* A four-cornered polygon, cut into quarters the way the drawers split until the chip takes every piece that can
   show, so near floors and walls don't leave holes where the PS1 leaves out a polygon too large for its chip. corner
   says where its corners are among the tile's points. */
static void AddFitting(const MapTile *tile, const uint8_t corner[4], TilePoint point[10], const uint16_t *planes)
{
    MapTile piece;
    int k;
    if (!LeftOut(point, 4)) {
        AddPolygon(tile, point, 4, planes);
        return;
    }
    if (OutOfSight(tile, point)) {
        return;
    }
    piece = *tile;
    piece.cut_further = 1;
    for (k = 0; k < 4; ++k) {
        memcpy(piece.world[k], tile->world[corner[k]], sizeof(piece.world[k]));
        memcpy(piece.in_view[k], tile->in_view[corner[k]], sizeof(piece.in_view[k]));
        piece.screen[k] = tile->screen[corner[k]];
    }
    FindMiddles(&piece, &g_cuts[0], point);
    AddPieces(&piece, &g_cuts[0], point, 0, planes);
}

int NearTileTest(MapTile *tile, int nearDistance)
{
    uint32_t flags = 0;
    int i;
    for (i = 0; i < 3; ++i) {
        flags |= ProjectPoint(tile, i);
    }
    /* A value in front of the camera past the chip's 16 bits */
    if (flags & GTE_OVERFLOW_FLAGS) {
        return 0;
    }
    if (ProjectPoint(tile, 3) & GTE_OVERFLOW_FLAGS) {
        return 0;
    }
    FindWindings(tile);
    if (tile->facing[0] <= 0 && tile->facing[1] >= 0) {
        return 0;
    }
    tile->area = (int32_t)((uint32_t)tile->first_winding - (uint32_t)tile->second_winding) >> 1;
    if (OffScreenVertically(tile)) {
        return 0;
    }
    FindPlace(tile);
    return tile->place >= nearDistance;
}

int FarTileTest(MapTile *tile, int twoSided)
{
    int i;
    for (i = 0; i < 4; ++i) {
        ProjectPoint(tile, i);
    }
    FindWindings(tile);
    if (!twoSided && tile->facing[0] < 0 && tile->facing[1] > 0) {
        return 0;
    }
    tile->area = 0;
    if (OffScreenVertically(tile)) {
        return 0;
    }
    FindPlace(tile);
    return 1;
}

void MapTilePolygons(MapTile *tile, int attr, const uint32_t colors[4], const uint16_t texels[4],
                     uint32_t quarterTextures, const uint8_t cornerOrder[4])
{
    TilePoint point[10];
    uint16_t quarters[16], pieceTexels[16];
    int i, k;
    TakeCorners(tile, colors, texels, point);
    /* In a triangle tile one corner lies on its neighbor, chosen by which half faces the camera */
    if (attr & MAP_ATTR_TRIANGLE) {
        int from = -1, to = -1;
        if (tile->facing[0] >= 0) {
            if (tile->facing[1] > 0) {
                from = 1;
                to = 3;
            }
        } else if (tile->facing[1] <= 0) {
            from = 2;
            to = 0;
        }
        if (from >= 0) {
            memcpy(tile->world[to], tile->world[from], sizeof(tile->world[0]));
            memcpy(tile->in_view[to], tile->in_view[from], sizeof(tile->in_view[0]));
            tile->screen[to] = tile->screen[from];
            point[to] = point[from];
        }
    }
    if (tile->area <= 2048 && (!g_groundDetail || tile->area <= 0)) {
        AddFitting(tile, g_corners, point, tile->shared_plane);
        return;
    }
    FindMiddles(tile, &g_cuts[0], point);
    /* Each quarter has a texture of its own, turned as its word says */
    for (i = 0; i < 4; ++i) {
        const unsigned texture = (quarterTextures >> (i * 8)) & 0xFF;
        const uint8_t *turn = g_quarterTurns[texture >> 6];
        const uint16_t texture_start = (uint16_t)((texture & 7) << 5 | (texture & 0x38) << 10);
        quarters[i * 4 + turn[0]] = texture_start;
        quarters[i * 4 + turn[1]] = (uint16_t)(texture_start + 0x1F);
        quarters[i * 4 + turn[2]] = (uint16_t)(texture_start + 0x1F00);
        quarters[i * 4 + turn[3]] = (uint16_t)(texture_start + 0x1F1F);
    }
    for (i = 0; i < 4; ++i) {
        for (k = 0; k < 4; ++k) {
            pieceTexels[i * 4 + k] = quarters[cornerOrder[i] * 4 + cornerOrder[k]];
        }
    }
    AddPieces(tile, &g_cuts[0], point, pieceTexels, tile->shared_plane);
}

/* The light that ripples over the map near the camera, added to a corner's shade */
static uint32_t LightRipple(const MapPieceLook *look, const int16_t corner[3], int depth, uint32_t shade)
{
    const signed char *pattern = (const signed char *)g_lightPattern;
    const int x = ((corner[0] + look->lightScrollX) >> 4) + (corner[1] >> 3);
    const int z = (look->lightScrollZ + corner[2]) >> 4;
    const int inner = (pattern[x & 0xFF] + pattern[z & 0xFF]) & 0xFF;
    const int ripple = (pattern[inner] >> 1) * (look->lightDistance - (depth >> 2)) / look->lightDistance;
    return (uint32_t)(ripple + (int)shade) & 0xFF;
}

/* The chip's depth cue (gte_lddp and gte_dpcs), toward the fog's color by weight / 4096, which it takes as 16 bits */
static uint32_t DepthCue(uint32_t color, const uint8_t far[3], int depth)
{
    const int weight = (int16_t)depth;
    uint32_t result = 0;
    int c;
    for (c = 0; c < 3; ++c) {
        const int channel = (int)((color >> (8 * c)) & 0xFF);
        const int moved = channel + (((int)far[c] - channel) * weight >> 12);
        result |= (uint32_t)(moved < 0 ? 0 : moved > 0xFF ? 0xFF : moved) << (8 * c);
    }
    return result;
}

/* More of the corners lie to the right of the point than not, and 2 of them below it */
static int CornersPast(int16_t x, int16_t y, const uint32_t screen[4])
{
    int i, right = 0, below = 0;
    for (i = 0; i < 4; ++i) {
        right += x < ScreenX(screen[i]);
    }
    if ((right & 3) == 0) {
        return 0;
    }
    for (i = 0; i < 4; ++i) {
        below += y < ScreenY(screen[i]);
    }
    return below == 2;
}

static int HidesPlayer(const MapPieceLook *look, const uint32_t screen[4])
{
    int16_t minX, maxX, minY, maxY;
    int i;
    if (!look->playerBox) {
        return CornersPast(look->playerTopX, look->playerTopY, screen) ||
               CornersPast(look->playerBottomX, look->playerBottomY, screen);
    }
    minX = maxX = ScreenX(screen[0]);
    minY = maxY = ScreenY(screen[0]);
    for (i = 1; i < 4; ++i) {
        const int16_t x = ScreenX(screen[i]), y = ScreenY(screen[i]);
        minX = x < minX ? x : minX;
        maxX = x > maxX ? x : maxX;
        minY = y < minY ? y : minY;
        maxY = y > maxY ? y : maxY;
    }
    return !(look->playerBottomX < minX || look->playerTopX > maxX || look->playerBottomY < minY ||
             look->playerTopY > maxY);
}

void MapPiecePolygon(MapTile *polygon, const MapPieceLook *look, uint32_t first, uint32_t second,
                     const uint16_t texels[4], uint32_t shades, int continues, MapPolygonDrawing *out)
{
    const uint32_t flags = first & 0xFF000000u;
    uint32_t chip[4] = {0, 0, 0, 0}, colors[4];
    TilePoint point[10];
    int i, depth, index, back = 0, way = -1;
    /* On a strip the first two corners are where the polygon before put its last two */
    if (continues) {
        memcpy(polygon->in_view[0], polygon->in_view[2], 2 * sizeof(polygon->in_view[0]));
        polygon->screen[0] = polygon->screen[2];
        polygon->screen[1] = polygon->screen[3];
    }
    for (i = continues ? 2 : 0; i < 4; ++i) {
        chip[i] = ProjectPoint(polygon, i);
    }
    /* A polygon list leaves out a polygon with a value in front of the camera past the chip's 16 bits, looking only at
       the corners it projects, which on a strip are the last two. */
    if (look->list && ((continues ? chip[2] : chip[0] | chip[1] | chip[2]) | chip[3]) & 0x7FC00000u) {
        return;
    }
    FindWindings(polygon);
    if (!(flags & 0x20000000u) && polygon->facing[0] <= 0 && polygon->facing[1] >= 0) {
        if (!look->fogged || !(flags & 0x4000000u)) {
            return;
        }
        back = 1; /* drawn nearly black */
    }
    polygon->area = (int32_t)((uint32_t)polygon->first_winding - (uint32_t)polygon->second_winding) >> 1;
    if (OffScreenVertically(polygon) || OffScreenSideways(polygon)) {
        return;
    }
    FindPlace(polygon);
    depth = polygon->place;
    if (look->list && depth < look->nearDistance) {
        return;
    }
    if (back) {
        int nearest = polygon->depth[0];
        for (i = 1; i < 4; ++i) {
            nearest = polygon->depth[i] < nearest ? polygon->depth[i] : nearest;
        }
        if ((nearest >> 2) < look->playerDepth) {
            return;
        }
    }
    /* The place by the strip's way, taken from the farthest corner and the average */
    {
        const int average = (polygon->depth[0] + polygon->depth[1] + polygon->depth[2] + polygon->depth[3]) >> 4;
        switch (flags & 0xC0000000u) {
        case 0:
            polygon->place = (average + polygon->place) >> 1;
            break;
        case 0x40000000u:
            break;
        case 0x80000000u:
            if (polygon->place >= 0x10) {
                polygon->place -= 0x10;
            }
            break;
        default:
            polygon->place = average;
            break;
        }
    }
    out->prim = look->pages[(second >> 24) & 0x3F];
    out->blend = 0;
    if (flags & 0x3000000u) {
        out->blend = kSeeThrough << 24;
        out->prim |= ((flags & 0x3000000u) - 0x1000000u) >> 3;
    } else if (look->list && depth < look->playerDepth && HidesPlayer(look, polygon->screen)) {
        if (back) {
            return;
        }
        out->blend = kSeeThrough << 24;
    }
    /* The farther view reaches past the fog table's last step, which stays */
    index = polygon->place >> (look->scaleShift + 7);
    out->fogStep = look->fogSteps[index < 0 ? 0 : index > 31 ? 31 : index];
    out->prim = (out->prim & 0xFFFF0000u) | ((out->prim + (uint32_t)out->fogStep) & 0xFFFFu);
    out->place = polygon->place;
    for (i = 0; i < 4; ++i) {
        uint32_t shade = (shades >> (8 * i)) & 0xFF;
        if (polygon->place < look->lightDistance) {
            shade = LightRipple(look, polygon->world[i], polygon->depth[i], shade);
        }
        colors[i] = (shade << 8 | shade) << 8 | shade;
    }
    if (look->colorHook) {
        look->colorHook(look, (const int16_t(*)[3])polygon->world, colors);
    }
    if (look->fogged) {
        for (i = 0; i < 4; ++i) {
            colors[i] = back ? 0x10101 : DepthCue(colors[i], look->farColor, polygon->depth[i] >> look->scaleShift);
        }
    }
    /* Split into 4 the way its strip says */
    if (look->list && polygon->place < look->splitDistance && !(first & 0x10000000u)) {
        const int32_t size = polygon->area < 0 ? (int32_t)(0u - (uint32_t)polygon->area) : polygon->area;
        if (size > 0xD00) {
            way = look->quarters ? 0 : (int)(second >> 30);
        }
    }
    TakeCorners(polygon, colors, texels, point);
    /* The drawers have 3 ways to split */
    if (way < 0 || way > 2) {
        AddFitting(polygon, g_corners, point, polygon->shared_plane);
    } else {
        FindMiddles(polygon, &g_cuts[way], point);
        AddPieces(polygon, &g_cuts[way], point, 0, polygon->shared_plane);
    }
}
