#include "ps1_libgte.h"
#include "main_draw_commands.h"

#include "ps1_libc.h"
#include "game_macros.h"
#include "map_drawing.h"
#include <INLINE_C.H>
#include "map_fog_tile.h"
#include "texture_value_animation.h"
#include "map_streams.h"
#include "map_piece_drawing.h"
#include "event_scene_views.h"
#include "gameplay_state_views.h"
#include "map_render_settings.h"
#include "render_functions.h"

/* 0x8002C760 */
void SetMapPieceDetailLevel(int cellX, int cellZ, short cell, short *spot)
{
    MapPiece *piece;
    VECTOR viewPosition;
    int viewDepth;

    gte_ldv0(spot);
    gte_rt();
    gte_stlvnl(&viewPosition);
    viewDepth = viewPosition.z >> 2;
    if (viewDepth < ViewDistance(g_drawDistance)) { /* farther view */
        piece = &g_mapPieces->pieces[cell & MAP_ATTR_PIECE_MASK];
        if (viewDepth < DetailDistance(g_highDetailDistance)) { /* farther view */
            piece->state |= MAP_PIECE_HIGH_DETAIL;
            return;
        }
        if (viewDepth < DetailDistance(g_mediumDetailDistance)) { /* farther view */
            piece->state |= MAP_PIECE_MEDIUM_DETAIL;
            return;
        }
        piece->state |= MAP_PIECE_LOW_DETAIL;
    }
}

/* 0x80078DB0 */
MapTileCornerIndices g_splitTileQuadCorners[4] = {
    { .corners = { { 0, 4, 7, 5 } } },
    { .corners = { { 4, 1, 5, 8 } } },
    { .corners = { { 7, 5, 2, 6 } } },
    { .corners = { { 5, 8, 6, 3 } } },
};

/* 0x80078DC0 */
MapTileCornerIndices g_splitTileTriangleCorners[4] = {
    { .corners = { { 0, 1, 4, 0 } } },
    { .corners = { { 1, 3, 8, 0 } } },
    { .corners = { { 3, 2, 6, 0 } } },
    { .corners = { { 2, 0, 7, 0 } } },
};

/* 0x80078DD0 */
MapTileCornerIndices g_mapRowSplitQuadCorners[4] = {
    { .corners = { { 0, 1, 4, 5 } } },
    { .corners = { { 4, 5, 6, 7 } } },
    { .corners = { { 6, 7, 8, 9 } } },
    { .corners = { { 8, 9, 2, 3 } } },
};

/* 0x80078DE0 */
MapTileCornerIndices g_mapRowSplitTriangleCorners[4] = {
    { .corners = { { 0, 4, 6, 0 } } },
    { .corners = { { 1, 7, 5, 0 } } },
    { .corners = { { 2, 6, 8, 0 } } },
    { .corners = { { 3, 9, 7, 0 } } },
};

/* 0x80078DF0 */
MapTileCornerIndices g_mapColumnSplitQuadCorners[4] = {
    { .corners = { { 0, 4, 2, 5 } } },
    { .corners = { { 4, 6, 5, 7 } } },
    { .corners = { { 6, 8, 7, 9 } } },
    { .corners = { { 8, 1, 9, 3 } } },
};

/* 0x80078E00 */
MapTileCornerIndices g_mapColumnSplitTriangleCorners[4] = {
    { .corners = { { 0, 6, 4, 0 } } },
    { .corners = { { 1, 8, 6, 0 } } },
    { .corners = { { 2, 5, 7, 0 } } },
    { .corners = { { 3, 7, 9, 0 } } },
};

/* 0x80078E10 */
MapTileCornerIndices g_subtileCornerOrders[4] = {
    { .corners = { { 0, 1, 2, 3 } } },
    { .corners = { { 1, 3, 0, 2 } } },
    { .corners = { { 3, 2, 1, 0 } } },
    { .corners = { { 2, 0, 3, 1 } } },
};

/* The packed cell table uses local row and column offsets. */
/* 0x80027A20 */
void DrawMapCellsFacingZ(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ)
{
    int inNearRange;
    int cameraCell;
    int16_t spot[4];
    int row;
    int col;
    int col0;
    int col1;
    int distance;
    int startSlope;
    int endSlope;
    if (((g_cameraState.rotation.angles.yaw - ANGLE_45) & 0x800) != 0) {
        startSlope = viewEdgeSlope1;
        endSlope = viewEdgeSlope2;
        distance = (g_cameraPosition.z + 256) / 512 - minZ + 62;
    } else {
        startSlope = viewEdgeSlope2;
        endSlope = viewEdgeSlope1;
        distance = (g_cameraPosition.z + 256) / 512 - minZ + 65;
    }
    cameraCell = (g_cameraPosition.x + 256) / 512;
    spot[1] = ((((SinCosPair *)rcossin_tbl)[-g_cameraState.rotation.angles.pitch & ANGLE_MASK].s *
                (g_mapVisibilityHeightScale + 1)) >>
               4) +
              g_cameraPosition.y;
    spot[3] = 400;
    for (col = minZ; (uint32_t)col <= maxZ; col++, distance--) {
        col0 = ViewEdgeBound(distance, startSlope, cameraCell + 61); /* widescreen */
        col1 = ViewEdgeBound(distance, endSlope, cameraCell + 66); /* widescreen */
        if (col0 < minX || col0 > maxX) {
            col0 = minX;
        }
        if (col1 < minX || col1 > maxX) {
            col1 = maxX;
        }
        if (col >= nearMinZ && col <= nearMaxZ) {
            inNearRange = 1;
        } else {
            inNearRange = 0;
        }
        spot[2] = (col << 9) - 0x7f00;
        for (row = col0; row <= col1; row++) {
            if (!inNearRange || row < nearMinX || row > nearMaxX) {
                spot[0] = (row << 9) - 0x7f00;
                g_currentMapCell = &g_mapCells[g_mapCellCountX * (col - g_mapCellMinZ) + (row - g_mapCellMinX)];
                if (*(int16_t *)g_currentMapCell < 0) {
                    TestMapPrimitiveVisibility(row, col, *(int16_t *)g_currentMapCell, spot);
                }
            }
        }
    }
}

/* 0x800281B4 */
void DrawFarMapTile(int cellX, int cellZ, short attr)
{
    TileDrawWork *w = g_mapTileWork;
    uint32_t *packet;
    uint32_t paletteBank;
    uint32_t lastColor;
    uint16_t *clut;

    if (attr & MAP_ATTR_DIAGONAL) {
        w->v[2].x = (uint32_t)((int16_t)((uint32_t)cellX << 9) - 0x8000) << g_mapScaleShift;
        w->v[1].z = (uint32_t)((int16_t)((uint32_t)cellZ << 9) - 0x8000) << g_mapScaleShift;
        w->v[0].x = g_tileCorner1X = (0x200u << g_mapScaleShift) + w->v[2].x;
        w->v[0].z = g_tileCorner2Z = (0x200u << g_mapScaleShift) + w->v[1].z;
    } else {
        w->v[2].x = w->v[0].x = (uint32_t)((int16_t)((uint32_t)cellX << 9) - 0x8000) << g_mapScaleShift;
        w->v[2].z = (uint32_t)((int16_t)((uint32_t)cellZ << 9) - 0x8000) << g_mapScaleShift;
        w->v[1].x = (0x200u << g_mapScaleShift) + w->v[2].x;
        w->v[0].z = g_tileCorner1Z = (0x200u << g_mapScaleShift) + w->v[2].z;
    }
    gte_ldv3c(w->v);
    g_tileCornerOrderIndex = (attr & 0x300) >> 8;
    gte_rtpt_b();
    w->cellCornerShades.word = g_currentMapCell->extra;
    if (attr & MAP_ATTR_DIAGONAL) {
        g_tileCornerOrderIndex += 8;
        w->v[3].x = w->v[2].x;
        w->v[3].z = w->v[1].z;
        w->col[2] = w->cellCornerShades.corners[0];
        w->col[0] = w->cellCornerShades.corners[1];
        w->col[3] = w->cellCornerShades.corners[2];
        w->col[1] = w->cellCornerShades.corners[3];
    } else {
        w->v[3].x = w->v[1].x;
        w->v[3].z = w->v[2].z;
        w->col[0] = w->cellCornerShades.corners[0];
        w->col[1] = w->cellCornerShades.corners[1];
        w->col[2] = w->cellCornerShades.corners[2];
        w->col[3] = w->cellCornerShades.corners[3];
    }
    gte_nclip();
    gte_stopz(&g_polygonFirstHalfFacing);
    gte_ldv0(&w->v[3]);
    gte_stsxy3(&w->pt[0], &w->pt[1], &w->pt[2]);
    gte_rtps();
    gte_nclip();
    gte_stopz(&g_polygonSecondHalfFacing);
    if (!(attr & MAP_ATTR_TWO_SIDED) && g_polygonFirstHalfFacing < 0 && g_polygonSecondHalfFacing > 0)
        return;
    gte_stsxy(&w->pt[3]);
    if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
        (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
        g_polygonAverageScreenY =
            (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] + g_tileScreenPoints[7]) >> 2;
        if (g_polygonAverageScreenY >= 240)
            return;
    }
    gte_stsz4(&w->zz[0], &w->zz[1], &w->zz[2], &w->zz[3]);
    w->z = (w->zz[0] < w->zz[1]) ? w->zz[1] : w->zz[0];
    if (w->z < w->zz[2])
        w->z = w->zz[2];
    if (w->z < w->zz[3])
        w->z = w->zz[3];
    w->tileUvs[0] = w->tileUvs[1] = g_mapTileUvs[attr & 0x1f];
    w->tileUvs[1] += 0x1f001f00;
    w->cornerOrder.word = g_tileCornerOrders[g_tileCornerOrderIndex].word;
    w->z >>= 2;
    g_tilePolygonUvs[0] = g_tileCornerUv(g_tileCornerIndex(0));
    g_tilePolygonUvs[1] = g_tileCornerUv(g_tileCornerIndex(1));
    g_tilePolygonUvs[2] = g_tileCornerUv(g_tileCornerIndex(2));
    g_tilePolygonUvs[3] = g_tileCornerUv(g_tileCornerIndex(3));
    if (w->z < g_lightPatternDistance) {
        w->col[0] =
            (w->col[0] +
             ((g_lightPatternBytes
                   [(g_lightPatternBytes[(((w->v[0].x + g_lightPatternScrollX) >> 4) + (w->v[0].y >> 3)) & 0xff] +
                     g_lightPatternBytes[((w->v[0].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                    0xff] >>
               1) *
              (g_lightPatternDistance - (w->zz[0] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        w->col[1] =
            (w->col[1] +
             ((g_lightPatternBytes
                   [(g_lightPatternBytes[(((w->v[1].x + g_lightPatternScrollX) >> 4) + (w->v[1].y >> 3)) & 0xff] +
                     g_lightPatternBytes[((w->v[1].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                    0xff] >>
               1) *
              (g_lightPatternDistance - (w->zz[1] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        w->col[2] =
            (w->col[2] +
             ((g_lightPatternBytes
                   [(g_lightPatternBytes[(((w->v[2].x + g_lightPatternScrollX) >> 4) + (w->v[2].y >> 3)) & 0xff] +
                     g_lightPatternBytes[((w->v[2].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                    0xff] >>
               1) *
              (g_lightPatternDistance - (w->zz[2] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        w->col[3] =
            (w->col[3] +
             ((g_lightPatternBytes
                   [(g_lightPatternBytes[(((w->v[3].x + g_lightPatternScrollX) >> 4) + (w->v[3].y >> 3)) & 0xff] +
                     g_lightPatternBytes[((w->v[3].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                    0xff] >>
               1) *
              (g_lightPatternDistance - (w->zz[3] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
    }
    clut = &g_polygonClut;
    paletteBank = attr & 0x80;
    paletteBank = paletteBank != 0;
    *clut = (paletteBank + 0x1f0) * 0x40 | (attr >> 3) & 8;
    w->col[0] |= w->col[0] << 8 | w->col[0] << 16;
    w->col[1] |= w->col[1] << 8 | w->col[1] << 16;
    w->col[2] |= w->col[2] << 8 | w->col[2] << 16;
    w->col[3] |= w->col[3] << 8 | w->col[3] << 16;
    if (!(attr & 0x20))
        *clut += MapFogPaletteStep(w->z); /* farther view */
    if (attr & MAP_ATTR_TRIANGLE) {
        if (g_polygonFirstHalfFacing >= 0) {
            if (g_polygonSecondHalfFacing > 0) {
                w->v[3] = w->v[1];
                CopyScreenPoint(&w->pt[3], &w->pt[1]); /* frame interpolation */
                w->col[3] = w->col[1];
                g_tilePolygonUvs[3] = g_tilePolygonUvs[1];
            }
        } else if (g_polygonSecondHalfFacing <= 0) {
            w->v[0] = w->v[2];
            CopyScreenPoint(&w->pt[0], &w->pt[2]); /* frame interpolation */
            w->col[0] = w->col[2];
            g_tilePolygonUvs[0] = g_tilePolygonUvs[2];
        }
    }
    packet = g_nextPacket;
    PACKED_TILE_FIELD(packet, vertex[0].xy) = w->pt[0];
    PACKED_TILE_FIELD(packet, vertex[1].xy) = w->pt[1];
    PACKED_TILE_FIELD(packet, vertex[2].xy) = w->pt[2];
    PACKED_TILE_FIELD(packet, vertex[3].xy) = w->pt[3];
    COPY_MAP_QUAD_CORNERS(packet, w->pt); /* frame interpolation */
    PACKED_TILE_FIELD(packet, vertex[0].color) = w->col[0] | GPU_GOURAUD_TEXTURED_QUAD_COLOR;
    PACKED_TILE_FIELD(packet, vertex[1].color) = w->col[1];
    PACKED_TILE_FIELD(packet, vertex[2].color) = w->col[2];
    lastColor = w->col[3];
    PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
    PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
    PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
    PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
    PACKED_TILE_FIELD(packet, vertex[3].color) = lastColor;
    g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
    PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[w->z] & 0xffffff) | 0x0c000000;
    g_orderingTable[w->z] = PACKET_LINK(packet);
    HookMapPolygonFog(packet, g_nextPacket); /* farther view */
}

/* 0x80028BCC */
void DrawNearMapTile(int cellX, int cellZ, short attr)
{
    TileDrawWork *w = g_mapTileWork;
    uint32_t *packet;
    uint32_t paletteBank;

    if (attr & MAP_ATTR_DIAGONAL) {
        w->v[2].x = ((uint32_t)(int16_t)((uint32_t)cellX << 9) - 0x8000u) << g_mapScaleShift;
        w->v[1].z = ((uint32_t)(int16_t)((uint32_t)cellZ << 9) - 0x8000u) << g_mapScaleShift;
        w->v[0].x = g_tileCorner1X = (0x200u << g_mapScaleShift) + w->v[2].x;
        w->v[0].z = g_tileCorner2Z = (0x200u << g_mapScaleShift) + w->v[1].z;
    } else {
        w->v[2].x = w->v[0].x = ((uint32_t)(int16_t)((uint32_t)cellX << 9) - 0x8000u) << g_mapScaleShift;
        w->v[2].z = ((uint32_t)(int16_t)((uint32_t)cellZ << 9) - 0x8000u) << g_mapScaleShift;
        w->v[1].x = (0x200u << g_mapScaleShift) + w->v[2].x;
        w->v[0].z = g_tileCorner1Z = (0x200u << g_mapScaleShift) + w->v[2].z;
    }
    gte_ldv3c(&w->v[0]);
    g_tileCornerOrderIndex = (attr & 0x300) >> 8;
    gte_rtpt_b();
    w->cellCornerShades.word = g_currentMapCell->extra;
    if (attr & MAP_ATTR_DIAGONAL) {
        w->v[3].x = w->v[2].x;
        w->v[3].z = w->v[1].z;
        w->col[2] = w->cellCornerShades.corners[0];
        w->col[0] = w->cellCornerShades.corners[1];
        w->col[3] = w->cellCornerShades.corners[2];
        w->col[1] = w->cellCornerShades.corners[3];
        g_tileCornerOrderIndex += 8;
    } else {
        w->v[3].x = w->v[1].x;
        w->v[3].z = w->v[2].z;
        w->col[0] = w->cellCornerShades.corners[0];
        w->col[1] = w->cellCornerShades.corners[1];
        w->col[2] = w->cellCornerShades.corners[2];
        w->col[3] = w->cellCornerShades.corners[3];
    }
    gte_stflg(&g_polygonFirstHalfFacing);
    gte_nclip();
    if (g_polygonFirstHalfFacing & GTE_OVERFLOW_FLAGS)
        return;
    gte_stopz(&g_polygonFirstHalfFacing);
    gte_ldv0(&w->v[3]);
    gte_stsxy3(&w->pt[0], &w->pt[1], &w->pt[2]);
    gte_rtps();
    gte_stflg(&g_polygonSecondHalfFacing);
    gte_nclip();
    if (g_polygonSecondHalfFacing & GTE_OVERFLOW_FLAGS)
        return;
    gte_stopz(&g_polygonSecondHalfFacing);
    if (g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0)
        return;
    g_tileScreenArea = (int32_t)((uint32_t)g_polygonFirstHalfFacing - (uint32_t)g_polygonSecondHalfFacing) >> 1;
    gte_stsxy(&w->pt[3]);
    if (g_tileScreenY(0) >= 240 && g_tileScreenY(1) >= 240 && g_tileScreenY(2) >= 240 && g_tileScreenY(3) >= 240) {
        g_polygonAverageScreenY =
            ((short)g_tileScreenY(0) + (short)g_tileScreenY(1) + (short)g_tileScreenY(2) + (short)g_tileScreenY(3)) >>
            2;
        if (g_polygonAverageScreenY >= 240)
            return;
    }
    gte_stsz4(&w->zz[0], &w->zz[1], &w->zz[2], &w->zz[3]);
    w->z = (w->zz[0] < w->zz[1]) ? w->zz[1] : w->zz[0];
    if (w->z < w->zz[2])
        w->z = w->zz[2];
    if (w->z < w->zz[3])
        w->z = w->zz[3];
    w->z >>= 2;
    if (w->z < g_nearDrawDistance)
        return;
    w->tileUvs[0] = w->tileUvs[1] = g_mapTileUvs[attr & 0x1f];
    w->tileUvs[1] += 0x1f001f00;
    w->cornerOrder.word = g_tileCornerOrders[g_tileCornerOrderIndex].word;
    g_tilePolygonUvs[0] = g_tileCornerUv(g_tileCornerIndex(0));
    g_tilePolygonUvs[1] = g_tileCornerUv(g_tileCornerIndex(1));
    g_tilePolygonUvs[2] = g_tileCornerUv(g_tileCornerIndex(2));
    g_tilePolygonUvs[3] = g_tileCornerUv(g_tileCornerIndex(3));
    if (w->z < g_lightPatternDistance) {
        w->col[0] =
            (w->col[0] +
             ((g_lightPatternBytes
                   [(g_lightPatternBytes[(((w->v[0].x + g_lightPatternScrollX) >> 4) + (w->v[0].y >> 3)) & 0xff] +
                     g_lightPatternBytes[((w->v[0].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                    0xff] >>
               1) *
              ((int)g_lightPatternDistance - (w->zz[0] >> 2))) /
                 (int)g_lightPatternDistance) &
            0xff;
        w->col[1] =
            (w->col[1] +
             ((g_lightPatternBytes
                   [(g_lightPatternBytes[(((w->v[1].x + g_lightPatternScrollX) >> 4) + (w->v[1].y >> 3)) & 0xff] +
                     g_lightPatternBytes[((w->v[1].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                    0xff] >>
               1) *
              ((int)g_lightPatternDistance - (w->zz[1] >> 2))) /
                 (int)g_lightPatternDistance) &
            0xff;
        w->col[2] =
            (w->col[2] +
             ((g_lightPatternBytes
                   [(g_lightPatternBytes[(((w->v[2].x + g_lightPatternScrollX) >> 4) + (w->v[2].y >> 3)) & 0xff] +
                     g_lightPatternBytes[((w->v[2].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                    0xff] >>
               1) *
              ((int)g_lightPatternDistance - (w->zz[2] >> 2))) /
                 (int)g_lightPatternDistance) &
            0xff;
        w->col[3] =
            (w->col[3] +
             ((g_lightPatternBytes
                   [(g_lightPatternBytes[(((w->v[3].x + g_lightPatternScrollX) >> 4) + (w->v[3].y >> 3)) & 0xff] +
                     g_lightPatternBytes[((w->v[3].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                    0xff] >>
               1) *
              ((int)g_lightPatternDistance - (w->zz[3] >> 2))) /
                 (int)g_lightPatternDistance) &
            0xff;
    }
    paletteBank = attr & 0x80;
    paletteBank = paletteBank != 0;
    g_polygonClut = (paletteBank + 0x1f0) * 0x40 | (attr * 2 >> 4) & 8;
    w->col[0] |= w->col[0] << 8 | w->col[0] << 16;
    w->col[1] |= w->col[1] << 8 | w->col[1] << 16;
    w->col[2] |= w->col[2] << 8 | w->col[2] << 16;
    w->col[3] |= w->col[3] << 8 | w->col[3] << 16;
    if (!(attr & 0x20))
        g_polygonClut += MapFogPaletteStep(w->z); /* farther view */
    if (attr & MAP_ATTR_TRIANGLE) {
        if (g_polygonFirstHalfFacing >= 0) {
            if (g_polygonSecondHalfFacing > 0) {
                w->v[3] = w->v[1];
                CopyScreenPoint(&w->pt[3], &w->pt[1]); /* frame interpolation */
                w->col[3] = w->col[1];
                g_tilePolygonUvs[3] = g_tilePolygonUvs[1];
            }
        } else if (g_polygonSecondHalfFacing <= 0) {
            w->v[0] = w->v[2];
            CopyScreenPoint(&w->pt[0], &w->pt[2]); /* frame interpolation */
            w->col[0] = w->col[2];
            g_tilePolygonUvs[0] = g_tilePolygonUvs[2];
        }
    }
    if (g_tileScreenArea > 2048) {
        for (w->quadrant = 0; w->quadrant < 4; w->quadrant++) {
            w->quadrantTexture =
                (g_mapTileUvs[(attr & 0x1f) + 0x20] & (0xffu << (w->quadrant * 8))) >> (w->quadrant * 8);
            w->splitCorners.word = g_subtileCornerOrders[(w->quadrantTexture & 0xc0) >> 6].word;
            w->quadrantUvBase = (w->quadrantTexture & 7) << 5 | (w->quadrantTexture & 0x38) << 10;
            g_tileQuadrantUv((w->quadrant * 4) + g_tileSplitCornerIndex(0)) = w->quadrantUvBase;
            g_tileQuadrantUv((w->quadrant * 4) + g_tileSplitCornerIndex(1)) = w->quadrantUvBase + 0x1f;
            g_tileQuadrantUv((w->quadrant * 4) + g_tileSplitCornerIndex(2)) = w->quadrantUvBase + 0x1f00;
            g_tileQuadrantUv((w->quadrant * 4) + g_tileSplitCornerIndex(3)) = w->quadrantUvBase + 0x1f1f;
        }
        SPLIT_MAP_POLYGON(SplitNearMapTile(), g_nextPacket); /* farther view */
    } else {
        packet = g_nextPacket;
        PACKED_TILE_FIELD(packet, vertex[0].xy) = w->pt[0];
        PACKED_TILE_FIELD(packet, vertex[1].xy) = w->pt[1];
        PACKED_TILE_FIELD(packet, vertex[2].xy) = w->pt[2];
        PACKED_TILE_FIELD(packet, vertex[3].xy) = w->pt[3];
        COPY_MAP_QUAD_CORNERS(packet, w->pt); /* frame interpolation */
        PACKED_TILE_FIELD(packet, vertex[0].color) = w->col[0] | GPU_GOURAUD_TEXTURED_QUAD_COLOR;
        PACKED_TILE_FIELD(packet, vertex[1].color) = w->col[1];
        PACKED_TILE_FIELD(packet, vertex[2].color) = w->col[2];
        PACKED_TILE_FIELD(packet, vertex[3].color) = w->col[3];
        PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | ((uint32_t)g_polygonClut << 16);
        PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | ((uint32_t)g_polygonTpage << 16);
        PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
        PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
        g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
        PACKED_TILE_FIELD(packet, tag) = PACKET_TAG(PACKET_AT(g_orderingTable[w->z]), 12);
        g_orderingTable[w->z] = PACKET_ADDRESS(packet);
        HookMapPolygonFog(packet, g_nextPacket); /* farther view */
    }
}

/* 0x8002B9A0 */
void DrawNearFoggedMapTile(int cellX, int cellZ, short tile)
{
    TileDrawWork *polygon = g_mapTileWork;
    uint32_t *packet;
    uint32_t paletteBank;
    uint32_t lastColor;
    unsigned int i;
    uint16_t *clut;

    if (tile & MAP_ATTR_DIAGONAL) {
        polygon->v[2].x = (uint32_t)((int16_t)((uint32_t)cellX << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[1].z = (uint32_t)((int16_t)((uint32_t)cellZ << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[0].x = g_tileCorner1X = (0x200u << g_mapScaleShift) + polygon->v[2].x;
        polygon->v[0].z = g_tileCorner2Z = (0x200u << g_mapScaleShift) + polygon->v[1].z;
    } else {
        polygon->v[2].x = polygon->v[0].x = (uint32_t)((int16_t)((uint32_t)cellX << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[2].z = (uint32_t)((int16_t)((uint32_t)cellZ << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[1].x = (0x200u << g_mapScaleShift) + polygon->v[2].x;
        polygon->v[0].z = g_tileCorner1Z = (0x200u << g_mapScaleShift) + polygon->v[2].z;
    }
    gte_ldv3c(polygon->v);
    g_tileCornerOrderIndex = (tile & 0x300) >> 8;
    gte_rtpt_b();
    polygon->cellCornerShades.word = g_currentMapCell->extra;
    if (tile & MAP_ATTR_DIAGONAL) {
        g_tileCornerOrderIndex += 8;
        polygon->v[3].x = polygon->v[2].x;
        polygon->v[3].z = polygon->v[1].z;
        polygon->col[2] = polygon->cellCornerShades.corners[0];
        polygon->col[0] = polygon->cellCornerShades.corners[1];
        polygon->col[3] = polygon->cellCornerShades.corners[2];
        polygon->col[1] = polygon->cellCornerShades.corners[3];
    } else {
        polygon->v[3].x = polygon->v[1].x;
        polygon->v[3].z = polygon->v[2].z;
        polygon->col[0] = polygon->cellCornerShades.corners[0];
        polygon->col[1] = polygon->cellCornerShades.corners[1];
        polygon->col[2] = polygon->cellCornerShades.corners[2];
        polygon->col[3] = polygon->cellCornerShades.corners[3];
    }
    gte_stflg(&g_polygonFirstHalfFacing);
    gte_nclip();
    if (g_polygonFirstHalfFacing & GTE_OVERFLOW_FLAGS)
        return;
    gte_stopz(&g_polygonFirstHalfFacing);
    gte_ldv0(&polygon->v[3]);
    gte_stsxy3(&polygon->pt[0], &polygon->pt[1], &polygon->pt[2]);
    gte_rtps();
    gte_stflg(&g_polygonSecondHalfFacing);
    gte_nclip();
    if (g_polygonSecondHalfFacing & GTE_OVERFLOW_FLAGS)
        return;
    gte_stopz(&g_polygonSecondHalfFacing);
    if (g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0)
        return;
    g_tileScreenArea = (int32_t)((uint32_t)g_polygonFirstHalfFacing - (uint32_t)g_polygonSecondHalfFacing) >> 1;
    gte_stsxy(&polygon->pt[3]);
    if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
        (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
        g_polygonAverageScreenY =
            (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] + g_tileScreenPoints[7]) >> 2;
        if (g_polygonAverageScreenY >= 240)
            return;
    }
    gte_stsz4(&polygon->zz[0], &polygon->zz[1], &polygon->zz[2], &polygon->zz[3]);
    polygon->z = (polygon->zz[0] < polygon->zz[1]) ? polygon->zz[1] : polygon->zz[0];
    if (polygon->z < polygon->zz[2])
        polygon->z = polygon->zz[2];
    if (polygon->z < polygon->zz[3])
        polygon->z = polygon->zz[3];
    polygon->z >>= 2;
    if (polygon->z < g_nearDrawDistance)
        return;
    polygon->tileUvs[0] = polygon->tileUvs[1] = g_mapTileUvs[tile & 0x1f];
    polygon->tileUvs[1] += 0x1f001f00;
    polygon->cornerOrder.word = g_tileCornerOrders[g_tileCornerOrderIndex].word;
    g_tilePolygonUvs[0] = g_tileCornerUv(g_tileCornerIndex(0));
    g_tilePolygonUvs[1] = g_tileCornerUv(g_tileCornerIndex(1));
    g_tilePolygonUvs[2] = g_tileCornerUv(g_tileCornerIndex(2));
    g_tilePolygonUvs[3] = g_tileCornerUv(g_tileCornerIndex(3));
    if (polygon->z < g_lightPatternDistance) {
        polygon->col[0] =
            (polygon->col[0] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[0].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[0].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[0].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[0] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        polygon->col[1] =
            (polygon->col[1] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[1].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[1].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[1].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[1] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        polygon->col[2] =
            (polygon->col[2] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[2].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[2].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[2].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[2] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        polygon->col[3] =
            (polygon->col[3] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[3].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[3].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[3].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[3] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
    }
    polygon->col[0] |= polygon->col[0] << 8 | polygon->col[0] << 16;
    polygon->col[1] |= polygon->col[1] << 8 | polygon->col[1] << 16;
    polygon->col[2] |= polygon->col[2] << 8 | polygon->col[2] << 16;
    polygon->col[3] |= polygon->col[3] << 8 | polygon->col[3] << 16;
    for (i = 0; i < 4; i++) {
        fogDepths[i] = polygon->zz[i] >> g_mapScaleShift;
        gte_lddp(fogDepths[i]);
        gte_ldrgb(&polygon->col[i]);
        gte_dpcs();
        gte_strgb(&polygon->col[i]);
    }
    clut = &g_polygonClut;
    paletteBank = tile & 0x80;
    paletteBank = paletteBank != 0;
    *clut = (paletteBank + 0x1f0) * 0x40 | (tile >> 3) & 8;
    if (!(tile & 0x20))
        *clut += MapFogPaletteStep(polygon->z); /* farther view */
    if (tile & MAP_ATTR_TRIANGLE) {
        if (g_polygonFirstHalfFacing >= 0) {
            if (g_polygonSecondHalfFacing > 0) {
                polygon->v[3] = polygon->v[1];
                CopyScreenPoint(&polygon->pt[3], &polygon->pt[1]); /* frame interpolation */
                polygon->col[3] = polygon->col[1];
                g_tilePolygonUvs[3] = g_tilePolygonUvs[1];
            }
        } else if (g_polygonSecondHalfFacing <= 0) {
            polygon->v[0] = polygon->v[2];
            CopyScreenPoint(&polygon->pt[0], &polygon->pt[2]); /* frame interpolation */
            polygon->col[0] = polygon->col[2];
            g_tilePolygonUvs[0] = g_tilePolygonUvs[2];
        }
    }
    if (g_tileScreenArea > 2048) {
        for (polygon->quadrant = 0; polygon->quadrant < 4; polygon->quadrant++) {
            polygon->quadrantTexture =
                (g_mapTileUvs[(tile & 0x1f) + 0x20] & (0xffu << (polygon->quadrant * 8))) >> (polygon->quadrant * 8);
            polygon->splitCorners.word = g_subtileCornerOrders[(polygon->quadrantTexture & 0xc0) >> 6].word;
            polygon->quadrantUvBase = (polygon->quadrantTexture & 7) << 5 | (polygon->quadrantTexture & 0x38) << 10;
            g_tileQuadrantUv(polygon->quadrant * 4 + g_tileSplitCornerIndex(0)) = polygon->quadrantUvBase;
            g_tileQuadrantUv(polygon->quadrant * 4 + g_tileSplitCornerIndex(1)) = polygon->quadrantUvBase + 0x1f;
            g_tileQuadrantUv(polygon->quadrant * 4 + g_tileSplitCornerIndex(2)) = polygon->quadrantUvBase + 0x1f00;
            g_tileQuadrantUv(polygon->quadrant * 4 + g_tileSplitCornerIndex(3)) = polygon->quadrantUvBase + 0x1f1f;
        }
        SPLIT_MAP_POLYGON(SplitNearMapTile(), g_nextPacket); /* farther view */
    } else {
        packet = g_nextPacket;
        PACKED_TILE_FIELD(packet, vertex[0].xy) = polygon->pt[0];
        PACKED_TILE_FIELD(packet, vertex[1].xy) = polygon->pt[1];
        PACKED_TILE_FIELD(packet, vertex[2].xy) = polygon->pt[2];
        PACKED_TILE_FIELD(packet, vertex[3].xy) = polygon->pt[3];
        COPY_MAP_QUAD_CORNERS(packet, polygon->pt); /* frame interpolation */
        PACKED_TILE_FIELD(packet, vertex[0].color) = polygon->col[0] | GPU_GOURAUD_TEXTURED_QUAD_COLOR;
        PACKED_TILE_FIELD(packet, vertex[1].color) = polygon->col[1];
        PACKED_TILE_FIELD(packet, vertex[2].color) = polygon->col[2];
        lastColor = polygon->col[3];
        PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
        PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
        PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
        PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
        PACKED_TILE_FIELD(packet, vertex[3].color) = lastColor;
        g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
        PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[polygon->z] & 0xffffff) | 0x0c000000;
        g_orderingTable[polygon->z] = PACKET_LINK(packet);
        HookMapPolygonFog(packet, g_nextPacket); /* farther view */
    }
}

/* 0x8006AD24 */
MapTileCornerIndices g_tileCornerOrders[16] = {
    { .corners = { { 0, 1, 2, 3 } } }, { .corners = { { 2, 0, 3, 1 } } }, { .corners = { { 3, 2, 1, 0 } } },
    { .corners = { { 1, 3, 0, 2 } } }, { .corners = { { 1, 0, 3, 2 } } }, { .corners = { { 0, 2, 1, 3 } } },
    { .corners = { { 2, 3, 0, 1 } } }, { .corners = { { 3, 1, 2, 0 } } }, { .corners = { { 1, 3, 0, 2 } } },
    { .corners = { { 0, 1, 2, 3 } } }, { .corners = { { 2, 0, 3, 1 } } }, { .corners = { { 3, 2, 1, 0 } } },
    { .corners = { { 3, 1, 2, 0 } } }, { .corners = { { 1, 0, 3, 2 } } }, { .corners = { { 0, 2, 1, 3 } } },
    { .corners = { { 2, 3, 0, 1 } } },
};

/* 0x80027D3C */
void TestMapPrimitiveVisibility(int cellX, int cellZ, int cell, short *spot)
{
    TileDrawWork *tile;
    uint32_t cornerHeights;
    WorldPoint out;
    int depth;
    short attributes;
    MapPiece *piece;

    attributes = cell;
    tile = g_mapTileWork;
    cornerHeights = g_currentMapCell->corners;
    if (attributes & MAP_ATTR_NOT_PIECE) {
        if ((short)(attributes & MAP_ATTR_DIAGONAL)) {
            tile->v[2].y = -(cornerHeights & 0xff) << 4;
            tile->v[0].y = -((cornerHeights & 0xff00) >> 4);
            tile->v[3].y = -((cornerHeights >> 16) & 0xff) << 4;
            tile->v[1].y = -((cornerHeights >> 24) & 0xff) << 4;
        } else {
            tile->v[0].y = -(cornerHeights & 0xff) << 4;
            tile->v[1].y = -((cornerHeights & 0xff00) >> 4);
            tile->v[2].y = -((cornerHeights >> 16) & 0xff) << 4;
            tile->v[3].y = -((cornerHeights >> 24) & 0xff) << 4;
        }
    }
    gte_ldv0(spot);
    gte_rt();
    gte_stlvnl(&out);
    depth = out.z >> 2;
    if (depth >= ViewDistance(g_drawDistance)) { /* farther view */
        return;
    }
    if (depth < 0) {
        depth = 0;
    }
    /* The side limit is about 1.66 times the depth, plus the tile radius. */
    depth = MapCellSideLimit(depth, spot, out.x, cornerHeights); /* widescreen */
    if (out.x < -depth || out.x > depth) {
        return;
    }
    depth = out.z >> 2;
    /* A cell without a map piece is drawn as a tile here. */
    if (attributes & MAP_ATTR_NOT_PIECE) {
        gte_SetTransVector(g_viewMatrix.translation);
        tile->v[0].y = (uint32_t)tile->v[0].y << g_mapScaleShift;
        tile->v[1].y = (uint32_t)tile->v[1].y << g_mapScaleShift;
        tile->v[2].y = (uint32_t)tile->v[2].y << g_mapScaleShift;
        tile->v[3].y = (uint32_t)tile->v[3].y << g_mapScaleShift;
        if (depth < g_nearTileDistance) {
            FI_MAP_TILE(DrawNearMapTile, cellX, cellZ, attributes, MAP_DRAW_NEAR); /* frame interpolation */
        } else {
            FI_MAP_TILE(DrawFarMapTile, cellX, cellZ, attributes, 0); /* frame interpolation */
        }
        gte_SetTransVector(g_mapViewTranslation);
    } else {
        piece = &g_mapPieces->pieces[attributes & MAP_ATTR_PIECE_MASK];
        if (depth < DetailDistance(g_highDetailDistance)) { /* farther view */
            piece->state |= MAP_PIECE_HIGH_DETAIL;
        } else if (depth < DetailDistance(g_mediumDetailDistance)) { /* farther view */
            piece->state |= MAP_PIECE_MEDIUM_DETAIL;
        } else {
            piece->state |= MAP_PIECE_LOW_DETAIL;
        }
        if (piece->drawTile >= 0) {
            return;
        }
        gte_SetTransVector(g_viewMatrix.translation);
        cornerHeights = g_currentMapCell->corners;
        if ((short)(attributes & MAP_ATTR_DIAGONAL)) {
            tile->v[2].y = -(cornerHeights & 0xff) << (g_mapScaleShift + 4);
            tile->v[0].y = -((cornerHeights & 0xff00) >> 8) << (g_mapScaleShift + 4);
            tile->v[3].y = -((cornerHeights >> 16) & 0xff) << (g_mapScaleShift + 4);
            tile->v[1].y = -((cornerHeights >> 24) & 0xff) << (g_mapScaleShift + 4);
        } else {
            tile->v[0].y = -(cornerHeights & 0xff) << (g_mapScaleShift + 4);
            tile->v[1].y = -((cornerHeights & 0xff00) >> 8) << (g_mapScaleShift + 4);
            tile->v[2].y = -((cornerHeights >> 16) & 0xff) << (g_mapScaleShift + 4);
            tile->v[3].y = -((cornerHeights >> 24) & 0xff) << (g_mapScaleShift + 4);
        }
        if (piece->state & MAP_PIECE_HIGH_DETAIL) {
            FI_MAP_TILE(DrawNearMapTile, piece->cellX, piece->cellZ, attributes & 0xf000 | piece->drawTile & 0xff | 0xc000, MAP_DRAW_NEAR); /* frame interpolation */
        } else {
            FI_MAP_TILE(DrawFarMapTile, piece->cellX, piece->cellZ, attributes & 0xf000 | piece->drawTile & 0xff | 0xc000, 0); /* frame interpolation */
        }
        gte_SetTransVector(g_mapViewTranslation);
    }
}

/* 0x8002D8FC */
void DrawFarFoggedMapTileColorAdjusted(int cellX, int cellZ, short tile)
{
    TileDrawWork *polygon = g_mapTileWork;
    uint32_t *packet;
    uint32_t paletteBank;
    uint32_t lastColor;
    unsigned int i;
    uint16_t *clut;

    if (tile & MAP_ATTR_DIAGONAL) {
        polygon->v[2].x = (uint32_t)((int16_t)((uint32_t)cellX << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[1].z = (uint32_t)((int16_t)((uint32_t)cellZ << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[0].x = g_tileCorner1X = (0x200u << g_mapScaleShift) + polygon->v[2].x;
        polygon->v[0].z = g_tileCorner2Z = (0x200u << g_mapScaleShift) + polygon->v[1].z;
    } else {
        polygon->v[2].x = polygon->v[0].x = (uint32_t)((int16_t)((uint32_t)cellX << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[2].z = (uint32_t)((int16_t)((uint32_t)cellZ << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[1].x = (0x200u << g_mapScaleShift) + polygon->v[2].x;
        polygon->v[0].z = g_tileCorner1Z = (0x200u << g_mapScaleShift) + polygon->v[2].z;
    }
    gte_ldv3c(polygon->v);
    g_tileCornerOrderIndex = (tile & 0x300) >> 8;
    gte_rtpt_b();
    polygon->cellCornerShades.word = g_currentMapCell->extra;
    if (tile & MAP_ATTR_DIAGONAL) {
        g_tileCornerOrderIndex += 8;
        polygon->v[3].x = polygon->v[2].x;
        polygon->v[3].z = polygon->v[1].z;
        polygon->col[2] = polygon->cellCornerShades.corners[0];
        polygon->col[0] = polygon->cellCornerShades.corners[1];
        polygon->col[3] = polygon->cellCornerShades.corners[2];
        polygon->col[1] = polygon->cellCornerShades.corners[3];
    } else {
        polygon->v[3].x = polygon->v[1].x;
        polygon->v[3].z = polygon->v[2].z;
        polygon->col[0] = polygon->cellCornerShades.corners[0];
        polygon->col[1] = polygon->cellCornerShades.corners[1];
        polygon->col[2] = polygon->cellCornerShades.corners[2];
        polygon->col[3] = polygon->cellCornerShades.corners[3];
    }
    gte_nclip();
    gte_stopz(&g_polygonFirstHalfFacing);
    gte_ldv0(&polygon->v[3]);
    gte_stsxy3(&polygon->pt[0], &polygon->pt[1], &polygon->pt[2]);
    gte_rtps();
    gte_nclip();
    gte_stopz(&g_polygonSecondHalfFacing);
    if (!(tile & MAP_ATTR_TWO_SIDED) && g_polygonFirstHalfFacing < 0 && g_polygonSecondHalfFacing > 0)
        return;
    gte_stsxy(&polygon->pt[3]);
    if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
        (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
        g_polygonAverageScreenY =
            (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] + g_tileScreenPoints[7]) >> 2;
        if (g_polygonAverageScreenY >= 240)
            return;
    }
    gte_stsz4(&polygon->zz[0], &polygon->zz[1], &polygon->zz[2], &polygon->zz[3]);
    polygon->z = (polygon->zz[0] < polygon->zz[1]) ? polygon->zz[1] : polygon->zz[0];
    if (polygon->z < polygon->zz[2])
        polygon->z = polygon->zz[2];
    if (polygon->z < polygon->zz[3])
        polygon->z = polygon->zz[3];
    polygon->tileUvs[0] = polygon->tileUvs[1] = g_mapTileUvs[tile & 0x1f];
    polygon->tileUvs[1] += 0x1f001f00;
    polygon->cornerOrder.word = g_tileCornerOrders[g_tileCornerOrderIndex].word;
    polygon->z >>= 2;
    g_tilePolygonUvs[0] = g_tileCornerUv(g_tileCornerIndex(0));
    g_tilePolygonUvs[1] = g_tileCornerUv(g_tileCornerIndex(1));
    g_tilePolygonUvs[2] = g_tileCornerUv(g_tileCornerIndex(2));
    g_tilePolygonUvs[3] = g_tileCornerUv(g_tileCornerIndex(3));
    if (polygon->z < g_lightPatternDistance) {
        polygon->col[0] =
            (polygon->col[0] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[0].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[0].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[0].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[0] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        polygon->col[1] =
            (polygon->col[1] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[1].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[1].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[1].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[1] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        polygon->col[2] =
            (polygon->col[2] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[2].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[2].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[2].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[2] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        polygon->col[3] =
            (polygon->col[3] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[3].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[3].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[3].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[3] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
    }
    polygon->col[0] |= polygon->col[0] << 8 | polygon->col[0] << 16;
    polygon->col[1] |= polygon->col[1] << 8 | polygon->col[1] << 16;
    polygon->col[2] |= polygon->col[2] << 8 | polygon->col[2] << 16;
    polygon->col[3] |= polygon->col[3] << 8 | polygon->col[3] << 16;
    g_mapTileColorAdjust();
    for (i = 0; i < 4; i++) {
        fogDepths[i] = polygon->zz[i] >> g_mapScaleShift;
        gte_lddp(fogDepths[i]);
        gte_ldrgb(&polygon->col[i]);
        gte_dpcs();
        gte_strgb(&polygon->col[i]);
    }
    clut = &g_polygonClut;
    paletteBank = tile & 0x80;
    paletteBank = paletteBank != 0;
    *clut = (paletteBank + 0x1f0) * 0x40 | (tile >> 3) & 8;
    if (!(tile & 0x20))
        *clut += MapFogPaletteStep(polygon->z); /* farther view */
    if (tile & MAP_ATTR_TRIANGLE) {
        if (g_polygonFirstHalfFacing >= 0) {
            if (g_polygonSecondHalfFacing > 0) {
                polygon->v[3] = polygon->v[1];
                CopyScreenPoint(&polygon->pt[3], &polygon->pt[1]); /* frame interpolation */
                polygon->col[3] = polygon->col[1];
                g_tilePolygonUvs[3] = g_tilePolygonUvs[1];
            }
        } else if (g_polygonSecondHalfFacing <= 0) {
            polygon->v[0] = polygon->v[2];
            CopyScreenPoint(&polygon->pt[0], &polygon->pt[2]); /* frame interpolation */
            polygon->col[0] = polygon->col[2];
            g_tilePolygonUvs[0] = g_tilePolygonUvs[2];
        }
    }
    packet = g_nextPacket;
    PACKED_TILE_FIELD(packet, vertex[0].xy) = polygon->pt[0];
    PACKED_TILE_FIELD(packet, vertex[1].xy) = polygon->pt[1];
    PACKED_TILE_FIELD(packet, vertex[2].xy) = polygon->pt[2];
    PACKED_TILE_FIELD(packet, vertex[3].xy) = polygon->pt[3];
    COPY_MAP_QUAD_CORNERS(packet, polygon->pt); /* frame interpolation */
    PACKED_TILE_FIELD(packet, vertex[0].color) = polygon->col[0] | GPU_GOURAUD_TEXTURED_QUAD_COLOR;
    PACKED_TILE_FIELD(packet, vertex[1].color) = polygon->col[1];
    PACKED_TILE_FIELD(packet, vertex[2].color) = polygon->col[2];
    lastColor = polygon->col[3];
    PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
    PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
    PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
    PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
    PACKED_TILE_FIELD(packet, vertex[3].color) = lastColor;
    g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
    PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[polygon->z] & 0xffffff) | 0x0c000000;
    g_orderingTable[polygon->z] = PACKET_LINK(packet);
    HookMapPolygonFog(packet, g_nextPacket); /* farther view */
}

typedef void (*FoggedMapQuadSplitter)(void);

extern uint32_t g_lightPattern[64];
extern void (*g_mapTileColorAdjust)(void);
extern FoggedMapQuadSplitter g_foggedMapQuadSplitters[3];

void SplitFoggedMapQuad(void);
void SplitFoggedMapQuadRows(void);
void SplitFoggedMapQuadColumns(void);

#define polygonMinX (*(int16_t *)FAST_MEMORY(0x1F8001D4))
#define polygonMinY (*(int16_t *)FAST_MEMORY(0x1F8001D6))
#define polygonMaxX (*(int16_t *)FAST_MEMORY(0x1F8001D8))
#define polygonMaxY (*(int16_t *)FAST_MEMORY(0x1F8001DA))
/* What DrawMapGeometry measures of the player each frame for the map piece drawers. The point shares corners[0]. */
#define playerPoint (*(PaddedShortVector *)FAST_MEMORY(0x1F8000C0))

#define LIGHT_PATTERN(v, depth)                                                                                  \
    ((g_lightPatternBytes[(g_lightPatternBytes[((((v).x + g_lightPatternScrollX) >> 4) + ((v).y >> 3)) & 0xff] + \
                           g_lightPatternBytes[(((v).z + g_lightPatternScrollZ) >> 4) & 0xff]) &                 \
                          0xff] >>                                                                               \
      1) *                                                                                                       \
     (g_lightPatternDistance - ((depth) >> 2)) / g_lightPatternDistance)

/* 0x80078E20 */
void (*g_mapGeometryDrawers[4])(void) = {
    DrawVisibleMapCells,
    DrawVisibleMapCellsFogged,
    SetMapPieceDetailLevels,
    DrawVisibleMapCellsFoggedColorAdjusted,
};

/* 0x80078E30 */
void (*g_mapPieceDrawers[4])(void) = {
    DrawVisibleMapPieces,
    DrawVisibleMapPiecesFogged,
    DrawVisibleMapPiecesNoTiles,
    DrawVisibleMapPiecesFoggedColorAdjusted,
};

/* 0x80078E40 */
FoggedMapQuadSplitter g_foggedMapQuadSplitters[3] = {
    SplitFoggedMapQuad,
    SplitFoggedMapQuadRows,
    SplitFoggedMapQuadColumns,
};

/* 0x8002F3C4 */
void DrawMapMesh(uint32_t *strips)
{
    MapDrawing *polygon;
    int stripRemaining;
    int polygonsLeft;
    uint32_t w0;
    uint32_t w1;
    uint32_t depthMode;
    uint32_t *packet;

    polygon = &g_mapDrawing;
    do {
        if ((polygon->drawFlags & 1) == 0) {
            vertexCursor = g_mapPieceDefs + (strips[0] & 0xffff);
            polygonsLeft = strips[0] >> 16;
            uvCursor = g_mapPieceDefs + (strips[1] & 0xffff);
            colorCursor = g_mapPieceDefs + (strips[1] >> 16);
            stripRemaining = 0;
            do {
                w0 = vertexCursor[0];
                w1 = vertexCursor[1];
                if (stripRemaining == 0) {
                    polygon->corners[0].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[0].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[0].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->corners[1].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[1].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[1].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->playerBottomDepth = vertexCursor[2];
                    polygon->corners[2].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                    gte_ldv3(&polygon->corners[0], &polygon->corners[1], &polygon->corners[2]);
                    polygon->playerBottomDepth = vertexCursor[3];
                    gte_rtpt_b();
                    polygon->corners[3].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[3].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                } else {
                    polygon->corners[2].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    gte_ldv0(&polygon->corners[2]);
                    polygon->corners[3].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    gte_rtps_b();
                    polygon->corners[3].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                }
                gte_nclip();
                gte_stopz(&g_polygonFirstHalfFacing);
                gte_ldv0(&polygon->corners[3]);
                gte_stsxy3(&polygon->screenPoints[0], &polygon->screenPoints[1], &polygon->screenPoints[2]);
                gte_rtps();
                gte_nclip();
                gte_stopz(&g_polygonSecondHalfFacing);
                if ((w0 & 0x20000000) == 0 && g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0) {
                    goto next;
                }
                g_polygonFirstHalfFacing = (g_polygonFirstHalfFacing - g_polygonSecondHalfFacing) >> 1;
                gte_stsxy(&polygon->screenPoints[3]);
                if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
                    (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
                    polygonMinY = (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] +
                                   g_tileScreenPoints[7]) >>
                                  2;
                    if ((uint16_t)polygonMinY >= 240) {
                        goto next;
                    }
                }
                if ((uint16_t)g_tileScreenPoints[0] >= 320 && (uint16_t)g_tileScreenPoints[2] >= 320 &&
                    (uint16_t)g_tileScreenPoints[4] >= 320 && (uint16_t)g_tileScreenPoints[6] >= 320) {
                    polygonMinX = (g_tileScreenPoints[0] + g_tileScreenPoints[2] + g_tileScreenPoints[4] +
                                   g_tileScreenPoints[6]) >>
                                  2;
                    if (MAP_POLYGON_PAST_SIDES(g_tileScreenPoints, polygonMinX)) { /* widescreen */
                        goto next;
                    }
                }
                gte_stsz4(&polygon->cornerDepths[0], &polygon->cornerDepths[1], &polygon->cornerDepths[2],
                          &polygon->cornerDepths[3]);
                polygon->depth = polygon->cornerDepths[0] < polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                                     : polygon->cornerDepths[0];
                if (polygon->depth < polygon->cornerDepths[2]) {
                    polygon->depth = polygon->cornerDepths[2];
                }
                if (polygon->depth < polygon->cornerDepths[3]) {
                    polygon->depth = polygon->cornerDepths[3];
                }
                polygon->depth >>= 2;
                polygon->polygonDepth = polygon->depth;
                depthMode = w0 & 0xc0000000;
                if (depthMode != 0x40000000) {
                    if (depthMode == 0) {
                        gte_avsz4();
                        gte_stotz(&polygon->playerBottomDepth);
                        polygon->depth = (polygon->depth + polygon->playerBottomDepth) >> 1;
                    } else if (depthMode == 0x80000000) {
                        if (polygon->depth >= 16) {
                            polygon->depth -= 16;
                        }
                    } else {
                        gte_avsz4();
                        gte_stotz(&polygon->depth);
                    }
                }
                polygon->clutAndTpage = g_mapMeshTexturePages[(w1 >> 24) & 0x3f];
                if (w0 & 0x3000000) {
                    polygon->blend = 0x2000000;
                    polygon->clutAndTpage |= ((w0 & 0x3000000) - 0x1000000) >> 3;
                } else {
                    polygon->blend = 0;
                }
                g_polygonClut += MapFogPaletteStep(polygon->depth); /* farther view */
                polygon->uvPairs[0] = uvCursor[0];
                polygon->uvPairs[1] = uvCursor[1];
                polygon->colors[0] = colorCursor[0];
                polygon->colors[1] = (polygon->colors[0] & 0xff00) >> 8;
                polygon->colors[2] = (polygon->colors[0] & 0xff0000) >> 16;
                polygon->colors[3] = (polygon->colors[0] & 0xff000000) >> 24;
                polygon->colors[0] &= 0xff;
                if (polygon->depth < g_lightPatternDistance) {
                    polygon->colors[0] =
                        (polygon->colors[0] + LIGHT_PATTERN(polygon->corners[0], polygon->cornerDepths[0])) & 0xff;
                    polygon->colors[1] =
                        (polygon->colors[1] + LIGHT_PATTERN(polygon->corners[1], polygon->cornerDepths[1])) & 0xff;
                    polygon->colors[2] =
                        (polygon->colors[2] + LIGHT_PATTERN(polygon->corners[2], polygon->cornerDepths[2])) & 0xff;
                    polygon->colors[3] =
                        (polygon->colors[3] + LIGHT_PATTERN(polygon->corners[3], polygon->cornerDepths[3])) & 0xff;
                }
                polygon->colors[0] |= polygon->colors[0] << 8 | polygon->colors[0] << 16;
                polygon->colors[1] |= polygon->colors[1] << 8 | polygon->colors[1] << 16;
                polygon->colors[2] |= polygon->colors[2] << 8 | polygon->colors[2] << 16;
                polygon->colors[3] |= polygon->colors[3] << 8 | polygon->colors[3] << 16;
                packet = g_nextPacket;
                g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
                PACKED_TILE_FIELD(packet, vertex[0].xy) = polygon->screenPoints[0].xy;
                PACKED_TILE_FIELD(packet, vertex[1].xy) = polygon->screenPoints[1].xy;
                PACKED_TILE_FIELD(packet, vertex[2].xy) = polygon->screenPoints[2].xy;
                PACKED_TILE_FIELD(packet, vertex[3].xy) = polygon->screenPoints[3].xy;
                COPY_MAP_QUAD_CORNERS(packet, polygon->screenPoints); /* frame interpolation */
                PACKED_TILE_FIELD(packet, vertex[0].color) =
                    polygon->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR | polygon->colors[0];
                PACKED_TILE_FIELD(packet, vertex[1].color) = polygon->colors[1];
                PACKED_TILE_FIELD(packet, vertex[2].color) = polygon->colors[2];
                PACKED_TILE_FIELD(packet, vertex[3].color) = polygon->colors[3];
                PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
                PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
                PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
                PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
                PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[polygon->depth] & 0xffffff) | 0x0c000000;
                g_orderingTable[polygon->depth] = PACKET_LINK(packet);
                HookMapPolygonFog(packet, g_nextPacket); /* farther view */
            next:
                if (stripRemaining == 0) {
                    stripRemaining = (vertexCursor[2] & 0xff000000) >> 24;
                    vertexCursor += 4;
                } else {
                    stripRemaining--;
                    vertexCursor += 2;
                }
                if (stripRemaining != 0) {
                    polygon->corners[0] = polygon->corners[2];
                    polygon->corners[1] = polygon->corners[3];
                }
                uvCursor += 2;
                colorCursor += 1;
            } while (--polygonsLeft != 0);
        }
        polygon->drawFlags >>= 1;
        strips += 2;
    } while (--g_mapMeshGroupCount != 0);
}

/* 0x8003004C */
void DrawMapPolygonList(uint32_t *strips)
{
    MapDrawing *polygon;
    int stripRemaining;
    int polygonsLeft;
    uint32_t w0;
    uint32_t w1;
    uint32_t depthMode;
    uint32_t *packet;

    polygon = &g_mapDrawing;
    do {
        if ((polygon->drawFlags & 1) == 0) {
            vertexCursor = g_mapPieceDefs + (strips[0] & 0xffff);
            polygonsLeft = strips[0] >> 16;
            uvCursor = g_mapPieceDefs + (strips[1] & 0xffff);
            colorCursor = g_mapPieceDefs + (strips[1] >> 16);
            stripRemaining = 0;
            do {
                w0 = vertexCursor[0];
                w1 = vertexCursor[1];
                if (stripRemaining == 0) {
                    polygon->corners[0].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[0].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[0].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->corners[1].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[1].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[1].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->playerBottomDepth = vertexCursor[2];
                    polygon->corners[2].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                    gte_ldv3(&polygon->corners[0], &polygon->corners[1], &polygon->corners[2]);
                    polygon->playerBottomDepth = vertexCursor[3];
                    gte_rtpt_b();
                    polygon->corners[3].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[3].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                } else {
                    polygon->corners[2].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    gte_ldv0(&polygon->corners[2]);
                    polygon->corners[3].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    gte_rtps_b();
                    polygon->corners[3].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                }
                gte_stflg(&g_polygonFirstHalfFacing);
                gte_nclip();
                if (g_polygonFirstHalfFacing & GTE_OVERFLOW_FLAGS) {
                    goto next;
                }
                gte_stopz(&g_polygonFirstHalfFacing);
                gte_ldv0(&polygon->corners[3]);
                gte_stsxy3(&polygon->screenPoints[0], &polygon->screenPoints[1], &polygon->screenPoints[2]);
                gte_rtps();
                gte_stflg(&g_polygonSecondHalfFacing);
                gte_nclip();
                if (g_polygonSecondHalfFacing & GTE_OVERFLOW_FLAGS) {
                    goto next;
                }
                gte_stopz(&g_polygonSecondHalfFacing);
                if ((w0 & 0x20000000) == 0 && g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0) {
                    goto next;
                }
                g_polygonFirstHalfFacing = (g_polygonFirstHalfFacing - g_polygonSecondHalfFacing) >> 1;
                gte_stsxy(&polygon->screenPoints[3]);
                if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
                    (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
                    polygonMinY = (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] +
                                   g_tileScreenPoints[7]) >>
                                  2;
                    if ((uint16_t)polygonMinY >= 240) {
                        goto next;
                    }
                }
                if ((uint16_t)g_tileScreenPoints[0] >= 320 && (uint16_t)g_tileScreenPoints[2] >= 320 &&
                    (uint16_t)g_tileScreenPoints[4] >= 320 && (uint16_t)g_tileScreenPoints[6] >= 320) {
                    polygonMinX = (g_tileScreenPoints[0] + g_tileScreenPoints[2] + g_tileScreenPoints[4] +
                                   g_tileScreenPoints[6]) >>
                                  2;
                    if (MAP_POLYGON_PAST_SIDES(g_tileScreenPoints, polygonMinX)) { /* widescreen */
                        goto next;
                    }
                }
                gte_stsz4(&polygon->cornerDepths[0], &polygon->cornerDepths[1], &polygon->cornerDepths[2],
                          &polygon->cornerDepths[3]);
                polygon->depth = polygon->cornerDepths[0] < polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                                     : polygon->cornerDepths[0];
                if (polygon->depth < polygon->cornerDepths[2]) {
                    polygon->depth = polygon->cornerDepths[2];
                }
                if (polygon->depth < polygon->cornerDepths[3]) {
                    polygon->depth = polygon->cornerDepths[3];
                }
                polygon->depth >>= 2;
                if (polygon->depth < g_nearDrawDistance) {
                    goto next;
                }
                polygon->polygonDepth = polygon->depth;
                depthMode = w0 & 0xc0000000;
                if (depthMode != 0x40000000) {
                    if (depthMode == 0) {
                        gte_avsz4();
                        gte_stotz(&polygon->playerBottomDepth);
                        polygon->depth = (polygon->depth + polygon->playerBottomDepth) >> 1;
                    } else if (depthMode == 0x80000000) {
                        if (polygon->depth >= 16) {
                            polygon->depth -= 16;
                        }
                    } else {
                        gte_avsz4();
                        gte_stotz(&polygon->depth);
                    }
                }
                polygon->clutAndTpage = g_mapMeshTexturePages[(w1 >> 24) & 0x3f];
                if (w0 & 0x3000000) {
                    polygon->blend = 0x2000000;
                    polygon->clutAndTpage |= ((w0 & 0x3000000) - 0x1000000) >> 3;
                } else if (polygon->polygonDepth < polygon->player.depth) {
                    polygon->playerBottomDepth = g_mapPlayerTopScreenX < g_tileScreenPoints[0];
                    if (g_mapPlayerTopScreenX < g_tileScreenPoints[2]) {
                        polygon->playerBottomDepth++;
                    }
                    if (g_mapPlayerTopScreenX < g_tileScreenPoints[4]) {
                        polygon->playerBottomDepth++;
                    }
                    if (g_mapPlayerTopScreenX < g_tileScreenPoints[6]) {
                        polygon->playerBottomDepth++;
                    }
                    if ((polygon->playerBottomDepth & 3) != 0) {
                        polygon->cornersBelowPlayer = g_mapPlayerTopScreenY < g_tileScreenPoints[1];
                        if (g_mapPlayerTopScreenY < g_tileScreenPoints[3]) {
                            polygon->cornersBelowPlayer++;
                        }
                        if (g_mapPlayerTopScreenY < g_tileScreenPoints[5]) {
                            polygon->cornersBelowPlayer++;
                        }
                        if (g_mapPlayerTopScreenY < g_tileScreenPoints[7]) {
                            polygon->cornersBelowPlayer++;
                        }
                        if (polygon->cornersBelowPlayer == 2) {
                            goto inFront;
                        }
                    }
                    polygon->playerBottomDepth = g_mapPlayerBottomScreenX < g_tileScreenPoints[0];
                    if (g_mapPlayerBottomScreenX < g_tileScreenPoints[2]) {
                        polygon->playerBottomDepth++;
                    }
                    if (g_mapPlayerBottomScreenX < g_tileScreenPoints[4]) {
                        polygon->playerBottomDepth++;
                    }
                    if (g_mapPlayerBottomScreenX < g_tileScreenPoints[6]) {
                        polygon->playerBottomDepth++;
                    }
                    if ((polygon->playerBottomDepth & 3) != 0) {
                        polygon->cornersBelowPlayer = g_mapPlayerBottomScreenY < g_tileScreenPoints[1];
                        if (g_mapPlayerBottomScreenY < g_tileScreenPoints[3]) {
                            polygon->cornersBelowPlayer++;
                        }
                        if (g_mapPlayerBottomScreenY < g_tileScreenPoints[5]) {
                            polygon->cornersBelowPlayer++;
                        }
                        if (g_mapPlayerBottomScreenY < g_tileScreenPoints[7]) {
                            polygon->cornersBelowPlayer++;
                        }
                        if (polygon->cornersBelowPlayer == 2) {
                        inFront:
                            polygon->blend = 0x2000000;
                            goto shaded;
                        }
                    }
                    polygon->blend = 0;
                } else {
                    polygon->blend = 0;
                }
            shaded:
                g_polygonClut += MapFogPaletteStep(polygon->depth); /* farther view */
                polygon->uvPairs[0] = uvCursor[0];
                polygon->uvPairs[1] = uvCursor[1];
                polygon->colors[0] = colorCursor[0];
                polygon->colors[1] = (polygon->colors[0] & 0xff00) >> 8;
                polygon->colors[2] = (polygon->colors[0] & 0xff0000) >> 16;
                polygon->colors[3] = polygon->colors[0] >> 24;
                polygon->colors[0] &= 0xff;
                if (polygon->depth < g_lightPatternDistance) {
                    polygon->colors[0] =
                        (polygon->colors[0] + LIGHT_PATTERN(polygon->corners[0], polygon->cornerDepths[0])) & 0xff;
                    polygon->colors[1] =
                        (polygon->colors[1] + LIGHT_PATTERN(polygon->corners[1], polygon->cornerDepths[1])) & 0xff;
                    polygon->colors[2] =
                        (polygon->colors[2] + LIGHT_PATTERN(polygon->corners[2], polygon->cornerDepths[2])) & 0xff;
                    polygon->colors[3] =
                        (polygon->colors[3] + LIGHT_PATTERN(polygon->corners[3], polygon->cornerDepths[3])) & 0xff;
                }
                polygon->colors[0] |= polygon->colors[0] << 8 | polygon->colors[0] << 16;
                polygon->colors[1] |= polygon->colors[1] << 8 | polygon->colors[1] << 16;
                polygon->colors[2] |= polygon->colors[2] << 8 | polygon->colors[2] << 16;
                polygon->colors[3] |= polygon->colors[3] << 8 | polygon->colors[3] << 16;
                if (polygon->depth < g_mapSplitDistance &&
                    (g_polygonFirstHalfFacing < 0 ? -g_polygonFirstHalfFacing : g_polygonFirstHalfFacing) > 3328 &&
                    (w0 & 0x10000000) == 0) {
                    SPLIT_MAP_POLYGON(g_foggedMapQuadSplitters[w1 >> 30](), g_nextPacket); /* farther view */
                    goto next;
                }
                packet = g_nextPacket;
                PACKED_TILE_FIELD(packet, vertex[0].xy) = polygon->screenPoints[0].xy;
                PACKED_TILE_FIELD(packet, vertex[1].xy) = polygon->screenPoints[1].xy;
                PACKED_TILE_FIELD(packet, vertex[2].xy) = polygon->screenPoints[2].xy;
                PACKED_TILE_FIELD(packet, vertex[3].xy) = polygon->screenPoints[3].xy;
                COPY_MAP_QUAD_CORNERS(packet, polygon->screenPoints); /* frame interpolation */
                PACKED_TILE_FIELD(packet, vertex[0].color) =
                    polygon->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR | polygon->colors[0];
                PACKED_TILE_FIELD(packet, vertex[1].color) = polygon->colors[1];
                PACKED_TILE_FIELD(packet, vertex[2].color) = polygon->colors[2];
                PACKED_TILE_FIELD(packet, vertex[3].color) = polygon->colors[3];
                PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
                PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
                PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
                PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
                g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
                PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[polygon->depth] & 0xffffff) | 0x0c000000;
                g_orderingTable[polygon->depth] = PACKET_LINK(packet);
                HookMapPolygonFog(packet, g_nextPacket); /* farther view */
            next:
                if (stripRemaining == 0) {
                    stripRemaining = vertexCursor[2] >> 24;
                    vertexCursor += 4;
                } else {
                    stripRemaining--;
                    vertexCursor += 2;
                }
                if (stripRemaining != 0) {
                    gte_ldv3(&polygon->corners[1], &polygon->corners[2], &polygon->corners[3]);
                    gte_rtpt();
                    polygon->corners[0] = polygon->corners[2];
                    polygon->corners[1] = polygon->corners[3];
                }
                uvCursor += 2;
                colorCursor += 1;
            } while (--polygonsLeft != 0);
        }
        polygon->drawFlags >>= 1;
        strips += 2;
    } while (--g_mapMeshGroupCount != 0);
}

/* Averages two packed colors, or two packed UV pairs, one byte channel at a time. */
#define MAP_AVERAGE_COLOR(a, b)                                                                        \
    (((((a) & 0xffu) + ((b) & 0xffu)) >> 1) | (((((a) & 0xff00u) + ((b) & 0xff00u)) >> 1) & 0xff00u) | \
     (((((a) & 0xff0000u) + ((b) & 0xff0000u)) >> 1) & 0xff0000u))
#define MAP_AVERAGE_UV(a, b) \
    (((((a) & 0xffu) + ((b) & 0xffu)) >> 1) | (((((a) & 0xff00u) + ((b) & 0xff00u)) >> 1) & 0xff00u))

/* 0x800297A8 */
void SplitNearMapTile(void)
{
    TileDrawWork *w;
    uint32_t i;
    PaddedShortVector *midpoint, *firstPoint, *secondPoint;
    uint32_t uvRow;
    uint32_t firstUvOffset, middleUvOffset, secondUvOffset;
    uint32_t middleVectorOffset, secondVectorOffset;
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *lastPacket;
    int area;
    int sum;
    int32_t *depth;

    w = g_mapTileWork;
    for (i = 0; i < 3; i++) {
        midpoint = (PaddedShortVector *)((i + 4) * sizeof(PaddedShortVector) + (uintptr_t)w);
        firstPoint = (PaddedShortVector *)(i * sizeof(PaddedShortVector) + (uintptr_t)w);
        secondPoint = (PaddedShortVector *)((i + 1) * sizeof(PaddedShortVector) + (uintptr_t)w);
        firstUvOffset = i * sizeof(uint16_t);
        midpoint->x = (firstPoint->x + secondPoint->x) >> 1;
        midpoint->y = (firstPoint->y + secondPoint->y) >> 1;
        midpoint->z = (firstPoint->z + secondPoint->z) >> 1;
        *(w->col + 4 + i) = MAP_AVERAGE_COLOR(*(w->col + i), *(w->col + i + 1));
        secondUvOffset = (i + 1) * sizeof(uint16_t);
        polygonUvs[4 + i] = MAP_AVERAGE_UV(*(uint16_t *)((uint8_t *)polygonUvs + firstUvOffset),
                                           *(uint16_t *)((uint8_t *)polygonUvs + secondUvOffset));
    }
    gte_ldv3c(&w->v[4]);
    gte_rtpt();
    for (i = 0; i < 2; i++) {
        middleUvOffset = (i + 7) * sizeof(uint16_t);
        middleVectorOffset = (i + 7) * sizeof(PaddedShortVector);
        firstPoint = w->v + i;
        sum = firstPoint->x;
        secondUvOffset = (i + 2) * sizeof(uint16_t);
        secondVectorOffset = (i + 2) * sizeof(PaddedShortVector);
        sum += ((PaddedShortVector *)(secondVectorOffset + (uintptr_t)w))->x;
        ((PaddedShortVector *)(middleVectorOffset + (uintptr_t)w))->x = sum >> 1;
        ((PaddedShortVector *)(middleVectorOffset + (uintptr_t)w))->y =
            (firstPoint->y + ((PaddedShortVector *)(secondVectorOffset + (uintptr_t)w))->y) >> 1;
        ((PaddedShortVector *)(middleVectorOffset + (uintptr_t)w))->z =
            (firstPoint->z + ((PaddedShortVector *)(secondVectorOffset + (uintptr_t)w))->z) >> 1;
        *(w->col + 7 + i) = MAP_AVERAGE_COLOR(*(w->col + i), *(w->col + i + 2));
        *(uint16_t *)((uint8_t *)polygonUvs + middleUvOffset) =
            MAP_AVERAGE_UV(polygonUvs[i], *(uint16_t *)((uint8_t *)polygonUvs + secondUvOffset));
    }
    gte_stsxy3(&w->pt[4], &w->pt[5], &w->pt[6]);
    gte_ldv3c(&w->v[7]);
    gte_rtpt();
    packet = g_nextPacket;
    i = 0;
    firstPacket = packet;
    gte_stsxy0(&w->pt[7]);
    gte_stsxy1(&w->pt[8]);
    for (; i < 4; i++) {
        w->splitCorners.word = g_splitTileQuadCorners[i].word;
        uvRow = g_tileCornerIndex(i) * 4;
        PACKED_TILE_FIELD(packet, vertex[0].xy) = *(w->pt + g_tileSplitCornerIndex(0));
        PACKED_TILE_FIELD(packet, vertex[1].xy) = *(w->pt + g_tileSplitCornerIndex(1));
        PACKED_TILE_FIELD(packet, vertex[2].xy) = *(w->pt + g_tileSplitCornerIndex(2));
        PACKED_TILE_FIELD(packet, vertex[3].xy) = *(w->pt + g_tileSplitCornerIndex(3));
        COPY_SPLIT_QUAD_CORNERS(packet, w->pt); /* frame interpolation */
        PACKED_TILE_FIELD(packet, vertex[0].color) =
            *(w->col + g_tileSplitCornerIndex(0)) | GPU_GOURAUD_TEXTURED_QUAD_COLOR;
        PACKED_TILE_FIELD(packet, vertex[1].color) = *(w->col + g_tileSplitCornerIndex(1));
        PACKED_TILE_FIELD(packet, vertex[2].color) = *(w->col + g_tileSplitCornerIndex(2));
        PACKED_TILE_FIELD(packet, vertex[3].color) = *(w->col + g_tileSplitCornerIndex(3));
        PACKED_TILE_FIELD(packet, vertex[0].uv) =
            g_tileQuadrantUv(uvRow + g_tileCornerIndex(0)) | ((uint32_t)g_polygonClut << 16);
        PACKED_TILE_FIELD(packet, vertex[1].uv) =
            g_tileQuadrantUv(uvRow + g_tileCornerIndex(1)) | ((uint32_t)g_polygonTpage << 16);
        PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tileQuadrantUv(uvRow + g_tileCornerIndex(2));
        PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tileQuadrantUv(uvRow + g_tileCornerIndex(3));
        PACKED_TILE_FIELD(packet, tag) =
            PACKET_TAG(packet + GPU_PACKET_WORDS(MapTileQuadPacket), GPU_PACKET_WORDS(MapTileQuadPacket) - 1);
        packet += GPU_PACKET_WORDS(MapTileQuadPacket);
        uvRow = 0;
        w->splitCorners.word = g_splitTileTriangleCorners[i].word;
        gte_ldv3(&w->v[g_tileSplitCornerIndex(0)], &w->v[g_tileSplitCornerIndex(1)], &w->v[g_tileSplitCornerIndex(2)]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&area);
        if (area >= 0) {
            PACKED_TILE_FIELD(packet, vertex[0].xy) = *(w->pt + g_tileSplitCornerIndex(0));
            PACKED_TILE_FIELD(packet, vertex[1].xy) = *(w->pt + g_tileSplitCornerIndex(1));
            PACKED_TILE_FIELD(packet, vertex[2].xy) = *(w->pt + g_tileSplitCornerIndex(2));
            COPY_SPLIT_TRIANGLE_CORNERS(packet, w->pt); /* frame interpolation */
            PACKED_TILE_FIELD(packet, vertex[0].color) =
                *(w->col + g_tileSplitCornerIndex(0)) | GPU_GOURAUD_TEXTURED_TRIANGLE_COLOR;
            PACKED_TILE_FIELD(packet, vertex[1].color) = *(w->col + g_tileSplitCornerIndex(1));
            PACKED_TILE_FIELD(packet, vertex[2].color) = *(w->col + g_tileSplitCornerIndex(2));
            PACKED_TILE_FIELD(packet, vertex[0].uv) =
                polygonUvs[g_tileSplitCornerIndex(0)] | ((uint32_t)g_polygonClut << 16);
            PACKED_TILE_FIELD(packet, vertex[1].uv) =
                polygonUvs[g_tileSplitCornerIndex(1)] | ((uint32_t)g_polygonTpage << 16);
            PACKED_TILE_FIELD(packet, vertex[2].uv) = polygonUvs[g_tileSplitCornerIndex(2)];
            PACKED_TILE_FIELD(packet, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(MapTileTrianglePacket),
                                                        GPU_PACKET_WORDS(MapTileTrianglePacket) - 1);
            packet += GPU_PACKET_WORDS(MapTileTrianglePacket);
            uvRow = 1;
        }
    }
    lastPacket =
        uvRow ? packet - GPU_PACKET_WORDS(MapTileTrianglePacket) : packet - GPU_PACKET_WORDS(MapTileQuadPacket);
    depth = &w->z;
    addPrims(&g_orderingTable[*depth], firstPacket, lastPacket);
    g_nextPacket = packet;
}

/* 0x80031084 */
void SplitFoggedMapQuad(void)
{
    TileDrawWork *w;
    uint32_t i;
    uint32_t hasTriangle;
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *lastPacket;
    int area;
    int sum;
    uint32_t middleUvOffset, secondUvOffset, firstUvOffset;
    PaddedShortVector *firstPoint, *secondPoint;
    PaddedShortVector *nearPoint, *farPoint, *midpoint, *middlePoint;
    int32_t *depth;

    w = g_mapTileWork;
    for (i = 0; i < 3; i++) {
        middlePoint = (PaddedShortVector *)((4 + i) * sizeof(PaddedShortVector) + (uintptr_t)w);
        firstPoint = (PaddedShortVector *)(i * sizeof(PaddedShortVector) + (uintptr_t)w);
        secondPoint = (PaddedShortVector *)((i + 1) * sizeof(PaddedShortVector) + (uintptr_t)w);
        secondUvOffset = (i + 1) * sizeof(uint16_t);
        middleUvOffset = (i + 4) * sizeof(uint16_t);
        firstUvOffset = i * sizeof(uint16_t);
        middlePoint->x = (firstPoint->x + secondPoint->x) >> 1;
        middlePoint->y = (firstPoint->y + secondPoint->y) >> 1;
        middlePoint->z = (firstPoint->z + secondPoint->z) >> 1;
        *(w->col + i + 4) = MAP_AVERAGE_COLOR(*(w->col + i), *(w->col + i + 1));
        *(uint16_t *)((uint8_t *)polygonUvs + middleUvOffset) =
            MAP_AVERAGE_UV(*(uint16_t *)((uint8_t *)polygonUvs + firstUvOffset),
                           *(uint16_t *)((uint8_t *)polygonUvs + secondUvOffset));
    }
    gte_ldv3(&w->v[4], &w->v[5], &w->v[6]);
    gte_rtpt();
    for (i = 0; i < 2; i++) {
        middleUvOffset = (i + 7) * sizeof(uint16_t);
        midpoint = (PaddedShortVector *)((7 + i) * sizeof(PaddedShortVector) + (uintptr_t)w);
        nearPoint = &w->v[i];
        sum = nearPoint->x;
        secondUvOffset = (i + 2) * sizeof(uint16_t);
        farPoint = (PaddedShortVector *)((i + 2) * sizeof(PaddedShortVector) + (uintptr_t)w);
        sum += farPoint->x;
        midpoint->x = sum >> 1;
        midpoint->y = (nearPoint->y + farPoint->y) >> 1;
        midpoint->z = (nearPoint->z + farPoint->z) >> 1;
        *(w->col + i + 7) = MAP_AVERAGE_COLOR(*(w->col + i), *(w->col + i + 2));
        *(uint16_t *)((uint8_t *)polygonUvs + middleUvOffset) =
            MAP_AVERAGE_UV(polygonUvs[i], *(uint16_t *)((uint8_t *)polygonUvs + secondUvOffset));
    }
    gte_stsxy3(&w->pt[4], &w->pt[5], &w->pt[6]);
    gte_ldv3(&w->v[7], &w->v[8], &w->v[6]);
    gte_rtpt();
    gte_stsxy0(&w->pt[7]);
    gte_stsxy1(&w->pt[8]);
    packet = g_nextPacket;
    firstPacket = packet;
    for (i = 0; i < 4; i++) {
        w->splitCorners.word = g_splitTileQuadCorners[i].word;
        PACKED_TILE_FIELD(packet, vertex[0].xy) = *(w->pt + g_tileSplitCornerIndex(0));
        PACKED_TILE_FIELD(packet, vertex[1].xy) = *(w->pt + g_tileSplitCornerIndex(1));
        PACKED_TILE_FIELD(packet, vertex[2].xy) = *(w->pt + g_tileSplitCornerIndex(2));
        PACKED_TILE_FIELD(packet, vertex[3].xy) = *(w->pt + g_tileSplitCornerIndex(3));
        COPY_SPLIT_QUAD_CORNERS(packet, w->pt); /* frame interpolation */
        PACKED_TILE_FIELD(packet, vertex[0].color) =
            *(w->col + g_tileSplitCornerIndex(0)) | w->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR;
        PACKED_TILE_FIELD(packet, vertex[1].color) = *(w->col + g_tileSplitCornerIndex(1));
        PACKED_TILE_FIELD(packet, vertex[2].color) = *(w->col + g_tileSplitCornerIndex(2));
        PACKED_TILE_FIELD(packet, vertex[3].color) = *(w->col + g_tileSplitCornerIndex(3));
        PACKED_TILE_FIELD(packet, vertex[0].uv) =
            polygonUvs[g_tileSplitCornerIndex(0)] | ((uint32_t)g_polygonClut << 16);
        PACKED_TILE_FIELD(packet, vertex[1].uv) =
            polygonUvs[g_tileSplitCornerIndex(1)] | ((uint32_t)g_polygonTpage << 16);
        PACKED_TILE_FIELD(packet, vertex[2].uv) = polygonUvs[g_tileSplitCornerIndex(2)];
        PACKED_TILE_FIELD(packet, vertex[3].uv) = polygonUvs[g_tileSplitCornerIndex(3)];
        PACKED_TILE_FIELD(packet, tag) =
            PACKET_TAG(packet + GPU_PACKET_WORDS(MapTileQuadPacket), GPU_PACKET_WORDS(MapTileQuadPacket) - 1);
        packet += GPU_PACKET_WORDS(MapTileQuadPacket);
        w->splitCorners.word = g_splitTileTriangleCorners[i].word;
        hasTriangle = 0;
        gte_ldv3(&w->v[g_tileSplitCornerIndex(0)], &w->v[g_tileSplitCornerIndex(1)], &w->v[g_tileSplitCornerIndex(2)]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&area);
        if (area >= 0) {
            PACKED_TILE_FIELD(packet, vertex[0].xy) = *(w->pt + g_tileSplitCornerIndex(0));
            PACKED_TILE_FIELD(packet, vertex[1].xy) = *(w->pt + g_tileSplitCornerIndex(1));
            PACKED_TILE_FIELD(packet, vertex[2].xy) = *(w->pt + g_tileSplitCornerIndex(2));
            COPY_SPLIT_TRIANGLE_CORNERS(packet, w->pt); /* frame interpolation */
            PACKED_TILE_FIELD(packet, vertex[0].color) =
                *(w->col + g_tileSplitCornerIndex(0)) | w->blend | GPU_GOURAUD_TEXTURED_TRIANGLE_COLOR;
            PACKED_TILE_FIELD(packet, vertex[1].color) = *(w->col + g_tileSplitCornerIndex(1));
            PACKED_TILE_FIELD(packet, vertex[2].color) = *(w->col + g_tileSplitCornerIndex(2));
            PACKED_TILE_FIELD(packet, vertex[0].uv) =
                polygonUvs[g_tileSplitCornerIndex(0)] | ((uint32_t)g_polygonClut << 16);
            PACKED_TILE_FIELD(packet, vertex[1].uv) =
                polygonUvs[g_tileSplitCornerIndex(1)] | ((uint32_t)g_polygonTpage << 16);
            PACKED_TILE_FIELD(packet, vertex[2].uv) = polygonUvs[g_tileSplitCornerIndex(2)];
            PACKED_TILE_FIELD(packet, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(MapTileTrianglePacket),
                                                        GPU_PACKET_WORDS(MapTileTrianglePacket) - 1);
            packet += GPU_PACKET_WORDS(MapTileTrianglePacket);
            hasTriangle = 1;
        }
    }
    lastPacket =
        hasTriangle ? packet - GPU_PACKET_WORDS(MapTileTrianglePacket) : packet - GPU_PACKET_WORDS(MapTileQuadPacket);
    depth = &w->z;
    addPrims(&g_orderingTable[*depth], firstPacket, lastPacket);
    g_nextPacket = packet;
}

/* 0x80031730 */
void SplitFoggedMapQuadRows(void)
{
    TileDrawWork *w;
    int32_t *depth;
    uint32_t i;
    uint32_t middleUvOffset, secondUvOffset, nearUvOffset, farUvOffset;
    uint32_t hasTriangle;
    PaddedShortVector *midpoint, *nearPoint, *farPoint;
    PaddedShortVector *firstPoint, *secondPoint;
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *lastPacket;
    int area;

    w = g_mapTileWork;
    for (i = 0; i < 2; i++) {
        firstPoint = &w->v[i];
        midpoint = (PaddedShortVector *)((6 + i) * sizeof(PaddedShortVector) + (uintptr_t)w);
        secondPoint = (PaddedShortVector *)((i + 2) * sizeof(PaddedShortVector) + (uintptr_t)w);
        nearPoint = (PaddedShortVector *)((4 + i) * sizeof(PaddedShortVector) + (uintptr_t)w);
        farPoint = (PaddedShortVector *)((8 + i) * sizeof(PaddedShortVector) + (uintptr_t)w);
        middleUvOffset = (i + 6) * sizeof(uint16_t);
        secondUvOffset = (i + 2) * sizeof(uint16_t);
        midpoint->x = (firstPoint->x + secondPoint->x) >> 1;
        midpoint->y = (firstPoint->y + secondPoint->y) >> 1;
        midpoint->z = (firstPoint->z + secondPoint->z) >> 1;
        nearUvOffset = (i + 4) * sizeof(uint16_t);
        nearPoint->x = (firstPoint->x + midpoint->x) >> 1;
        nearPoint->y = (firstPoint->y + midpoint->y) >> 1;
        nearPoint->z = (firstPoint->z + midpoint->z) >> 1;
        farUvOffset = (i + 8) * sizeof(uint16_t);
        farPoint->x = (secondPoint->x + midpoint->x) >> 1;
        farPoint->y = (secondPoint->y + midpoint->y) >> 1;
        farPoint->z = (secondPoint->z + midpoint->z) >> 1;
        gte_ldv3(nearPoint, midpoint, farPoint);
        gte_rtpt();
        *(w->col + i + 6) = MAP_AVERAGE_COLOR(*(w->col + i), *(w->col + i + 2));
        *(w->col + i + 4) = MAP_AVERAGE_COLOR(*(w->col + i), *(w->col + i + 6));
        *(w->col + i + 8) = MAP_AVERAGE_COLOR(*(w->col + i + 2), *(w->col + i + 6));
        *(uint16_t *)((uint8_t *)polygonUvs + middleUvOffset) =
            MAP_AVERAGE_UV(polygonUvs[i], *(uint16_t *)((uint8_t *)polygonUvs + secondUvOffset));
        *(uint16_t *)((uint8_t *)polygonUvs + nearUvOffset) =
            MAP_AVERAGE_UV(polygonUvs[i], *(uint16_t *)((uint8_t *)polygonUvs + middleUvOffset));
        *(uint16_t *)((uint8_t *)polygonUvs + farUvOffset) =
            MAP_AVERAGE_UV(*(uint16_t *)((uint8_t *)polygonUvs + secondUvOffset),
                           *(uint16_t *)((uint8_t *)polygonUvs + middleUvOffset));
        gte_stsxy3(&w->pt[4 + i], &w->pt[6 + i], &w->pt[8 + i]);
    }
    packet = g_nextPacket;
    firstPacket = packet;
    for (i = 0; i < 4; i++) {
        w->splitCorners.word = g_mapRowSplitQuadCorners[i].word;
        PACKED_TILE_FIELD(packet, vertex[0].xy) = *(w->pt + g_tileSplitCornerIndex(0));
        PACKED_TILE_FIELD(packet, vertex[1].xy) = *(w->pt + g_tileSplitCornerIndex(1));
        PACKED_TILE_FIELD(packet, vertex[2].xy) = *(w->pt + g_tileSplitCornerIndex(2));
        PACKED_TILE_FIELD(packet, vertex[3].xy) = *(w->pt + g_tileSplitCornerIndex(3));
        COPY_SPLIT_QUAD_CORNERS(packet, w->pt); /* frame interpolation */
        PACKED_TILE_FIELD(packet, vertex[0].color) =
            *(w->col + g_tileSplitCornerIndex(0)) | w->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR;
        PACKED_TILE_FIELD(packet, vertex[1].color) = *(w->col + g_tileSplitCornerIndex(1));
        PACKED_TILE_FIELD(packet, vertex[2].color) = *(w->col + g_tileSplitCornerIndex(2));
        PACKED_TILE_FIELD(packet, vertex[3].color) = *(w->col + g_tileSplitCornerIndex(3));
        PACKED_TILE_FIELD(packet, vertex[0].uv) =
            polygonUvs[g_tileSplitCornerIndex(0)] | ((uint32_t)g_polygonClut << 16);
        PACKED_TILE_FIELD(packet, vertex[1].uv) =
            polygonUvs[g_tileSplitCornerIndex(1)] | ((uint32_t)g_polygonTpage << 16);
        PACKED_TILE_FIELD(packet, vertex[2].uv) = polygonUvs[g_tileSplitCornerIndex(2)];
        PACKED_TILE_FIELD(packet, vertex[3].uv) = polygonUvs[g_tileSplitCornerIndex(3)];
        PACKED_TILE_FIELD(packet, tag) =
            PACKET_TAG(packet + GPU_PACKET_WORDS(MapTileQuadPacket), GPU_PACKET_WORDS(MapTileQuadPacket) - 1);
        packet += GPU_PACKET_WORDS(MapTileQuadPacket);
        hasTriangle = 0;
        w->splitCorners.word = g_mapRowSplitTriangleCorners[i].word;
        gte_ldv3(&w->v[g_tileSplitCornerIndex(0)], &w->v[g_tileSplitCornerIndex(1)], &w->v[g_tileSplitCornerIndex(2)]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&area);
        if (area >= 0) {
            PACKED_TILE_FIELD(packet, vertex[0].xy) = *(w->pt + g_tileSplitCornerIndex(0));
            PACKED_TILE_FIELD(packet, vertex[1].xy) = *(w->pt + g_tileSplitCornerIndex(1));
            PACKED_TILE_FIELD(packet, vertex[2].xy) = *(w->pt + g_tileSplitCornerIndex(2));
            COPY_SPLIT_TRIANGLE_CORNERS(packet, w->pt); /* frame interpolation */
            PACKED_TILE_FIELD(packet, vertex[0].color) =
                *(w->col + g_tileSplitCornerIndex(0)) | w->blend | GPU_GOURAUD_TEXTURED_TRIANGLE_COLOR;
            PACKED_TILE_FIELD(packet, vertex[1].color) = *(w->col + g_tileSplitCornerIndex(1));
            PACKED_TILE_FIELD(packet, vertex[2].color) = *(w->col + g_tileSplitCornerIndex(2));
            PACKED_TILE_FIELD(packet, vertex[0].uv) =
                polygonUvs[g_tileSplitCornerIndex(0)] | ((uint32_t)g_polygonClut << 16);
            PACKED_TILE_FIELD(packet, vertex[1].uv) =
                polygonUvs[g_tileSplitCornerIndex(1)] | ((uint32_t)g_polygonTpage << 16);
            PACKED_TILE_FIELD(packet, vertex[2].uv) = polygonUvs[g_tileSplitCornerIndex(2)];
            PACKED_TILE_FIELD(packet, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(MapTileTrianglePacket),
                                                        GPU_PACKET_WORDS(MapTileTrianglePacket) - 1);
            packet += GPU_PACKET_WORDS(MapTileTrianglePacket);
            hasTriangle = 1;
        }
    }
    lastPacket =
        hasTriangle ? packet - GPU_PACKET_WORDS(MapTileTrianglePacket) : packet - GPU_PACKET_WORDS(MapTileQuadPacket);
    depth = &w->z;
    addPrims(&g_orderingTable[*depth], firstPacket, lastPacket);
    g_nextPacket = packet;
}

/* 0x80031E54 */
void SplitFoggedMapQuadColumns(void)
{
    TileDrawWork *w;
    uint32_t i;
    uint32_t middleUvOffset, nearUvOffset, farUvOffset;
    uint32_t firstUvOffset;
    uint32_t first;
    uint32_t second;
    PaddedShortVector *midpoint, *nearPoint, *farPoint;
    PaddedShortVector *firstPoint, *secondPoint;
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *lastPacket;
    int area;
    int32_t *depth;

    w = g_mapTileWork;
    for (i = 0; i < 2; i++) {
        first = i ? 2 : 0;
        midpoint = (PaddedShortVector *)((6 + i) * sizeof(PaddedShortVector) + (uintptr_t)w);
        firstPoint = (PaddedShortVector *)(first * sizeof(PaddedShortVector) + (uintptr_t)w);
        second = first + 1;
        secondPoint = (PaddedShortVector *)(second * sizeof(PaddedShortVector) + (uintptr_t)w);
        nearPoint = (PaddedShortVector *)((4 + i) * sizeof(PaddedShortVector) + (uintptr_t)w);
        farPoint = (PaddedShortVector *)((8 + i) * sizeof(PaddedShortVector) + (uintptr_t)w);
        middleUvOffset = (i + 6) * sizeof(uint16_t);
        firstUvOffset = first * sizeof(uint16_t);
        midpoint->x = (firstPoint->x + secondPoint->x) >> 1;
        midpoint->y = (firstPoint->y + secondPoint->y) >> 1;
        midpoint->z = (firstPoint->z + secondPoint->z) >> 1;
        nearUvOffset = (i + 4) * sizeof(uint16_t);
        second *= sizeof(uint16_t);
        nearPoint->x = (firstPoint->x + midpoint->x) >> 1;
        nearPoint->y = (firstPoint->y + midpoint->y) >> 1;
        nearPoint->z = (firstPoint->z + midpoint->z) >> 1;
        farUvOffset = (i + 8) * sizeof(uint16_t);
        farPoint->x = (secondPoint->x + midpoint->x) >> 1;
        farPoint->y = (secondPoint->y + midpoint->y) >> 1;
        farPoint->z = (secondPoint->z + midpoint->z) >> 1;
        gte_ldv3(nearPoint, midpoint, farPoint);
        gte_rtpt();
        *(w->col + i + 6) = MAP_AVERAGE_COLOR(*(w->col + first), *(w->col + first + 1));
        *(w->col + i + 4) = MAP_AVERAGE_COLOR(*(w->col + first), *(w->col + i + 6));
        *(w->col + i + 8) = MAP_AVERAGE_COLOR(*(w->col + first + 1), *(w->col + i + 6));
        *(uint16_t *)((uint8_t *)polygonUvs + middleUvOffset) = MAP_AVERAGE_UV(
            *(uint16_t *)((uint8_t *)polygonUvs + firstUvOffset), *(uint16_t *)((uint8_t *)polygonUvs + second));
        *(uint16_t *)((uint8_t *)polygonUvs + nearUvOffset) =
            MAP_AVERAGE_UV(*(uint16_t *)((uint8_t *)polygonUvs + firstUvOffset),
                           *(uint16_t *)((uint8_t *)polygonUvs + middleUvOffset));
        *(uint16_t *)((uint8_t *)polygonUvs + farUvOffset) = MAP_AVERAGE_UV(
            *(uint16_t *)((uint8_t *)polygonUvs + second), *(uint16_t *)((uint8_t *)polygonUvs + middleUvOffset));
        gte_stsxy3(&w->pt[4 + i], &w->pt[6 + i], &w->pt[8 + i]);
    }
    packet = g_nextPacket;
    firstPacket = packet;
    for (i = 0; i < 4; i++) {
        w->splitCorners.word = g_mapColumnSplitQuadCorners[i].word;
        PACKED_TILE_FIELD(packet, vertex[0].xy) = *(w->pt + g_tileSplitCornerIndex(0));
        PACKED_TILE_FIELD(packet, vertex[1].xy) = *(w->pt + g_tileSplitCornerIndex(1));
        PACKED_TILE_FIELD(packet, vertex[2].xy) = *(w->pt + g_tileSplitCornerIndex(2));
        PACKED_TILE_FIELD(packet, vertex[3].xy) = *(w->pt + g_tileSplitCornerIndex(3));
        COPY_SPLIT_QUAD_CORNERS(packet, w->pt); /* frame interpolation */
        PACKED_TILE_FIELD(packet, vertex[0].color) =
            *(w->col + g_tileSplitCornerIndex(0)) | w->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR;
        PACKED_TILE_FIELD(packet, vertex[1].color) = *(w->col + g_tileSplitCornerIndex(1));
        PACKED_TILE_FIELD(packet, vertex[2].color) = *(w->col + g_tileSplitCornerIndex(2));
        PACKED_TILE_FIELD(packet, vertex[3].color) = *(w->col + g_tileSplitCornerIndex(3));
        PACKED_TILE_FIELD(packet, vertex[0].uv) =
            polygonUvs[g_tileSplitCornerIndex(0)] | ((uint32_t)g_polygonClut << 16);
        PACKED_TILE_FIELD(packet, vertex[1].uv) =
            polygonUvs[g_tileSplitCornerIndex(1)] | ((uint32_t)g_polygonTpage << 16);
        PACKED_TILE_FIELD(packet, vertex[2].uv) = polygonUvs[g_tileSplitCornerIndex(2)];
        PACKED_TILE_FIELD(packet, vertex[3].uv) = polygonUvs[g_tileSplitCornerIndex(3)];
        PACKED_TILE_FIELD(packet, tag) =
            PACKET_TAG(packet + GPU_PACKET_WORDS(MapTileQuadPacket), GPU_PACKET_WORDS(MapTileQuadPacket) - 1);
        packet += GPU_PACKET_WORDS(MapTileQuadPacket);
        first = 0;
        w->splitCorners.word = g_mapColumnSplitTriangleCorners[i].word;
        gte_ldv3(&w->v[g_tileSplitCornerIndex(0)], &w->v[g_tileSplitCornerIndex(1)], &w->v[g_tileSplitCornerIndex(2)]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&area);
        if (area >= 0) {
            PACKED_TILE_FIELD(packet, vertex[0].xy) = *(w->pt + g_tileSplitCornerIndex(0));
            PACKED_TILE_FIELD(packet, vertex[1].xy) = *(w->pt + g_tileSplitCornerIndex(1));
            PACKED_TILE_FIELD(packet, vertex[2].xy) = *(w->pt + g_tileSplitCornerIndex(2));
            COPY_SPLIT_TRIANGLE_CORNERS(packet, w->pt); /* frame interpolation */
            PACKED_TILE_FIELD(packet, vertex[0].color) =
                *(w->col + g_tileSplitCornerIndex(0)) | w->blend | GPU_GOURAUD_TEXTURED_TRIANGLE_COLOR;
            PACKED_TILE_FIELD(packet, vertex[1].color) = *(w->col + g_tileSplitCornerIndex(1));
            PACKED_TILE_FIELD(packet, vertex[2].color) = *(w->col + g_tileSplitCornerIndex(2));
            PACKED_TILE_FIELD(packet, vertex[0].uv) =
                polygonUvs[g_tileSplitCornerIndex(0)] | ((uint32_t)g_polygonClut << 16);
            PACKED_TILE_FIELD(packet, vertex[1].uv) =
                polygonUvs[g_tileSplitCornerIndex(1)] | ((uint32_t)g_polygonTpage << 16);
            PACKED_TILE_FIELD(packet, vertex[2].uv) = polygonUvs[g_tileSplitCornerIndex(2)];
            PACKED_TILE_FIELD(packet, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(MapTileTrianglePacket),
                                                        GPU_PACKET_WORDS(MapTileTrianglePacket) - 1);
            packet += GPU_PACKET_WORDS(MapTileTrianglePacket);
            first = 1;
        }
    }
    lastPacket =
        first ? packet - GPU_PACKET_WORDS(MapTileTrianglePacket) : packet - GPU_PACKET_WORDS(MapTileQuadPacket);
    depth = &w->z;
    addPrims(&g_orderingTable[*depth], firstPacket, lastPacket);
    g_nextPacket = packet;
}

/* 0x80032974 */
void DrawFoggedMapMesh(uint32_t *strips)
{
    MapDrawing *polygon;
    int stripRemaining;
    int polygonsLeft;
    uint32_t w0;
    uint32_t w1;
    int i;
    uint32_t depthMode;
    uint32_t *packet;

    polygon = &g_mapDrawing;
    do {
        if ((polygon->drawFlags & 1) == 0) {
            vertexCursor = g_mapPieceDefs + (strips[0] & 0xffff);
            polygonsLeft = strips[0] >> 16;
            uvCursor = g_mapPieceDefs + (strips[1] & 0xffff);
            colorCursor = g_mapPieceDefs + (strips[1] >> 16);
            stripRemaining = 0;
            do {
                w0 = vertexCursor[0];
                w1 = vertexCursor[1];
                if (stripRemaining == 0) {
                    polygon->corners[0].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[0].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[0].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->corners[1].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[1].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[1].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->playerBottomDepth = vertexCursor[2];
                    polygon->corners[2].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                    gte_ldv3(&polygon->corners[0], &polygon->corners[1], &polygon->corners[2]);
                    polygon->playerBottomDepth = vertexCursor[3];
                    gte_rtpt_b();
                    polygon->corners[3].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[3].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                } else {
                    polygon->corners[2].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    gte_ldv0(&polygon->corners[2]);
                    polygon->corners[3].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    gte_rtps_b();
                    polygon->corners[3].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                }
                gte_nclip();
                gte_stopz(&g_polygonFirstHalfFacing);
                gte_ldv0(&polygon->corners[3]);
                gte_stsxy3(&polygon->screenPoints[0], &polygon->screenPoints[1], &polygon->screenPoints[2]);
                gte_rtps();
                gte_nclip();
                gte_stopz(&g_polygonSecondHalfFacing);
                w0 &= 0xff000000;
                if (!(w0 & 0x20000000) && g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0) {
                    if (!(w0 & 0x4000000)) {
                        goto next;
                    }
                    w0 |= 1;
                }
                g_polygonFirstHalfFacing = (g_polygonFirstHalfFacing - g_polygonSecondHalfFacing) >> 1;
                gte_stsxy(&polygon->screenPoints[3]);
                if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
                    (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
                    polygonMinY = (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] +
                                   g_tileScreenPoints[7]) >>
                                  2;
                    if ((uint16_t)polygonMinY >= 240) {
                        goto next;
                    }
                }
                if ((uint16_t)g_tileScreenPoints[0] >= 320 && (uint16_t)g_tileScreenPoints[2] >= 320 &&
                    (uint16_t)g_tileScreenPoints[4] >= 320 && (uint16_t)g_tileScreenPoints[6] >= 320) {
                    polygonMinX = (g_tileScreenPoints[0] + g_tileScreenPoints[2] + g_tileScreenPoints[4] +
                                   g_tileScreenPoints[6]) >>
                                  2;
                    if (MAP_POLYGON_PAST_SIDES(g_tileScreenPoints, polygonMinX)) { /* widescreen */
                        goto next;
                    }
                }
                gte_stsz4(&polygon->cornerDepths[0], &polygon->cornerDepths[1], &polygon->cornerDepths[2],
                          &polygon->cornerDepths[3]);
                polygon->depth = polygon->cornerDepths[0] < polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                                     : polygon->cornerDepths[0];
                if (polygon->depth < polygon->cornerDepths[2]) {
                    polygon->depth = polygon->cornerDepths[2];
                }
                if (polygon->depth < polygon->cornerDepths[3]) {
                    polygon->depth = polygon->cornerDepths[3];
                }
                polygon->depth >>= 2;
                polygon->polygonDepth = polygon->depth;
                /* The nearest corner's depth, kept in the fog loop's counter. */
                i = polygon->cornerDepths[0] > polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                        : polygon->cornerDepths[0];
                if (i > polygon->cornerDepths[2]) {
                    i = polygon->cornerDepths[2];
                }
                if (i > polygon->cornerDepths[3]) {
                    i = polygon->cornerDepths[3];
                }
                i >>= 2;
                if (i < polygon->player.depth && (w0 & 1)) {
                    goto next;
                }
                depthMode = w0 & 0xc0000000;
                if (depthMode != 0x40000000) {
                    if (depthMode == 0) {
                        gte_avsz4();
                        gte_stotz(&polygon->playerBottomDepth);
                        polygon->depth = (polygon->depth + polygon->playerBottomDepth) >> 1;
                    } else if (depthMode == 0x80000000) {
                        if (polygon->depth >= 16) {
                            polygon->depth -= 16;
                        }
                    } else {
                        gte_avsz4();
                        gte_stotz(&polygon->depth);
                    }
                }
                polygon->clutAndTpage = g_mapMeshTexturePages[(w1 >> 24) & 0x3f];
                if (w0 & 0x3000000) {
                    polygon->blend = 0x2000000;
                    polygon->clutAndTpage |= ((w0 & 0x3000000) - 0x1000000) >> 3;
                } else {
                    polygon->blend = 0;
                }
                g_polygonClut += MapFogPaletteStep(polygon->depth); /* farther view */
                polygon->uvPairs[0] = uvCursor[0];
                polygon->uvPairs[1] = uvCursor[1];
                polygon->colors[0] = colorCursor[0];
                polygon->colors[1] = (polygon->colors[0] & 0xff00) >> 8;
                polygon->colors[2] = (polygon->colors[0] & 0xff0000) >> 16;
                polygon->colors[3] = (polygon->colors[0] & 0xff000000) >> 24;
                polygon->colors[0] &= 0xff;
                if (polygon->depth < g_lightPatternDistance) {
                    polygon->colors[0] =
                        (polygon->colors[0] + LIGHT_PATTERN(polygon->corners[0], polygon->cornerDepths[0])) & 0xff;
                    polygon->colors[1] =
                        (polygon->colors[1] + LIGHT_PATTERN(polygon->corners[1], polygon->cornerDepths[1])) & 0xff;
                    polygon->colors[2] =
                        (polygon->colors[2] + LIGHT_PATTERN(polygon->corners[2], polygon->cornerDepths[2])) & 0xff;
                    polygon->colors[3] =
                        (polygon->colors[3] + LIGHT_PATTERN(polygon->corners[3], polygon->cornerDepths[3])) & 0xff;
                }
                polygon->colors[0] |= polygon->colors[0] << 8 | polygon->colors[0] << 16;
                polygon->colors[1] |= polygon->colors[1] << 8 | polygon->colors[1] << 16;
                polygon->colors[2] |= polygon->colors[2] << 8 | polygon->colors[2] << 16;
                polygon->colors[3] |= polygon->colors[3] << 8 | polygon->colors[3] << 16;
                packet = g_nextPacket;
                g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
                PACKED_TILE_FIELD(packet, vertex[0].xy) = polygon->screenPoints[0].xy;
                PACKED_TILE_FIELD(packet, vertex[1].xy) = polygon->screenPoints[1].xy;
                PACKED_TILE_FIELD(packet, vertex[2].xy) = polygon->screenPoints[2].xy;
                PACKED_TILE_FIELD(packet, vertex[3].xy) = polygon->screenPoints[3].xy;
                COPY_MAP_QUAD_CORNERS(packet, polygon->screenPoints); /* frame interpolation */
                if (w0 & 1) {
                    PACKED_TILE_FIELD(packet, vertex[0].color) =
                        polygon->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR | 0x10101;
                    PACKED_TILE_FIELD(packet, vertex[1].color) = PACKED_TILE_FIELD(packet, vertex[2].color) =
                        PACKED_TILE_FIELD(packet, vertex[3].color) = 0x10101;
                } else {
                    for (i = 0; i < 4; i++) {
                        fogDepths[i] = polygon->cornerDepths[i] >> g_mapScaleShift;
                        gte_lddp(fogDepths[i]);
                        gte_ldrgb(&polygon->colors[i]);
                        gte_dpcs();
                        gte_strgb(&polygon->colors[i]);
                    }
                    PACKED_TILE_FIELD(packet, vertex[0].color) =
                        polygon->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR | polygon->colors[0];
                    PACKED_TILE_FIELD(packet, vertex[1].color) = polygon->colors[1];
                    PACKED_TILE_FIELD(packet, vertex[2].color) = polygon->colors[2];
                    PACKED_TILE_FIELD(packet, vertex[3].color) = polygon->colors[3];
                }
                PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
                PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
                PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
                PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
                PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[polygon->depth] & 0xffffff) | 0x0c000000;
                g_orderingTable[polygon->depth] = PACKET_LINK(packet);
                HookMapPolygonFog(packet, g_nextPacket); /* farther view */
            next:
                if (stripRemaining == 0) {
                    stripRemaining = (vertexCursor[2] & 0xff000000) >> 24;
                    vertexCursor += 4;
                } else {
                    stripRemaining--;
                    vertexCursor += 2;
                }
                if (stripRemaining != 0) {
                    polygon->corners[0] = polygon->corners[2];
                    polygon->corners[1] = polygon->corners[3];
                }
                uvCursor += 2;
                colorCursor += 1;
            } while (--polygonsLeft != 0);
        }
        polygon->drawFlags >>= 1;
        strips += 2;
    } while (--g_mapMeshGroupCount != 0);
}

/* 0x80033748 */
void DrawMapPolygonListFogged(uint32_t *strips)
{
    MapDrawing *polygon;
    int stripRemaining;
    int polygonsLeft;
    uint32_t w0;
    uint32_t w1;
    int i;
    uint32_t depthMode;
    uint32_t *packet;

    polygon = &g_mapDrawing;
    do {
        if ((polygon->drawFlags & 1) == 0) {
            vertexCursor = g_mapPieceDefs + (strips[0] & 0xffff);
            polygonsLeft = strips[0] >> 16;
            uvCursor = g_mapPieceDefs + (strips[1] & 0xffff);
            colorCursor = g_mapPieceDefs + (strips[1] >> 16);
            stripRemaining = 0;
            do {
                w0 = vertexCursor[0];
                w1 = vertexCursor[1];
                if (stripRemaining == 0) {
                    polygon->corners[0].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[0].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[0].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->corners[1].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[1].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[1].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->playerBottomDepth = vertexCursor[2];
                    polygon->corners[2].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                    gte_ldv3(&polygon->corners[0], &polygon->corners[1], &polygon->corners[2]);
                    polygon->playerBottomDepth = vertexCursor[3];
                    gte_rtpt_b();
                    polygon->corners[3].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[3].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                } else {
                    polygon->corners[2].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    gte_ldv0(&polygon->corners[2]);
                    polygon->corners[3].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    gte_rtps_b();
                    polygon->corners[3].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                }
                gte_stflg(&g_polygonFirstHalfFacing);
                gte_nclip();
                if (g_polygonFirstHalfFacing & GTE_OVERFLOW_FLAGS) {
                    goto next;
                }
                gte_stopz(&g_polygonFirstHalfFacing);
                gte_ldv0(&polygon->corners[3]);
                gte_stsxy3(&polygon->screenPoints[0], &polygon->screenPoints[1], &polygon->screenPoints[2]);
                gte_rtps();
                gte_stflg(&g_polygonSecondHalfFacing);
                gte_nclip();
                if (g_polygonSecondHalfFacing & GTE_OVERFLOW_FLAGS) {
                    goto next;
                }
                gte_stopz(&g_polygonSecondHalfFacing);
                w0 &= 0xff000000;
                if (!(w0 & 0x20000000) && g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0) {
                    if (!(w0 & 0x4000000)) {
                        goto next;
                    }
                    w0 |= 1;
                }
                g_polygonFirstHalfFacing = (g_polygonFirstHalfFacing - g_polygonSecondHalfFacing) >> 1;
                gte_stsxy(&polygon->screenPoints[3]);
                if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
                    (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
                    polygonMinY = (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] +
                                   g_tileScreenPoints[7]) >>
                                  2;
                    if ((uint16_t)polygonMinY >= 240) {
                        goto next;
                    }
                }
                if ((uint16_t)g_tileScreenPoints[0] >= 320 && (uint16_t)g_tileScreenPoints[2] >= 320 &&
                    (uint16_t)g_tileScreenPoints[4] >= 320 && (uint16_t)g_tileScreenPoints[6] >= 320) {
                    polygonMinX = (g_tileScreenPoints[0] + g_tileScreenPoints[2] + g_tileScreenPoints[4] +
                                   g_tileScreenPoints[6]) >>
                                  2;
                    if (MAP_POLYGON_PAST_SIDES(g_tileScreenPoints, polygonMinX)) { /* widescreen */
                        goto next;
                    }
                }
                gte_stsz4(&polygon->cornerDepths[0], &polygon->cornerDepths[1], &polygon->cornerDepths[2],
                          &polygon->cornerDepths[3]);
                polygon->depth = polygon->cornerDepths[0] < polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                                     : polygon->cornerDepths[0];
                if (polygon->depth < polygon->cornerDepths[2]) {
                    polygon->depth = polygon->cornerDepths[2];
                }
                if (polygon->depth < polygon->cornerDepths[3]) {
                    polygon->depth = polygon->cornerDepths[3];
                }
                polygon->depth >>= 2;
                if (polygon->depth < g_nearDrawDistance) {
                    goto next;
                }
                polygon->polygonDepth = polygon->depth;
                /* The nearest corner's depth, kept in the color loop's counter. */
                i = polygon->cornerDepths[0] > polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                        : polygon->cornerDepths[0];
                if (i > polygon->cornerDepths[2]) {
                    i = polygon->cornerDepths[2];
                }
                if (i > polygon->cornerDepths[3]) {
                    i = polygon->cornerDepths[3];
                }
                i >>= 2;
                if (i < polygon->player.depth && (w0 & 1)) {
                    goto next;
                }
                depthMode = w0 & 0xc0000000;
                if (depthMode != 0x40000000) {
                    if (depthMode == 0) {
                        gte_avsz4();
                        gte_stotz(&polygon->playerBottomDepth);
                        polygon->depth = (polygon->depth + polygon->playerBottomDepth) >> 1;
                    } else if (depthMode == 0x80000000) {
                        if (polygon->depth >= 16) {
                            polygon->depth -= 16;
                        }
                    } else {
                        gte_avsz4();
                        gte_stotz(&polygon->depth);
                    }
                }
                polygon->clutAndTpage = g_mapMeshTexturePages[(w1 >> 24) & 0x3f];
                if (w0 & 0x3000000) {
                    polygon->blend = 0x2000000;
                    polygon->clutAndTpage |= ((w0 & 0x3000000) - 0x1000000) >> 3;
                } else if (polygon->polygonDepth < polygon->player.depth) {
                    polygonMinX =
                        g_tileScreenPoints[0] > g_tileScreenPoints[2] ? g_tileScreenPoints[2] : g_tileScreenPoints[0];
                    if (polygonMinX > g_tileScreenPoints[4]) {
                        polygonMinX = g_tileScreenPoints[4];
                    }
                    if (polygonMinX > g_tileScreenPoints[6]) {
                        polygonMinX = g_tileScreenPoints[6];
                    }
                    polygonMaxX =
                        g_tileScreenPoints[0] < g_tileScreenPoints[2] ? g_tileScreenPoints[2] : g_tileScreenPoints[0];
                    if (polygonMaxX < g_tileScreenPoints[4]) {
                        polygonMaxX = g_tileScreenPoints[4];
                    }
                    if (polygonMaxX < g_tileScreenPoints[6]) {
                        polygonMaxX = g_tileScreenPoints[6];
                    }
                    polygonMinY =
                        g_tileScreenPoints[1] > g_tileScreenPoints[3] ? g_tileScreenPoints[3] : g_tileScreenPoints[1];
                    if (polygonMinY > g_tileScreenPoints[5]) {
                        polygonMinY = g_tileScreenPoints[5];
                    }
                    if (polygonMinY > g_tileScreenPoints[7]) {
                        polygonMinY = g_tileScreenPoints[7];
                    }
                    polygonMaxY =
                        g_tileScreenPoints[1] < g_tileScreenPoints[3] ? g_tileScreenPoints[3] : g_tileScreenPoints[1];
                    if (polygonMaxY < g_tileScreenPoints[5]) {
                        polygonMaxY = g_tileScreenPoints[5];
                    }
                    if (polygonMaxY < g_tileScreenPoints[7]) {
                        polygonMaxY = g_tileScreenPoints[7];
                    }
                    polygon->blend = g_mapPlayerBottomScreenX < polygonMinX || g_mapPlayerTopScreenX > polygonMaxX ||
                                             g_mapPlayerBottomScreenY < polygonMinY ||
                                             g_mapPlayerTopScreenY > polygonMaxY
                                         ? 0
                                         : 0x2000000;
                    if (polygon->blend == 0x2000000 && (w0 & 1)) {
                        goto next;
                    }
                } else {
                    polygon->blend = 0;
                }
                g_polygonClut += MapFogPaletteStep(polygon->depth); /* farther view */
                polygon->uvPairs[0] = uvCursor[0];
                polygon->uvPairs[1] = uvCursor[1];
                polygon->colors[0] = colorCursor[0];
                polygon->colors[1] = (polygon->colors[0] & 0xff00) >> 8;
                polygon->colors[2] = (polygon->colors[0] & 0xff0000) >> 16;
                polygon->colors[3] = polygon->colors[0] >> 24;
                polygon->colors[0] &= 0xff;
                if (polygon->depth < g_lightPatternDistance) {
                    polygon->colors[0] =
                        (polygon->colors[0] + LIGHT_PATTERN(polygon->corners[0], polygon->cornerDepths[0])) & 0xff;
                    polygon->colors[1] =
                        (polygon->colors[1] + LIGHT_PATTERN(polygon->corners[1], polygon->cornerDepths[1])) & 0xff;
                    polygon->colors[2] =
                        (polygon->colors[2] + LIGHT_PATTERN(polygon->corners[2], polygon->cornerDepths[2])) & 0xff;
                    polygon->colors[3] =
                        (polygon->colors[3] + LIGHT_PATTERN(polygon->corners[3], polygon->cornerDepths[3])) & 0xff;
                }
                polygon->colors[0] |= polygon->colors[0] << 8 | polygon->colors[0] << 16;
                polygon->colors[1] |= polygon->colors[1] << 8 | polygon->colors[1] << 16;
                polygon->colors[2] |= polygon->colors[2] << 8 | polygon->colors[2] << 16;
                polygon->colors[3] |= polygon->colors[3] << 8 | polygon->colors[3] << 16;
                if (w0 & 1) {
                    polygon->colors[0] = polygon->colors[1] = polygon->colors[2] = polygon->colors[3] = 0x10101;
                } else {
                    for (i = 0; i < 4; i++) {
                        fogDepths[i] = polygon->cornerDepths[i] >> g_mapScaleShift;
                        gte_lddp(fogDepths[i]);
                        gte_ldrgb(&polygon->colors[i]);
                        gte_dpcs();
                        gte_strgb(&polygon->colors[i]);
                    }
                }
                if (polygon->depth < g_mapSplitDistance &&
                    (g_polygonFirstHalfFacing < 0 ? -g_polygonFirstHalfFacing : g_polygonFirstHalfFacing) > 3328 &&
                    (w0 & 0x10000000) == 0) {
                    SPLIT_MAP_POLYGON(g_foggedMapQuadSplitters[w1 >> 30](), g_nextPacket); /* farther view */
                    goto next;
                }
                packet = g_nextPacket;
                PACKED_TILE_FIELD(packet, vertex[0].xy) = polygon->screenPoints[0].xy;
                PACKED_TILE_FIELD(packet, vertex[1].xy) = polygon->screenPoints[1].xy;
                PACKED_TILE_FIELD(packet, vertex[2].xy) = polygon->screenPoints[2].xy;
                PACKED_TILE_FIELD(packet, vertex[3].xy) = polygon->screenPoints[3].xy;
                COPY_MAP_QUAD_CORNERS(packet, polygon->screenPoints); /* frame interpolation */
                PACKED_TILE_FIELD(packet, vertex[0].color) =
                    polygon->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR | polygon->colors[0];
                PACKED_TILE_FIELD(packet, vertex[1].color) = polygon->colors[1];
                PACKED_TILE_FIELD(packet, vertex[2].color) = polygon->colors[2];
                PACKED_TILE_FIELD(packet, vertex[3].color) = polygon->colors[3];
                PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
                PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
                PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
                PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
                g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
                PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[polygon->depth] & 0xffffff) | 0x0c000000;
                g_orderingTable[polygon->depth] = PACKET_LINK(packet);
                HookMapPolygonFog(packet, g_nextPacket); /* farther view */
            next:
                if (stripRemaining == 0) {
                    stripRemaining = vertexCursor[2] >> 24;
                    vertexCursor += 4;
                } else {
                    stripRemaining--;
                    vertexCursor += 2;
                }
                if (stripRemaining != 0) {
                    gte_ldv3(&polygon->corners[1], &polygon->corners[2], &polygon->corners[3]);
                    gte_rtpt();
                    polygon->corners[0] = polygon->corners[2];
                    polygon->corners[1] = polygon->corners[3];
                }
                uvCursor += 2;
                colorCursor += 1;
            } while (--polygonsLeft != 0);
        }
        polygon->drawFlags >>= 1;
        strips += 2;
    } while (--g_mapMeshGroupCount != 0);
}

/* 0x80034C48 */
void DrawMapMeshNoTiles(uint32_t *strips)
{
    MapDrawing *polygon;
    int stripRemaining;
    int polygonsLeft;
    uint32_t w0;
    uint32_t w1;
    uint32_t depthMode;
    uint32_t *packet;

    polygon = &g_mapDrawing;
    do {
        if ((polygon->drawFlags & 1) == 0) {
            vertexCursor = g_mapPieceDefs + (strips[0] & 0xffff);
            polygonsLeft = strips[0] >> 16;
            uvCursor = g_mapPieceDefs + (strips[1] & 0xffff);
            colorCursor = g_mapPieceDefs + (strips[1] >> 16);
            stripRemaining = 0;
            do {
                w0 = vertexCursor[0];
                w1 = vertexCursor[1];
                if (stripRemaining == 0) {
                    polygon->corners[0].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[0].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[0].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->corners[1].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[1].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[1].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->playerBottomDepth = vertexCursor[2];
                    polygon->corners[2].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                    gte_ldv3(&polygon->corners[0], &polygon->corners[1], &polygon->corners[2]);
                    polygon->playerBottomDepth = vertexCursor[3];
                    gte_rtpt_b();
                    polygon->corners[3].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[3].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                } else {
                    polygon->corners[2].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    gte_ldv0(&polygon->corners[2]);
                    polygon->corners[3].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    gte_rtps_b();
                    polygon->corners[3].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                }
                gte_nclip();
                gte_stopz(&g_polygonFirstHalfFacing);
                gte_ldv0(&polygon->corners[3]);
                gte_stsxy3(&polygon->screenPoints[0], &polygon->screenPoints[1], &polygon->screenPoints[2]);
                gte_rtps();
                gte_nclip();
                gte_stopz(&g_polygonSecondHalfFacing);
                if ((w0 & 0x20000000) == 0 && g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0) {
                    goto next;
                }
                g_polygonFirstHalfFacing = (g_polygonFirstHalfFacing - g_polygonSecondHalfFacing) >> 1;
                gte_stsxy(&polygon->screenPoints[3]);
                if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
                    (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
                    polygonMinY = (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] +
                                   g_tileScreenPoints[7]) >>
                                  2;
                    if ((uint16_t)polygonMinY >= 240) {
                        goto next;
                    }
                }
                if ((uint16_t)g_tileScreenPoints[0] >= 320 && (uint16_t)g_tileScreenPoints[2] >= 320 &&
                    (uint16_t)g_tileScreenPoints[4] >= 320 && (uint16_t)g_tileScreenPoints[6] >= 320) {
                    polygonMinX = (g_tileScreenPoints[0] + g_tileScreenPoints[2] + g_tileScreenPoints[4] +
                                   g_tileScreenPoints[6]) >>
                                  2;
                    if (MAP_POLYGON_PAST_SIDES(g_tileScreenPoints, polygonMinX)) { /* widescreen */
                        goto next;
                    }
                }
                gte_stsz4(&polygon->cornerDepths[0], &polygon->cornerDepths[1], &polygon->cornerDepths[2],
                          &polygon->cornerDepths[3]);
                polygon->depth = polygon->cornerDepths[0] < polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                                     : polygon->cornerDepths[0];
                if (polygon->depth < polygon->cornerDepths[2]) {
                    polygon->depth = polygon->cornerDepths[2];
                }
                if (polygon->depth < polygon->cornerDepths[3]) {
                    polygon->depth = polygon->cornerDepths[3];
                }
                polygon->depth >>= 2;
                polygon->polygonDepth = polygon->depth;
                depthMode = w0 & 0xc0000000;
                if (depthMode != 0x40000000) {
                    if (depthMode == 0) {
                        gte_avsz4();
                        gte_stotz(&polygon->playerBottomDepth);
                        polygon->depth = (polygon->depth + polygon->playerBottomDepth) >> 1;
                    } else if (depthMode == 0x80000000) {
                        if (polygon->depth >= 16) {
                            polygon->depth -= 16;
                        }
                    } else {
                        gte_avsz4();
                        gte_stotz(&polygon->depth);
                    }
                }
                polygon->clutAndTpage = g_mapMeshTexturePages[(w1 >> 24) & 0x3f];
                if (w0 & 0x3000000) {
                    polygon->blend = 0x2000000;
                    polygon->clutAndTpage |= ((w0 & 0x3000000) - 0x1000000) >> 3;
                } else {
                    polygon->blend = 0;
                }
                g_polygonClut += MapFogPaletteStep(polygon->depth); /* farther view */
                polygon->uvPairs[0] = uvCursor[0];
                polygon->uvPairs[1] = uvCursor[1];
                polygon->colors[0] = colorCursor[0];
                polygon->colors[1] = (polygon->colors[0] & 0xff00) >> 8;
                polygon->colors[2] = (polygon->colors[0] & 0xff0000) >> 16;
                polygon->colors[3] = (polygon->colors[0] & 0xff000000) >> 24;
                polygon->colors[0] &= 0xff;
                if (polygon->depth < g_lightPatternDistance) {
                    polygon->colors[0] =
                        (polygon->colors[0] + LIGHT_PATTERN(polygon->corners[0], polygon->cornerDepths[0])) & 0xff;
                    polygon->colors[1] =
                        (polygon->colors[1] + LIGHT_PATTERN(polygon->corners[1], polygon->cornerDepths[1])) & 0xff;
                    polygon->colors[2] =
                        (polygon->colors[2] + LIGHT_PATTERN(polygon->corners[2], polygon->cornerDepths[2])) & 0xff;
                    polygon->colors[3] =
                        (polygon->colors[3] + LIGHT_PATTERN(polygon->corners[3], polygon->cornerDepths[3])) & 0xff;
                }
                polygon->colors[0] |= polygon->colors[0] << 8 | polygon->colors[0] << 16;
                polygon->colors[1] |= polygon->colors[1] << 8 | polygon->colors[1] << 16;
                polygon->colors[2] |= polygon->colors[2] << 8 | polygon->colors[2] << 16;
                polygon->colors[3] |= polygon->colors[3] << 8 | polygon->colors[3] << 16;
                packet = g_nextPacket;
                g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
                PACKED_TILE_FIELD(packet, vertex[0].xy) = polygon->screenPoints[0].xy;
                PACKED_TILE_FIELD(packet, vertex[1].xy) = polygon->screenPoints[1].xy;
                PACKED_TILE_FIELD(packet, vertex[2].xy) = polygon->screenPoints[2].xy;
                PACKED_TILE_FIELD(packet, vertex[3].xy) = polygon->screenPoints[3].xy;
                COPY_MAP_QUAD_CORNERS(packet, polygon->screenPoints); /* frame interpolation */
                PACKED_TILE_FIELD(packet, vertex[0].color) =
                    polygon->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR | polygon->colors[0];
                PACKED_TILE_FIELD(packet, vertex[1].color) = polygon->colors[1];
                PACKED_TILE_FIELD(packet, vertex[2].color) = polygon->colors[2];
                PACKED_TILE_FIELD(packet, vertex[3].color) = polygon->colors[3];
                PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
                PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
                PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
                PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
                PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[polygon->depth] & 0xffffff) | 0x0c000000;
                g_orderingTable[polygon->depth] = PACKET_LINK(packet);
                HookMapPolygonFog(packet, g_nextPacket); /* farther view */
            next:
                if (stripRemaining == 0) {
                    stripRemaining = (vertexCursor[2] & 0xff000000) >> 24;
                    vertexCursor += 4;
                } else {
                    stripRemaining--;
                    vertexCursor += 2;
                }
                if (stripRemaining != 0) {
                    polygon->corners[0] = polygon->corners[2];
                    polygon->corners[1] = polygon->corners[3];
                }
                uvCursor += 2;
                colorCursor += 1;
            } while (--polygonsLeft != 0);
        }
        polygon->drawFlags >>= 1;
        strips += 2;
    } while (--g_mapMeshGroupCount != 0);
}

/* 0x800358D0 */
void DrawMapPolygonListNoTiles(uint32_t *strips)
{
    MapDrawing *polygon;
    int stripRemaining;
    int polygonsLeft;
    uint32_t w0;
    uint32_t w1;
    uint32_t depthMode;
    uint32_t *packet;

    polygon = &g_mapDrawing;
    do {
        if ((polygon->drawFlags & 1) == 0) {
            vertexCursor = g_mapPieceDefs + (strips[0] & 0xffff);
            polygonsLeft = strips[0] >> 16;
            uvCursor = g_mapPieceDefs + (strips[1] & 0xffff);
            colorCursor = g_mapPieceDefs + (strips[1] >> 16);
            stripRemaining = 0;
            do {
                w0 = vertexCursor[0];
                w1 = vertexCursor[1];
                if (stripRemaining == 0) {
                    polygon->corners[0].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[0].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[0].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->corners[1].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[1].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[1].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->playerBottomDepth = vertexCursor[2];
                    polygon->corners[2].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                    gte_ldv3(&polygon->corners[0], &polygon->corners[1], &polygon->corners[2]);
                    polygon->playerBottomDepth = vertexCursor[3];
                    gte_rtpt_b();
                    polygon->corners[3].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[3].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                } else {
                    polygon->corners[2].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    gte_ldv0(&polygon->corners[2]);
                    polygon->corners[3].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    gte_rtps_b();
                    polygon->corners[3].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                }
                gte_stflg(&g_polygonFirstHalfFacing);
                gte_nclip();
                if (g_polygonFirstHalfFacing & GTE_OVERFLOW_FLAGS) {
                    goto next;
                }
                gte_stopz(&g_polygonFirstHalfFacing);
                gte_ldv0(&polygon->corners[3]);
                gte_stsxy3(&polygon->screenPoints[0], &polygon->screenPoints[1], &polygon->screenPoints[2]);
                gte_rtps();
                gte_stflg(&g_polygonSecondHalfFacing);
                gte_nclip();
                if (g_polygonSecondHalfFacing & GTE_OVERFLOW_FLAGS) {
                    goto next;
                }
                gte_stopz(&g_polygonSecondHalfFacing);
                if ((w0 & 0x20000000) == 0 && g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0) {
                    goto next;
                }
                g_polygonFirstHalfFacing = (g_polygonFirstHalfFacing - g_polygonSecondHalfFacing) >> 1;
                gte_stsxy(&polygon->screenPoints[3]);
                if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
                    (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
                    polygonMinY = (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] +
                                   g_tileScreenPoints[7]) >>
                                  2;
                    if ((uint16_t)polygonMinY >= 240) {
                        goto next;
                    }
                }
                if ((uint16_t)g_tileScreenPoints[0] >= 320 && (uint16_t)g_tileScreenPoints[2] >= 320 &&
                    (uint16_t)g_tileScreenPoints[4] >= 320 && (uint16_t)g_tileScreenPoints[6] >= 320) {
                    polygonMinX = (g_tileScreenPoints[0] + g_tileScreenPoints[2] + g_tileScreenPoints[4] +
                                   g_tileScreenPoints[6]) >>
                                  2;
                    if (MAP_POLYGON_PAST_SIDES(g_tileScreenPoints, polygonMinX)) { /* widescreen */
                        goto next;
                    }
                }
                gte_stsz4(&polygon->cornerDepths[0], &polygon->cornerDepths[1], &polygon->cornerDepths[2],
                          &polygon->cornerDepths[3]);
                polygon->depth = polygon->cornerDepths[0] < polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                                     : polygon->cornerDepths[0];
                if (polygon->depth < polygon->cornerDepths[2]) {
                    polygon->depth = polygon->cornerDepths[2];
                }
                if (polygon->depth < polygon->cornerDepths[3]) {
                    polygon->depth = polygon->cornerDepths[3];
                }
                polygon->depth >>= 2;
                if (polygon->depth < g_nearDrawDistance) {
                    goto next;
                }
                polygon->polygonDepth = polygon->depth;
                depthMode = w0 & 0xc0000000;
                if (depthMode != 0x40000000) {
                    if (depthMode == 0) {
                        gte_avsz4();
                        gte_stotz(&polygon->playerBottomDepth);
                        polygon->depth = (polygon->depth + polygon->playerBottomDepth) >> 1;
                    } else if (depthMode == 0x80000000) {
                        if (polygon->depth >= 16) {
                            polygon->depth -= 16;
                        }
                    } else {
                        gte_avsz4();
                        gte_stotz(&polygon->depth);
                    }
                }
                polygon->clutAndTpage = g_mapMeshTexturePages[(w1 >> 24) & 0x3f];
                if (w0 & 0x3000000) {
                    polygon->blend = 0x2000000;
                    polygon->clutAndTpage |= ((w0 & 0x3000000) - 0x1000000) >> 3;
                } else if (polygon->polygonDepth < polygon->player.depth) {
                    polygonMinX =
                        g_tileScreenPoints[0] > g_tileScreenPoints[2] ? g_tileScreenPoints[2] : g_tileScreenPoints[0];
                    if (polygonMinX > g_tileScreenPoints[4]) {
                        polygonMinX = g_tileScreenPoints[4];
                    }
                    if (polygonMinX > g_tileScreenPoints[6]) {
                        polygonMinX = g_tileScreenPoints[6];
                    }
                    polygonMaxX =
                        g_tileScreenPoints[0] < g_tileScreenPoints[2] ? g_tileScreenPoints[2] : g_tileScreenPoints[0];
                    if (polygonMaxX < g_tileScreenPoints[4]) {
                        polygonMaxX = g_tileScreenPoints[4];
                    }
                    if (polygonMaxX < g_tileScreenPoints[6]) {
                        polygonMaxX = g_tileScreenPoints[6];
                    }
                    polygonMinY =
                        g_tileScreenPoints[1] > g_tileScreenPoints[3] ? g_tileScreenPoints[3] : g_tileScreenPoints[1];
                    if (polygonMinY > g_tileScreenPoints[5]) {
                        polygonMinY = g_tileScreenPoints[5];
                    }
                    if (polygonMinY > g_tileScreenPoints[7]) {
                        polygonMinY = g_tileScreenPoints[7];
                    }
                    polygonMaxY =
                        g_tileScreenPoints[1] < g_tileScreenPoints[3] ? g_tileScreenPoints[3] : g_tileScreenPoints[1];
                    if (polygonMaxY < g_tileScreenPoints[5]) {
                        polygonMaxY = g_tileScreenPoints[5];
                    }
                    if (polygonMaxY < g_tileScreenPoints[7]) {
                        polygonMaxY = g_tileScreenPoints[7];
                    }
                    polygon->blend = g_mapPlayerBottomScreenX < polygonMinX || g_mapPlayerTopScreenX > polygonMaxX ||
                                             g_mapPlayerBottomScreenY < polygonMinY ||
                                             g_mapPlayerTopScreenY > polygonMaxY
                                         ? 0
                                         : 0x2000000;
                } else {
                    polygon->blend = 0;
                }
                g_polygonClut += MapFogPaletteStep(polygon->depth); /* farther view */
                polygon->uvPairs[0] = uvCursor[0];
                polygon->uvPairs[1] = uvCursor[1];
                polygon->colors[0] = colorCursor[0];
                polygon->colors[1] = (polygon->colors[0] & 0xff00) >> 8;
                polygon->colors[2] = (polygon->colors[0] & 0xff0000) >> 16;
                polygon->colors[3] = polygon->colors[0] >> 24;
                polygon->colors[0] &= 0xff;
                if (polygon->depth < g_lightPatternDistance) {
                    polygon->colors[0] =
                        (polygon->colors[0] + LIGHT_PATTERN(polygon->corners[0], polygon->cornerDepths[0])) & 0xff;
                    polygon->colors[1] =
                        (polygon->colors[1] + LIGHT_PATTERN(polygon->corners[1], polygon->cornerDepths[1])) & 0xff;
                    polygon->colors[2] =
                        (polygon->colors[2] + LIGHT_PATTERN(polygon->corners[2], polygon->cornerDepths[2])) & 0xff;
                    polygon->colors[3] =
                        (polygon->colors[3] + LIGHT_PATTERN(polygon->corners[3], polygon->cornerDepths[3])) & 0xff;
                }
                polygon->colors[0] |= polygon->colors[0] << 8 | polygon->colors[0] << 16;
                polygon->colors[1] |= polygon->colors[1] << 8 | polygon->colors[1] << 16;
                polygon->colors[2] |= polygon->colors[2] << 8 | polygon->colors[2] << 16;
                polygon->colors[3] |= polygon->colors[3] << 8 | polygon->colors[3] << 16;
                if (polygon->depth < g_mapSplitDistance &&
                    (g_polygonFirstHalfFacing < 0 ? -g_polygonFirstHalfFacing : g_polygonFirstHalfFacing) > 3328 &&
                    (w0 & 0x10000000) == 0) {
                    SPLIT_MAP_POLYGON(SplitFoggedMapQuad(), g_nextPacket); /* farther view */
                    goto next;
                }
                packet = g_nextPacket;
                PACKED_TILE_FIELD(packet, vertex[0].xy) = polygon->screenPoints[0].xy;
                PACKED_TILE_FIELD(packet, vertex[1].xy) = polygon->screenPoints[1].xy;
                PACKED_TILE_FIELD(packet, vertex[2].xy) = polygon->screenPoints[2].xy;
                PACKED_TILE_FIELD(packet, vertex[3].xy) = polygon->screenPoints[3].xy;
                COPY_MAP_QUAD_CORNERS(packet, polygon->screenPoints); /* frame interpolation */
                PACKED_TILE_FIELD(packet, vertex[0].color) =
                    polygon->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR | polygon->colors[0];
                PACKED_TILE_FIELD(packet, vertex[1].color) = polygon->colors[1];
                PACKED_TILE_FIELD(packet, vertex[2].color) = polygon->colors[2];
                PACKED_TILE_FIELD(packet, vertex[3].color) = polygon->colors[3];
                PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
                PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
                PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
                PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
                g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
                PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[polygon->depth] & 0xffffff) | 0x0c000000;
                g_orderingTable[polygon->depth] = PACKET_LINK(packet);
                HookMapPolygonFog(packet, g_nextPacket); /* farther view */
            next:
                if (stripRemaining == 0) {
                    stripRemaining = vertexCursor[2] >> 24;
                    vertexCursor += 4;
                } else {
                    stripRemaining--;
                    vertexCursor += 2;
                }
                if (stripRemaining != 0) {
                    gte_ldv3(&polygon->corners[1], &polygon->corners[2], &polygon->corners[3]);
                    gte_rtpt();
                    polygon->corners[0] = polygon->corners[2];
                    polygon->corners[1] = polygon->corners[3];
                }
                uvCursor += 2;
                colorCursor += 1;
            } while (--polygonsLeft != 0);
        }
        polygon->drawFlags >>= 1;
        strips += 2;
    } while (--g_mapMeshGroupCount != 0);
}

/* 0x80036CA0 */
void DrawFoggedMapMeshColorAdjusted(uint32_t *strips)
{
    MapDrawing *polygon;
    int stripRemaining;
    int polygonsLeft;
    uint32_t w0;
    uint32_t w1;
    int i;
    uint32_t depthMode;
    uint32_t *packet;

    polygon = &g_mapDrawing;
    do {
        if ((polygon->drawFlags & 1) == 0) {
            vertexCursor = g_mapPieceDefs + (strips[0] & 0xffff);
            polygonsLeft = strips[0] >> 16;
            uvCursor = g_mapPieceDefs + (strips[1] & 0xffff);
            colorCursor = g_mapPieceDefs + (strips[1] >> 16);
            stripRemaining = 0;
            do {
                w0 = vertexCursor[0];
                w1 = vertexCursor[1];
                if (stripRemaining == 0) {
                    polygon->corners[0].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[0].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[0].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->corners[1].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[1].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[1].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->playerBottomDepth = vertexCursor[2];
                    polygon->corners[2].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                    gte_ldv3(&polygon->corners[0], &polygon->corners[1], &polygon->corners[2]);
                    polygon->playerBottomDepth = vertexCursor[3];
                    gte_rtpt_b();
                    polygon->corners[3].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[3].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                } else {
                    polygon->corners[2].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    gte_ldv0(&polygon->corners[2]);
                    polygon->corners[3].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    gte_rtps_b();
                    polygon->corners[3].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                }
                gte_nclip();
                gte_stopz(&g_polygonFirstHalfFacing);
                gte_ldv0(&polygon->corners[3]);
                gte_stsxy3(&polygon->screenPoints[0], &polygon->screenPoints[1], &polygon->screenPoints[2]);
                gte_rtps();
                gte_nclip();
                gte_stopz(&g_polygonSecondHalfFacing);
                w0 &= 0xff000000;
                if (!(w0 & 0x20000000) && g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0) {
                    if (!(w0 & 0x4000000)) {
                        goto next;
                    }
                    w0 |= 1;
                }
                g_polygonFirstHalfFacing = (g_polygonFirstHalfFacing - g_polygonSecondHalfFacing) >> 1;
                gte_stsxy(&polygon->screenPoints[3]);
                if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
                    (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
                    polygonMinY = (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] +
                                   g_tileScreenPoints[7]) >>
                                  2;
                    if ((uint16_t)polygonMinY >= 240) {
                        goto next;
                    }
                }
                if ((uint16_t)g_tileScreenPoints[0] >= 320 && (uint16_t)g_tileScreenPoints[2] >= 320 &&
                    (uint16_t)g_tileScreenPoints[4] >= 320 && (uint16_t)g_tileScreenPoints[6] >= 320) {
                    polygonMinX = (g_tileScreenPoints[0] + g_tileScreenPoints[2] + g_tileScreenPoints[4] +
                                   g_tileScreenPoints[6]) >>
                                  2;
                    if (MAP_POLYGON_PAST_SIDES(g_tileScreenPoints, polygonMinX)) { /* widescreen */
                        goto next;
                    }
                }
                gte_stsz4(&polygon->cornerDepths[0], &polygon->cornerDepths[1], &polygon->cornerDepths[2],
                          &polygon->cornerDepths[3]);
                polygon->depth = polygon->cornerDepths[0] < polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                                     : polygon->cornerDepths[0];
                if (polygon->depth < polygon->cornerDepths[2]) {
                    polygon->depth = polygon->cornerDepths[2];
                }
                if (polygon->depth < polygon->cornerDepths[3]) {
                    polygon->depth = polygon->cornerDepths[3];
                }
                polygon->depth >>= 2;
                polygon->polygonDepth = polygon->depth;
                /* The nearest corner's depth, kept in the fog loop's counter. */
                i = polygon->cornerDepths[0] > polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                        : polygon->cornerDepths[0];
                if (i > polygon->cornerDepths[2]) {
                    i = polygon->cornerDepths[2];
                }
                if (i > polygon->cornerDepths[3]) {
                    i = polygon->cornerDepths[3];
                }
                i >>= 2;
                if (i < polygon->player.depth && (w0 & 1)) {
                    goto next;
                }
                depthMode = w0 & 0xc0000000;
                if (depthMode != 0x40000000) {
                    if (depthMode == 0) {
                        gte_avsz4();
                        gte_stotz(&polygon->playerBottomDepth);
                        polygon->depth = (polygon->depth + polygon->playerBottomDepth) >> 1;
                    } else if (depthMode == 0x80000000) {
                        if (polygon->depth >= 16) {
                            polygon->depth -= 16;
                        }
                    } else {
                        gte_avsz4();
                        gte_stotz(&polygon->depth);
                    }
                }
                polygon->clutAndTpage = g_mapMeshTexturePages[(w1 >> 24) & 0x3f];
                if (w0 & 0x3000000) {
                    polygon->blend = 0x2000000;
                    polygon->clutAndTpage |= ((w0 & 0x3000000) - 0x1000000) >> 3;
                } else {
                    polygon->blend = 0;
                }
                g_polygonClut += MapFogPaletteStep(polygon->depth); /* farther view */
                polygon->uvPairs[0] = uvCursor[0];
                polygon->uvPairs[1] = uvCursor[1];
                polygon->colors[0] = colorCursor[0];
                polygon->colors[1] = (polygon->colors[0] & 0xff00) >> 8;
                polygon->colors[2] = (polygon->colors[0] & 0xff0000) >> 16;
                polygon->colors[3] = (polygon->colors[0] & 0xff000000) >> 24;
                polygon->colors[0] &= 0xff;
                if (polygon->depth < g_lightPatternDistance) {
                    polygon->colors[0] =
                        (polygon->colors[0] + LIGHT_PATTERN(polygon->corners[0], polygon->cornerDepths[0])) & 0xff;
                    polygon->colors[1] =
                        (polygon->colors[1] + LIGHT_PATTERN(polygon->corners[1], polygon->cornerDepths[1])) & 0xff;
                    polygon->colors[2] =
                        (polygon->colors[2] + LIGHT_PATTERN(polygon->corners[2], polygon->cornerDepths[2])) & 0xff;
                    polygon->colors[3] =
                        (polygon->colors[3] + LIGHT_PATTERN(polygon->corners[3], polygon->cornerDepths[3])) & 0xff;
                }
                polygon->colors[0] |= polygon->colors[0] << 8 | polygon->colors[0] << 16;
                polygon->colors[1] |= polygon->colors[1] << 8 | polygon->colors[1] << 16;
                polygon->colors[2] |= polygon->colors[2] << 8 | polygon->colors[2] << 16;
                polygon->colors[3] |= polygon->colors[3] << 8 | polygon->colors[3] << 16;
                g_mapTileColorAdjust();
                packet = g_nextPacket;
                g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
                PACKED_TILE_FIELD(packet, vertex[0].xy) = polygon->screenPoints[0].xy;
                PACKED_TILE_FIELD(packet, vertex[1].xy) = polygon->screenPoints[1].xy;
                PACKED_TILE_FIELD(packet, vertex[2].xy) = polygon->screenPoints[2].xy;
                PACKED_TILE_FIELD(packet, vertex[3].xy) = polygon->screenPoints[3].xy;
                COPY_MAP_QUAD_CORNERS(packet, polygon->screenPoints); /* frame interpolation */
                if (w0 & 1) {
                    PACKED_TILE_FIELD(packet, vertex[0].color) =
                        polygon->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR | 0x10101;
                    PACKED_TILE_FIELD(packet, vertex[1].color) = PACKED_TILE_FIELD(packet, vertex[2].color) =
                        PACKED_TILE_FIELD(packet, vertex[3].color) = 0x10101;
                } else {
                    for (i = 0; i < 4; i++) {
                        fogDepths[i] = polygon->cornerDepths[i] >> g_mapScaleShift;
                        gte_lddp(fogDepths[i]);
                        gte_ldrgb(&polygon->colors[i]);
                        gte_dpcs();
                        gte_strgb(&polygon->colors[i]);
                    }
                    PACKED_TILE_FIELD(packet, vertex[0].color) =
                        polygon->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR | polygon->colors[0];
                    PACKED_TILE_FIELD(packet, vertex[1].color) = polygon->colors[1];
                    PACKED_TILE_FIELD(packet, vertex[2].color) = polygon->colors[2];
                    PACKED_TILE_FIELD(packet, vertex[3].color) = polygon->colors[3];
                }
                PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
                PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
                PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
                PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
                PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[polygon->depth] & 0xffffff) | 0x0c000000;
                g_orderingTable[polygon->depth] = PACKET_LINK(packet);
                HookMapPolygonFog(packet, g_nextPacket); /* farther view */
            next:
                if (stripRemaining == 0) {
                    stripRemaining = (vertexCursor[2] & 0xff000000) >> 24;
                    vertexCursor += 4;
                } else {
                    stripRemaining--;
                    vertexCursor += 2;
                }
                if (stripRemaining != 0) {
                    polygon->corners[0] = polygon->corners[2];
                    polygon->corners[1] = polygon->corners[3];
                }
                uvCursor += 2;
                colorCursor += 1;
            } while (--polygonsLeft != 0);
        }
        polygon->drawFlags >>= 1;
        strips += 2;
    } while (--g_mapMeshGroupCount != 0);
}

/* 0x80037A88 */
void DrawMapPolygonListFoggedColorAdjusted(uint32_t *strips)
{
    MapDrawing *polygon;
    int stripRemaining;
    int polygonsLeft;
    uint32_t w0;
    uint32_t w1;
    int i;
    uint32_t depthMode;
    uint32_t *packet;

    polygon = &g_mapDrawing;
    do {
        if ((polygon->drawFlags & 1) == 0) {
            vertexCursor = g_mapPieceDefs + (strips[0] & 0xffff);
            polygonsLeft = strips[0] >> 16;
            uvCursor = g_mapPieceDefs + (strips[1] & 0xffff);
            colorCursor = g_mapPieceDefs + (strips[1] >> 16);
            stripRemaining = 0;
            do {
                w0 = vertexCursor[0];
                w1 = vertexCursor[1];
                if (stripRemaining == 0) {
                    polygon->corners[0].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[0].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[0].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->corners[1].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[1].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[1].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    polygon->playerBottomDepth = vertexCursor[2];
                    polygon->corners[2].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                    gte_ldv3(&polygon->corners[0], &polygon->corners[1], &polygon->corners[2]);
                    polygon->playerBottomDepth = vertexCursor[3];
                    gte_rtpt_b();
                    polygon->corners[3].x =
                        ((signed char)polygon->playerBottomDepth << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[3].y =
                        ((signed char)((polygon->playerBottomDepth & 0xff00) >> 8) << polygon->scaleShift) +
                        polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((polygon->playerBottomDepth & 0xff0000) >> 16) << polygon->scaleShift) +
                        polygon->pieceZ;
                } else {
                    polygon->corners[2].x = ((signed char)w0 << polygon->scaleShift) + polygon->pieceX;
                    polygon->corners[2].y =
                        ((signed char)((w0 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[2].z =
                        ((signed char)((w0 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                    gte_ldv0(&polygon->corners[2]);
                    polygon->corners[3].x = ((signed char)w1 << polygon->scaleShift) + polygon->pieceX;
                    gte_rtps_b();
                    polygon->corners[3].y =
                        ((signed char)((w1 & 0xff00) >> 8) << polygon->scaleShift) + polygon->pieceY;
                    polygon->corners[3].z =
                        ((signed char)((w1 & 0xff0000) >> 16) << polygon->scaleShift) + polygon->pieceZ;
                }
                gte_stflg(&g_polygonFirstHalfFacing);
                gte_nclip();
                if (g_polygonFirstHalfFacing & GTE_OVERFLOW_FLAGS) {
                    goto next;
                }
                gte_stopz(&g_polygonFirstHalfFacing);
                gte_ldv0(&polygon->corners[3]);
                gte_stsxy3(&polygon->screenPoints[0], &polygon->screenPoints[1], &polygon->screenPoints[2]);
                gte_rtps();
                gte_stflg(&g_polygonSecondHalfFacing);
                gte_nclip();
                if (g_polygonSecondHalfFacing & GTE_OVERFLOW_FLAGS) {
                    goto next;
                }
                gte_stopz(&g_polygonSecondHalfFacing);
                w0 &= 0xff000000;
                if (!(w0 & 0x20000000) && g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0) {
                    if (!(w0 & 0x4000000)) {
                        goto next;
                    }
                    w0 |= 1;
                }
                g_polygonFirstHalfFacing = (g_polygonFirstHalfFacing - g_polygonSecondHalfFacing) >> 1;
                gte_stsxy(&polygon->screenPoints[3]);
                if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
                    (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
                    polygonMinY = (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] +
                                   g_tileScreenPoints[7]) >>
                                  2;
                    if ((uint16_t)polygonMinY >= 240) {
                        goto next;
                    }
                }
                if ((uint16_t)g_tileScreenPoints[0] >= 320 && (uint16_t)g_tileScreenPoints[2] >= 320 &&
                    (uint16_t)g_tileScreenPoints[4] >= 320 && (uint16_t)g_tileScreenPoints[6] >= 320) {
                    polygonMinX = (g_tileScreenPoints[0] + g_tileScreenPoints[2] + g_tileScreenPoints[4] +
                                   g_tileScreenPoints[6]) >>
                                  2;
                    if (MAP_POLYGON_PAST_SIDES(g_tileScreenPoints, polygonMinX)) { /* widescreen */
                        goto next;
                    }
                }
                gte_stsz4(&polygon->cornerDepths[0], &polygon->cornerDepths[1], &polygon->cornerDepths[2],
                          &polygon->cornerDepths[3]);
                polygon->depth = polygon->cornerDepths[0] < polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                                     : polygon->cornerDepths[0];
                if (polygon->depth < polygon->cornerDepths[2]) {
                    polygon->depth = polygon->cornerDepths[2];
                }
                if (polygon->depth < polygon->cornerDepths[3]) {
                    polygon->depth = polygon->cornerDepths[3];
                }
                polygon->depth >>= 2;
                if (polygon->depth < g_nearDrawDistance) {
                    goto next;
                }
                polygon->polygonDepth = polygon->depth;
                /* The nearest corner's depth, kept in the color loop's counter. */
                i = polygon->cornerDepths[0] > polygon->cornerDepths[1] ? polygon->cornerDepths[1]
                                                                        : polygon->cornerDepths[0];
                if (i > polygon->cornerDepths[2]) {
                    i = polygon->cornerDepths[2];
                }
                if (i > polygon->cornerDepths[3]) {
                    i = polygon->cornerDepths[3];
                }
                i >>= 2;
                if (i < polygon->player.depth && (w0 & 1)) {
                    goto next;
                }
                depthMode = w0 & 0xc0000000;
                if (depthMode != 0x40000000) {
                    if (depthMode == 0) {
                        gte_avsz4();
                        gte_stotz(&polygon->playerBottomDepth);
                        polygon->depth = (polygon->depth + polygon->playerBottomDepth) >> 1;
                    } else if (depthMode == 0x80000000) {
                        if (polygon->depth >= 16) {
                            polygon->depth -= 16;
                        }
                    } else {
                        gte_avsz4();
                        gte_stotz(&polygon->depth);
                    }
                }
                polygon->clutAndTpage = g_mapMeshTexturePages[(w1 >> 24) & 0x3f];
                if (w0 & 0x3000000) {
                    polygon->blend = 0x2000000;
                    polygon->clutAndTpage |= ((w0 & 0x3000000) - 0x1000000) >> 3;
                } else if (polygon->polygonDepth < polygon->player.depth) {
                    polygonMinX =
                        g_tileScreenPoints[0] > g_tileScreenPoints[2] ? g_tileScreenPoints[2] : g_tileScreenPoints[0];
                    if (polygonMinX > g_tileScreenPoints[4]) {
                        polygonMinX = g_tileScreenPoints[4];
                    }
                    if (polygonMinX > g_tileScreenPoints[6]) {
                        polygonMinX = g_tileScreenPoints[6];
                    }
                    polygonMaxX =
                        g_tileScreenPoints[0] < g_tileScreenPoints[2] ? g_tileScreenPoints[2] : g_tileScreenPoints[0];
                    if (polygonMaxX < g_tileScreenPoints[4]) {
                        polygonMaxX = g_tileScreenPoints[4];
                    }
                    if (polygonMaxX < g_tileScreenPoints[6]) {
                        polygonMaxX = g_tileScreenPoints[6];
                    }
                    polygonMinY =
                        g_tileScreenPoints[1] > g_tileScreenPoints[3] ? g_tileScreenPoints[3] : g_tileScreenPoints[1];
                    if (polygonMinY > g_tileScreenPoints[5]) {
                        polygonMinY = g_tileScreenPoints[5];
                    }
                    if (polygonMinY > g_tileScreenPoints[7]) {
                        polygonMinY = g_tileScreenPoints[7];
                    }
                    polygonMaxY =
                        g_tileScreenPoints[1] < g_tileScreenPoints[3] ? g_tileScreenPoints[3] : g_tileScreenPoints[1];
                    if (polygonMaxY < g_tileScreenPoints[5]) {
                        polygonMaxY = g_tileScreenPoints[5];
                    }
                    if (polygonMaxY < g_tileScreenPoints[7]) {
                        polygonMaxY = g_tileScreenPoints[7];
                    }
                    polygon->blend = g_mapPlayerBottomScreenX < polygonMinX || g_mapPlayerTopScreenX > polygonMaxX ||
                                             g_mapPlayerBottomScreenY < polygonMinY ||
                                             g_mapPlayerTopScreenY > polygonMaxY
                                         ? 0
                                         : 0x2000000;
                    if (polygon->blend == 0x2000000 && (w0 & 1)) {
                        goto next;
                    }
                } else {
                    polygon->blend = 0;
                }
                g_polygonClut += MapFogPaletteStep(polygon->depth); /* farther view */
                polygon->uvPairs[0] = uvCursor[0];
                polygon->uvPairs[1] = uvCursor[1];
                polygon->colors[0] = colorCursor[0];
                polygon->colors[1] = (polygon->colors[0] & 0xff00) >> 8;
                polygon->colors[2] = (polygon->colors[0] & 0xff0000) >> 16;
                polygon->colors[3] = polygon->colors[0] >> 24;
                polygon->colors[0] &= 0xff;
                if (polygon->depth < g_lightPatternDistance) {
                    polygon->colors[0] =
                        (polygon->colors[0] + LIGHT_PATTERN(polygon->corners[0], polygon->cornerDepths[0])) & 0xff;
                    polygon->colors[1] =
                        (polygon->colors[1] + LIGHT_PATTERN(polygon->corners[1], polygon->cornerDepths[1])) & 0xff;
                    polygon->colors[2] =
                        (polygon->colors[2] + LIGHT_PATTERN(polygon->corners[2], polygon->cornerDepths[2])) & 0xff;
                    polygon->colors[3] =
                        (polygon->colors[3] + LIGHT_PATTERN(polygon->corners[3], polygon->cornerDepths[3])) & 0xff;
                }
                polygon->colors[0] |= polygon->colors[0] << 8 | polygon->colors[0] << 16;
                polygon->colors[1] |= polygon->colors[1] << 8 | polygon->colors[1] << 16;
                polygon->colors[2] |= polygon->colors[2] << 8 | polygon->colors[2] << 16;
                polygon->colors[3] |= polygon->colors[3] << 8 | polygon->colors[3] << 16;
                g_mapTileColorAdjust();
                if (w0 & 1) {
                    polygon->colors[0] = polygon->colors[1] = polygon->colors[2] = polygon->colors[3] = 0x10101;
                } else {
                    for (i = 0; i < 4; i++) {
                        fogDepths[i] = polygon->cornerDepths[i] >> g_mapScaleShift;
                        gte_lddp(fogDepths[i]);
                        gte_ldrgb(&polygon->colors[i]);
                        gte_dpcs();
                        gte_strgb(&polygon->colors[i]);
                    }
                }
                if (polygon->depth < g_mapSplitDistance &&
                    (g_polygonFirstHalfFacing < 0 ? -g_polygonFirstHalfFacing : g_polygonFirstHalfFacing) > 3328 &&
                    (w0 & 0x10000000) == 0) {
                    SPLIT_MAP_POLYGON(g_foggedMapQuadSplitters[w1 >> 30](), g_nextPacket); /* farther view */
                    goto next;
                }
                packet = g_nextPacket;
                PACKED_TILE_FIELD(packet, vertex[0].xy) = polygon->screenPoints[0].xy;
                PACKED_TILE_FIELD(packet, vertex[1].xy) = polygon->screenPoints[1].xy;
                PACKED_TILE_FIELD(packet, vertex[2].xy) = polygon->screenPoints[2].xy;
                PACKED_TILE_FIELD(packet, vertex[3].xy) = polygon->screenPoints[3].xy;
                COPY_MAP_QUAD_CORNERS(packet, polygon->screenPoints); /* frame interpolation */
                PACKED_TILE_FIELD(packet, vertex[0].color) =
                    polygon->blend | GPU_GOURAUD_TEXTURED_QUAD_COLOR | polygon->colors[0];
                PACKED_TILE_FIELD(packet, vertex[1].color) = polygon->colors[1];
                PACKED_TILE_FIELD(packet, vertex[2].color) = polygon->colors[2];
                PACKED_TILE_FIELD(packet, vertex[3].color) = polygon->colors[3];
                PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
                PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
                PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
                PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
                g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
                PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[polygon->depth] & 0xffffff) | 0x0c000000;
                g_orderingTable[polygon->depth] = PACKET_LINK(packet);
                HookMapPolygonFog(packet, g_nextPacket); /* farther view */
            next:
                if (stripRemaining == 0) {
                    stripRemaining = vertexCursor[2] >> 24;
                    vertexCursor += 4;
                } else {
                    stripRemaining--;
                    vertexCursor += 2;
                }
                if (stripRemaining != 0) {
                    gte_ldv3(&polygon->corners[1], &polygon->corners[2], &polygon->corners[3]);
                    gte_rtpt();
                    polygon->corners[0] = polygon->corners[2];
                    polygon->corners[1] = polygon->corners[3];
                }
                uvCursor += 2;
                colorCursor += 1;
            } while (--polygonsLeft != 0);
        }
        polygon->drawFlags >>= 1;
        strips += 2;
    } while (--g_mapMeshGroupCount != 0);
}

/* 0x80026A2C */
void BuildMapRenderStreams(TextureValueAnimation *streams, uint8_t *data)
{
    uint32_t *entry;
    uint32_t *values;
    uint32_t i, j, groupIndex, polygonIndex, polygonCount, stripRemaining, polygon, pieceDef;
    g_animatedValueSequences = streams;
    g_animatedValueSequenceCount = data[0];
    if (g_animatedValueSequenceCount != 0) {
        for (i = 0; i < g_animatedValueSequenceCount; i++) {
            entry = (uint32_t *)(data + i * 8) + 1;
            pieceDef = *(uint8_t *)entry;
            groupIndex = (uint8_t)(entry[0] >> 8);
            polygonIndex = (entry[0] & 0xffff0000) >> 16;
            streams->flags = entry[1];
            streams->count = ((uint8_t *)entry)[5];
            values = (uint32_t *)data + ((entry[1] & 0xffff0000) >> 16);
            streams->seq = (uint16_t *)values;
            streams->timer = 0;
            streams->index = 0;
            streams->tbl = (TextureAnimationFrame *)(values + ((uint32_t)(streams->count + 1) >> 1));
            entry = &g_mapPieceDefs[pieceDef * 3 + 1];
            entry = g_mapPieceDefs + (entry[2] & 0xffff);
            entry = g_mapPieceDefs + (entry[0] & 0xffff);
            entry += ((MeshHeader *)entry)->counts.texturePageCount + 1;
            for (j = 0; j < groupIndex; j++) {
                vertexCursor = g_mapPieceDefs + (entry[0] & 0xffff);
                polygonCount = (entry[0] & 0xffff0000) >> 16;
                uvCursor = g_mapPieceDefs + (entry[1] & 0xffff);
                colorCursor = g_mapPieceDefs + ((entry[1] & 0xffff0000) >> 16);
                stripRemaining = 0;
                for (polygon = 0; polygon < polygonCount; polygon++) {
                    if (stripRemaining == 0) {
                        stripRemaining = (vertexCursor[2] & 0xff000000) >> 24;
                        vertexCursor += 4;
                    } else {
                        stripRemaining--;
                        vertexCursor += 2;
                    }
                    uvCursor += 2;
                    colorCursor += 1;
                }
                entry += 2;
            }
            vertexCursor = g_mapPieceDefs + (entry[0] & 0xffff);
            uvCursor = g_mapPieceDefs + (entry[1] & 0xffff);
            colorCursor = g_mapPieceDefs + ((entry[1] & 0xffff0000) >> 16);
            stripRemaining = 0;
            for (polygon = 0; polygon < polygonIndex; polygon++) {
                if (stripRemaining == 0) {
                    stripRemaining = (vertexCursor[2] & 0xff000000) >> 24;
                    vertexCursor += 4;
                } else {
                    stripRemaining--;
                    vertexCursor += 2;
                }
                uvCursor += 2;
                colorCursor += 1;
            }
            streams->out = uvCursor;
            streams->output.colorOutput = colorCursor;
            streams++;
        }
    }
}

/* 0x8002E390 */
void DrawNearFoggedMapTileColorAdjusted(int cellX, int cellZ, short tile)
{
    TileDrawWork *polygon = g_mapTileWork;
    uint32_t *packet;
    uint32_t paletteBank;
    uint32_t lastColor;
    unsigned int i;
    uint16_t *clut;

    if (tile & MAP_ATTR_DIAGONAL) {
        polygon->v[2].x = (uint32_t)((int16_t)((uint32_t)cellX << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[1].z = (uint32_t)((int16_t)((uint32_t)cellZ << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[0].x = g_tileCorner1X = (0x200u << g_mapScaleShift) + polygon->v[2].x;
        polygon->v[0].z = g_tileCorner2Z = (0x200u << g_mapScaleShift) + polygon->v[1].z;
    } else {
        polygon->v[2].x = polygon->v[0].x = (uint32_t)((int16_t)((uint32_t)cellX << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[2].z = (uint32_t)((int16_t)((uint32_t)cellZ << 9) - 0x8000) << g_mapScaleShift;
        polygon->v[1].x = (0x200u << g_mapScaleShift) + polygon->v[2].x;
        polygon->v[0].z = g_tileCorner1Z = (0x200u << g_mapScaleShift) + polygon->v[2].z;
    }
    gte_ldv3c(polygon->v);
    g_tileCornerOrderIndex = (tile & 0x300) >> 8;
    gte_rtpt_b();
    polygon->cellCornerShades.word = g_currentMapCell->extra;
    if (tile & MAP_ATTR_DIAGONAL) {
        g_tileCornerOrderIndex += 8;
        polygon->v[3].x = polygon->v[2].x;
        polygon->v[3].z = polygon->v[1].z;
        polygon->col[2] = polygon->cellCornerShades.corners[0];
        polygon->col[0] = polygon->cellCornerShades.corners[1];
        polygon->col[3] = polygon->cellCornerShades.corners[2];
        polygon->col[1] = polygon->cellCornerShades.corners[3];
    } else {
        polygon->v[3].x = polygon->v[1].x;
        polygon->v[3].z = polygon->v[2].z;
        polygon->col[0] = polygon->cellCornerShades.corners[0];
        polygon->col[1] = polygon->cellCornerShades.corners[1];
        polygon->col[2] = polygon->cellCornerShades.corners[2];
        polygon->col[3] = polygon->cellCornerShades.corners[3];
    }
    gte_stflg(&g_polygonFirstHalfFacing);
    gte_nclip();
    if (g_polygonFirstHalfFacing & GTE_OVERFLOW_FLAGS) {
        return;
    }
    gte_stopz(&g_polygonFirstHalfFacing);
    gte_ldv0(&polygon->v[3]);
    gte_stsxy3(&polygon->pt[0], &polygon->pt[1], &polygon->pt[2]);
    gte_rtps();
    gte_stflg(&g_polygonSecondHalfFacing);
    gte_nclip();
    if (g_polygonSecondHalfFacing & GTE_OVERFLOW_FLAGS) {
        return;
    }
    gte_stopz(&g_polygonSecondHalfFacing);
    if (g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0) {
        return;
    }
    g_tileScreenArea = (int32_t)((uint32_t)g_polygonFirstHalfFacing - (uint32_t)g_polygonSecondHalfFacing) >> 1;
    gte_stsxy(&polygon->pt[3]);
    if ((uint16_t)g_tileScreenPoints[1] >= 240 && (uint16_t)g_tileScreenPoints[3] >= 240 &&
        (uint16_t)g_tileScreenPoints[5] >= 240 && (uint16_t)g_tileScreenPoints[7] >= 240) {
        g_polygonAverageScreenY =
            (g_tileScreenPoints[1] + g_tileScreenPoints[3] + g_tileScreenPoints[5] + g_tileScreenPoints[7]) >> 2;
        if (g_polygonAverageScreenY >= 240) {
            return;
        }
    }
    gte_stsz4(&polygon->zz[0], &polygon->zz[1], &polygon->zz[2], &polygon->zz[3]);
    polygon->z = (polygon->zz[0] < polygon->zz[1]) ? polygon->zz[1] : polygon->zz[0];
    if (polygon->z < polygon->zz[2]) {
        polygon->z = polygon->zz[2];
    }
    if (polygon->z < polygon->zz[3]) {
        polygon->z = polygon->zz[3];
    }
    polygon->z >>= 2;
    if (polygon->z < g_nearDrawDistance) {
        return;
    }
    polygon->tileUvs[0] = polygon->tileUvs[1] = g_mapTileUvs[tile & 0x1f];
    polygon->tileUvs[1] += 0x1f001f00;
    polygon->cornerOrder.word = g_tileCornerOrders[g_tileCornerOrderIndex].word;
    g_tilePolygonUvs[0] = g_tileCornerUv(g_tileCornerIndex(0));
    g_tilePolygonUvs[1] = g_tileCornerUv(g_tileCornerIndex(1));
    g_tilePolygonUvs[2] = g_tileCornerUv(g_tileCornerIndex(2));
    g_tilePolygonUvs[3] = g_tileCornerUv(g_tileCornerIndex(3));
    if (polygon->z < g_lightPatternDistance) {
        polygon->col[0] =
            (polygon->col[0] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[0].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[0].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[0].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[0] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        polygon->col[1] =
            (polygon->col[1] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[1].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[1].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[1].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[1] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        polygon->col[2] =
            (polygon->col[2] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[2].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[2].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[2].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[2] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
        polygon->col[3] =
            (polygon->col[3] +
             ((g_lightPatternBytes[(g_lightPatternBytes[(((polygon->v[3].x + g_lightPatternScrollX) >> 4) +
                                                         (polygon->v[3].y >> 3)) &
                                                        0xff] +
                                    g_lightPatternBytes[((polygon->v[3].z + g_lightPatternScrollZ) >> 4) & 0xff]) &
                                   0xff] >>
               1) *
              (g_lightPatternDistance - (polygon->zz[3] >> 2))) /
                 g_lightPatternDistance) &
            0xff;
    }
    polygon->col[0] |= polygon->col[0] << 8 | polygon->col[0] << 16;
    polygon->col[1] |= polygon->col[1] << 8 | polygon->col[1] << 16;
    polygon->col[2] |= polygon->col[2] << 8 | polygon->col[2] << 16;
    polygon->col[3] |= polygon->col[3] << 8 | polygon->col[3] << 16;
    g_mapTileColorAdjust();
    for (i = 0; i < 4; i++) {
        fogDepths[i] = polygon->zz[i] >> g_mapScaleShift;
        gte_lddp(fogDepths[i]);
        gte_ldrgb(&polygon->col[i]);
        gte_dpcs();
        gte_strgb(&polygon->col[i]);
    }
    clut = &g_polygonClut;
    paletteBank = tile & 0x80;
    paletteBank = paletteBank != 0;
    *clut = (paletteBank + 0x1f0) * 0x40 | (tile >> 3) & 8;
    if (!(tile & 0x20)) {
        *clut += MapFogPaletteStep(polygon->z); /* farther view */
    }
    if (tile & MAP_ATTR_TRIANGLE) {
        if (g_polygonFirstHalfFacing >= 0) {
            if (g_polygonSecondHalfFacing > 0) {
                polygon->v[3] = polygon->v[1];
                CopyScreenPoint(&polygon->pt[3], &polygon->pt[1]); /* frame interpolation */
                polygon->col[3] = polygon->col[1];
                g_tilePolygonUvs[3] = g_tilePolygonUvs[1];
            }
        } else if (g_polygonSecondHalfFacing <= 0) {
            polygon->v[0] = polygon->v[2];
            CopyScreenPoint(&polygon->pt[0], &polygon->pt[2]); /* frame interpolation */
            polygon->col[0] = polygon->col[2];
            g_tilePolygonUvs[0] = g_tilePolygonUvs[2];
        }
    }
    if (g_tileScreenArea > 2048) {
        for (polygon->quadrant = 0; polygon->quadrant < 4; polygon->quadrant++) {
            polygon->quadrantTexture =
                (g_mapTileUvs[(tile & 0x1f) + 0x20] & (0xffu << (polygon->quadrant * 8))) >> (polygon->quadrant * 8);
            polygon->splitCorners.word = g_subtileCornerOrders[(polygon->quadrantTexture & 0xc0) >> 6].word;
            polygon->quadrantUvBase = (polygon->quadrantTexture & 7) << 5 | (polygon->quadrantTexture & 0x38) << 10;
            g_tileQuadrantUv(polygon->quadrant * 4 + g_tileSplitCornerIndex(0)) = polygon->quadrantUvBase;
            g_tileQuadrantUv(polygon->quadrant * 4 + g_tileSplitCornerIndex(1)) = polygon->quadrantUvBase + 0x1f;
            g_tileQuadrantUv(polygon->quadrant * 4 + g_tileSplitCornerIndex(2)) = polygon->quadrantUvBase + 0x1f00;
            g_tileQuadrantUv(polygon->quadrant * 4 + g_tileSplitCornerIndex(3)) = polygon->quadrantUvBase + 0x1f1f;
        }
        SPLIT_MAP_POLYGON(SplitNearMapTile(), g_nextPacket); /* farther view */
    } else {
        packet = g_nextPacket;
        PACKED_TILE_FIELD(packet, vertex[0].xy) = polygon->pt[0];
        PACKED_TILE_FIELD(packet, vertex[1].xy) = polygon->pt[1];
        PACKED_TILE_FIELD(packet, vertex[2].xy) = polygon->pt[2];
        PACKED_TILE_FIELD(packet, vertex[3].xy) = polygon->pt[3];
        COPY_MAP_QUAD_CORNERS(packet, polygon->pt); /* frame interpolation */
        PACKED_TILE_FIELD(packet, vertex[0].color) = polygon->col[0] | GPU_GOURAUD_TEXTURED_QUAD_COLOR;
        PACKED_TILE_FIELD(packet, vertex[1].color) = polygon->col[1];
        PACKED_TILE_FIELD(packet, vertex[2].color) = polygon->col[2];
        lastColor = polygon->col[3];
        PACKED_TILE_FIELD(packet, vertex[0].uv) = g_tilePolygonUvs[0] | (g_polygonClut << 16);
        PACKED_TILE_FIELD(packet, vertex[1].uv) = g_tilePolygonUvs[1] | (g_polygonTpage << 16);
        PACKED_TILE_FIELD(packet, vertex[2].uv) = g_tilePolygonUvs[2];
        PACKED_TILE_FIELD(packet, vertex[3].uv) = g_tilePolygonUvs[3];
        PACKED_TILE_FIELD(packet, vertex[3].color) = lastColor;
        g_nextPacket = packet + sizeof(MapTileQuadPacket) / sizeof(uint32_t);
        PACKED_TILE_FIELD(packet, tag) = (g_orderingTable[polygon->z] & 0xffffff) | 0x0c000000;
        g_orderingTable[polygon->z] = PACKET_LINK(packet);
        HookMapPolygonFog(packet, g_nextPacket); /* farther view */
    }
}

/* 0x8002D484 */
void DrawMapCellTilesColorAdjusted(int cellX, int cellZ, int cell, short *spot)
{
    TileDrawWork *tile;
    uint32_t cornerHeights;
    WorldPoint out;
    int depth;
    short attributes;
    MapPiece *piece;

    attributes = cell;
    tile = g_mapTileWork;
    cornerHeights = g_currentMapCell->corners;
    if (attributes & MAP_ATTR_NOT_PIECE) {
        if ((short)(attributes & MAP_ATTR_DIAGONAL)) {
            tile->v[2].y = -(cornerHeights & 0xff) << 4;
            tile->v[0].y = -((cornerHeights & 0xff00) >> 4);
            tile->v[3].y = -((cornerHeights >> 16) & 0xff) << 4;
            tile->v[1].y = -((cornerHeights >> 24) & 0xff) << 4;
        } else {
            tile->v[0].y = -(cornerHeights & 0xff) << 4;
            tile->v[1].y = -((cornerHeights & 0xff00) >> 4);
            tile->v[2].y = -((cornerHeights >> 16) & 0xff) << 4;
            tile->v[3].y = -((cornerHeights >> 24) & 0xff) << 4;
        }
    }
    gte_ldv0(spot);
    gte_rt();
    gte_stlvnl(&out);
    depth = out.z >> 2;
    if (depth >= ViewDistance(g_drawDistance)) { /* farther view */
        return;
    }
    if (depth < 0) {
        depth = 0;
    }
    /* The side limit is about 1.66 times the depth, plus the tile radius. */
    depth = MapCellSideLimit(depth, spot, out.x, cornerHeights); /* widescreen */
    if (out.x < -depth || out.x > depth) {
        return;
    }
    depth = out.z >> 2;
    /* A cell without a map piece is drawn as a tile here. */
    if (attributes & MAP_ATTR_NOT_PIECE) {
        gte_SetTransVector(g_viewMatrix.translation);
        tile->v[0].y = (uint32_t)tile->v[0].y << g_mapScaleShift;
        tile->v[1].y = (uint32_t)tile->v[1].y << g_mapScaleShift;
        tile->v[2].y = (uint32_t)tile->v[2].y << g_mapScaleShift;
        tile->v[3].y = (uint32_t)tile->v[3].y << g_mapScaleShift;
        if (depth < g_nearTileDistance) {
            FI_MAP_TILE(DrawNearFoggedMapTileColorAdjusted, cellX, cellZ, attributes, MAP_DRAW_NEAR | MAP_DRAW_FOGGED | MAP_DRAW_COLOR_HOOK); /* frame interpolation */
        } else {
            FI_MAP_TILE(DrawFarFoggedMapTileColorAdjusted, cellX, cellZ, attributes, MAP_DRAW_FOGGED | MAP_DRAW_COLOR_HOOK); /* frame interpolation */
        }
        gte_SetTransVector(g_mapViewTranslation);
    } else {
        piece = &g_mapPieces->pieces[attributes & MAP_ATTR_PIECE_MASK];
        if (depth < DetailDistance(g_highDetailDistance)) { /* farther view */
            piece->state |= MAP_PIECE_HIGH_DETAIL;
        } else if (depth < DetailDistance(g_mediumDetailDistance)) { /* farther view */
            piece->state |= MAP_PIECE_MEDIUM_DETAIL;
        } else {
            piece->state |= MAP_PIECE_LOW_DETAIL;
        }
        if (piece->drawTile >= 0) {
            return;
        }
        gte_SetTransVector(g_viewMatrix.translation);
        cornerHeights = g_currentMapCell->corners;
        if ((short)(attributes & MAP_ATTR_DIAGONAL)) {
            tile->v[2].y = -(cornerHeights & 0xff) << (g_mapScaleShift + 4);
            tile->v[0].y = -((cornerHeights & 0xff00) >> 8) << (g_mapScaleShift + 4);
            tile->v[3].y = -((cornerHeights >> 16) & 0xff) << (g_mapScaleShift + 4);
            tile->v[1].y = -((cornerHeights >> 24) & 0xff) << (g_mapScaleShift + 4);
        } else {
            tile->v[0].y = -(cornerHeights & 0xff) << (g_mapScaleShift + 4);
            tile->v[1].y = -((cornerHeights & 0xff00) >> 8) << (g_mapScaleShift + 4);
            tile->v[2].y = -((cornerHeights >> 16) & 0xff) << (g_mapScaleShift + 4);
            tile->v[3].y = -((cornerHeights >> 24) & 0xff) << (g_mapScaleShift + 4);
        }
        if (piece->state & MAP_PIECE_HIGH_DETAIL) {
            FI_MAP_TILE(DrawNearMapTile, piece->cellX, piece->cellZ, attributes & 0xf000 | piece->drawTile & 0xff | 0xc000, MAP_DRAW_NEAR); /* frame interpolation */
        } else {
            FI_MAP_TILE(DrawFarMapTile, piece->cellX, piece->cellZ, attributes & 0xf000 | piece->drawTile & 0xff | 0xc000, 0); /* frame interpolation */
        }
        gte_SetTransVector(g_mapViewTranslation);
    }
}

/* 0x80026D0C */
void SetMapRenderScaleLevel(uint8_t level)
{
    int fogNear;
    MapRenderSettings *settings;
    settings = g_stageRenderSettings;
    g_mapScaleShift = level;
    g_drawDistance = g_drawDistances[g_mapScaleShift];
    g_pointDrawDistance = g_pointDrawDistances[g_mapScaleShift];
    fogNear = settings->fogNear << g_mapScaleShift;
    if (fogNear > 13107) {
        fogNear = 13107;
    }
    SetFogNear(fogNear, 384);
}

/* 0x80026D9C */
void DrawMapGeometry(void)
{
    MapPiece *pieces;
    int playerScreenHeight;
    int amount;

    pieces = g_mapPieces->pieces;
    if (g_screenWipeActive != 0) {
        return;
    }
    g_lightPatternScrollX += (signed char)g_lightPatternSpeedX;
    g_lightPatternScrollZ += (signed char)g_lightPatternSpeedZ;
    WidenMapView(); /* frame interpolation */
    DrawRepeatedMap(); /* farther view */
    amount = *(uint32_t *)g_mapPieces & 0xffff;
    for (; amount > 0; amount--, pieces++) {
        pieces->state &= ~(MAP_PIECE_HIGH_DETAIL | MAP_PIECE_MEDIUM_DETAIL | MAP_PIECE_LOW_DETAIL);
    }
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_SetTransVector(g_mapViewTranslation);
    g_polygonTpage = 0x1e;
    g_mapGeometryDrawers[g_mapFlags & 3]();
    gte_SetTransVector(g_viewMatrix.translation);
    if (g_eventScene.flags != 0 || (g_mapFlags & 0x40) != 0) {
        g_mapPlayerProjection.depth = 0;
    } else {
        playerPoint.x = g_player.position.components.x.parts.units << g_mapScaleShift;
        playerPoint.y = (g_player.position.components.y.parts.units - 164) << g_mapScaleShift;
        playerPoint.z = g_player.position.components.z.parts.units << g_mapScaleShift;
        gte_ldv0(&playerPoint);
        gte_rtps();
        gte_stszotz(&g_mapPlayerProjection.depth);
        gte_stsxy(&g_mapPlayerTopScreenX);
        playerPoint.y = (g_player.position.components.y.parts.units - 16) << g_mapScaleShift;
        gte_ldv0(&playerPoint);
        gte_rtps();
        gte_stszotz(&g_mapPlayerBottomDepth);
        gte_stsxy(&g_mapPlayerBottomScreenX);
        if (g_mapPlayerProjection.depth > g_mapPlayerBottomDepth) {
            g_mapPlayerProjection.depth = g_mapPlayerBottomDepth;
        }
        playerScreenHeight = g_mapPlayerTopScreenY - g_mapPlayerBottomScreenY;
        if (playerScreenHeight < 0) {
            playerScreenHeight = g_mapPlayerBottomScreenY - g_mapPlayerTopScreenY;
        }
        amount = playerScreenHeight >> 2;
        g_mapPlayerTopScreenX -= amount;
        g_mapPlayerBottomScreenX += amount;
    }
    g_mapSplitDistance = g_stageRenderSettings->splitDistance << g_mapScaleShift;
    g_mapPieceDrawers[g_mapFlags & 3]();
}

/* 0x800270C8 */
void DrawVisibleMapCells(void)
{
    short pitchCos;
    int cx;
    int cz;
    int radius;
    int x0;
    int x1;
    int z0;
    int z1;
    int cameraCell;
    int yaw;
    int column;
    int s1;
    int c1;
    int s2;
    int c2;
    int row;
    int16_t spot[4];
    cx = *(rcossin_tbl + (g_cameraState.rotation.angles.yaw & ANGLE_MASK) * 2);
    if (cx == 4096) {
        cx = 4095;
    } else if (cx == -4096) {
        cx = -4095;
    }
    cz = (rcossin_tbl + 1)[(g_cameraState.rotation.angles.yaw & ANGLE_MASK) * 2];
    if (cz == 4096) {
        cz = 4095;
    } else if (cz == -4096) {
        cz = -4095;
    }
    pitchCos = (rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2];
    radius = (pitchCos < 0 ? -pitchCos : pitchCos) * 2;
    radius = radius * ViewScale256(g_drawDistance) >> 8; /* farther view */
    cx = (g_cameraPosition.x + cx * radius / 4096) / 512 + 64;
    cz = (g_cameraPosition.z + cz * radius / 4096) / 512 + 64;
    if ((rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2] >= 0) {
        radius = (rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2] / 256;
    } else {
        radius = -(rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2] / 256;
    }
    radius = MapCellWindowRadius(radius, g_drawDistance); /* farther view */
    x0 = cx - radius;
    if (x0 < g_mapCellMinX) {
        x0 = g_mapCellMinX;
    }
    x1 = cx + radius;
    if (x1 > g_mapCellMaxX) {
        x1 = g_mapCellMaxX;
    }
    z0 = cz - radius;
    if (z0 < g_mapCellMinZ) {
        z0 = g_mapCellMinZ;
    }
    z1 = cz + radius;
    if (z1 > g_mapCellMaxZ) {
        z1 = g_mapCellMaxZ;
    }
    cx = abs(*(rcossin_tbl + (g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2) / 384);
    cx = MapNearRadius(cx); /* widescreen */
    cameraCell = (g_cameraPosition.x + 256) / 512;
    nearMinX = cameraCell - cx + 61;
    if (nearMinX < g_mapCellMinX) {
        nearMinX = g_mapCellMinX;
    }
    nearMaxX = cameraCell + cx + 67;
    if (nearMaxX > g_mapCellMaxX) {
        nearMaxX = g_mapCellMaxX;
    }
    cameraCell = (g_cameraPosition.z + 256) / 512;
    nearMinZ = cameraCell - cx + 61;
    if (nearMinZ < g_mapCellMinZ) {
        nearMinZ = g_mapCellMinZ;
    }
    nearMaxZ = cameraCell + cx + 67;
    if (nearMaxZ > g_mapCellMaxZ) {
        nearMaxZ = g_mapCellMaxZ;
    }
    yaw = g_cameraState.rotation.angles.yaw;
    cx = (yaw - g_mapViewEdgeAngle) & ANGLE_MASK; /* widescreen */
    s1 = rcossin_tbl[cx * 2] + 1;
    c1 = (rcossin_tbl + 1)[cx * 2] + 1;
    cz = (yaw + g_mapViewEdgeAngle) & ANGLE_MASK; /* widescreen */
    s2 = rcossin_tbl[cz * 2] + 1;
    c2 = (rcossin_tbl + 1)[cz * 2] + 1;
    if (((yaw - ANGLE_45) & 0x400) == 0) {
        viewEdgeSlope1 = ViewEdgeSlope(c1, s1); /* widescreen */
        viewEdgeSlope2 = ViewEdgeSlope(c2, s2); /* widescreen */
        DrawMapCellsFacingX(x0, x1, z0, z1);
    } else {
        viewEdgeSlope1 = ViewEdgeSlope(s1, c1); /* widescreen */
        viewEdgeSlope2 = ViewEdgeSlope(s2, c2); /* widescreen */
        DrawMapCellsFacingZ(x0, x1, z0, z1);
    }
    x0 = nearMinX;
    x1 = nearMaxX;
    z0 = nearMinZ;
    z1 = nearMaxZ;
    spot[1] =
        GetMapVisibilityHeight(g_cameraState.rotation.angles.pitch, &g_mapVisibilityHeightScale) + g_cameraPosition.y;
    spot[3] = 600;
    for (row = z0; row <= z1; row++) {
        spot[2] = (row * 512) - 32512;
        for (column = x0; column <= x1; column++) {
            spot[0] = (column * 512) - 32512;
            g_currentMapCell = &g_mapCells[g_mapCellCountX * (row - g_mapCellMinZ) + (column - g_mapCellMinX)];
            if (*(int16_t *)g_currentMapCell < 0) {
                TestMapPrimitiveVisibility(column, row, *(int16_t *)g_currentMapCell, spot);
            }
        }
    }
}

/* 0x80029E48 */
void DrawVisibleMapCellsFogged(void)
{
    short pitchCos;
    int cx;
    int cz;
    int radius;
    int x0;
    int x1;
    int z0;
    int z1;
    int cameraCell;
    int yaw;
    int column;
    int s1;
    int c1;
    int s2;
    int c2;
    int row;
    int16_t spot[4];
    cx = *(rcossin_tbl + (g_cameraState.rotation.angles.yaw & ANGLE_MASK) * 2);
    if (cx == 4096) {
        cx = 4095;
    } else if (cx == -4096) {
        cx = -4095;
    }
    cz = (rcossin_tbl + 1)[(g_cameraState.rotation.angles.yaw & ANGLE_MASK) * 2];
    if (cz == 4096) {
        cz = 4095;
    } else if (cz == -4096) {
        cz = -4095;
    }
    pitchCos = (rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2];
    radius = (pitchCos < 0 ? -pitchCos : pitchCos) * 2;
    radius = radius * ViewScale256(g_drawDistance) >> 8; /* farther view */
    cx = (g_cameraPosition.x + cx * radius / 4096) / 512 + 64;
    cz = (g_cameraPosition.z + cz * radius / 4096) / 512 + 64;
    if ((rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2] >= 0) {
        radius = (rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2] / 256;
    } else {
        radius = -(rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2] / 256;
    }
    radius = MapCellWindowRadius(radius, g_drawDistance); /* farther view */
    x0 = cx - radius;
    if (x0 < g_mapCellMinX) {
        x0 = g_mapCellMinX;
    }
    x1 = cx + radius;
    if (x1 > g_mapCellMaxX) {
        x1 = g_mapCellMaxX;
    }
    z0 = cz - radius;
    if (z0 < g_mapCellMinZ) {
        z0 = g_mapCellMinZ;
    }
    z1 = cz + radius;
    if (z1 > g_mapCellMaxZ) {
        z1 = g_mapCellMaxZ;
    }
    cx = abs(*(rcossin_tbl + (g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2) / 384);
    cx = MapNearRadius(cx); /* widescreen */
    cameraCell = (g_cameraPosition.x + 256) / 512;
    nearMinX = cameraCell - cx + 61;
    if (nearMinX < g_mapCellMinX) {
        nearMinX = g_mapCellMinX;
    }
    nearMaxX = cameraCell + cx + 67;
    if (nearMaxX > g_mapCellMaxX) {
        nearMaxX = g_mapCellMaxX;
    }
    cameraCell = (g_cameraPosition.z + 256) / 512;
    nearMinZ = cameraCell - cx + 61;
    if (nearMinZ < g_mapCellMinZ) {
        nearMinZ = g_mapCellMinZ;
    }
    nearMaxZ = cameraCell + cx + 67;
    if (nearMaxZ > g_mapCellMaxZ) {
        nearMaxZ = g_mapCellMaxZ;
    }
    yaw = g_cameraState.rotation.angles.yaw;
    cx = (yaw - g_mapViewEdgeAngle) & ANGLE_MASK; /* widescreen */
    s1 = rcossin_tbl[cx * 2] + 1;
    c1 = (rcossin_tbl + 1)[cx * 2] + 1;
    cz = (yaw + g_mapViewEdgeAngle) & ANGLE_MASK; /* widescreen */
    s2 = rcossin_tbl[cz * 2] + 1;
    c2 = (rcossin_tbl + 1)[cz * 2] + 1;
    if (((yaw - ANGLE_45) & 0x400) == 0) {
        viewEdgeSlope1 = ViewEdgeSlope(c1, s1); /* widescreen */
        viewEdgeSlope2 = ViewEdgeSlope(c2, s2); /* widescreen */
        DrawMapCellRows(x0, x1, z0, z1);
    } else {
        viewEdgeSlope1 = ViewEdgeSlope(s1, c1); /* widescreen */
        viewEdgeSlope2 = ViewEdgeSlope(s2, c2); /* widescreen */
        DrawMapCellColumns(x0, x1, z0, z1);
    }
    x0 = nearMinX;
    x1 = nearMaxX;
    z0 = nearMinZ;
    z1 = nearMaxZ;
    spot[1] =
        GetMapVisibilityHeight(g_cameraState.rotation.angles.pitch, &g_mapVisibilityHeightScale) + g_cameraPosition.y;
    spot[3] = 600;
    for (row = z0; row <= z1; row++) {
        spot[2] = (row * 512) - 32512;
        for (column = x0; column <= x1; column++) {
            spot[0] = (column * 512) - 32512;
            g_currentMapCell = &g_mapCells[g_mapCellCountX * (row - g_mapCellMinZ) + (column - g_mapCellMinX)];
            if (*(int16_t *)g_currentMapCell < 0) {
                DrawMapCellTiles(column, row, *(int16_t *)g_currentMapCell, spot);
            }
        }
    }
}

/* 0x8002C810 */
void DrawVisibleMapCellsFoggedColorAdjusted(void)
{
    short pitchCos;
    int cx;
    int cz;
    int radius;
    int x0;
    int x1;
    int z0;
    int z1;
    int cameraCell;
    int yaw;
    int column;
    int s1;
    int c1;
    int s2;
    int c2;
    int row;
    int16_t spot[4];
    cx = *(rcossin_tbl + (g_cameraState.rotation.angles.yaw & ANGLE_MASK) * 2);
    if (cx == 4096) {
        cx = 4095;
    } else if (cx == -4096) {
        cx = -4095;
    }
    cz = (rcossin_tbl + 1)[(g_cameraState.rotation.angles.yaw & ANGLE_MASK) * 2];
    if (cz == 4096) {
        cz = 4095;
    } else if (cz == -4096) {
        cz = -4095;
    }
    pitchCos = (rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2];
    radius = (pitchCos < 0 ? -pitchCos : pitchCos) * 2;
    radius = radius * ViewScale256(g_drawDistance) >> 8; /* farther view */
    cx = (g_cameraPosition.x + cx * radius / 4096) / 512 + 64;
    cz = (g_cameraPosition.z + cz * radius / 4096) / 512 + 64;
    if ((rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2] >= 0) {
        radius = (rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2] / 256;
    } else {
        radius = -(rcossin_tbl + 1)[(g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2] / 256;
    }
    radius = MapCellWindowRadius(radius, g_drawDistance); /* farther view */
    x0 = cx - radius;
    if (x0 < g_mapCellMinX) {
        x0 = g_mapCellMinX;
    }
    x1 = cx + radius;
    if (x1 > g_mapCellMaxX) {
        x1 = g_mapCellMaxX;
    }
    z0 = cz - radius;
    if (z0 < g_mapCellMinZ) {
        z0 = g_mapCellMinZ;
    }
    z1 = cz + radius;
    if (z1 > g_mapCellMaxZ) {
        z1 = g_mapCellMaxZ;
    }
    cx = abs(*(rcossin_tbl + (g_cameraState.rotation.angles.pitch & ANGLE_MASK) * 2) / 384);
    cx = MapNearRadius(cx); /* widescreen */
    cameraCell = (g_cameraPosition.x + 256) / 512;
    nearMinX = cameraCell - cx + 61;
    if (nearMinX < g_mapCellMinX) {
        nearMinX = g_mapCellMinX;
    }
    nearMaxX = cameraCell + cx + 67;
    if (nearMaxX > g_mapCellMaxX) {
        nearMaxX = g_mapCellMaxX;
    }
    cameraCell = (g_cameraPosition.z + 256) / 512;
    nearMinZ = cameraCell - cx + 61;
    if (nearMinZ < g_mapCellMinZ) {
        nearMinZ = g_mapCellMinZ;
    }
    nearMaxZ = cameraCell + cx + 67;
    if (nearMaxZ > g_mapCellMaxZ) {
        nearMaxZ = g_mapCellMaxZ;
    }
    yaw = g_cameraState.rotation.angles.yaw;
    cx = (yaw - g_mapViewEdgeAngle) & ANGLE_MASK; /* widescreen */
    s1 = rcossin_tbl[cx * 2] + 1;
    c1 = (rcossin_tbl + 1)[cx * 2] + 1;
    cz = (yaw + g_mapViewEdgeAngle) & ANGLE_MASK; /* widescreen */
    s2 = rcossin_tbl[cz * 2] + 1;
    c2 = (rcossin_tbl + 1)[cz * 2] + 1;
    if (((yaw - ANGLE_45) & 0x400) == 0) {
        viewEdgeSlope1 = ViewEdgeSlope(c1, s1); /* widescreen */
        viewEdgeSlope2 = ViewEdgeSlope(c2, s2); /* widescreen */
        DrawMapCellRowsColorAdjusted(x0, x1, z0, z1);
    } else {
        viewEdgeSlope1 = ViewEdgeSlope(s1, c1); /* widescreen */
        viewEdgeSlope2 = ViewEdgeSlope(s2, c2); /* widescreen */
        DrawMapCellColumnsColorAdjusted(x0, x1, z0, z1);
    }
    x0 = nearMinX;
    x1 = nearMaxX;
    z0 = nearMinZ;
    z1 = nearMaxZ;
    spot[1] =
        GetMapVisibilityHeight(g_cameraState.rotation.angles.pitch, &g_mapVisibilityHeightScale) + g_cameraPosition.y;
    spot[3] = 600;
    for (row = z0; row <= z1; row++) {
        spot[2] = (row * 512) - 32512;
        for (column = x0; column <= x1; column++) {
            spot[0] = (column * 512) - 32512;
            g_currentMapCell = &g_mapCells[g_mapCellCountX * (row - g_mapCellMinZ) + (column - g_mapCellMinX)];
            if (*(int16_t *)g_currentMapCell < 0) {
                DrawMapCellTilesColorAdjusted(column, row, *(int16_t *)g_currentMapCell, spot);
            }
        }
    }
}
