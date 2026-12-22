#include "background_layers.h"
#include "draw_env.h"
#include "event_scene_views.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "main_video_task.h"
#include "map_cell_drawing.h"
#include "map_drawing.h"
#include "map_fog_tile.h"
#include "map_piece_drawing.h"
#include "map_streams.h"
#include "packet_tags.h"
#include "point_projection.h"
#include "sine_cosine_table.h"
#include <INLINE_C.H>

/* The packed cell table uses local row and column offsets. */
/* 0x8002CE50 */
void DrawMapCellRowsColorAdjusted(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ)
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
        distance = (g_cameraPosition.x + 256) / 512 - minX + 65;
    } else {
        startSlope = viewEdgeSlope2;
        endSlope = viewEdgeSlope1;
        distance = (g_cameraPosition.x + 256) / 512 - minX + 62;
    }
    cameraCell = (g_cameraPosition.z + 256) / 512;
    spot[1] = ((((SinCosPair *)rcossin_tbl)[-g_cameraState.rotation.angles.pitch & ANGLE_MASK].s *
                (g_mapVisibilityHeightScale + 1)) >>
               4) +
              g_cameraPosition.y;
    spot[3] = 400;
    for (row = minX; (uint32_t)row <= maxX; row++, distance--) {
        col0 = ViewEdgeBound(distance, startSlope, cameraCell + 61); /* widescreen */
        col1 = ViewEdgeBound(distance, endSlope, cameraCell + 66); /* widescreen */
        if (col0 < minZ || col0 > maxZ) {
            col0 = minZ;
        }
        if (col1 < minZ || col1 > maxZ) {
            col1 = maxZ;
        }
        if (row >= nearMinX && row <= nearMaxX) {
            inNearRange = 1;
        } else {
            inNearRange = 0;
        }
        spot[0] = (row << 9) - 0x7f00;
        for (col = col0; col <= col1; col++) {
            if (!inNearRange || col < nearMinZ || col > nearMaxZ) {
                spot[2] = (col << 9) - 0x7f00;
                g_currentMapCell = &g_mapCells[g_mapCellCountX * (col - g_mapCellMinZ) + (row - g_mapCellMinX)];
                if (*(int16_t *)g_currentMapCell < 0) {
                    DrawMapCellTilesColorAdjusted(row, col, *(int16_t *)g_currentMapCell, spot);
                }
            }
        }
    }
}

/* The packed cell table uses local row and column offsets. */
/* 0x8002D168 */
void DrawMapCellColumnsColorAdjusted(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ)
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
                    DrawMapCellTilesColorAdjusted(row, col, *(int16_t *)g_currentMapCell, spot);
                }
            }
        }
    }
}

/* 0x800BEEF0 */
void DrawBackgroundGradient(void)
{
    uint32_t *packet;
    uint32_t *start;
    int columns, layerHeight;
    uint32_t point[2];
    short out[2];
    int y, yy;
    uint32_t *bandColors;
    uint32_t color;
    P_TAG *last;
    DrawBuffer *buffer;
    if (g_drawClearBackground == 0 && (g_showBackgroundGradient & 2) != 0) {
        packet = g_nextPacket;
        start = packet;
        if ((g_backgroundLayers[0].flags & 2) != 0) {
            columns = g_backgroundLayers[0].columns;
            layerHeight = g_backgroundLayers[0].height;
        } else {
            columns = 80;
            layerHeight = 576;
        }
        point[0] = 0;
        point[1] = (columns * 2 - 80) * 160;
        BuildBillboardTransform(point, (uint16_t *)out);
        y = layerHeight + out[1] - 120;
        BeginFIGradient(g_backgroundGradient, y); /* frame interpolation */
        bandColors = g_backgroundGradient + (y / 32) * 2;
        for (yy = -(y % 32); yy < 240; yy += 32) {
            packet[2] = (uint32_t)yy << 16;
            packet[4] = (uint32_t)yy << 16 | 320;
            packet[6] = (uint32_t)(yy + 32) << 16;
            packet[8] = (uint32_t)(yy + 32) << 16 | 320;
            color = bandColors < g_backgroundGradient ? 0 : *bandColors;
            bandColors++;
            if ((int)color < 0) {
                break;
            }
            packet[1] = color & 0xffffff | GPU_GOURAUD_QUAD_COLOR;
            packet[3] = color;
            color = bandColors < g_backgroundGradient ? 0 : *bandColors;
            bandColors++;
            packet[5] = color;
            packet[7] = color;
            packet[0] = PACKET_TAG(packet + 9, 8);
            packet += 9;
        }
        last = (P_TAG *)(packet - 9);
        buffer = g_currentDrawBuffer;
        last->tag = (last->tag & 0xff000000) | (buffer->orderingTable[7] & 0xffffff);
        buffer->orderingTable[7] = (buffer->orderingTable[7] & 0xff000000) | PACKET_LINK(start);
        g_nextPacket = packet;
        EndFIGradient(); /* frame interpolation */
    }
}

/* 0x8002AF34 */
void DrawFarFoggedMapTile(int cellX, int cellZ, short tile)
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

/* 0x8002EFEC */
void DrawVisibleMapPieces(void)
{
    MapPiece *piece;
    uint32_t *entry;
    uint32_t value;
    MapDrawing *drawing = &g_mapDrawing;
    piece = g_mapPieces->pieces;
    drawing->cameraFacingSides = 0;
    if (g_eventScene.flags == 0) {
        value = ((g_cameraState.rotation.angles.yaw + 2112) & ANGLE_MASK) >> 7;
        if (value <= 4 || value >= 28) {
            drawing->cameraFacingSides = 1;
        }
        if (value >= 20 && value <= 28) {
            drawing->cameraFacingSides |= 2;
        }
        if (value >= 12 && value <= 20) {
            drawing->cameraFacingSides |= 4;
        }
        if (value >= 4 && value <= 12) {
            drawing->cameraFacingSides |= 8;
        }
    }
    for (g_mapPiecesLeft = g_mapPieces->totalPieceCount; g_mapPiecesLeft > 0; g_mapPiecesLeft--) {
        if ((piece->state & (MAP_PIECE_HIGH_DETAIL | MAP_PIECE_MEDIUM_DETAIL | MAP_PIECE_LOW_DETAIL)) != 0) {
            entry = &g_mapPieceDefs[piece->def * 3 + 1];
            g_currentMapCell =
                &g_mapCells[g_mapCellCountX * (piece->cellZ - g_mapCellMinZ) + (piece->cellX - g_mapCellMinX)];
            drawing->pieceY =
                (1024 - ((piece->drawTile & 0x7f00) >> 4) + -(g_currentMapCell->corners >> 16 & 0xff) * 16)
                << g_mapScaleShift;
            drawing->pieceX = (((short)piece->cellX << 9) + ((entry[1] & 0x10000000) ? -0x7e00 : -0x7f00))
                              << g_mapScaleShift;
            drawing->pieceZ = (((short)piece->cellZ << 9) + ((entry[1] & 0x20000000) ? -0x7e00 : -0x7f00))
                              << g_mapScaleShift;
            entry = g_mapPieceDefs + (entry[2] & 0xffff) + (piece->state & 3) * 3;
            if ((entry[1] & (0x10000000 << MAP_MESH_VARIANT(piece->state))) != 0) {
                drawing->drawFlags = (piece->state & 4) ? 1 : 2;
            } else {
                drawing->drawFlags = 0;
            }
            if ((entry[1] & (0x1000000 << MAP_MESH_VARIANT(piece->state))) != 0) {
                drawing->drawFlags <<= 4;
                drawing->drawFlags |= drawing->cameraFacingSides;
            }
            entry = g_mapPieceDefs + (entry[MAP_MESH_VARIANT(piece->state)] & 0xffff);
            g_mapMeshGroupCount = ((MeshHeader *)entry)->counts.groupCount;
            value = ((MeshHeader *)entry)->counts.texturePageCount;
            drawing->scaleShift = ((MeshHeader *)entry)->counts.scaleShift + g_mapScaleShift;
            g_mapMeshTexturePages = ++entry;
            entry += value;
            BeginFIMapPiece(entry, (piece->state & MAP_PIECE_HIGH_DETAIL) != 0 ? MAP_DRAW_LIST : 0); /* frame interpolation */
            if ((piece->state & MAP_PIECE_HIGH_DETAIL) != 0) {
                DrawMapPolygonList(entry);
            } else {
                DrawMapMesh(entry);
            }
        }
        EndFIMapItem(); /* frame interpolation */
        piece++;
    }
}

/* 0x8003259C */
void DrawVisibleMapPiecesFogged(void)
{
    MapPiece *piece;
    uint32_t *entry;
    uint32_t value;
    MapDrawing *drawing = &g_mapDrawing;
    piece = g_mapPieces->pieces;
    drawing->cameraFacingSides = 0;
    if (g_eventScene.flags == 0) {
        value = ((g_cameraState.rotation.angles.yaw + 2112) & ANGLE_MASK) >> 7;
        if (value <= 4 || value >= 28) {
            drawing->cameraFacingSides = 1;
        }
        if (value >= 20 && value <= 28) {
            drawing->cameraFacingSides |= 2;
        }
        if (value >= 12 && value <= 20) {
            drawing->cameraFacingSides |= 4;
        }
        if (value >= 4 && value <= 12) {
            drawing->cameraFacingSides |= 8;
        }
    }
    for (g_mapPiecesLeft = g_mapPieces->totalPieceCount; g_mapPiecesLeft > 0; g_mapPiecesLeft--) {
        if ((piece->state & (MAP_PIECE_HIGH_DETAIL | MAP_PIECE_MEDIUM_DETAIL | MAP_PIECE_LOW_DETAIL)) != 0) {
            entry = &g_mapPieceDefs[piece->def * 3 + 1];
            g_currentMapCell =
                &g_mapCells[g_mapCellCountX * (piece->cellZ - g_mapCellMinZ) + (piece->cellX - g_mapCellMinX)];
            drawing->pieceY =
                (1024 - ((piece->drawTile & 0x7f00) >> 4) + -(g_currentMapCell->corners >> 16 & 0xff) * 16)
                << g_mapScaleShift;
            drawing->pieceX = (((short)piece->cellX << 9) + ((entry[1] & 0x10000000) ? -0x7e00 : -0x7f00))
                              << g_mapScaleShift;
            drawing->pieceZ = (((short)piece->cellZ << 9) + ((entry[1] & 0x20000000) ? -0x7e00 : -0x7f00))
                              << g_mapScaleShift;
            entry = g_mapPieceDefs + (entry[2] & 0xffff) + (piece->state & 3) * 3;
            if ((entry[1] & (0x10000000 << MAP_MESH_VARIANT(piece->state))) != 0) {
                drawing->drawFlags = (piece->state & 4) ? 1 : 2;
            } else {
                drawing->drawFlags = 0;
            }
            if ((entry[1] & (0x1000000 << MAP_MESH_VARIANT(piece->state))) != 0) {
                drawing->drawFlags <<= 4;
                drawing->drawFlags |= drawing->cameraFacingSides;
            }
            entry = g_mapPieceDefs + (entry[MAP_MESH_VARIANT(piece->state)] & 0xffff);
            g_mapMeshGroupCount = ((MeshHeader *)entry)->counts.groupCount;
            value = ((MeshHeader *)entry)->counts.texturePageCount;
            drawing->scaleShift = ((MeshHeader *)entry)->counts.scaleShift + g_mapScaleShift;
            g_mapMeshTexturePages = ++entry;
            entry += value;
            BeginFIMapPiece(entry, (piece->state & MAP_PIECE_HIGH_DETAIL) != 0 ? MAP_DRAW_LIST | MAP_DRAW_FOGGED | MAP_DRAW_PLAYER_BOX : MAP_DRAW_FOGGED); /* frame interpolation */
            if ((piece->state & MAP_PIECE_HIGH_DETAIL) != 0) {
                DrawMapPolygonListFogged(entry);
            } else {
                DrawFoggedMapMesh(entry);
            }
        }
        EndFIMapItem(); /* frame interpolation */
        piece++;
    }
}

/* 0x80034870 */
void DrawVisibleMapPiecesNoTiles(void)
{
    MapPiece *piece;
    uint32_t *entry;
    uint32_t value;
    MapDrawing *drawing = &g_mapDrawing;
    piece = g_mapPieces->pieces;
    drawing->cameraFacingSides = 0;
    if (g_eventScene.flags == 0) {
        value = ((g_cameraState.rotation.angles.yaw + 2112) & ANGLE_MASK) >> 7;
        if (value <= 4 || value >= 28) {
            drawing->cameraFacingSides = 1;
        }
        if (value >= 20 && value <= 28) {
            drawing->cameraFacingSides |= 2;
        }
        if (value >= 12 && value <= 20) {
            drawing->cameraFacingSides |= 4;
        }
        if (value >= 4 && value <= 12) {
            drawing->cameraFacingSides |= 8;
        }
    }
    for (g_mapPiecesLeft = g_mapPieces->totalPieceCount; g_mapPiecesLeft > 0; g_mapPiecesLeft--) {
        if ((piece->state & (MAP_PIECE_HIGH_DETAIL | MAP_PIECE_MEDIUM_DETAIL | MAP_PIECE_LOW_DETAIL)) != 0) {
            entry = &g_mapPieceDefs[piece->def * 3 + 1];
            g_currentMapCell =
                &g_mapCells[g_mapCellCountX * (piece->cellZ - g_mapCellMinZ) + (piece->cellX - g_mapCellMinX)];
            drawing->pieceY =
                (1024 - ((piece->drawTile & 0x7f00) >> 4) + -(g_currentMapCell->corners >> 16 & 0xff) * 16)
                << g_mapScaleShift;
            drawing->pieceX = (((short)piece->cellX << 9) + ((entry[1] & 0x10000000) ? -0x7e00 : -0x7f00))
                              << g_mapScaleShift;
            drawing->pieceZ = (((short)piece->cellZ << 9) + ((entry[1] & 0x20000000) ? -0x7e00 : -0x7f00))
                              << g_mapScaleShift;
            entry = g_mapPieceDefs + (entry[2] & 0xffff) + (piece->state & 3) * 3;
            if ((entry[1] & (0x10000000 << MAP_MESH_VARIANT(piece->state))) != 0) {
                drawing->drawFlags = (piece->state & 4) ? 1 : 2;
            } else {
                drawing->drawFlags = 0;
            }
            if ((entry[1] & (0x1000000 << MAP_MESH_VARIANT(piece->state))) != 0) {
                drawing->drawFlags <<= 4;
                drawing->drawFlags |= drawing->cameraFacingSides;
            }
            entry = g_mapPieceDefs + (entry[MAP_MESH_VARIANT(piece->state)] & 0xffff);
            g_mapMeshGroupCount = ((MeshHeader *)entry)->counts.groupCount;
            value = ((MeshHeader *)entry)->counts.texturePageCount;
            drawing->scaleShift = ((MeshHeader *)entry)->counts.scaleShift + g_mapScaleShift;
            g_mapMeshTexturePages = ++entry;
            entry += value;
            BeginFIMapPiece(entry, (piece->state & MAP_PIECE_HIGH_DETAIL) != 0 ? MAP_DRAW_LIST | MAP_DRAW_PLAYER_BOX | MAP_DRAW_QUARTERS : 0); /* frame interpolation */
            if ((piece->state & MAP_PIECE_HIGH_DETAIL) != 0) {
                DrawMapPolygonListNoTiles(entry);
            } else {
                DrawMapMeshNoTiles(entry);
            }
        }
        EndFIMapItem(); /* frame interpolation */
        piece++;
    }
}

/* 0x800368C8 */
void DrawVisibleMapPiecesFoggedColorAdjusted(void)
{
    MapPiece *piece;
    uint32_t *entry;
    uint32_t value;
    MapDrawing *drawing = &g_mapDrawing;
    piece = g_mapPieces->pieces;
    drawing->cameraFacingSides = 0;
    if (g_eventScene.flags == 0) {
        value = ((g_cameraState.rotation.angles.yaw + 2112) & ANGLE_MASK) >> 7;
        if (value <= 4 || value >= 28) {
            drawing->cameraFacingSides = 1;
        }
        if (value >= 20 && value <= 28) {
            drawing->cameraFacingSides |= 2;
        }
        if (value >= 12 && value <= 20) {
            drawing->cameraFacingSides |= 4;
        }
        if (value >= 4 && value <= 12) {
            drawing->cameraFacingSides |= 8;
        }
    }
    for (g_mapPiecesLeft = g_mapPieces->totalPieceCount; g_mapPiecesLeft > 0; g_mapPiecesLeft--) {
        if ((piece->state & (MAP_PIECE_HIGH_DETAIL | MAP_PIECE_MEDIUM_DETAIL | MAP_PIECE_LOW_DETAIL)) != 0) {
            entry = &g_mapPieceDefs[piece->def * 3 + 1];
            g_currentMapCell =
                &g_mapCells[g_mapCellCountX * (piece->cellZ - g_mapCellMinZ) + (piece->cellX - g_mapCellMinX)];
            drawing->pieceY =
                (1024 - ((piece->drawTile & 0x7f00) >> 4) + -(g_currentMapCell->corners >> 16 & 0xff) * 16)
                << g_mapScaleShift;
            drawing->pieceX = (((short)piece->cellX << 9) + ((entry[1] & 0x10000000) ? -0x7e00 : -0x7f00))
                              << g_mapScaleShift;
            drawing->pieceZ = (((short)piece->cellZ << 9) + ((entry[1] & 0x20000000) ? -0x7e00 : -0x7f00))
                              << g_mapScaleShift;
            entry = g_mapPieceDefs + (entry[2] & 0xffff) + (piece->state & 3) * 3;
            if ((entry[1] & (0x10000000 << MAP_MESH_VARIANT(piece->state))) != 0) {
                drawing->drawFlags = (piece->state & 4) ? 1 : 2;
            } else {
                drawing->drawFlags = 0;
            }
            if ((entry[1] & (0x1000000 << MAP_MESH_VARIANT(piece->state))) != 0) {
                drawing->drawFlags <<= 4;
                drawing->drawFlags |= drawing->cameraFacingSides;
            }
            entry = g_mapPieceDefs + (entry[MAP_MESH_VARIANT(piece->state)] & 0xffff);
            g_mapMeshGroupCount = ((MeshHeader *)entry)->counts.groupCount;
            value = ((MeshHeader *)entry)->counts.texturePageCount;
            drawing->scaleShift = ((MeshHeader *)entry)->counts.scaleShift + g_mapScaleShift;
            g_mapMeshTexturePages = ++entry;
            entry += value;
            BeginFIMapPiece(entry, (piece->state & MAP_PIECE_HIGH_DETAIL) != 0 ? MAP_DRAW_LIST | MAP_DRAW_FOGGED | MAP_DRAW_PLAYER_BOX | MAP_DRAW_COLOR_HOOK : MAP_DRAW_FOGGED | MAP_DRAW_COLOR_HOOK); /* frame interpolation */
            if ((piece->state & MAP_PIECE_HIGH_DETAIL) != 0) {
                DrawMapPolygonListFoggedColorAdjusted(entry);
            } else {
                DrawFoggedMapMeshColorAdjusted(entry);
            }
        }
        EndFIMapItem(); /* frame interpolation */
        piece++;
    }
}

/* 0x8002AABC */
void DrawMapCellTiles(int cellX, int cellZ, int cell, short *spot)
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
            FI_MAP_TILE(DrawNearFoggedMapTile, cellX, cellZ, attributes, MAP_DRAW_NEAR | MAP_DRAW_FOGGED); /* frame interpolation */
        } else {
            FI_MAP_TILE(DrawFarFoggedMapTile, cellX, cellZ, attributes, MAP_DRAW_FOGGED); /* frame interpolation */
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
