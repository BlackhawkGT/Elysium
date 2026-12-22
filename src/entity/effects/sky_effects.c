#include "angles.h"
#include "camera.h"
#include "draw_env.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flares_and_glows.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "libgte.h"
#include "packet_tags.h"
#include "player_views.h"
#include "rainbow_draw.h"
#include "random.h"
#include "rotating_ice_blade_functions.h"
#include "scalar_types.h"
#include "screen_fade_tasks.h"
#include "shaded_quad.h"
#include "sky_effects.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "world_functions.h"
#include "world_map_marker_data.h"
#include "zimmerman_glyde_gun.h"
#include <INLINE_C.H>

/* 0x800EAF94 */
void Rainbow_Init(SmallEntity *self)
{
    LongVector *position = (LongVector *)&self->position;
    self->state = 1;
    position->x = 0;
    self->spawnFlags |= SPAWN_LATE_UPDATE;
    position->y = 90000;
    position->z = 300000;
}

/* 0x800EAFCC */
void Rainbow_Draw(SmallEntity *self)
{
    RainbowPoint pt[2];
    LongVector viewPosition;
    uint32_t drawnSegments;
    ShadedQuad *packet;
    int scale;
    int screenX;
    int screenY;
    int radius;
    int bandRadius;
    uint32_t segment;
    short angleIndex;
    uint32_t innerStart;
    uint32_t innerEnd;
    uint32_t outerStart;
    uint32_t outerEnd;
    short colorIndex;
    short nextColorIndex;
    uint32_t band;
    drawnSegments = 0;
    ApplyMatrixLV(&g_viewMatrix, &SKY_EFFECT_DATA(self)->rainbow.position, &viewPosition);
    viewPosition.x += g_viewMatrix.translation[0];
    viewPosition.y += g_viewMatrix.translation[1];
    viewPosition.z += g_viewMatrix.translation[2];
    if (viewPosition.z > 0) {
        scale = 0x1800000 / viewPosition.z;
        screenY = (viewPosition.y * scale >> 16) + 120;
        screenY -= g_player.position.components.y.parts.units >> 5;
        screenX = (viewPosition.x * scale >> 16) + 160;
        if (IN_WIDE_RANGE(screenX, 608, 1536) && (uint16_t)(screenY + 136) <= 1024) { /* widescreen */
            packet = (ShadedQuad *)g_nextPacket;
            BeginFIRainbow(self, &SKY_EFFECT_DATA(self)->rainbow.position, g_player.position.components.y.parts.units); /* frame interpolation */
            radius = scale * 200000 >> 16;
            ((DR_TPAGE *)packet)->code[0] = 0xe1000240;
            ((DR_TPAGE *)packet)->tag = PACKET_TAG((DR_TPAGE *)packet + 1, 1);
            packet = (ShadedQuad *)((DR_TPAGE *)packet + 1);
            angleIndex = 20;
            segment = 23;
            pt[1].components.x = g_sinTable64[20];
            pt[1].components.y = g_cosTable64[20];
            do {
                angleIndex++;
                *(uint32_t *)&pt[0] = *(uint32_t *)&pt[1];
                pt[1].components.x = g_sinTable64[angleIndex];
                pt[1].components.y = g_cosTable64[angleIndex];
                innerStart = ((screenY + (radius * pt[0].components.y >> 12)) << 16) |
                             ((screenX + (radius * pt[0].components.x >> 12)) & 0xffff);
                if ((short)(innerStart >> 16) >= -8 && (short)(innerStart >> 16) <= 256 && (short)innerStart >= -16 - g_screenExtraWidth) { /* widescreen */
                    innerEnd = ((screenY + (radius * pt[1].components.y >> 12)) << 16) |
                               ((screenX + (radius * pt[1].components.x >> 12)) & 0xffff);
                    if ((short)innerEnd <= 336 + g_screenExtraWidth) { /* widescreen */
                        drawnSegments |= 1 << segment;
                        nextColorIndex = g_rainbowSegmentColors[segment + 1];
                        colorIndex = g_rainbowSegmentColors[segment];
                        bandRadius = radius;
                        band = 2;
                        do {
                            bandRadius += g_rainbowDarkBandWidths[band];
                            outerStart = ((screenY + (bandRadius * pt[0].components.y >> 12)) << 16) |
                                         ((screenX + (bandRadius * pt[0].components.x >> 12)) & 0xffff);
                            outerEnd = ((screenY + (bandRadius * pt[1].components.y >> 12)) << 16) |
                                       ((screenX + (bandRadius * pt[1].components.x >> 12)) & 0xffff);
                            packet->c2 = g_rainbowDarkColors[nextColorIndex].c[band];
                            packet->c0 = g_rainbowDarkColors[nextColorIndex].c[band + 1] | 0x3a000000;
                            packet->c3 = g_rainbowDarkColors[colorIndex].c[band];
                            packet->c1 = g_rainbowDarkColors[colorIndex].c[band + 1];
                            packet->xy0 = innerStart;
                            packet->xy1 = innerEnd;
                            packet->tag = PACKET_TAG(packet + 1, 8);
                            packet->xy2 = outerStart;
                            packet->xy3 = outerEnd;
                            packet++;
                            innerStart = outerStart;
                            innerEnd = outerEnd;
                        } while (band-- > 0);
                    }
                }
            } while (segment-- > 0);
            ((DR_TPAGE *)packet)->code[0] = 0xe1000220;
            ((DR_TPAGE *)packet)->tag = PACKET_TAG(packet + 1, 1);
            packet++;
            angleIndex = 20;
            segment = 23;
            pt[1].components.x = g_sinTable64[20];
            pt[1].components.y = g_cosTable64[20];
            do {
                angleIndex++;
                *(uint32_t *)&pt[0] = *(uint32_t *)&pt[1];
                pt[1].components.x = g_sinTable64[angleIndex];
                pt[1].components.y = g_cosTable64[angleIndex];
                if ((drawnSegments >> segment) & 1) {
                    innerStart = ((screenY + (radius * pt[0].components.y >> 12)) << 16) |
                                 ((screenX + (radius * pt[0].components.x >> 12)) & 0xffff);
                    innerEnd = ((screenY + (radius * pt[1].components.y >> 12)) << 16) |
                               ((screenX + (radius * pt[1].components.x >> 12)) & 0xffff);
                    nextColorIndex = g_rainbowSegmentColors[segment + 1];
                    colorIndex = g_rainbowSegmentColors[segment];
                    bandRadius = radius;
                    band = 4;
                    do {
                        bandRadius += g_rainbowBrightBandWidths[band];
                        outerStart = ((screenY + (bandRadius * pt[0].components.y >> 12)) << 16) |
                                     ((screenX + (bandRadius * pt[0].components.x >> 12)) & 0xffff);
                        outerEnd = ((screenY + (bandRadius * pt[1].components.y >> 12)) << 16) |
                                   ((screenX + (bandRadius * pt[1].components.x >> 12)) & 0xffff);
                        packet->c2 = g_rainbowBrightColors[nextColorIndex].c[band];
                        packet->c0 = g_rainbowBrightColors[nextColorIndex].c[band + 1] | 0x3a000000;
                        packet->c3 = g_rainbowBrightColors[colorIndex].c[band];
                        packet->c1 = g_rainbowBrightColors[colorIndex].c[band + 1];
                        packet->xy0 = innerStart;
                        packet->xy1 = innerEnd;
                        packet->xy2 = outerStart;
                        packet->xy3 = outerEnd;
                        packet->tag = PACKET_TAG(packet + 1, 8);
                        packet++;
                        innerStart = outerStart;
                        innerEnd = outerEnd;
                    } while (band-- > 0);
                }
            } while (segment-- > 0);
            addPrims(&g_currentDrawBuffer->orderingTable[6], g_nextPacket, packet - 1);
            g_nextPacket = (uint32_t *)packet;
            EndFIRainbow(); /* frame interpolation */
        }
    }
}

/* 0x800EE1F8 */
void SunLensFlare_Init(SmallEntity *self)
{
    SKY_EFFECT_DATA(self)->sunLensFlare.sprites = g_sunLensFlareVariants[self->variant];
    self->state++;
}

/* 0x800EE224 */
void SunLensFlare_Draw(SmallEntity *self)
{
    int distanceFromCenter;
    uint32_t yaw;
    short pitch;
    struct {
        SVECTOR worldPoint;
        union {
            short values[2];
            uint16_t output[2];
            uint32_t packed;
        } screenPoint;
    } points;
    const ShortVector *cameraPosition = &g_cameraPosition;

    points.worldPoint.x = cameraPosition->x + self->position.x;
    points.worldPoint.y = self->position.y;
    points.worldPoint.z = cameraPosition->z + self->position.z;
    TransformPlayerRenderVector(&points.worldPoint.x, points.screenPoint.output);
    points.screenPoint.values[0] = (points.screenPoint.values[0] - 160) * 25 / 16 + 160;
    distanceFromCenter = points.screenPoint.values[0] - 160;
    if (distanceFromCenter < 0) {
        distanceFromCenter = 160 - points.screenPoint.values[0];
    }
    distanceFromCenter *= distanceFromCenter;
    points.screenPoint.values[1] =
        points.screenPoint.values[1] +
        (short)((int32_t)((uint32_t)(points.screenPoint.values[1] - 240) * distanceFromCenter * 7) >> 21);
    pitch = (short)((uint16_t)g_cameraState.rotation.angles.pitch << 4) >> 4;
    if (pitch >= 0) {
        yaw = (uint16_t)g_cameraState.rotation.angles.yaw & ANGLE_MASK;
        if ((uint16_t)(points.screenPoint.values[0] + 80 + g_screenExtraWidth) <= 480 + 2 * g_screenExtraWidth && /* widescreen */
            (uint16_t)(points.screenPoint.values[1] + 80) <= 400) {
            SunLensFlare_DrawSpriteChain(points.screenPoint.values, 0, pitch, yaw);
            SunLensFlare_DrawSpriteChain(points.screenPoint.values, self->variant + 1, pitch, yaw);
        }
    }
}

/* 0x800F3C98 */
void IcefieldAurora_Init(Unit *self)
{
    self->state = 1;
    self->spawnFlags |= SPAWN_LATE_UPDATE;
    COLOR_WAVE_UNIT_DATA(self)->colorCodeData.wave = (NEXT_RANDOM2() & 0x1f) << 8;
}

/* 0x800F3CE4 */
void IcefieldAurora_Draw(Unit *self)
{
    VECTOR viewPosition;
    PlayerPackedVector points[4];
    MapPointWord screenPoints[4];
    short heights[2] = { 1024, 5120 };
    uint32_t *packet;
    signed char i;
    signed char j;
    uint8_t cA, cB, cC;
    uint8_t angA, angB, angC;
    uint8_t offScreen;
    AuroraWaves *data;

    offScreen = 0;
    data = (AuroraWaves *)&self->data;
    if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
        data->redPhase += 3;
        data->greenPhase += 4;
        data->bluePhase += 1;
        self->spawn.settings.spawnSetting2 = 3;
    }
    self->spawn.settings.spawnSetting2--;
    cA = data->redPhase;
    cB = data->greenPhase;
    cC = data->bluePhase;
    data->swayPhaseB += 0xdf;
    data->swayPhaseC += 0x47;
    angA = data->swayPhaseA >> 8;
    angB = data->swayPhaseB >> 8;
    angC = data->swayPhaseC >> 8;
    packet = g_nextPacket;
    GPU_PACKET_FIELD(packet, DR_TPAGE, code[0]) = GPU_DRAW_MODE(0x20, 1, 0);
    GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + 2, 1);
    packet += 2;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    points[2].components.x = self->position.x;
    points[2].components.y = self->position.y;
    points[2].components.z = self->position.z;
    gte_ldv0(&points[2]);
    gte_rtps();
    gte_stsxy(&screenPoints[2]);
    i = 2;
    do {
        points[i - 1].components.x = points[i].components.x;
        points[i - 1].components.y = points[i].components.y + heights[i - 1];
        points[i - 1].components.z = points[i].components.z;
        gte_ldv0(&points[i - 1]);
        gte_rtps();
        i--;
        gte_stsxy(&screenPoints[i]);
    } while (i != 0);

    i = 16;
    do {
        CopyScreenPoint(&screenPoints[3].word, &screenPoints[2].word); /* frame interpolation */
        points[3].words.xy = points[2].words.xy;
        points[3].words.zAndPad = points[2].words.zAndPad;
        angA = (angA + 2) & 0x3f;
        angB = (angB + 7) & 0x3f;
        angC = (angC + 11) & 0x3f;
        points[2].components.x = AURORA_SWAY_X(points[2].components.x, angA, angB, angC);
        points[2].components.z += 768;
        gte_ldv0(&points[2]);
        gte_rt();
        cA += 3;
        cB += 4;
        cC += 1;
        gte_stlvnl(&viewPosition);
        gte_rtps();
        i--;
        gte_stsxy(&screenPoints[2]);
        if (viewPosition.z > g_pointDrawDistance * 4 || viewPosition.z < 48 ||
            (uint16_t)(screenPoints[2].point.x + 32 + g_screenExtraWidth) > 352 + 2 * g_screenExtraWidth || (uint16_t)(screenPoints[2].point.y + 256) > 496) { /* widescreen */
            offScreen = 1;
        } else {
            if (offScreen) {
                points[1].components.x = points[3].components.x;
                points[1].components.y = points[3].components.y + heights[1];
                points[1].components.z = points[3].components.z;
                gte_ldv0(&points[1]);
                gte_rtps();
                gte_stsxy(&screenPoints[1]);
                j = 1;
                do {
                    points[j - 1].components.x = points[j].components.x;
                    points[j - 1].components.y = points[j].components.y + heights[j - 1];
                    points[j - 1].components.z = points[j].components.z;
                    gte_ldv0(&points[j - 1]);
                    gte_rtps();
                    j--;
                    gte_stsxy(&screenPoints[j]);
                } while (j != 0);
                offScreen = 0;
            }
            j = 2;
            do {
                switch (j) {
                    case 2:
                        GPU_PACKET_FIELD(packet, POLY_G4, r0) = 0x3a000000;
                        GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0;
                        GPU_PACKET_FIELD(packet, POLY_G4, r2) = FADE_AURORA_COLOR(AURORA_COLOR(cA, cB, cC), i + 1);
                        GPU_PACKET_FIELD(packet, POLY_G4, r3) =
                            FADE_AURORA_COLOR(AURORA_COLOR(cA + 3, cB + 4, cC + 1), i);
                        break;
                    case 1:
                        GPU_PACKET_FIELD(packet, POLY_G4, r0) =
                            FADE_AURORA_COLOR(AURORA_COLOR(cA, cB, cC), i + 1) | 0x3a000000;
                        GPU_PACKET_FIELD(packet, POLY_G4, r1) =
                            FADE_AURORA_COLOR(AURORA_COLOR(cA + 3, cB + 4, cC + 1), i);
                        GPU_PACKET_FIELD(packet, POLY_G4, r2) = 0x50010;
                        GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0x50010;
                        break;
                }
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x0), &screenPoints[3].point, sizeof(MapPoint)); /* frame interpolation */
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x1), &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                j--;
                points[j].components.x = AURORA_SWAY_X(points[j].components.x, angA, angB, angC);
                points[j].components.z += 768;
                gte_ldv0(&points[j]);
                gte_rtps();
                CopyScreenPoints(&screenPoints[3].point, &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x2), &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                gte_stsxy(&screenPoints[j]);
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x3), &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                GPU_PACKET_FIELD(packet, POLY_G4, tag) = PACKET_TAG(packet + 9, 8);
                packet += 9;
            } while (j != 0);
        }
    } while (i != 0);

    i = self->spawn.settings.spawnSetting;
    while (i != 0) {
        CopyScreenPoint(&screenPoints[3].word, &screenPoints[2].word); /* frame interpolation */
        points[3].words.xy = points[2].words.xy;
        points[3].words.zAndPad = points[2].words.zAndPad;
        angA = (angA + 2) & 0x3f;
        angB = (angB + 7) & 0x3f;
        angC = (angC + 11) & 0x3f;
        points[2].components.x = AURORA_SWAY_X(points[2].components.x, angA, angB, angC);
        points[2].components.z += 768;
        gte_ldv0(&points[2]);
        gte_rt();
        cA += 3;
        cB += 4;
        cC += 1;
        gte_stlvnl(&viewPosition);
        gte_rtps();
        i--;
        gte_stsxy(&screenPoints[2]);
        if (viewPosition.z > g_pointDrawDistance * 4 || viewPosition.z < 48 ||
            (uint16_t)(screenPoints[2].point.x + 32 + g_screenExtraWidth) > 352 + 2 * g_screenExtraWidth || (uint16_t)(screenPoints[2].point.y + 256) > 496) { /* widescreen */
            offScreen = 1;
        } else {
            if (offScreen) {
                points[1].components.x = points[3].components.x;
                points[1].components.y = points[3].components.y + heights[1];
                points[1].components.z = points[3].components.z;
                gte_ldv0(&points[1]);
                gte_rtps();
                gte_stsxy(&screenPoints[1]);
                j = 1;
                do {
                    points[j - 1].components.x = points[j].components.x;
                    points[j - 1].components.y = points[j].components.y + heights[j - 1];
                    points[j - 1].components.z = points[j].components.z;
                    gte_ldv0(&points[j - 1]);
                    gte_rtps();
                    j--;
                    gte_stsxy(&screenPoints[j]);
                } while (j != 0);
                offScreen = 0;
            }
            j = 2;
            do {
                switch (j) {
                    case 2:
                        GPU_PACKET_FIELD(packet, POLY_G4, r0) = 0x3a000000;
                        GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0;
                        GPU_PACKET_FIELD(packet, POLY_G4, r2) = AURORA_COLOR(cA, cB, cC);
                        GPU_PACKET_FIELD(packet, POLY_G4, r3) = AURORA_COLOR(cA + 3, cB + 4, cC + 1);
                        break;
                    case 1:
                        GPU_PACKET_FIELD(packet, POLY_G4, r0) = AURORA_COLOR(cA, cB, cC) | 0x3a000000;
                        GPU_PACKET_FIELD(packet, POLY_G4, r1) = AURORA_COLOR(cA + 3, cB + 4, cC + 1);
                        GPU_PACKET_FIELD(packet, POLY_G4, r2) = 0x50010;
                        GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0x50010;
                        break;
                }
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x0), &screenPoints[3].point, sizeof(MapPoint)); /* frame interpolation */
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x1), &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                j--;
                points[j].components.x = AURORA_SWAY_X(points[j].components.x, angA, angB, angC);
                points[j].components.z += 768;
                gte_ldv0(&points[j]);
                gte_rtps();
                CopyScreenPoints(&screenPoints[3].point, &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x2), &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                gte_stsxy(&screenPoints[j]);
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x3), &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                GPU_PACKET_FIELD(packet, POLY_G4, tag) = PACKET_TAG(packet + 9, 8);
                packet += 9;
            } while (j != 0);
        }
    }

    i = 0;
    do {
        CopyScreenPoint(&screenPoints[3].word, &screenPoints[2].word); /* frame interpolation */
        points[3].words.xy = points[2].words.xy;
        points[3].words.zAndPad = points[2].words.zAndPad;
        angA = (angA + 2) & 0x3f;
        angB = (angB + 7) & 0x3f;
        angC = (angC + 11) & 0x3f;
        points[2].components.x = AURORA_SWAY_X(points[2].components.x, angA, angB, angC);
        points[2].components.z += 768;
        gte_ldv0(&points[2]);
        gte_rt();
        cA += 3;
        cB += 4;
        cC += 1;
        gte_stlvnl(&viewPosition);
        gte_rtps();
        i++;
        gte_stsxy(&screenPoints[2]);
        if (viewPosition.z > g_pointDrawDistance * 4 || viewPosition.z < 48 ||
            (uint16_t)(screenPoints[2].point.x + 32 + g_screenExtraWidth) > 352 + 2 * g_screenExtraWidth || (uint16_t)(screenPoints[2].point.y + 256) > 496) { /* widescreen */
            offScreen = 1;
        } else {
            if (offScreen) {
                points[1].components.x = points[3].components.x;
                points[1].components.y = points[3].components.y + heights[1];
                points[1].components.z = points[3].components.z;
                gte_ldv0(&points[1]);
                gte_rtps();
                gte_stsxy(&screenPoints[1]);
                j = 1;
                do {
                    points[j - 1].components.x = points[j].components.x;
                    points[j - 1].components.y = points[j].components.y + heights[j - 1];
                    points[j - 1].components.z = points[j].components.z;
                    gte_ldv0(&points[j - 1]);
                    gte_rtps();
                    j--;
                    gte_stsxy(&screenPoints[j]);
                } while (j != 0);
                offScreen = 0;
            }
            j = 2;
            do {
                switch (j) {
                    case 2:
                        GPU_PACKET_FIELD(packet, POLY_G4, r0) = 0x3a000000;
                        GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0;
                        GPU_PACKET_FIELD(packet, POLY_G4, r2) = FADE_AURORA_COLOR(AURORA_COLOR(cA, cB, cC), i - 1);
                        GPU_PACKET_FIELD(packet, POLY_G4, r3) =
                            FADE_AURORA_COLOR(AURORA_COLOR(cA + 3, cB + 4, cC + 1), i);
                        break;
                    case 1:
                        GPU_PACKET_FIELD(packet, POLY_G4, r0) =
                            FADE_AURORA_COLOR(AURORA_COLOR(cA, cB, cC), i - 1) | 0x3a000000;
                        GPU_PACKET_FIELD(packet, POLY_G4, r1) =
                            FADE_AURORA_COLOR(AURORA_COLOR(cA + 3, cB + 4, cC + 1), i);
                        GPU_PACKET_FIELD(packet, POLY_G4, r2) = 0x50010;
                        GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0x50010;
                        break;
                }
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x0), &screenPoints[3].point, sizeof(MapPoint)); /* frame interpolation */
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x1), &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                j--;
                points[j].components.x = AURORA_SWAY_X(points[j].components.x, angA, angB, angC);
                points[j].components.z += 768;
                gte_ldv0(&points[j]);
                gte_rtps();
                CopyScreenPoints(&screenPoints[3].point, &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x2), &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                gte_stsxy(&screenPoints[j]);
                CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x3), &screenPoints[j].point, sizeof(MapPoint)); /* frame interpolation */
                GPU_PACKET_FIELD(packet, POLY_G4, tag) = PACKET_TAG(packet + 9, 8);
                packet += 9;
            } while (j != 0);
        }
    } while (i < 16);

    if (packet > g_nextPacket + 26) {
        addPrims(&g_currentDrawBuffer->orderingTable[6], g_nextPacket, packet - 9);
        g_nextPacket = packet;
    }
}

/* 0x800FA344 */
void SunLensFlare_DrawSpriteChain(const short *screenCoordinates, int chainIndex, short pitch, short yaw)
{
    ScreenPoint screenPoint;
    LensFlareSprite *sprite;
    LensFlarePacket *packet;
    int flicker;
    int spacing;
    int distance;
    int color;

    sprite = g_sunLensFlareVariants[chainIndex];
    packet = (LensFlarePacket *)g_nextEffectPacket;
    flicker = (g_frameCounter & 1) ? 0x80808 : 0;
    spacing = sprite->spacing;
    if (spacing != 0x7fff) {
        do {
            if ((uint16_t)(yaw - ANGLE_90) > ANGLE_180) {
                spacing = -spacing;
            }
            distance = spacing * (pitch - 512) / 1024;
            screenPoint.x = screenCoordinates[0] + distance * g_sinCosPairs[yaw & ANGLE_MASK][0] / 1024;
            screenPoint.y = screenCoordinates[1] + distance * g_sinCosPairs[yaw & ANGLE_MASK][1] / 2048;
            color = sprite->color - flicker;
            if (color < 0) {
                color = 0;
            }
            packet->colorCode = color | 0xf4000000;
            color = sprite->color2 - flicker;
            if (color < 0) {
                color = 0;
            }
            packet->color2 = color | (sprite->color2 & 0xff000000);
            memcpy(&packet->screenPosition, &screenPoint, sizeof(screenPoint));
            packet->size = ((uint32_t)(uint16_t)sprite->size << 16) | 1;
            packet->texture = sprite->texture;
            packet->drawMode = (((g_cameraState.rotation.angles.yaw >> 4) & 0x3f) << 16) | 0x4000;
            HookFixedOnScreen(packet); /* frame interpolation */
            sprite++;
            packet++;
            spacing = sprite->spacing;
        } while (spacing != 0x7fff);
    }
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800EAF58 */
void UpdateRainbow(SmallEntity *self)
{
    g_rainbowStates[self->state](self);
}

/* 0x800F9A30 */
void UpdateSunLensFlare(SmallEntity *self)
{
    g_sunLensFlareStates[self->state](self);
}

extern UnitFunc g_icefieldAuroraStates[];

/* 0x800F3C5C */
void UpdateIcefieldAurora(Unit *self)
{
    g_icefieldAuroraStates[self->state](self);
}
