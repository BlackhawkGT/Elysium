#include "ps1_libgte.h"

#include "ps1_libc.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgte.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "sky_effects.h"
#include "angles.h"
#include <INLINE_C.H>
#include "entity.h"
#include "rainbow_draw.h"
#include "struct_copies.h"
#include "energy_blast_glow.h"
#include "blade_arm_wall_flash.h"
#include "electric_arc.h"
#include "machine_gun_unit_effects.h"

/* 0x8010AD0C */
void DrawEnergyBlastGlow(Unit *self, EnergyBlastGlowData *data)
{
    ModelPartMatrixCopy rotation;
    EntityMatrix transform;
    LongVector viewPosition;
    PaddedShortVector vectors[4];
    EnergyBlastScreenPoints screen;
    int facing;
    int otz;
    unsigned side;
    uint32_t *packet;
    uint32_t *layer;
    unsigned angle;
    unsigned count;

    vectors[0].x = (uint32_t)data->owner->position.components.x.parts.units << g_mapScaleShift;
    vectors[0].y = (uint32_t)data->owner->position.components.y.parts.units << g_mapScaleShift;
    vectors[0].z = (uint32_t)data->owner->position.components.z.parts.units << g_mapScaleShift;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&vectors[0]);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > g_pointDrawDistance * 4 || viewPosition.z < 48) {
        return;
    }
    gte_rtps_b();
    gte_stsxy(&screen.edges[0]);
    if (!IN_WIDE_RANGE(screen.edges[0].components.x, 352, 1024) || /* widescreen */
        (uint16_t)(screen.edges[0].components.y + 136) > 1024) {
        return;
    }
    rotation.copy.v[0] = 4096;
    rotation.copy.v[1] = 0;
    rotation.copy.v[2] = 4096;
    rotation.copy.v[3] = 0;
    rotation.copy.v[4] = 4096;
    rotation.copy.v[5] = 0;
    rotation.copy.v[6] = 0;
    rotation.copy.v[7] = 0;
    RotMatrixZYX_gte((SVECTOR *)&data->owner->rotation, &rotation.matrix);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldclmv(&rotation.matrix.rotation[0][0]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][0]);
    gte_ldclmv(&rotation.matrix.rotation[0][1]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][1]);
    gte_ldclmv(&rotation.matrix.rotation[0][2]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][2]);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldv0(&vectors[0]);
    gte_rtv0();
    gte_stlvnl(&viewPosition);
    transform.translation[0] = g_viewMatrix.translation[0] + viewPosition.x;
    transform.translation[1] = g_viewMatrix.translation[1] + viewPosition.y;
    transform.translation[2] = g_viewMatrix.translation[2] + viewPosition.z;
    gte_SetRotMatrix(&transform);
    gte_SetTransMatrix(&transform);
    angle = 0;
    packet = g_nextPacket;
    vectors[0].z = self->position.z - 96;
    vectors[1].z = self->position.z + 96;
    vectors[0].x = (g_cosTable64[0] >> 9) + self->position.x;
    vectors[0].y = (g_sinTable64[0] >> 9) + self->position.y;
    gte_ldv0(&vectors[0]);
    gte_rtps();
    vectors[1].x = (g_cosTable64[0] >> 9) + self->position.x;
    vectors[1].y = (g_sinTable64[0] >> 9) + self->position.y;
    gte_stsxy(&screen.edges[0]);
    gte_ldv0(&vectors[1]);
    gte_rtps();
    gte_stsxy(&screen.edges[1]);
    count = 0;
    do {
        angle = (angle + 16) & 0x3f;
        vectors[0].x = (g_cosTable64[angle] >> 9) + self->position.x;
        vectors[0].y = (g_sinTable64[angle] >> 9) + self->position.y;
        gte_ldv0(&vectors[0]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x0), &screen.edges[0], sizeof(screen.edges[0])); /* frame interpolation */
        gte_rtps_b();
        GPU_PACKET_FIELD(packet, POLY_G4, r2) = 0x38ffffff;
        GPU_PACKET_FIELD(packet, POLY_G4, r0) = 0x38ffffff;
        gte_stsxy(&screen.edges[0]);
        gte_nclip();
        vectors[1].x = (g_cosTable64[angle] >> 9) + self->position.x;
        vectors[1].y = (g_sinTable64[angle] >> 9) + self->position.y;
        gte_stopz(&facing);
        gte_ldv0(&vectors[1]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x1), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
        gte_rtps_b();
        GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0x90ff;
        GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0x90ff;
        gte_stsxy(&screen.edges[1]);
        if (facing >= 0) {
            gte_avsz4();
            CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x2), &screen.edges[0], sizeof(screen.edges[0])); /* frame interpolation */
            CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x3), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
            gte_stotz(&otz);
            if (otz < 1) {
                otz = 1;
            }
            layer = &g_orderingTable[otz];
            packet[0] = *layer | 0x8000000;
            *layer = PACKET_ADDRESS(packet);
            packet += GPU_PACKET_WORDS(POLY_G4);
        }
        count++;
    } while (count < 4);
    gte_ldv0(&self->position);
    gte_rtps();
    vectors[0].z = self->position.z - 192;
    vectors[1].z = self->position.z + 192;
    gte_stsxy(&screen.edges[0]);
    count = 0;
    do {
        vectors[0].x = (g_cosTable64[angle] >> 8) + self->position.x;
        vectors[0].y = (g_sinTable64[angle] >> 8) + self->position.y;
        gte_ldv0(&vectors[0]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G3, x0), &screen.edges[0], sizeof(screen.edges[0])); /* frame interpolation */
        gte_rtps_b();
        vectors[1].x = vectors[0].x;
        vectors[1].y = vectors[0].y;
        gte_stsxy(&screen.edges[1]);
        gte_ldv0(&vectors[1]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G3, x1), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
        gte_rtps_b();
        GPU_PACKET_FIELD(packet + 2, POLY_G3, r0) = 0x320090ff;
        GPU_PACKET_FIELD(packet + 2, POLY_G3, r2) = 0;
        GPU_PACKET_FIELD(packet + 2, POLY_G3, r1) = 0;
        gte_stsxy(&screen.edges[1]);
        gte_avsz4();
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G3, x2), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
        gte_stotz(&otz);
        packet[1] = 0xe1000220;
        packet[0] = PACKET_TAG(packet + 2, 1);
        if (otz < 1) {
            otz = 1;
        }
        layer = &g_orderingTable[otz];
        packet[2] = *layer | 0x6000000;
        *layer = PACKET_ADDRESS(packet);
        packet += 2 + GPU_PACKET_WORDS(POLY_G3);
        angle = (angle + 16) & 0x3f;
        count++;
    } while (count < 4);
    vectors[2].x = self->position.x;
    vectors[2].y = self->position.y;
    vectors[2].z = self->position.z - 320;
    gte_ldv0(&vectors[2]);
    gte_rtps();
    gte_stsxy(&screen.caps[0]);
    vectors[2].z = self->position.z + 320;
    gte_ldv0(&vectors[2]);
    gte_rtps();
    gte_stsxy(&screen.caps[1]);
    count = 0;
    do {
        side = (count >> 1) & 1;
        vectors[side].x = (g_cosTable64[angle] >> 8) + self->position.x;
        vectors[side].y = (g_sinTable64[angle] >> 8) + self->position.y;
        gte_ldv0(&vectors[side]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x1), &screen.edges[0], sizeof(screen.edges[0])); /* frame interpolation */
        gte_rtps_b();
        vectors[side].x = (g_cosTable64[(angle + 32) & 0x3f] >> 8) + self->position.x;
        vectors[side].y = (g_sinTable64[(angle + 32) & 0x3f] >> 8) + self->position.y;
        gte_stsxy(&screen.edges[1]);
        gte_ldv0(&vectors[side]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x0), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
        gte_rtps_b();
        packet[1] = 0xe1000220;
        packet[0] = PACKET_TAG(packet + 2, 1);
        gte_stsxy(&screen.edges[1]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x2), &screen.caps[side], sizeof(screen.caps[side])); /* frame interpolation */
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x3), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
        gte_avsz4();
        GPU_PACKET_FIELD(packet + 2, POLY_G4, r0) = 0x3a000000;
        GPU_PACKET_FIELD(packet + 2, POLY_G4, r1) = 0x90ff;
        GPU_PACKET_FIELD(packet + 2, POLY_G4, r3) = 0;
        GPU_PACKET_FIELD(packet + 2, POLY_G4, r2) = 0;
        gte_stotz(&otz);
        if (otz < 1) {
            otz = 1;
        }
        layer = &g_orderingTable[otz];
        packet[2] = *layer | 0x8000000;
        *layer = PACKET_ADDRESS(packet);
        packet += 2 + GPU_PACKET_WORDS(POLY_G4);
        angle = (angle + 16) & 0x3f;
        count++;
    } while (count < 4);
    vectors[0].x = (g_cosTable64[0] >> 9) + self->position.x;
    vectors[0].y = (g_sinTable64[0] >> 9) + self->position.y;
    vectors[1].x = (g_cosTable64[ANGLE_90 / 64] >> 9) + self->position.x;
    vectors[1].y = (g_sinTable64[ANGLE_90 / 64] >> 9) + self->position.y;
    vectors[2].x = (g_cosTable64[ANGLE_270 / 64] >> 9) + self->position.x;
    vectors[2].y = (g_sinTable64[ANGLE_270 / 64] >> 9) + self->position.y;
    vectors[0].z = vectors[1].z = vectors[2].z = self->position.z + 96;
    gte_ldv3c(vectors);
    gte_rtpt();
    packet[1] = 0xe1000220;
    packet[0] = PACKET_TAG(packet + 2, 1);
    gte_stsxy3c(&screen);
    CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x0), &screen.edges[0], sizeof(screen.edges[0])); /* frame interpolation */
    CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x1), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
    CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x2), &screen.caps[0], sizeof(screen.caps[0])); /* frame interpolation */
    vectors[2].x = (g_cosTable64[ANGLE_180 / 64] >> 9) + self->position.x;
    vectors[2].y = (g_sinTable64[ANGLE_180 / 64] >> 9) + self->position.y;
    gte_ldv0(&vectors[2]);
    gte_rtps();
    GPU_PACKET_FIELD(packet + 2, POLY_G4, r1) = 0x380090ff;
    GPU_PACKET_FIELD(packet + 2, POLY_G4, r0) = 0x380090ff;
    GPU_PACKET_FIELD(packet + 2, POLY_G4, r3) = 0x90ff;
    GPU_PACKET_FIELD(packet + 2, POLY_G4, r2) = 0x90ff;
    gte_stsxy(&screen.caps[0]);
    gte_avsz4();
    CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x3), &screen.caps[0], sizeof(screen.caps[0])); /* frame interpolation */
    gte_stotz(&otz);
    if (otz < 1) {
        otz = 1;
    }
    layer = &g_orderingTable[otz];
    packet[2] = *layer | 0x8000000;
    *layer = PACKET_ADDRESS(packet);
    packet += 2 + GPU_PACKET_WORDS(POLY_G4);
    g_nextPacket = packet;
}

/* 0x8010B9C0 */
void DrawMachineGunArmHitBurst(Unit *self, uint8_t *data)
{
    uint8_t unused[8]; /* Dead code - this stack space is never used. */
    ScreenPoint center;
    ScreenPoint point;
    short projectedDepth;
    short depth;
    int size;
    uint32_t *firstPacket;
    uint32_t *packet;
    uint32_t *orderingTable;
    uint32_t color1;
    uint32_t color2;
    int i;
    uint32_t angle;
    int radius;
    int outerRadius;
    int middleRadius;
    int cosine;
    int sine;
    if (TransformPlayerRenderVector(&self->position.x, &center.x) >= 0) {
        size = ProjectRenderVector(&self->position.x, (8 - (signed char)self->spawn.settings.spawnSetting) << 7,
                                   &projectedDepth);
        if (size != 0) {
            depth = projectedDepth - (size >> 4);
            if (depth <= 0) {
                depth = 1;
            }
            packet = g_nextPacket;
            firstPacket = packet;
            packet[1] = 0xe1000220;
            packet[0] = PACKET_TAG(packet + 2, 1);
            packet += 2;
            i = (signed char)self->spawn.settings.spawnSetting * 16;
            color1 = i * 12 >> 6 | (i * 24 >> 6 & 0xff) << 8 | (i * 8 >> 6 & 0xff) << 16;
            color2 = i * 64 >> 6 | (i * 96 >> 6 & 0xff) << 8 | (i * 32 >> 6 & 0xff) << 16;
            for (i = 0; i < 8; i++) {
                packet[1] = packet[7] = packet[10] = packet[16] = 0x3a000000;
                packet[3] = packet[12] = color1;
                packet[5] = packet[14] = color2;
                angle = data[i] << 6;
                cosine = *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1);
                sine = rcossin_tbl[(angle & ANGLE_MASK) * 2];
                radius = size * data[i + 8] * 3;
                outerRadius = radius >> 8;
                middleRadius = radius >> 9;
                radius >>= 10;
                point.x = (outerRadius * cosine >> 12) + center.x;
                point.y = (outerRadius * sine >> 12) + center.y;
                packet[4] = *(uint32_t *)&point;
                point.x = (middleRadius * cosine >> 12) + center.x;
                point.y = (middleRadius * sine >> 12) + center.y;
                packet[6] = packet[15] = *(uint32_t *)&point;
                point.x = (radius * cosine >> 12) + center.x;
                point.y = (radius * sine >> 12) + center.y;
                packet[13] = *(uint32_t *)&point;
                angle -= 32;
                cosine = *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1);
                sine = rcossin_tbl[(angle & ANGLE_MASK) * 2];
                point.x = (middleRadius * cosine >> 12) + center.x;
                point.y = (middleRadius * sine >> 12) + center.y;
                packet[2] = packet[11] = *(uint32_t *)&point;
                angle += 64;
                cosine = *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1);
                sine = rcossin_tbl[(angle & ANGLE_MASK) * 2];
                point.x = (middleRadius * cosine >> 12) + center.x;
                point.y = (middleRadius * sine >> 12) + center.y;
                packet[8] = packet[17] = *(uint32_t *)&point;
                HookCornersMadeFrom(packet, 15, &center); /* frame interpolation */
                HookCornersMadeFrom(packet + 9, 15, &center); /* frame interpolation */
                packet[0] = PACKET_TAG(packet + 9, 8);
                packet[9] = PACKET_TAG(packet + 18, 8);
                packet += 18;
            }
            i = (signed char)self->spawn.settings.spawnSetting * 16;
            color1 = i | 0x26000000 | i << 8 | i << 16;
            for (i = 0; i < 16; i++) {
                packet[1] = color1;
                packet[6] = ((PackedScreenPoint *)&center)->word;
                packet[3] = 0x7d1020e0;
                packet[5] = 0x2f20ef;
                packet[7] = 0x3fe8;
                outerRadius = (size * (data[i] & 0xf) * 3 >> 9) + 1;
                point.x = (outerRadius * g_cosTable64[i * 4] >> 12) + center.x;
                point.y = (outerRadius * g_sinTable64[i * 4] >> 12) + center.y;
                packet[2] = *(uint32_t *)&point;
                cosine = (i + 1) * 4 & 0x3c;
                point.x = (outerRadius * g_cosTable64[cosine] >> 12) + center.x;
                point.y = (outerRadius * g_sinTable64[cosine] >> 12) + center.y;
                packet[4] = *(uint32_t *)&point;
                HookCornersMadeFrom(packet, 7, &center); /* frame interpolation */
                packet[0] = PACKET_TAG(packet + 8, 7);
                packet += 8;
            }
            orderingTable = g_orderingTable + depth;
            packet[-8] = *orderingTable | 0x7000000;
            *orderingTable = PACKET_ADDRESS(firstPacket);
            g_nextPacket = packet;
        }
    }
}
