#include "forbidden_island_storm_states.h"
#include "game_macros.h"
#include "map_render_state.h"
#include "scalar_types.h"
#include <INLINE_C.H>
#include "angles.h"
#include "camera.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "libgte.h"
#include "packet_tags.h"
#include "sky_effects.h"

/* 0x800EC010 */
int IsMapPointOffScreen(PaddedShortVector *input, PaddedShortVector *scaled, LongVector *projected,
                        RainbowPoint *screen)
{
    scaled->x = input->x << g_mapScaleShift;
    scaled->y = input->y << g_mapScaleShift;
    scaled->z = input->z << g_mapScaleShift;
    gte_ldv0(scaled);
    gte_rt();
    gte_stlvnl(projected);
    if (projected->z > g_pointDrawDistance * 4 || projected->z < 48) {
        return 1;
    }
    gte_rtps_b();
    gte_stsxy(screen);
    if (!IN_WIDE_RANGE(screen->components.x, 352, 1024)) { /* widescreen */
        return 1;
    }
    return (uint16_t)(screen->components.y + 136) > 1024;
}

/* 0x800EC0EC */
void ForbiddenIslandStorm_DrawNineSpriteRings(Model *self, EntityMatrix *data)
{
    int32_t size;
    LongVector projected;
    PaddedShortVector corners[3];
    PaddedShortVector point;
    RainbowPoint screen[4];
    short tpage;
    short radius;
    short ring;
    short j;
    short scaleShift;
    short angle;
    unsigned spanX;
    int spanY;
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    uint16_t clut;
    POLY_FT4 *packet;
    uint32_t *orderingTable;
    uint32_t *identity;

    identity = g_identityMatrix.v;
    identity[0] = 4096;
    identity[1] = 0;
    identity[2] = 4096;
    identity[3] = 0;
    identity[4] = 4096;
    identity[5] = 0;
    identity[6] = 0;
    identity[7] = 0;
    tpage = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
            ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
            ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2);
    for (ring = 0; ring < 9; ring++) {
        /* The ring angles are kept in the model's rotation matrix, its rows read as one run of nine angles. */
        data->rotation[0][ring] -= 6 + ring;
        data->rotation[0][ring] %= ANGLE_360;
        size = g_forbiddenIslandStormNineRingSizes[ring];
        radius = g_forbiddenIslandStormNineRingRadii[ring];
        for (j = 0; j < 32; j++) {
            left = g_forbiddenIslandStormNineRingSpriteColumns[j % 8];
            top = (uint8_t)g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty;
            right = left + 63;
            bottom = top + 63;
            angle = (short)((j * 128 + data->rotation[0][ring]) % ANGLE_360);
            if ((ShortestAngleDelta12(angle, ANGLE_270 - g_cameraState.rotation.angles.yaw) < 0
                     ? -ShortestAngleDelta12(angle, ANGLE_270 - g_cameraState.rotation.angles.yaw)
                     : ShortestAngleDelta12(angle, ANGLE_270 - g_cameraState.rotation.angles.yaw)) > 1224) {
                continue;
            }
            point.x =
                (radius * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] >> 12) + self->position.components.x.parts.units;
            point.z = (radius * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> 12) + self->position.components.z.parts.units;
            point.y = self->position.components.y.parts.units + g_forbiddenIslandStormNineRingHeights[ring] +
                      (g_sinTable64[(ring + j * 2) % 64] >> 8);
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            FIPointPiece(ring * 0x20 + j, 0); /* frame interpolation */
            if (IsMapPointOffScreen(&point, &corners[0], &projected, screen) == 0) {
                gte_SetRotMatrix(identity);
                gte_SetTransMatrix(identity);
                scaleShift = 12 - g_mapScaleShift;
                spanX = size * g_cosTable64[ANGLE_135 / 64] >> scaleShift;
                spanY = size * g_sinTable64[ANGLE_135 / 64] >> scaleShift;
                corners[0].x = projected.x - spanX;
                corners[0].y = projected.y - spanY;
                corners[1].x = projected.x + spanX;
                corners[1].y = projected.y + spanY;
                corners[2].x = projected.x;
                corners[2].y = projected.y;
                corners[2].z = projected.z;
                corners[1].z = projected.z;
                corners[0].z = projected.z;
                gte_ldv3c(corners);
                clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy << 6) |
                       (((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx +
                          g_forbiddenIslandStormNineRingPaletteShifts[ring]) >>
                         4) &
                        0x3f);
                packet = (*(POLY_FT4 **)&g_nextPacket)++;
                orderingTable = g_orderingTable + (projected.z >> 2);
                gte_rtpt_b();
                packet->tag = *orderingTable | 0x9000000;
                PRIM_RGBC(packet) = 0x2c808080;
                PRIM_UV(packet) = (uint32_t)clut << 16 | top << 8 | left;
                *(uint32_t *)&packet->u1 = (uint32_t)(uint16_t)tpage << 16 | top << 8 | right;
                *(uint32_t *)&packet->u2 = (uint32_t)bottom << 8 | left;
                *(uint32_t *)&packet->u3 = (uint32_t)bottom << 8 | right;
                gte_stsxy3c(screen);
                CopyScreenPoint(&PRIM_XY(packet, 0), &screen[0].packed); /* frame interpolation */
                PRIM_XY(packet, 1) =
                    ((screen[2].components.y + screen[2].components.x - screen[0].components.x) << 16) |
                    (uint16_t)(screen[2].components.x + screen[2].components.y - screen[1].components.y);
                PRIM_XY(packet, 2) =
                    ((screen[2].components.y + screen[2].components.x - screen[1].components.x) << 16) |
                    (uint16_t)(screen[2].components.x + screen[2].components.y - screen[0].components.y);
                CopyScreenPoint(&PRIM_XY(packet, 3), &screen[1].packed); /* frame interpolation */
                HookCornersMadeOnScreen(packet, 1 << 1 | 1 << 2); /* frame interpolation */
                *orderingTable = PACKET_ADDRESS(packet);
            }
        }
    }
}

/* 0x800EC734 */
void ForbiddenIslandStorm_DrawSparseSpriteRings(Model *self, EntityMatrix *data)
{
    int32_t size;
    LongVector projected;
    PaddedShortVector corners[3];
    PaddedShortVector point;
    RainbowPoint screen[4];
    short tpage;
    uint16_t clut;
    short radius;
    short ring;
    short j;
    short scaleShift;
    short angle;
    unsigned spanX;
    int spanY;
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    POLY_FT4 *packet;
    uint32_t *orderingTable;
    uint32_t *identity;

    identity = g_identityMatrix.v;
    identity[0] = 4096;
    identity[1] = 0;
    identity[2] = 4096;
    identity[3] = 0;
    identity[4] = 4096;
    identity[5] = 0;
    identity[6] = 0;
    identity[7] = 0;
    tpage = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
            ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
            ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2);
    for (ring = 0; ring < 4; ring++) {
        /* The ring angles are kept in the model's rotation matrix, its rows read as one run of four angles. */
        data->rotation[0][ring] -= 8 + ring;
        data->rotation[0][ring] %= ANGLE_360;
        size = g_forbiddenIslandStormSparseRingSizes[ring];
        /* Replaced for each sprite below. */
        radius = g_forbiddenIslandStormSparseRingRadii[ring];
        for (j = 0; j < 8; j++) {
            left = j % 3 * 64;
            top = (uint8_t)g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty;
            radius =
                g_forbiddenIslandStormSparseRingRadii[ring] + (g_forbiddenIslandStormSparseRingSizes[j & 7] >> 3) - 32;
            right = left + 63;
            bottom = top + 63;
            angle = (short)((j * 128 + data->rotation[0][ring]) % ANGLE_360);
            if ((ShortestAngleDelta12(angle, ANGLE_270 - g_cameraState.rotation.angles.yaw) < 0
                     ? -ShortestAngleDelta12(angle, ANGLE_270 - g_cameraState.rotation.angles.yaw)
                     : ShortestAngleDelta12(angle, ANGLE_270 - g_cameraState.rotation.angles.yaw)) > 1224) {
                continue;
            }
            point.x =
                (radius * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] >> 12) + self->position.components.x.parts.units;
            point.z = (radius * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> 12) + self->position.components.z.parts.units;
            point.y = self->position.components.y.parts.units + g_forbiddenIslandStormSparseRingHeights[ring] +
                      (g_sinTable64[(ring + j * 2) % 64] >> 8);
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            FIPointPiece(ring * 0x20 + j, 0); /* frame interpolation */
            if (IsMapPointOffScreen(&point, &corners[0], &projected, screen) == 0) {
                gte_SetRotMatrix(identity);
                gte_SetTransMatrix(identity);
                scaleShift = 12 - g_mapScaleShift;
                spanX = size * g_cosTable64[ANGLE_135 / 64] >> scaleShift;
                spanY = size * g_sinTable64[ANGLE_135 / 64] >> scaleShift;
                corners[0].x = projected.x - spanX;
                corners[0].y = projected.y - spanY;
                corners[1].x = projected.x + spanX;
                corners[1].y = projected.y + spanY;
                corners[2].x = projected.x;
                corners[2].y = projected.y;
                corners[2].z = projected.z;
                corners[1].z = projected.z;
                corners[0].z = projected.z;
                gte_ldv3c(corners);
                clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy << 6) |
                       (((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx +
                          g_forbiddenIslandStormSparseRingPaletteShifts[ring]) >>
                         4) &
                        0x3f);
                packet = (*(POLY_FT4 **)&g_nextPacket)++;
                orderingTable = g_orderingTable + (projected.z >> 2);
                gte_rtpt_b();
                packet->tag = *orderingTable | 0x9000000;
                PRIM_RGBC(packet) = 0x2c808080;
                PRIM_UV(packet) = (uint32_t)clut << 16 | top << 8 | left;
                *(uint32_t *)&packet->u1 = (uint32_t)(uint16_t)tpage << 16 | top << 8 | right;
                *(uint32_t *)&packet->u2 = (uint32_t)bottom << 8 | left;
                *(uint32_t *)&packet->u3 = (uint32_t)bottom << 8 | right;
                gte_stsxy3c(screen);
                CopyScreenPoint(&PRIM_XY(packet, 0), &screen[0].packed); /* frame interpolation */
                PRIM_XY(packet, 1) =
                    ((screen[2].components.y + screen[2].components.x - screen[0].components.x) << 16) |
                    (uint16_t)(screen[2].components.x + screen[2].components.y - screen[1].components.y);
                PRIM_XY(packet, 2) =
                    ((screen[2].components.y + screen[2].components.x - screen[1].components.x) << 16) |
                    (uint16_t)(screen[2].components.x + screen[2].components.y - screen[0].components.y);
                CopyScreenPoint(&PRIM_XY(packet, 3), &screen[1].packed); /* frame interpolation */
                HookCornersMadeOnScreen(packet, 1 << 1 | 1 << 2); /* frame interpolation */
                *orderingTable = PACKET_ADDRESS(packet);
            }
        }
    }
}

/* 0x800ECDA4 */
void ForbiddenIslandStorm_DrawFourSpriteRings(Model *self, EntityMatrix *data)
{
    int32_t size;
    LongVector projected;
    PaddedShortVector corners[3];
    PaddedShortVector point;
    RainbowPoint screen[4];
    short tpage;
    uint16_t clut;
    short radius;
    short ring;
    short j;
    short scaleShift;
    short angle;
    unsigned spanX;
    int spanY;
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    POLY_FT4 *packet;
    uint32_t *orderingTable;
    uint32_t *identity;

    identity = g_identityMatrix.v;
    identity[0] = 4096;
    identity[1] = 0;
    identity[2] = 4096;
    identity[3] = 0;
    identity[4] = 4096;
    identity[5] = 0;
    identity[6] = 0;
    identity[7] = 0;
    tpage = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
            ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
            ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2);
    for (ring = 0; ring < 4; ring++) {
        /* The ring angles are kept in the model's rotation matrix, its rows read as one run of four angles. */
        data->rotation[0][ring] -= 6 + ring;
        data->rotation[0][ring] %= ANGLE_360;
        size = g_forbiddenIslandStormFourRingSizes[ring];
        radius = g_forbiddenIslandStormFourRingRadii[ring];
        point.y = self->position.components.y.parts.units + g_forbiddenIslandStormFourRingHeights[ring];
        if ((signed char)self->spawn.settings.spawnSetting != 0) {
            clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy << 6) |
                   (((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx +
                      g_forbiddenIslandStormFourRingPaletteShifts[ring]) >>
                     4) &
                    0x3f);
        } else {
            clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy2 << 6) |
                   (((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx2 +
                      g_forbiddenIslandStormFourRingPaletteShifts[ring]) >>
                     4) &
                    0x3f);
        }
        for (j = 0; j < 32; j++) {
            left = g_forbiddenIslandStormFourRingSpriteColumns[j % 8];
            top = (uint8_t)g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty;
            right = left + 63;
            bottom = top + 63;
            angle = (short)((j * 128 + data->rotation[0][ring]) % ANGLE_360);
            if (ring != 0 &&
                (ShortestAngleDelta12(g_cameraState.rotation.angles.yaw + ANGLE_90, ANGLE_360 - angle) < 0
                     ? -ShortestAngleDelta12(g_cameraState.rotation.angles.yaw + ANGLE_90, ANGLE_360 - angle)
                     : ShortestAngleDelta12(g_cameraState.rotation.angles.yaw + ANGLE_90, ANGLE_360 - angle)) < 674) {
                continue;
            }
            point.x =
                (radius * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] >> 12) + self->position.components.x.parts.units;
            point.z = (radius * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> 12) + self->position.components.z.parts.units;
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            FIPointPiece(ring * 0x20 + j, 0); /* frame interpolation */
            if (IsMapPointOffScreen(&point, &corners[0], &projected, screen) == 0) {
                gte_SetRotMatrix(identity);
                gte_SetTransMatrix(identity);
                scaleShift = 12 - g_mapScaleShift;
                spanX = size * g_cosTable64[ANGLE_135 / 64] >> scaleShift;
                spanY = size * g_sinTable64[ANGLE_135 / 64] >> scaleShift;
                corners[0].x = projected.x - spanX;
                corners[0].y = projected.y - spanY;
                corners[1].x = projected.x + spanX;
                corners[1].y = projected.y + spanY;
                corners[2].x = projected.x;
                corners[2].y = projected.y;
                corners[2].z = projected.z;
                corners[1].z = projected.z;
                corners[0].z = projected.z;
                gte_ldv3c(corners);
                packet = (*(POLY_FT4 **)&g_nextPacket)++;
                orderingTable = g_orderingTable + (projected.z >> 2);
                gte_rtpt_b();
                packet->tag = *orderingTable | 0x9000000;
                PRIM_RGBC(packet) = 0x2c808080;
                PRIM_UV(packet) = (uint32_t)clut << 16 | top << 8 | left;
                *(uint32_t *)&packet->u1 = (uint32_t)(uint16_t)tpage << 16 | top << 8 | right;
                *(uint32_t *)&packet->u2 = (uint32_t)bottom << 8 | left;
                *(uint32_t *)&packet->u3 = (uint32_t)bottom << 8 | right;
                gte_stsxy3c(screen);
                CopyScreenPoint(&PRIM_XY(packet, 0), &screen[0].packed); /* frame interpolation */
                PRIM_XY(packet, 1) =
                    ((screen[2].components.y + screen[2].components.x - screen[0].components.x) << 16) |
                    (uint16_t)(screen[2].components.x + screen[2].components.y - screen[1].components.y);
                PRIM_XY(packet, 2) =
                    ((screen[2].components.y + screen[2].components.x - screen[1].components.x) << 16) |
                    (uint16_t)(screen[2].components.x + screen[2].components.y - screen[0].components.y);
                CopyScreenPoint(&PRIM_XY(packet, 3), &screen[1].packed); /* frame interpolation */
                HookCornersMadeOnScreen(packet, 1 << 1 | 1 << 2); /* frame interpolation */
                *orderingTable = PACKET_ADDRESS(packet);
            }
        }
    }
}
