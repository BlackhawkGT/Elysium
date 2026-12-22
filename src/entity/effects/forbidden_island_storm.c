#include "angles.h"
#include "camera.h"
#include "draw_env.h"
#include "entity.h"
#include "entity_allocators.h"
#include "forbidden_island_storm_states.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgte.h"
#include "map_render_state.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "sky_effects.h"
#include "struct_copies.h"
#include <INLINE_C.H>

/* 0x800E8C64 */
void UpdateForbiddenIslandStorm(Model *self)
{
    g_forbiddenIslandStormStates[self->state](self, &self->matrix);
}

/* 0x800E8D64 */
void ForbiddenIslandStorm_RunVariant(Model *self, void *data)
{
    g_forbiddenIslandStormVariants[self->variant](self, data);
}

/* 0x800E8CA0 */
void ForbiddenIslandStorm_Init(Model *self, void *data)
{
    Model *copy;
    uint16_t *ringAngles = data;
    int ring;
    int32_t angle;
    uint16_t *slot;

    for (ring = 7, slot = &ringAngles[7], angle = ANGLE_315; ring >= 0; ring--, angle -= ANGLE_45) {
        *slot-- = angle;
    }
    if (self->variant == 0) {
        copy = CreateStageModel();
        if (copy != 0) {
            copy->flags = 1;
            copy->type = self->type;
            copy->spawnFlags |= SPAWN_LATE_UPDATE;
            copy->variant = 1;
            copy->position = self->position;
            copy->spawn.spawnSettings = self->spawn.spawnSettings;
        }
    }
    self->state = 1;
    ForbiddenIslandStorm_RunVariant(self, ringAngles);
}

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

/* 0x800EA188 */
void ForbiddenIslandStorm_DrawBackdropWithTwoStrips(Model *self, EntityMatrix *scrolls)
{
    short depth;
    PaddedShortVector position;
    uint16_t clut;
    uint32_t *orderingTable;
    uint32_t *packet;
    short i;
    short x;
    short stripX;
    short y;
    short scroll;
    short scrollStep;

    depth = 0;
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy << 6) |
               ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx >> 4) & 0x3f);
    } else {
        clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy2 << 6) |
               ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx2 >> 4) & 0x3f);
    }
    orderingTable = &g_currentDrawBuffer->orderingTable[6];
    packet = g_nextPacket;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    i = 0;
    packet += 2;
    for (y = 64; y >= 0; y -= 16) {
        for (x = -((g_screenExtraWidth + 15) & ~15); x < 0x140 + g_screenExtraWidth; x += 16) { /* widescreen */
            packet[0] = PACKET_TAG(packet + 4, 3);
            packet[1] = 0x7c808080;
            packet[2] = (y << 16) | (uint16_t)x;
            packet[3] = (clut << 16) | 0xe000 | g_forbiddenIslandStormTwoStripBackdropRows[i];
            packet += 4;
        }
        i++;
    }
    scrollStep = (g_cameraState.previousRotation.angles.yaw - g_cameraState.rotation.angles.yaw) * 8 + 1;
    scrolls->rotation[0][1] += scrollStep;
    if (scrolls->rotation[0][1] >= 4096) {
        scrolls->rotation[0][1] = 0;
    }
    scroll = scrolls->rotation[0][1] >> 4;
    BeginFIStormBand(&scrolls->rotation[0][1], self, scroll, 1, 0xff, packet); /* frame interpolation */
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
        stripX = (i << 5) + (scroll & 0x1f) - 32;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = 0x64808080;
        packet[2] = (uint16_t)stripX | 0x500000;
        packet[3] = (clut << 16) | (((uint8_t)(i - (scroll >> 5)) << 5) & 0xe0);
        packet[4] = 0xa00020;
        packet += 5;
    }
    EndFIStormBand(packet); /* frame interpolation */
    *(packet - 5) = *orderingTable | 0x4000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    ProjectRenderVector(&position.x, 0, &depth);
    orderingTable = g_orderingTable + depth;
    packet = g_nextPacket;
    scrollStep = 1 - (g_cameraState.previousRotation.angles.yaw - g_cameraState.rotation.angles.yaw) * 2;
    scrolls->rotation[0][2] += scrollStep;
    if (scrolls->rotation[0][2] >= 1024) {
        scrolls->rotation[0][2] = 0;
    }
    scroll = scrolls->rotation[0][2] >> 2;
    BeginFIStormBand(&scrolls->rotation[0][2], self, scroll, 0, 0xff, packet); /* frame interpolation */
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
        stripX = (i << 5) - (scroll & 0x1f);
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = 0x64808080;
        packet[2] = (uint16_t)stripX | 0xb00000;
        packet[3] = (clut << 16) | 0xa000 | (((uint8_t)(i + (scroll >> 5)) << 5) & 0xe0);
        packet[4] = 0x400020;
        packet += 5;
    }
    EndFIStormBand(packet); /* frame interpolation */
    *(packet - 5) = *orderingTable | 0x4000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x800EAD08 */
void ForbiddenIslandStorm_DrawTallBackdropWithStrip(Model *self, EntityMatrix *scrolls)
{
    uint16_t clut;
    uint32_t *orderingTable;
    uint32_t *packet;
    short i;
    short x;
    short stripX;
    short y;
    short scroll;
    int scrollStep;

    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy << 6) |
               ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx >> 4) & 0x3f);
    } else {
        clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy2 << 6) |
               ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx2 >> 4) & 0x3f);
    }
    orderingTable = &g_currentDrawBuffer->orderingTable[6];
    packet = g_nextPacket;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    i = 0;
    for (y = 144; y >= 0; y -= 16) {
        for (x = -((g_screenExtraWidth + 15) & ~15); x < 0x140 + g_screenExtraWidth; x += 16) { /* widescreen */
            packet[0] = PACKET_TAG(packet + 4, 3);
            packet[1] = 0x7c808080;
            packet[2] = (y << 16) | (uint16_t)x;
            packet[3] = (clut << 16) | 0xe000 | g_forbiddenIslandStormTallBackdropRows[i];
            packet += 4;
        }
        i++;
    }
    scrollStep = (g_cameraState.previousRotation.angles.yaw - g_cameraState.rotation.angles.yaw) * 8 + 1;
    scrolls->rotation[0][1] += scrollStep;
    if (scrolls->rotation[0][1] >= 4096) {
        scrolls->rotation[0][1] = 0;
    }
    scroll = scrolls->rotation[0][1] >> 4;
    BeginFIStormBand(&scrolls->rotation[0][1], self, scroll, 1, 0xff, packet); /* frame interpolation */
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
        stripX = (i << 5) + (scroll & 0x1f) - 32;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = 0x64808080;
        packet[2] = (uint16_t)stripX | 0xa00000;
        packet[3] = (clut << 16) | (((uint8_t)(i - (scroll >> 5)) << 5) & 0xe0);
        packet[4] = 0x500020;
        packet += 5;
    }
    EndFIStormBand(packet); /* frame interpolation */
    *(packet - 5) = *orderingTable | 0x4000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x800EB05C */
void ForbiddenIslandStorm_DrawGreenQuad(void)
{
    uint32_t screenXY[4];
    VECTOR viewPosition;
    SVECTOR point;
    int depth;
    int i;
    uint32_t *packet;
    uint32_t *slot;

    depth = 0;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    for (i = 0; i < 4; i++) {
        point.x = g_forbiddenIslandStormQuadCorners[i][0] << g_mapScaleShift;
        point.y = g_forbiddenIslandStormQuadCorners[i][1] << g_mapScaleShift;
        point.z = g_forbiddenIslandStormQuadCorners[i][2] << g_mapScaleShift;
        gte_ldv0(&point);
        gte_rt();
        gte_stlvnl(&viewPosition);
        depth += viewPosition.z;
        gte_rtps_b();
        gte_stsxy(&screenXY[i]);
    }
    depth >>= 4;
    if (depth >= 0) {
        packet = g_nextPacket;
        slot = &g_orderingTable[depth];
        packet[0] = PACKET_TAG(packet + 2, 1);
        packet[1] = 0xe1000200;
        packet += 2;
        packet[0] = PACKET_TAG(packet + 6, 5);
        packet[1] = 0x2ac0f0c0;
        CopyScreenPoint(&packet[2], &screenXY[0]); /* frame interpolation */
        CopyScreenPoint(&packet[3], &screenXY[1]); /* frame interpolation */
        CopyScreenPoint(&packet[4], &screenXY[2]); /* frame interpolation */
        CopyScreenPoint(&packet[5], &screenXY[3]); /* frame interpolation */
        packet += 6;
        *(packet - 6) = *slot | 0x5000000;
        *slot = PACKET_ADDRESS(g_nextPacket);
        g_nextPacket = packet;
    }
}

/* 0x800EA6BC */
void ForbiddenIslandStorm_DrawDriftingBackdrop(Model *self, EntityMatrix *scrolls)
{
    short depth;
    PaddedShortVector position;
    uint16_t clut;
    uint32_t *orderingTable;
    uint32_t *packet;
    short i;
    short x;
    short stripX;
    uint16_t textureU;
    short y;
    short scroll;

    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    depth = 0;
    position.z = self->position.components.z.parts.units;
    ProjectRenderVector(&position.x, 0, &depth);
    orderingTable = &g_currentDrawBuffer->orderingTable[6];
    packet = g_nextPacket;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting3].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting3].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting3].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting3].cy << 6) |
           ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting3].cx >> 4) & 0x3f);
    i = 0;
    for (y = 144; y > 80; y -= 16) {
        for (x = -((g_screenExtraWidth + 15) & ~15); x < 0x140 + g_screenExtraWidth; x += 16) { /* widescreen */
            packet[0] = PACKET_TAG(packet + 4, 3);
            packet[1] = 0x7c808080;
            packet[2] = (y << 16) | (uint16_t)x;
            packet[3] = (clut << 16) | g_forbiddenIslandStormDriftingBackdropRows[i];
            packet += 4;
        }
        i++;
    }
    if (scrolls->rotation[0][0]++ >= 1024) {
        scrolls->rotation[0][0] = 0;
    }
    scroll = scrolls->rotation[0][0] >> 2;
    BeginFIStormBand(&scrolls->rotation[0][0], self, scroll, 0, 0x60, packet); /* frame interpolation */
    for (y = 160; y < 240; y += 16) {
        for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
            stripX = (i << 5) - (scroll & 0x1f);
            textureU = ((i + (scroll >> 5)) << 5) & 0x60;
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = (y << 16) | (uint16_t)stripX;
            packet[3] = (clut << 16) | ((y - 144) << 8) | textureU;
            packet[4] = 0x100020;
            packet += 5;
        }
    }
    EndFIStormBand(packet); /* frame interpolation */
    if (scrolls->rotation[0][1]++ >= 1024) {
        scrolls->rotation[0][1] = 0;
    }
    scroll = scrolls->rotation[0][1] >> 2;
    BeginFIStormBand(&scrolls->rotation[0][1], self, scroll, 1, 0xff, packet); /* frame interpolation */
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy << 6) |
           ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx >> 4) & 0x3f);
    for (y = 16; y < 96; y += 16) {
        for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
            stripX = (i << 5) + (scroll & 0x1f) - 32;
            textureU = ((i - (scroll >> 5)) << 5) & 0xe0;
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = (y << 16) | (uint16_t)stripX;
            packet[3] = (clut << 16) | ((y + 32) << 8) | textureU;
            packet[4] = 0x100020;
            packet += 5;
        }
    }
    EndFIStormBand(packet); /* frame interpolation */
    *(packet - 5) = *orderingTable | 0x4000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
    orderingTable = g_orderingTable + depth;
    if (scrolls->rotation[0][2]++ >= 512) {
        scrolls->rotation[0][2] = 0;
    }
    scroll = scrolls->rotation[0][2] >> 1;
    BeginFIStormBand(&scrolls->rotation[0][2], self, scroll, 0, 0xff, packet); /* frame interpolation */
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy << 6) |
           (((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx + 0x10) >> 4) & 0x3f);
    for (y = 0; y < 96; y += 16) {
        for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
            stripX = (i << 5) - (scroll & 0x1f);
            textureU = ((i + (scroll >> 5)) << 5) & 0xe0;
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = (y << 16) | (uint16_t)stripX;
            packet[3] = (clut << 16) | ((y + 160) << 8) | textureU;
            packet[4] = 0x100020;
            packet += 5;
        }
    }
    EndFIStormBand(packet); /* frame interpolation */
    *(packet - 5) = *orderingTable | 0x4000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}
