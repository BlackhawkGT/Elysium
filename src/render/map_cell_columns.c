#include "angles.h"
#include "animation_playback.h"
#include "camera_orbit.h"
#include "effect_sprite.h"
#include "electric_ball.h"
#include "entity.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "libgte.h"
#include "main_draw_commands.h"
#include "main_game_loop.h"
#include "map_cell_drawing.h"
#include "packet_tags.h"
#include "point_projection.h"
#include "rainbow_draw.h"
#include "scene_geometry_packets.h"
#include "sky_effects.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "units.h"
#include <INLINE_C.H>
#include "sine_cosine_table.h"

/* 0x8002A7A0 */
void DrawMapCellColumns(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ)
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
    spot[1] =
        GetMapVisibilityHeight(g_cameraState.rotation.angles.pitch, &g_mapVisibilityHeightScale) + g_cameraPosition.y;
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
                    DrawMapCellTiles(row, col, *(int16_t *)g_currentMapCell, spot);
                }
            }
        }
    }
}

/* 0x8002A488 */
void DrawMapCellRows(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ)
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
                    DrawMapCellTiles(row, col, *(int16_t *)g_currentMapCell, spot);
                }
            }
        }
    }
}

/* 0x800390E8 */
void DrawEffectPackets(void)
{
    int winding0;
    int winding1;
    int position[4];
    SVECTOR points[3];
    union {
        RainbowPoint center;
        RainbowPoint corners[4];
    } screen;
    /* The ring's texture word, then its CLUT. */
    uint32_t field;
    /* The arc's last step, or the ring's outer angle. */
    int lastStep;
    int depth;
    MATRIX *matrix;
    uint32_t *packet;
    /* Holds the depth and flags word, then a pointer into the ordering table. */
    union {
        int flags;
        uint32_t *entry;
    } order;
    uint32_t *effect;
    int i;
    int words;
    int kind;
    uint32_t settings;
    int angle;
    int shift;
    int y;
    int flags;
    int shorterFirst;
    int size1;
    int size0;
    int x;
    uint32_t color;
    uint32_t code;
    /* The header word, then the first arc step. */
    uint32_t header;
    int baseAngle;
    int bias;
    /* The ring's header word, then its texture shift, then the u step of each segment. */
    int uStep;
    int cosine;
    int32_t scale;
    int color2;
    uint32_t outer;
    uint32_t inner;
    uint32_t lastInner;
    uint32_t lastOuter;
    int twoSided;
    short topV;
    int uMask;
    uint16_t u0;
    short bottomV;
    int u;

    if (g_screenWipeActive) {
        return;
    }
    matrix = &g_modelViewMatrix;
    /* Identity rotation and no translation, a word at a time. */
    ((uint32_t *)matrix)[0] = 4096;
    ((uint32_t *)matrix)[1] = 0;
    ((uint32_t *)matrix)[2] = 4096;
    ((uint32_t *)matrix)[3] = 0;
    ((uint32_t *)matrix)[4] = 4096;
    ((uint32_t *)matrix)[5] = 0;
    ((uint32_t *)matrix)[6] = 0;
    ((uint32_t *)matrix)[7] = 0;
    packet = g_nextPacket;
    BeginFIEffectPass((uint32_t *)(MAIN_EFFECT_PACKET_BASE + g_drawBufferIndex * MAIN_EFFECT_PACKET_AREA_SIZE), g_nextEffectPacket); /* frame interpolation */
    for (effect = (uint32_t *)(MAIN_EFFECT_PACKET_BASE + g_drawBufferIndex * MAIN_EFFECT_PACKET_AREA_SIZE);
         effect < g_nextEffectPacket; effect += words) {
        AddFIEffectItem(effect, packet); /* frame interpolation */
        SetRotAndTransMatrix(&g_viewMatrix);
        kind = ((P_TAG *)effect)->code;
        switch (0xfcu & kind) {
            case 0x2c:
                words = 10;
                if (CullWorldPrimitive((EffectSprite *)effect, &points[0].x, position, &screen.center.components.x,
                                       0) == 0) {
                    SetRotAndTransMatrix(matrix);
                    size0 = effect[6];
                    header = (((size0 >> 16) + 1536) & 0xfff) / 64;
                    shift = 12 - g_mapScaleShift;
                    size0 &= 0xffff;
                    x = size0 * g_cosTable64[header] >> shift;
                    y = size0 * g_sinTable64[header] >> shift;
                    points[2].x = position[0];
                    points[0].x = position[0] - x;
                    points[0].y = position[1] - y;
                    points[1].x = position[0] + x;
                    points[1].y = y + position[1];
                    points[0].z = points[1].z = points[2].z = position[2];
                    points[2].y = position[1];
                    gte_ldv3c(points);
                    order.entry = g_orderingTable + (position[2] >> 2) - 1;
                    gte_rtpt_b();
                    effect[0] = *order.entry | 0x9000000;
                    *order.entry = PACKET_ADDRESS(effect);
                    gte_stsxy3c(screen.corners);
                    HookCornersMadeOnScreen(effect, 1 << 1 | 1 << 2); /* frame interpolation */
                    CopyScreenPoint(&effect[2], &screen.corners[0].packed); /* frame interpolation */
                    effect[4] = (screen.corners[2].components.y + screen.corners[2].components.x -
                                 screen.corners[0].components.x)
                                    << 16 |
                                (uint16_t)(screen.corners[2].components.x + screen.corners[2].components.y -
                                           screen.corners[1].components.y);
                    effect[6] = (screen.corners[2].components.y + screen.corners[2].components.x -
                                 screen.corners[1].components.x)
                                    << 16 |
                                (uint16_t)(screen.corners[2].components.x + screen.corners[2].components.y -
                                           screen.corners[0].components.y);
                    CopyScreenPoint(&effect[8], &screen.corners[1].packed); /* frame interpolation */
                }
                break;
            case 0xf0:
            case 0xf4:
                words = 6;
                order.flags = effect[4];
                flags = (uint32_t)order.flags >> 16;
                size0 = effect[5];
                size1 = size0 >> 16;
                size0 &= 0xffff;
                if (kind == 0xf0) {
                    if (CullWorldPrimitive((EffectSprite *)effect, &points[0].x, position, &screen.center.components.x,
                                           1) != 0) {
                        break;
                    }
                    SetRotAndTransMatrix(matrix);
                    points[0].x = points[1].x = points[2].x = position[0];
                    points[0].z = points[1].z = points[2].z = position[2];
                    points[0].y = position[1] - (size0 * (1 << g_mapScaleShift));
                    points[1].y = position[1] - ((1 << g_mapScaleShift) * size1);
                    points[2].y = position[1];
                    gte_ldv3c(points);
                    gte_rtpt();
                    if (((uint32_t)order.flags >> 24) & 1) {
                        depth = 1;
                    } else {
                        depth = position[2] - ((size0 > size1 ? size0 : size1) >> 1) >> 2;
                        if (depth < 1) {
                            depth = 1;
                        }
                    }
                    order.entry = g_orderingTable + depth;
                    gte_stsxy3c(screen.corners);
                    x = screen.corners[2].components.x;
                    y = screen.corners[2].components.y;
                    shorterFirst = size0 <= size1;
                    size0 = y - screen.corners[0].components.y;
                    size1 = y - screen.corners[1].components.y;
                    /* Keep the two arcs apart on screen. */
                    if (size0 == size1) {
                        if (shorterFirst) {
                            size1++;
                        } else {
                            size0++;
                        }
                    }
                } else {
                    x = effect[2];
                    y = x >> 16;
                    x = (short)x;
                    if (!IN_WIDE_RANGE(x, 352, 1024) || (uint16_t)(y + 136) > 1024) { /* widescreen */
                        break;
                    }
                    order.entry = ((uint32_t)order.flags & 0xfff) + g_orderingTable;
                }
                flags &= 0xff;
                color2 = 0xffffff & effect[1];
                color = effect[3];
                header = effect[0];
                lastStep = ((int)((header >> 8) & 0xff) - 16) >> flags;
                baseAngle = (header >> 16) & 0xff;
                bias = (int)header >> 24;
                header = ((int)(header & 0xff) - 0x10) >> flags;
                angle = (header << flags) + baseAngle & 0x3f;
                scale = g_sinTable64[angle] * (128 + bias) >> 7;
                cosine = g_cosTable64[angle] * (128 - bias) >> 7;
                inner = (((y + (size0 * scale >> 12)) << 16) | ((x + (size0 * cosine >> 12)) & 0xffff));
                outer = (((y + (size1 * scale >> 12)) << 16) | ((x + (size1 * cosine >> 12)) & 0xffff));
                effect[1] = color >> 24 & 0xf0 | 0xe1000200;
                effect[0] = PACKET_ADDRESS(packet) | 0x1000000;
                i = header + 1;
                if (i < lastStep + 1) {
                    code = color2 | 0x38000000 | color & 0x2000000;
                    do {
                        angle = (i << flags) + baseAngle & 0x3f;
                        HookCornersMadeFrom(packet, 15, 0xf0 == kind ? &screen.corners[2].packed : &effect[2]); /* frame interpolation */
                        packet[0] = PACKET_TAG(packet + 9, 8);
                        packet[3] = code;
                        packet[1] = code;
                        packet[7] = color;
                        packet[5] = color;
                        packet[2] = inner;
                        packet[6] = outer;
                        scale = g_sinTable64[angle] * (128 + bias) >> 7;
                        cosine = g_cosTable64[angle] * (128 - bias) >> 7;
                        lastOuter = outer;
                        lastInner = inner;
                        inner = (((y + (size0 * scale >> 12)) << 16) | ((x + (size0 * cosine >> 12)) & 0xffff));
                        outer = (((y + (size1 * scale >> 12)) << 16) | (0xffff & (x + (size1 * cosine >> 12))));
                        /* A step too small to move either point still moves both by a pixel. */
                        if (inner == lastInner && outer == lastOuter) {
                            lastInner = GPU_XY((lastInner & 0xffff) + 1, ((int32_t)lastInner >> 16) + 1);
                            lastOuter = GPU_XY((lastOuter & 0xffff) + 1, ((int32_t)lastOuter >> 16) + 1);
                            packet[4] = lastInner;
                            packet[8] = lastOuter;
                        } else {
                            packet[4] = inner;
                            packet[8] = outer;
                        }
                        i++;
                        packet += 9;
                    } while (i < lastStep + 1);
                }
                packet[-9] = *order.entry | 0x8000000;
                *order.entry = PACKET_ADDRESS(effect);
                break;
            case 0xf8:
                words = 8;
                if (CullWorldPrimitive((EffectSprite *)effect, &points[0].x, position, &screen.center.components.x,
                                       1) != 0) {
                    break;
                }
                uStep = effect[0];
                header = ((uint32_t)uStep - 0x10) & 0x3f;
                settings = effect[4];
                size0 = effect[5];
                size1 = size0 >> 16;
                size0 &= 0xffff;
                baseAngle = (int)uStep >> 16 & 0x3f;
                lastStep = (((int)uStep >> 8) - 0x10) & 0x3f;
                shift = 12 - g_mapScaleShift;
                points[1].y = points[0].y + (size0 * g_sinTable64[header] >> shift);
                points[2].y = points[0].y + (size1 * g_sinTable64[lastStep] >> shift);
                size0 = size0 * g_cosTable64[header] >> 12;
                size1 = size1 * g_cosTable64[lastStep] >> 12;
                points[1].x = points[0].x + (size0 * g_cosTable64[baseAngle] >> shift);
                flags = settings >> 16;
                flags &= 0xff;
                twoSided = settings >> 24;
                angle = baseAngle + (1 << flags);
                uStep >>= 24;
                points[1].z = points[0].z + (size0 * g_sinTable64[baseAngle] >> shift);
                gte_ldv0(&points[1]);
                color2 = 0xffffff & effect[1];
                field = effect[6];
                gte_rtps_b();
                u0 = 0xff & field;
                bottomV = field >> 8 & 0xff;
                field >>= 16;
                gte_stsxy(&screen.corners[0].packed);
                points[2].x = points[0].x + (size1 * g_cosTable64[baseAngle] >> shift);
                points[2].z = points[0].z + (size1 * g_sinTable64[baseAngle] >> shift);
                gte_ldv0(&points[2]);
                color = effect[3];
                uMask = (1 << uStep) - 1;
                x = effect[7];
                gte_rtps_b();
                topV = (short)(x >> 8 & 0xff);
                uStep = ((int)(x & 0xff) - (short)u0) >> uStep;
                x = (uint32_t)x >> 16;
                gte_stsxy(&screen.corners[1].packed);
                for (i = angle; i < angle + 64; i += 1 << flags) {
                    code = color & 0x2ffffff | 0x3c000000;
                    packet[7] = code;
                    packet[1] = code;
                    CopyScreenPoint(&packet[2], &screen.corners[1].packed); /* frame interpolation */
                    CopyScreenPoint(&packet[5], &screen.corners[0].packed); /* frame interpolation */
                    baseAngle = i & 63;
                    points[1].x = points[0].x + (size0 * g_cosTable64[baseAngle] >> shift);
                    points[1].z = points[0].z + (size0 * g_sinTable64[baseAngle] >> shift);
                    gte_ldv0(&points[1]);
                    u = (1 + uStep) * ((i >> flags) & uMask) + u0;
                    gte_rtps_b();
                    packet[3] = (short)u | topV << 8 | field << 16;
                    packet[6] = (short)u | bottomV << 8 | x << 16;
                    gte_stsxy(&screen.corners[0].packed);
                    gte_nclip();
                    points[2].x = points[0].x + (size1 * g_cosTable64[baseAngle] >> shift);
                    points[2].z = points[0].z + (size1 * g_sinTable64[baseAngle] >> shift);
                    gte_stopz(&winding0);
                    gte_ldv0(&points[2]);
                    gte_rtps();
                    packet[9] = (short)(u + uStep) | topV << 8;
                    u += uStep;
                    packet[12] = (short)u | bottomV << 8;
                    gte_stsxy(&screen.corners[1].packed);
                    gte_nclip();
                    packet[10] = color2;
                    packet[4] = color2;
                    gte_stopz(&winding1);
                    if (twoSided != 0 || winding1 > 0 || winding0 < 0) {
                        gte_avsz4();
                        CopyScreenPoint(&packet[8], &screen.corners[1].packed); /* frame interpolation */
                        CopyScreenPoint(&packet[11], &screen.corners[0].packed); /* frame interpolation */
                        gte_stotz(&depth);
                        if (depth < 1) {
                            depth = 1;
                        }
                        order.entry = g_orderingTable + depth;
                        packet[0] = *order.entry | 0xc000000;
                        *order.entry = PACKET_ADDRESS(packet);
                        packet += 13;
                    }
                }
                break;
            default:
                EndFIEffectPass(packet); /* frame interpolation */
                return;
        }
    }
    EndFIEffectPass(packet); /* frame interpolation */
    g_nextPacket = packet;
}

/* Channel k of one color, faded toward another by frac sixteenths. */
#define FADE_CHANNEL(from, to, k, frac) \
    ((uint32_t)(from)[k] + (((uint32_t)(to)[k] - (uint32_t)(from)[k]) * (frac) >> 4))
#define FADE_COLOR(from, to, frac) \
    (FADE_CHANNEL(from, to, 0, frac) | (FADE_CHANNEL(from, to, 1, frac) << 8) | (FADE_CHANNEL(from, to, 2, frac) << 16))

/* 0x8003A2D0 */
void DrawPulsingShapes(void)
{
    VECTOR transformed;
    struct {
        SVECTOR position;
        PulsingShapeAngles rotation;
    } shapeVectors;
    struct {
        uint16_t x;
        short y;
        /* Dead code - this stack space is never used. */
        uint32_t unused;
    } screen;
    uint32_t cornerColors[4];
    /* Dead code - the last four bytes of each color buffer are never used. */
    uint8_t firstColor[8];
    uint8_t secondColor[8];
    MATRIX *matrix;
    uint32_t frac, phase;
    uint32_t sizeAngle;
    /* Holds the queued effect sprite, then each polygon's pointer into the ordering table. */
    uint32_t *sprite;
    uint32_t shapeType;
    PulsingShape *shape;
    uint32_t *packet;
    uint32_t secondVertex;
    uint32_t scaledSize;
    int depth;
    uint32_t *strip;
    uint32_t side;
    unsigned corner;
    int thirdVertex;
    uint32_t colorIndex;
    uint32_t *vertices;
    PulsingShapeColors *colors;

    if (g_screenWipeActive) {
        g_pulsingShapesEnd = g_pulsingShapes;
        return;
    }
    matrix = &g_modelViewMatrix;
    /* Identity rotation and no translation, a word at a time. */
    ((uint32_t *)matrix)[0] = 4096;
    ((uint32_t *)matrix)[1] = 0;
    ((uint32_t *)matrix)[2] = 4096;
    ((uint32_t *)matrix)[3] = 0;
    ((uint32_t *)matrix)[4] = 4096;
    ((uint32_t *)matrix)[5] = 0;
    ((uint32_t *)matrix)[6] = 0;
    ((uint32_t *)matrix)[7] = 0;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    packet = g_nextPacket;
    shape = g_pulsingShapes;
    if (shape < g_pulsingShapesEnd) {
        BeginFIPulsingShapes(g_pulsingShapes, g_pulsingShapesEnd); /* frame interpolation */
        do {
            AddFIPulsingShape(shape, packet); /* frame interpolation */
            shapeVectors.position.x = shape->position.x << g_mapScaleShift;
            shapeVectors.position.y = shape->position.y << g_mapScaleShift;
            shapeVectors.position.z = shape->position.z << g_mapScaleShift;
            gte_ldv0(&shapeVectors.position);
            gte_rtv0tr();
            gte_stlvnl(&transformed);
            if (transformed.z <= g_drawDistance * 4 && transformed.z >= 48) {
                gte_rtps_b();
                shapeType = shape->settings;
                colorIndex = (shapeType & 0xff00) >> 8;
                scaledSize = (shapeType >> 16) << (g_mapScaleShift + 8);
                shapeType &= 0xff;
                gte_stsxy(&screen.x);
                if (IN_WIDE_RANGE(screen.x, 352, 1024) && (uint16_t)(screen.y + 136U) <= 1024) { /* widescreen */
                    shapeVectors.rotation.words.xy = *(uint32_t *)&shape->angles.x;
                    shapeVectors.rotation.words.zpad = *(uint32_t *)&shape->angles.z;
                    RotMatrixZYX_gte(&shapeVectors.rotation.angles, matrix);
                    matrix->rotation[0][0] = matrix->rotation[0][0] * scaledSize >> 12;
                    matrix->rotation[0][1] = matrix->rotation[0][1] * scaledSize >> 12;
                    matrix->rotation[0][2] = matrix->rotation[0][2] * scaledSize >> 12;
                    matrix->rotation[1][0] = matrix->rotation[1][0] * scaledSize >> 12;
                    matrix->rotation[1][1] = matrix->rotation[1][1] * scaledSize >> 12;
                    matrix->rotation[1][2] = matrix->rotation[1][2] * scaledSize >> 12;
                    matrix->rotation[2][0] = matrix->rotation[2][0] * scaledSize >> 12;
                    matrix->rotation[2][1] = matrix->rotation[2][1] * scaledSize >> 12;
                    matrix->rotation[2][2] = matrix->rotation[2][2] * scaledSize >> 12;
                    gte_SetRotMatrix(&g_viewMatrix);
                    gte_ldclmv(&matrix->rotation[0][0]);
                    gte_rtir();
                    gte_stclmv(&g_modelViewMatrix.rotation[0][0]);
                    gte_ldclmv(&matrix->rotation[0][1]);
                    gte_rtir();
                    gte_stclmv(&g_modelViewMatrix.rotation[0][1]);
                    gte_ldclmv(&matrix->rotation[0][2]);
                    gte_rtir();
                    gte_stclmv(&g_modelViewMatrix.rotation[0][2]);
                    gte_SetRotMatrix(&g_viewMatrix);
                    gte_ldv0(&shapeVectors.position);
                    gte_rtv0();
                    gte_stlvnl(&transformed);
                    g_modelViewMatrix.translation[0] = g_viewMatrix.translation[0] + transformed.x;
                    g_modelViewMatrix.translation[1] = g_viewMatrix.translation[1] + transformed.y;
                    g_modelViewMatrix.translation[2] = g_viewMatrix.translation[2] + transformed.z;
                    gte_SetRotMatrix(&g_modelViewMatrix);
                    gte_SetTransMatrix(&g_modelViewMatrix);
                    vertices = g_pulsingShapeVertices[shapeType];
                    colors = &g_pulsingShapeColors[colorIndex];
                    switch (shapeType) {
                        case 1:
                            sprite = g_nextEffectPacket;
                            shapeVectors.position.x >>= g_mapScaleShift;
                            shapeVectors.position.y >>= g_mapScaleShift;
                            shapeVectors.position.z >>= g_mapScaleShift;
                            sprite[1] = 0x2e008080;
                            sprite[2] = (uint16_t)shapeVectors.position.x | ((uint32_t)shapeVectors.position.y << 16);
                            sprite[4] = shapeVectors.position.z;
                            sprite[3] = 0x7c122040;
                            sprite[5] = 0x2f205f;
                            sprite[7] = 0x3f40;
                            sprite[9] = 0x3f5f;
                            sizeAngle = (shape->angles.y >> 1) & 0xfff;
                            g_nextEffectPacket += sizeof(EffectSprite) / sizeof(*g_nextEffectPacket);
                            sprite[8] = 0;
                            sizeAngle = (sizeAngle << 16) | (scaledSize >> (g_mapScaleShift + 9));
                            sprite[6] = sizeAngle;
                            /* Falls through to draw the polygons too. */
                        case 0:
                            side = 0;
                            do {
                                phase = g_frameCounter + side * 16;
                                memcpy(firstColor, colors->first, 4);
                                memcpy(secondColor, colors->second, 4);
                                corner = 0;
                                do {
                                    frac = (phase + corner * 8) & 31;
                                    if (frac < 16) {
                                        cornerColors[corner] = FADE_COLOR(firstColor, secondColor, frac);
                                    } else {
                                        frac -= 16;
                                        cornerColors[corner] = FADE_COLOR(secondColor, firstColor, frac);
                                    }
                                    corner++;
                                } while (corner < 4);
                                gte_ldv0(vertices);
                                secondVertex = (side + 1) & 3;
                                gte_ldv1(vertices + secondVertex * 2 + 2);
                                thirdVertex = (side + 2) & 3;
                                gte_ldv2(vertices + thirdVertex * 2 + 2);
                                packet[1] = 0xe1000200;
                                *packet = PACKET_TAG(packet + 2, 1);
                                gte_rtpt_b();
                                packet[3] = cornerColors[1] | 0x32000000;
                                packet[5] = cornerColors[2];
                                packet[7] = cornerColors[3];
                                gte_stsxy3_g3(packet + 2);
                                gte_avsz3();
                                gte_stotz(&depth);
                                if (depth < 1)
                                    depth = 1;
                                sprite = g_orderingTable + depth;
                                packet[2] = *sprite | 0x6000000;
                                *sprite = PACKET_ADDRESS(packet);
                                packet += 9;
                                if (shapeType == 0) {
                                    gte_ldv0(vertices + ((side + 5) & 3) * 2 + 10);
                                    packet[1] = 0xe1000200;
                                    *packet = PACKET_TAG(packet + 2, 1);
                                    gte_rtps_b();
                                    packet[3] = cornerColors[0] | 0x3a000000;
                                    packet[5] = cornerColors[1];
                                    packet[7] = cornerColors[2];
                                    packet[9] = cornerColors[3];
                                    gte_stsxy3_g4(packet + 2);
                                    gte_ldv0(vertices + ((side + 6) & 3) * 2 + 10);
                                    gte_rtps();
                                    gte_avsz4();
                                    gte_stotz(&depth);
                                    if (depth < 1)
                                        depth = 1;
                                    sprite = g_orderingTable + depth;
                                    packet[2] = *sprite | 0x8000000;
                                    *sprite = PACKET_ADDRESS(packet);
                                    gte_stsxy(packet + 10);
                                    packet += 11;
                                    gte_ldv0(vertices + 18);
                                } else {
                                    gte_ldv0(vertices + 10);
                                }
                                packet[1] = 0xe1000200;
                                *packet = PACKET_TAG(packet + 2, 1);
                                gte_rtps_b();
                                packet[3] = cornerColors[0] | 0x32000000;
                                packet[5] = cornerColors[1];
                                packet[7] = cornerColors[2];
                                gte_avsz3();
                                gte_stotz(&depth);
                                if (depth < 1)
                                    depth = 1;
                                sprite = g_orderingTable + depth;
                                packet[2] = *sprite | 0x6000000;
                                *sprite = PACKET_ADDRESS(packet);
                                gte_stsxy3_g3(packet + 2);
                                packet += 9;
                                side++;
                            } while (side < 4);
                            break;
                        case 2:
                            sprite = g_nextEffectPacket;
                            shapeVectors.position.x >>= g_mapScaleShift;
                            shapeVectors.position.y >>= g_mapScaleShift;
                            shapeVectors.position.z >>= g_mapScaleShift;
                            sprite[1] = 0x2e008080;
                            sprite[2] = (uint16_t)shapeVectors.position.x | ((uint32_t)shapeVectors.position.y << 16);
                            sprite[4] = shapeVectors.position.z;
                            sprite[3] = 0x7c122000;
                            sprite[5] = 0x2f201f;
                            sprite[7] = 0x3f00;
                            sprite[9] = 0x3f1f;
                            sizeAngle = (shape->angles.y >> 1) & 0xfff;
                            g_nextEffectPacket += sizeof(EffectSprite) / sizeof(*g_nextEffectPacket);
                            sprite[8] = 0;
                            sizeAngle = (sizeAngle << 16) | (scaledSize >> (g_mapScaleShift + 8));
                            sprite[6] = sizeAngle;
                            side = 0;
                            do {
                                strip = vertices + side * 16;
                                phase = g_frameCounter + side * 16;
                                memcpy(firstColor, colors->first, 4);
                                memcpy(secondColor, colors->second, 4);
                                corner = 0;
                                do {
                                    frac = (phase + corner * 8) & 31;
                                    if (frac < 16) {
                                        cornerColors[corner] = FADE_COLOR(firstColor, secondColor, frac);
                                    } else {
                                        frac -= 16;
                                        cornerColors[corner] = FADE_COLOR(secondColor, firstColor, frac);
                                    }
                                    corner++;
                                } while (corner < 4);
                                gte_ldv0(strip);
                                gte_ldv1(strip + 2);
                                gte_ldv2(strip + 4);
                                packet[1] = 0xe1000200;
                                *packet = PACKET_TAG(packet + 2, 1);
                                gte_rtpt_b();
                                packet[3] = cornerColors[0] | 0x3a000000;
                                packet[5] = cornerColors[1];
                                packet[7] = cornerColors[2];
                                packet[9] = cornerColors[3];
                                gte_stsxy3_g4(packet + 2);
                                gte_ldv0(strip + 6);
                                gte_rtps();
                                gte_avsz4();
                                gte_stotz(&depth);
                                if (depth < 1)
                                    depth = 1;
                                sprite = g_orderingTable + depth;
                                packet[2] = *sprite | 0x8000000;
                                *sprite = PACKET_ADDRESS(packet);
                                gte_stsxy(packet + 10);
                                packet += 11;
                                gte_ldv0(strip + 8);
                                packet[1] = 0xe1000200;
                                *packet = PACKET_TAG(packet + 2, 1);
                                gte_rtps_b();
                                packet[3] = cornerColors[3] | 0x3a000000;
                                packet[5] = cornerColors[0];
                                packet[7] = cornerColors[1];
                                packet[9] = cornerColors[2];
                                gte_stsxy3_g4(packet + 2);
                                gte_ldv0(strip + 10);
                                gte_rtps();
                                gte_avsz4();
                                gte_stotz(&depth);
                                if (depth < 1)
                                    depth = 1;
                                sprite = g_orderingTable + depth;
                                packet[2] = *sprite | 0x8000000;
                                *sprite = PACKET_ADDRESS(packet);
                                gte_stsxy(packet + 10);
                                packet += 11;
                                gte_ldv0(strip + 12);
                                packet[1] = 0xe1000200;
                                *packet = PACKET_TAG(packet + 2, 1);
                                gte_rtps_b();
                                packet[3] = cornerColors[2] | 0x3a000000;
                                packet[5] = cornerColors[3];
                                packet[7] = cornerColors[0];
                                packet[9] = cornerColors[1];
                                gte_stsxy3_g4(packet + 2);
                                gte_ldv0(strip + 14);
                                gte_rtps();
                                gte_avsz4();
                                gte_stotz(&depth);
                                if (depth < 1)
                                    depth = 1;
                                sprite = g_orderingTable + depth;
                                packet[2] = *sprite | 0x8000000;
                                *sprite = PACKET_ADDRESS(packet);
                                gte_stsxy(packet + 10);
                                packet += 11;
                                side++;
                            } while (side < 2);
                            break;
                    }
                    ((uint32_t *)matrix)[0] = 4096;
                    ((uint32_t *)matrix)[1] = 0;
                    ((uint32_t *)matrix)[2] = 4096;
                    ((uint32_t *)matrix)[3] = 0;
                    ((uint32_t *)matrix)[4] = 4096;
                    ((uint32_t *)matrix)[5] = 0;
                    ((uint32_t *)matrix)[6] = 0;
                    ((uint32_t *)matrix)[7] = 0;
                    gte_SetRotMatrix(&g_viewMatrix);
                    gte_SetTransMatrix(&g_viewMatrix);
                }
            }
            shape++;
        } while (shape < g_pulsingShapesEnd);
        EndFIPulsingShapes(packet); /* frame interpolation */
    }
    g_nextPacket = packet;
    g_pulsingShapesEnd = g_pulsingShapes;
}
