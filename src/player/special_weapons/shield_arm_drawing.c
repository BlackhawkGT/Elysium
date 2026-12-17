#include "frame_counter.h"
#include "ps1_libgte.h"
#include "angles.h"
#include "game_globals.h"
#include "game_macros.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "shield_arm_drawing.h"
#include "sky_effects.h"
#include <INLINE_C.H>
#include "entity.h"
#include "game_functions.h"
#include "effect_ellipse.h"
#include "gpu_primitives.h"
#include "shield_arm_burst_functions.h"

#define g_sinCosPairs ((int16_t(*)[2])rcossin_tbl)

/* One 8-bit channel of two packed colors, mixed by mix (0-63 toward b) and scaled by wave (0-8). */
#define BLEND_CHANNEL(a, b, mix, wave) (((((a) & 255) * (64 - (mix)) + ((b) & 255) * (mix)) * (wave)) >> 10)

typedef union ShieldVertex {
    SVECTOR point;
    struct {
        uint32_t xy; /* x and y as one word, as GPU packets take them */
        uint32_t zPad;
    } packed;
} ShieldVertex;

/* 0x8010A1DC */
void DrawShieldArmShield(Model *self, ShieldArmShieldWork *state)
{
    ModelPartMatrixCopy matrix; /* Set to identity a word at a time. */
    EntityMatrix combined;
    int translated[4];
    ShieldVertex center, first, second;
    uint32_t *packet = g_nextPacket;
    uint32_t *bucket;
    uint32_t screen[2], firstColor, secondColor, paletteColor, nextPaletteColor;
    int ring, longitude, nextLongitude, count, radius, firstRadius, secondRadius, mix, wave, wavePhase, depth, facing,
        shift;
    int16_t angle, tilt;
    int sample, phase;
    matrix.copy.v[0] = 4096;
    matrix.copy.v[1] = 0;
    matrix.copy.v[2] = 4096;
    matrix.copy.v[3] = 0;
    matrix.copy.v[4] = 4096;
    matrix.copy.v[5] = 0;
    matrix.copy.v[6] = 0;
    matrix.copy.v[7] = 0;
    /* center first holds the rotation angles, a spin around Y. */
    center.packed.xy = (uint32_t)g_frameCounter << 18;
    center.packed.zPad = 0;
    RotMatrixZYX_gte(&center.point, &matrix.matrix);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldclmv(&matrix.matrix);
    gte_rtir();
    gte_stclmv(&combined);
    gte_ldclmv(&matrix.matrix.rotation[0][1]);
    gte_rtir();
    gte_stclmv(&combined.rotation[0][1]);
    gte_ldclmv(&matrix.matrix.rotation[0][2]);
    gte_rtir();
    gte_stclmv(&combined.rotation[0][2]);
    *(PartPosition *)&center = g_player.partPositions[0];
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldv0(&center);
    gte_rtv0();
    gte_stlvnl(translated);
    combined.translation[0] = g_viewMatrix.translation[0] + translated[0];
    combined.translation[1] = g_viewMatrix.translation[1] + translated[1];
    combined.translation[2] = g_viewMatrix.translation[2] + translated[2];
    gte_SetRotMatrix(&combined);
    gte_SetTransMatrix(&combined);
    shift = 12 - g_mapScaleShift;
    radius = (4 - state->fields.shrinkTimer) * 32;
    BeginFIShield(self, center.point.x, center.point.y, center.point.z, radius, state->fields.frame); /* frame interpolation */
    for (ring = 0; ring < 8; ring++) {
        angle = ((ring - 4) * 4) & 63;
        tilt = ((ring - 3) * 4) & 63;
        first.point.y = radius * g_sinTable64[angle] >> shift;
        second.point.y = radius * g_sinTable64[tilt] >> shift;
        firstRadius = radius * g_cosTable64[angle] >> 12;
        secondRadius = radius * g_cosTable64[tilt] >> 12;
        longitude = 0;
        first.point.x = firstRadius * g_cosTable64[0] >> shift;
        first.point.z = firstRadius * g_sinTable64[0] >> shift;
        gte_ldv0(&first);
        gte_rtps();
        paletteColor = g_shieldArmShieldColors[(state->fields.frame >> 2) & 7];
        gte_stsxy(&screen[0]);
        second.point.x = secondRadius * g_cosTable64[0] >> shift;
        second.point.z = secondRadius * g_sinTable64[0] >> shift;
        gte_ldv0(&second);
        gte_rtps();
        nextPaletteColor = g_shieldArmShieldColors[((state->fields.frame >> 2) + 1) & 7];
        gte_stsxy(&screen[1]);
        mix = (state->fields.frame * 16) & 63;
        /* A brightness wave runs through the rings, 8 at its peak and 0 in its trough. */
        wavePhase = g_frameCounter >> 1;
        wave = ((ring + wavePhase) & 15) - 8;
        if (wave < 0)
            wave = 8 - ((ring + wavePhase) & 15);
        firstColor = BLEND_CHANNEL(paletteColor, nextPaletteColor, mix, wave) | 0x3A000000 |
                     (BLEND_CHANNEL(paletteColor >> 8, nextPaletteColor >> 8, mix, wave) << 8) |
                     (BLEND_CHANNEL(paletteColor >> 16, nextPaletteColor >> 16, mix, wave) << 16);
        wave = ((ring + 1 + wavePhase) & 15) - 8;
        if (wave < 0)
            wave = 8 - ((ring + 1 + wavePhase) & 15);
        secondColor = BLEND_CHANNEL(paletteColor, nextPaletteColor, mix, wave) |
                      (BLEND_CHANNEL(paletteColor >> 8, nextPaletteColor >> 8, mix, wave) << 8) |
                      (BLEND_CHANNEL(paletteColor >> 16, nextPaletteColor >> 16, mix, wave) << 16);
        for (count = 0; count < 16; count++) {
            CopyScreenPoint(&packet[5], &screen[0]); /* frame interpolation */
            nextLongitude = (longitude + 4) & 63;
            first.point.x = firstRadius * g_cosTable64[nextLongitude] >> shift;
            first.point.z = firstRadius * g_sinTable64[nextLongitude] >> shift;
            longitude = nextLongitude;
            gte_ldv0(&first);
            gte_rtps();
            packet[8] = firstColor;
            packet[4] = firstColor;
            CopyScreenPoint(&packet[7], &screen[1]); /* frame interpolation */
            gte_stsxy(&screen[0]);
            second.point.x = secondRadius * g_cosTable64[nextLongitude] >> shift;
            second.point.z = secondRadius * g_sinTable64[nextLongitude] >> shift;
            gte_ldv0(&second);
            gte_rtps();
            packet[10] = secondColor;
            packet[6] = secondColor;
            CopyScreenPoint(&packet[9], &screen[0]); /* frame interpolation */
            gte_stsxy(&screen[1]);
            gte_nclip();
            CopyScreenPoint(&packet[11], &screen[1]); /* frame interpolation */
            gte_stopz(&facing);
            if (facing > 0) {
                gte_avsz4();
                packet[1] = GPU_DRAW_MODE(0x20, 1, 0);
                packet[2] = 0;
                packet[0] = PACKET_TAG(packet + 3, 2);
                gte_stszotz(&depth);
                if (depth < 1)
                    depth = 1;
                bucket = g_orderingTable + depth;
                packet[3] = *bucket | 0x8000000;
                *bucket = PACKET_LINK(packet);
                packet += 12;
            }
        }
    }
    g_nextPacket = packet;
    EndFIShield(); /* frame interpolation */
    packet = g_nextEffectPacket;
    packet[1] = 0xF0202020;
    packet[2] = center.packed.xy;
    packet[3] = 0x22000000;
    packet[4] = (uint16_t)center.point.z | 0x10000;
    packet[5] = (radius - 4) | (((radius * 5) >> 2) << 16);
    packet[0] = ((g_frameCounter & 63) << 16) | 0x4000;
    packet += 6;
    firstRadius = (g_player.specialWeaponActive & 15) + 1;
    for (count = 0; count < 48; count++) {
        sample = (int16_t)state->fields.angles[count];
        angle = ((sample >> 6) + sample) & 63;
        radius = g_sinCosPairs[(sample >> 1) & ANGLE_MASK][0];
        phase = firstRadius < 5 ? 0 : (sample >> 5) & 63;
        first.point.x = ((g_cosTable64[angle] * 120 >> 12) * radius >> 12) + center.point.x;
        first.point.z = ((g_sinTable64[angle] * 120 >> 12) * radius >> 12) + center.point.z;
        first.point.y = (g_sinCosPairs[(sample >> 1) & ANGLE_MASK][1] * 120 >> 12) + center.point.y;
        state->fields.angles[count] = (sample + 64) & ANGLE_MASK;
        packet[1] = 0xF0604020;
        packet[2] = first.packed.xy;
        packet[3] = 0x22000000;
        packet[4] = (uint16_t)first.point.z | 0x40000;
        packet[5] = firstRadius << 16;
        packet[0] = (phase << 16) | 0x4000;
        packet += 6;
    }
    g_nextEffectPacket = packet;
}

/* 0x8010AF80 */
void DrawShieldArmBurst(Model *self, ShieldArmBurstWork *data)
{
    short position[3];
    EllipsePoint screen;
    short depth;
    int scale;
    short sortDepth;
    int angle;
    int outerRadius;
    int innerRadius;
    EllipsePoint outerPoint;
    EllipsePoint innerPoint;
    uint8_t unused[8]; /* Dead code - this stack space is never used. */
    uint32_t color;
    POLY_FT4 *packet;
    uint32_t *depthList;
    int j;
    int u;
    uint32_t clut;
    uint32_t tpage;

    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.y.parts.units;
    position[2] = self->position.components.z.parts.units;
    if (TransformPlayerRenderVector(position, &screen.x) < 0) {
        return;
    }
    scale = ProjectRenderVector(position, data->size, &depth);
    if (scale == 0) {
        return;
    }
    sortDepth = depth - scale;
    if (sortDepth < 1) {
        sortDepth = 1;
    }
    angle = g_frameCounter & 3;
    outerRadius = scale * 17 >> 4;
    innerRadius = scale * 4 >> 4;
    outerPoint.x = (outerRadius * g_cosTable64[angle + 60] >> 12) + screen.x;
    outerPoint.y = (outerRadius * g_sinTable64[angle + 60] >> 12) + screen.y;
    innerPoint.x = (innerRadius * g_cosTable64[angle + 60] >> 12) + screen.x;
    innerPoint.y = (innerRadius * g_sinTable64[angle + 60] >> 12) + screen.y;
    if (data->remainingSteps >= 16) {
        color = 0x404040;
    } else {
        color = data->remainingSteps << 2;
        color |= (data->remainingSteps << 18) | (data->remainingSteps << 10);
    }
    packet = (POLY_FT4 *)g_nextPacket;
    j = 0;
    do {
        PRIM_RGBC(packet) = color | 0x2e000000;
        PRIM_XY(packet, 0) = *(uint32_t *)&outerPoint;
        PRIM_XY(packet, 1) = *(uint32_t *)&innerPoint;
        PRIM_UV(packet) = 0x7c903fe0;
        *(uint32_t *)&packet->u1 = 0x2f20e0;
        outerPoint.x = (outerRadius * g_cosTable64[angle] >> 12) + screen.x;
        outerPoint.y = (outerRadius * g_sinTable64[angle] >> 12) + screen.y;
        innerPoint.x = (innerRadius * g_cosTable64[angle] >> 12) + screen.x;
        innerPoint.y = (innerRadius * g_sinTable64[angle] >> 12) + screen.y;
        PRIM_XY(packet, 2) = *(uint32_t *)&outerPoint;
        PRIM_XY(packet, 3) = *(uint32_t *)&innerPoint;
        HookCornersMadeFrom(packet, 15, &screen); /* frame interpolation */
        *(uint32_t *)&packet->u2 = 0x3fff;
        *(uint32_t *)&packet->u3 = 0x20ff;
        depthList = &g_orderingTable[sortDepth];
        angle += 4;
        packet->tag = *depthList | 0x9000000;
        *depthList = PACKET_ADDRESS(packet);
        packet++;
    } while (++j < 16);
    g_nextPacket = (uint32_t *)packet;
    color <<= 1;
    packet = (POLY_FT4 *)g_nextEffectPacket;
    for (j = 0; j < 32; j += 2) {
        u = j * 0x100 + 0x200;
        ((ShieldArmBurstEffectPacket *)packet)->light.color = color | 0xf8000000;
        ((ShieldArmBurstEffectPacket *)packet)->light.outerColor = color | 0x22000000;
        *(uint32_t *)&((ShieldArmBurstEffectPacket *)packet)->light.x =
            (uint16_t)self->position.components.x.parts.units | (self->position.components.y.parts.units << 16);
        *(uint32_t *)&((ShieldArmBurstEffectPacket *)packet)->light.z =
            (uint16_t)self->position.components.z.parts.units | 0x20000;
        *(uint32_t *)&((ShieldArmBurstEffectPacket *)packet)->light.innerSize = (uint32_t)data->size << 16 | data->size;
        ((ShieldArmBurstEffectPacket *)packet)->light.arcShape = j | u | ((g_frameCounter & 0x3f) << 16) | 0x2000000;
        clut = 0x7c900000;
        tpage = 0x2f0000;
        if (j < 16) {
            ((ShieldArmBurstEffectPacket *)packet)->uv0Clut =
                (((j & 3) * 8 + 0x20) << 8) | (((j & 0xfc) * 8 + 0x60) | clut);
            ((ShieldArmBurstEffectPacket *)packet)->uv1Tpage =
                (((j & 3) * 8 + 0x2f) << 8) | (((j & 0xfc) * 8 + 0x7f) | tpage);
        } else {
            ((ShieldArmBurstEffectPacket *)packet)->uv0Clut =
                (((j & 3) * 8 + 0x2f) << 8) | ((((0x1e - j) & 0xfc) * 8 + 0x60) | clut);
            ((ShieldArmBurstEffectPacket *)packet)->uv1Tpage =
                (((j & 3) * 8 + 0x20) << 8) | ((((0x1e - j) & 0xfc) * 8 + 0x7f) | tpage);
        }
        packet = (POLY_FT4 *)((ShieldArmBurstEffectPacket *)packet + 1);
    }
    g_nextEffectPacket = (uint32_t *)packet;
}
