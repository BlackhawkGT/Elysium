#include "frame_counter.h"
#include "ps1_libgte.h"
#include "common_unit_work.h"
#include "effect_functions.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "random.h"
#include "game_globals.h"
#include "game_macros.h"
#include "angles.h"
#include "common_unit_views.h"
#include "packet_tags.h"
#include "gpu_primitives.h"
#include "libgte.h"
#include "struct_copies.h"
#include "model_part_transform_views.h"
#include "sky_effects.h"
#include "sine_cosine_table.h"
#include <INLINE_C.H>
#include "animation_playback.h"
#include "colors.h"
#include "gpu_textured_quads.h"
#include "screen_fade_tasks.h"
#include "sound_names.h"

/* 0x8010A628 */
void ShiningLaserBeam_Init(Unit *self, ShiningLaserWork *data)
{
    int i;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->age = 1;
    for (i = 0; i < 32; i++) {
        data->spikeRadii[i] = (NEXT_RANDOM2() & 0x3f) + 16;
        data->spikeAngles[i] = NEXT_RANDOM2() & 0x3f;
    }
    PlaySoundAtPlayer(SOUND_SHINING_LASER_START);
    DrawShiningLaserBeam(self, data);
    self->state++;
}

/* 0x8010A8B8 */
void DrawShiningLaserBeam(Unit *unit, ShiningLaserWork *data)
{
    ModelPartMatrixCopy identity;
    LongVector center;
    PaddedShortVector corners[4];
    uint32_t *light;
    uint32_t *packet;
    uint32_t *ot;
    int glowSize;
    int scaleShift;
    unsigned ray;
    uint32_t angle;
    int leftAngle;
    int rightAngle;
    int spikeLength;
    int shortLength;
    int longLength;
    int depth;
    glowSize = data->age * 2;
    light = g_nextEffectPacket;
    light[1] = 0xf0ffffff;
    light[3] = 0x22000000;
    light[2] = SHINING_LASER_WORK_DATA(data)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(data)->sprite.z | 0x20000;
    light[5] = glowSize << 16;
    light[0] = 0x4000;
    light += 6;
    light[1] = 0xf0ffffff;
    light[3] = 0x22000000;
    light[2] = SHINING_LASER_WORK_DATA(data)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(data)->sprite.z | 0x20000;
    light[5] = glowSize << 17;
    light[0] = 0x4000;
    light += 6;
    light[1] = 0xf078b858;
    light[3] = 0x22000000;
    light[2] = SHINING_LASER_WORK_DATA(data)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(data)->sprite.z | 0x20000;
    light[5] = glowSize * 0x30000;
    light[0] = 0x4000;
    light += 6;
    light[1] = 0xf00c1808;
    light[3] = 0x220c1808;
    light[2] = SHINING_LASER_WORK_DATA(data)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(data)->sprite.z | 0x10000;
    light[5] = glowSize * 4 | (glowSize * 4 + 1) << 16;
    light[0] = 0x4000;
    light += 6;
    g_nextEffectPacket = light;
    SetRotMatrix(&g_viewMatrix);
    SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&data->position);
    gte_rt();
    gte_stlvnl(&center);
    if (center.z > (int)(g_pointDrawDistance * 4))
        return;
    if (center.z < 48)
        return;
    identity.copy.v[0] = 4096;
    identity.copy.v[1] = 0;
    identity.copy.v[2] = 4096;
    identity.copy.v[3] = 0;
    identity.copy.v[4] = 4096;
    identity.copy.v[5] = 0;
    identity.copy.v[6] = 0;
    identity.copy.v[7] = 0;
    SetRotMatrix(&identity.matrix);
    SetTransMatrix(&identity.matrix);
    packet = g_nextPacket;
    light = packet;
    packet[1] = 0xe1000220;
    packet[2] = 0;
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    scaleShift = 12 - g_mapScaleShift;
    corners[2].x = center.x;
    corners[2].y = center.y;
    corners[0].z = corners[1].z = corners[2].z = center.z;
    for (ray = 0; ray < 4; ray++) {
        NEXT_RANDOM2();
        angle = g_randomSeed & ANGLE_MASK;
        leftAngle = angle - ANGLE_90 & ANGLE_MASK;
        rightAngle = angle + ANGLE_90 & ANGLE_MASK;
        NEXT_RANDOM2();
        glowSize = (g_randomSeed & 0x7f) + 96;
        longLength = 4;
        corners[0].x = (longLength * (rcossin_tbl + 1)[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
        corners[0].y = (longLength * rcossin_tbl[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
        corners[1].x = (glowSize * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
        corners[1].y = (glowSize * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
        gte_ldv3c(corners);
        GPU_PACKET_FIELD(packet, POLY_G4, r0) = GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0x3a0c1808;
        gte_rtpt_b();
        GPU_PACKET_FIELD(packet, POLY_G4, r2) = 0x303030;
        GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0;
        gte_stsxy3_g3(packet);
        corners[0].x = (longLength * (rcossin_tbl + 1)[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
        corners[0].y = (longLength * rcossin_tbl[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
        gte_ldv0(corners);
        gte_rtps();
        packet[0] = PACKET_TAG(packet + 9, 8);
        gte_stsxy(packet + 8);
        packet += 9;
    }
    depth = (center.z - ((glowSize > longLength ? glowSize : longLength) >> 1)) >> 2;
    if (depth < 0)
        depth = 1;
    ot = g_orderingTable + depth;
    ((POLY_G4 *)packet)[-1].tag = *ot | 0x8000000;
    *ot = PACKET_ADDRESS(light);
    if (unit->state == 1) {
        light = packet;
        packet[1] = 0xe1000220;
        packet[2] = 0;
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet += 3;
        corners[0].z = corners[1].z = corners[2].z = center.z;
        for (ray = 0; ray < 32; ray++, packet += 18) {
            angle = data->spikeAngles[ray] << 6;
            leftAngle = angle - 0x10 & ANGLE_MASK;
            rightAngle = angle + 0x10 & ANGLE_MASK;
            spikeLength = data->spikeRadii[ray] * (9 - data->age);
            shortLength = spikeLength - (spikeLength >> 2);
            longLength = spikeLength + (spikeLength >> 2);
            corners[2].x = (spikeLength * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[2].y = (spikeLength * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            corners[0].x = (spikeLength * (rcossin_tbl + 1)[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[0].y = (spikeLength * rcossin_tbl[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            corners[1].x = (shortLength * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[1].y = (shortLength * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            gte_ldv3c(corners);
            GPU_PACKET_FIELD(packet, POLY_G4, r0) = GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0x3a000000;
            gte_rtpt_b();
            GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0xc1808;
            GPU_PACKET_FIELD(packet, POLY_G4, r2) = 0x404040;
            gte_stsxy3_g3(packet);
            corners[0].x = (spikeLength * (rcossin_tbl + 1)[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[0].y = (spikeLength * rcossin_tbl[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            gte_ldv0(corners);
            gte_rtps();
            packet[0] = PACKET_TAG(packet + 9, 8);
            gte_stsxy(packet + 8);
            corners[0].x = (spikeLength * (rcossin_tbl + 1)[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[0].y = (spikeLength * rcossin_tbl[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            corners[1].x = (longLength * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[1].y = (longLength * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            gte_ldv3c(corners);
            GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(POLY_G4), POLY_G4, r0) =
                GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(POLY_G4), POLY_G4, r3) = 0x3a000000;
            gte_rtpt_b();
            GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(POLY_G4), POLY_G4, r1) = 0xc1808;
            GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(POLY_G4), POLY_G4, r2) = 0x404040;
            gte_stsxy3_g3(packet + 9);
            corners[0].x = (spikeLength * (rcossin_tbl + 1)[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[0].y = (spikeLength * rcossin_tbl[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            gte_ldv0(corners);
            gte_rtps();
            packet[9] = PACKET_TAG(packet + 18, 8);
            gte_stsxy(packet + 17);
        }
        depth = (center.z - ((shortLength > longLength ? shortLength : longLength) >> 1)) >> 2;
        if (depth < 0)
            depth = 1;
        ot = g_orderingTable + depth;
        ((POLY_G4 *)packet)[-1].tag = *ot | 0x8000000;
        *ot = PACKET_ADDRESS(light);
    }
    g_nextPacket = packet;
}

/* 0x8010B830 */
void DrawShiningLaserBeamGlow(const void *self, ShiningLaserWork *glow)
{
    uint32_t *light;
    int age;
    uint32_t red;
    uint32_t blue;
    uint32_t green;
    int sparkCount;
    int i;
    int distance;
    int angle;
    int size;
    int x;
    int z;
    LongVector sparkPos;

    light = g_nextEffectPacket;
    age = glow->age;
    red = (age * 88) >> 2;
    green = (age * 184) >> 2;
    blue = (age * 120) >> 2;
    light[1] = red | 0xf0000000 | (green << 8) | (blue << 16);
    light[3] = 0x22000000;
    light[2] = SHINING_LASER_WORK_DATA(glow)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(glow)->sprite.z | 0x20000;
    light[5] = 0x400000;
    light[0] = 0x4000;
    light += 6;
    red >>= 2;
    green >>= 2;
    blue >>= 2;
    sparkCount = glow->ringCount * 2;
    if (sparkCount > 32) {
        sparkCount = 32;
    }
    for (i = 0; i < sparkCount; i++) {
        distance = glow->spikeRadii[i] >> 3;
        angle = glow->spikeAngles[i];
        sparkPos = RotateVectorYXZ(&glow->rotation, distance * g_cosTable64[angle] >> 8,
                                   distance * g_sinTable64[angle] >> 8, (i * -256 - ((4 - glow->age) << 7)) << 4);
        light[1] = red | 0xf0000000 | (green << 8) | (blue << 16);
        light[3] = 0x22000000;
        x = glow->position.x + (sparkPos.x >> 16);
        light[2] = (x & 0xffff) | ((glow->position.y + (sparkPos.y >> 16)) << 16);
        z = glow->position.z + (sparkPos.z >> 16);
        light[4] = (z & 0xffff) | 0x30000;
        light[5] = ((NEXT_RANDOM2() & 0x1f) + 4) << 16;
        light[0] = 0x4000;
        light += 6;
    }
    red = (red * 2) / 3;
    green = (green * 2) / 3;
    blue = (blue * 2) / 3;
    light[1] = red | 0xf0000000 | (green << 8) | (blue << 16);
    light[3] = red | 0x22000000 | (green << 8) | (blue << 16);
    light[2] = SHINING_LASER_WORK_DATA(glow)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(glow)->sprite.z | 0x10000;
    size = (5 - glow->age) << 6;
    light[5] = size | ((size - 1) << 16);
    light[0] = 0x4000;
    light += 6;
    g_nextEffectPacket = light;
}

/* 0x8010B110 */
void DrawShiningLaserBeamGeometry(void *self, ShiningLaserWork *data)
{
    ModelPartMatrixCopy rotation;
    MATRIX transform;
    VECTOR translated;
    PaddedShortVector a;
    PaddedShortVector b;
    ScreenPoint sxy0;
    ScreenPoint sxy1;
    int otz;
    int opz;
    uint32_t *ot;
    POLY_GT4 *packet;
    int ring;
    int side;
    int n;
    short phase;
    int radius;
    uint16_t textureV;
    uint16_t textureVEnd;
    short angleIndex;

    BeginFILaserBeam(&data->position, &data->rotation, data->level, data->ringCount); /* frame interpolation */
    rotation.copy.v[0] = 4096;
    rotation.copy.v[1] = 0;
    rotation.copy.v[2] = 4096;
    rotation.copy.v[3] = 0;
    rotation.copy.v[4] = 4096;
    rotation.copy.v[5] = 0;
    rotation.copy.v[6] = 0;
    rotation.copy.v[7] = 0;
    RotMatrixZYX_gte((SVECTOR *)&data->rotation, &rotation.matrix);
    MulMatrix0(&g_viewMatrix, &rotation.matrix, &transform);
    ApplyMatrix(&g_viewMatrix, (SVECTOR *)&data->position, &translated);
    transform.translation[0] = g_viewMatrix.translation[0] + translated.x;
    transform.translation[1] = g_viewMatrix.translation[1] + translated.y;
    transform.translation[2] = g_viewMatrix.translation[2] + translated.z;
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    packet = (POLY_GT4 *)g_nextPacket;
    radius = (data->level + 4) * 4;
    phase = g_frameCounter & 7;
    a.z = 0;
    for (ring = 0; ring < data->ringCount; ring++) {
        b.z = -(ring + 1) * 256;
        b.x = (uint32_t)(g_cosTable64[phase + 56] * radius) >> 12;
        b.y = (uint32_t)(g_sinTable64[phase + 56] * radius) >> 12;
        *(uint32_t *)&a = ring ? *(uint32_t *)&b : 0;
        gte_ldv0(&a);
        gte_rtps();
        if ((textureV = ((ring << 5) - (g_frameCounter & 0xf) * 8) & 0x7f) >= 0x60) {
            textureV -= 0x60;
        }
        gte_stsxy(&sxy0);
        gte_ldv0(&b);
        gte_rtps();
        textureVEnd = textureV + 0x1f;
        gte_stsxy(&sxy1);
        for (side = 0; side < 64; side += 8) {
            b.x = (uint32_t)(g_cosTable64[phase + side] * radius) >> 12;
            b.y = (uint32_t)(g_sinTable64[phase + side] * radius) >> 12;
            *(uint32_t *)&a = ring ? *(uint32_t *)&b : 0;
            gte_ldv0(&a);
            CopyScreenPoint(&PRIM_XY(packet, 0), &sxy0); /* frame interpolation */
            gte_rtps_b();
            PRIM_RGBC(packet) = PRIM_VERTEX_COLOR(packet, 1) = 0x3e808080;
            PRIM_UV(packet) = (uint32_t)textureV << 8 | 0x7d5100e0;
            PRIM_VERTEX_UV(packet, 1) = (uint32_t)textureVEnd << 8 | 0x2e00e0;
            gte_stsxy(&sxy0);
            gte_ldv0(&b);
            CopyScreenPoint(&PRIM_XY(packet, 1), &sxy1); /* frame interpolation */
            gte_rtps_b();
            PRIM_VERTEX_COLOR(packet, 2) = PRIM_VERTEX_COLOR(packet, 3) = COLOR_NEUTRAL;
            PRIM_VERTEX_UV(packet, 2) = (uint32_t)textureV << 8 | 0xef;
            PRIM_VERTEX_UV(packet, 3) = (uint32_t)textureVEnd << 8 | 0xef;
            gte_stsxy(&sxy1);
            gte_nclip();
            CopyScreenPoint(&PRIM_XY(packet, 2), &sxy0); /* frame interpolation */
            CopyScreenPoint(&PRIM_XY(packet, 3), &sxy1); /* frame interpolation */
            gte_stopz(&opz);
            gte_avsz4();
            if (opz >= 0) {
                gte_stszotz(&otz);
                otz -= 32;
                if (otz < 0) {
                    otz = 0;
                }
                ot = g_orderingTable + otz;
                packet->tag = *ot | 0x0c000000;
                *ot = PACKET_ADDRESS(packet);
                packet++;
            }
        }
        a.z = b.z;
    }
    for (ring = g_frameCounter & 3; ring < data->ringCount; ring += 4) {
        a.x = (uint32_t)(g_cosTable64[phase + 56] * radius) >> 12;
        a.y = (uint32_t)(g_sinTable64[phase + 56] * radius) >> 12;
        a.z = -(ring + 1) * 256;
        gte_ldv0(&a);
        gte_rtps();
        gte_stsxy(&sxy0);
        b.x = (uint32_t)(g_cosTable64[(phase + 60) & 0x3f] * (radius + 64)) >> 12;
        b.y = (uint32_t)(g_sinTable64[(phase + 60) & 0x3f] * (radius + 64)) >> 12;
        b.z = -(ring * 256) - 384;
        gte_ldv0(&b);
        gte_rtps();
        gte_stsxy(&sxy1);
        for (n = 0; n < 64; n += 8) {
            a.x = (uint32_t)(g_cosTable64[phase + n] * radius) >> 12;
            a.y = (uint32_t)(g_sinTable64[phase + n] * radius) >> 12;
            gte_ldv0(&a);
            CopyScreenPoint(&PRIM_XY(packet, 0), &sxy0); /* frame interpolation */
            gte_rtps_b();
            PRIM_RGBC(packet) = PRIM_VERTEX_COLOR(packet, 2) = 0x3e404040;
            PRIM_UV(packet) = 0x7d526000;
            PRIM_VERTEX_UV(packet, 1) = 0x2e7f00;
            gte_stsxy(&sxy0);
            angleIndex = (phase + n + 4) & 0x3f;
            b.x = (uint32_t)(g_cosTable64[angleIndex] * (radius + 64)) >> 12;
            b.y = (uint32_t)(g_sinTable64[angleIndex] * (radius + 64)) >> 12;
            gte_ldv0(&b);
            CopyScreenPoint(&PRIM_XY(packet, 1), &sxy1); /* frame interpolation */
            gte_rtps_b();
            PRIM_VERTEX_COLOR(packet, 1) = PRIM_VERTEX_COLOR(packet, 3) = 0x404040;
            PRIM_VERTEX_UV(packet, 2) = 0x601f;
            PRIM_VERTEX_UV(packet, 3) = 0x7f1f;
            gte_stsxy(&sxy1);
            gte_avsz4();
            CopyScreenPoint(&PRIM_XY(packet, 2), &sxy0); /* frame interpolation */
            CopyScreenPoint(&PRIM_XY(packet, 3), &sxy1); /* frame interpolation */
            gte_stszotz(&otz);
            ot = g_orderingTable + otz;
            packet->tag = *ot | 0x0c000000;
            *ot = PACKET_ADDRESS(packet);
            packet++;
        }
    }
    g_nextPacket = (uint32_t *)packet;
    EndFILaserBeam(); /* frame interpolation */
}
