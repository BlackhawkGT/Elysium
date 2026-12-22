#include "effect_sprite.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "fingerii_energy_ring.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "libgte.h"
#include "packet_tags.h"
#include "player.h"
#include "random.h"
#include "rising_puff_sprites.h"
#include "scene_entity_functions.h"
#include "sky_effects.h"
#include "ps1_libgte.h"
#include "units.h"
#include <INLINE_C.H>

/* 0x800F998C */
signed char IsPointHiddenFromCamera(Unit *entity)
{
    uint32_t z;
    uint16_t v[4];
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    v[0] = (uint16_t)entity->position.x;
    v[1] = (uint16_t)entity->position.y;
    v[2] = (uint16_t)entity->position.z;
    gte_ldv0(v);
    gte_rtps();
    gte_stsxy(v);
    if (v[0] < 320 && v[1] < 240) {
        gte_stszotz(&z);
        if (z < g_drawDistance)
            return 0;
    }
    return -1;
}

/* 0x800FA224 */
void FingeriiEnergyRing_DrawKind0(Unit *self)
{
    uint32_t color;
    int radius;
    int height;
    int x;
    int z;
    int innerScale;
    int blend;
    int inverseBlend;
    uint32_t *packet;
    EnergyRingDrawing *work = &g_energyRingDrawing;

    color = work->fade.word;
    innerScale = FINGERII_ENERGY_RING_DATA(self)->innerScale;
    radius = self->extra.size;
    height = ((signed char)self->spawn.settings.spawnSetting4 << 2) * radius /
             (FINGERII_ENERGY_RING_DATA(self)->currentSize << 2);
    blend = FINGERII_ENERGY_RING_DATA(self)->blend;
    g_ringLocalCorners[2].y = height;
    work->localCorners[0].y = height;
    g_ringLocalCorners[3].y = 0;
    work->localCorners[1].y = 0;
    work->segment = 0;
    do {
        gte_SetRotMatrix(&work->matrix.matrix);
        gte_SetTransMatrix(&work->matrix.matrix);
        if (work->segment == 0) {
            x = g_cosTable64[0] * radius >> 12;
            z = g_sinTable64[0] * radius >> 12;
            work->localCorners[0].x = x;
            work->localCorners[0].z = z;
            work->localCorners[1].x = x * innerScale >> 5;
            work->localCorners[1].z = z * innerScale >> 5;
            x = g_cosTable64[2] * radius >> 12;
            z = g_sinTable64[2] * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x * innerScale >> 5;
            work->localCorners[3].z = z * innerScale >> 5;
            for (work->corner = 0; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3c(work->modelData.corners);
            gte_rtpt();
        } else {
            x = g_cosTable64[(work->segment + 1) * 2 & 0x3f] * radius >> 12;
            z = g_sinTable64[(work->segment + 1) * 2 & 0x3f] * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x * innerScale >> 5;
            work->localCorners[3].z = z * innerScale >> 5;
            for (work->corner = 2; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv0(&work->modelData.corners[2]);
            gte_rtps();
        }
        gte_ldv0(&work->modelData.corners[3]);
        gte_stsxy3(&work->screenCorners[0], &work->screenCorners[1], &work->screenCorners[2]);
        gte_rtps();
        gte_stsxy(&work->screenCorners[3]);
        gte_avsz4();
        gte_stotz(&work->segmentDepth);
        if (work->segmentDepth >= 1 && work->segmentDepth <= (int)g_drawDistance) {
            packet = g_nextPacket;
            setlen(packet, 1);
            packet[0] = PACKET_TAG(packet + 2, 1);
            inverseBlend = 16 - blend;
            g_ringBlendCoords[0] = (g_ringScreenCoords[2] * blend + g_ringScreenCoords[0] * inverseBlend) >> 4;
            g_ringBlendCoords[1] = (g_ringScreenCoords[3] * blend + g_ringScreenCoords[1] * inverseBlend) >> 4;
            g_ringBlendCoords[2] = (g_ringScreenCoords[6] * blend + g_ringScreenCoords[4] * inverseBlend) >> 4;
            g_ringBlendCoords[3] = (g_ringScreenCoords[7] * blend + g_ringScreenCoords[5] * inverseBlend) >> 4;
            packet[1] = GPU_DRAW_MODE(0x3e, 1, 1);
            packet += 2;
            CopyScreenPoint(&packet[2], &work->screenCorners[0].xy); /* frame interpolation */
            packet[4] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 1, &work->screenCorners[0].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[6], &work->screenCorners[2].xy); /* frame interpolation */
            packet[8] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 3, &work->screenCorners[2].xy, blend, 16); /* frame interpolation */
            packet[1] = 0x3a000000;
            packet[3] = color;
            packet[5] = 0;
            packet[7] = color;
            packet[0] = PACKET_TAG(packet + 9, 8);
            packet += 9;
            packet[2] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 0, &work->screenCorners[0].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[4], &work->screenCorners[1].xy); /* frame interpolation */
            packet[6] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 2, &work->screenCorners[2].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[8], &work->screenCorners[3].xy); /* frame interpolation */
            packet[1] = color | 0x3a000000;
            packet[3] = 0;
            packet[5] = color;
            packet[7] = 0;
            packet[0] = g_orderingTable[work->segmentDepth] | 0x8000000;
            g_orderingTable[work->segmentDepth] = PACKET_ADDRESS(g_nextPacket);
            packet += 9;
            g_nextPacket = packet;
        }
        work->segment++;
    } while (work->segment < 32);
}

/* 0x800FA930 */
void FingeriiEnergyRing_DrawKind1(Unit *self)
{
    uint32_t color;
    uint32_t nextColor;
    int radius;
    int height;
    int x;
    int z;
    int innerScale;
    int blend;
    int inverseBlend;
    uint32_t *packet;
    EnergyRingDrawing *work = &g_energyRingDrawing;

    work->segmentColors[0].word = work->segmentColors[1].word = work->segmentColors[2].word =
        work->segmentColors[3].word = work->fade.word;
    work->segmentColors[1].color.r >>= 1;
    work->segmentColors[1].color.g >>= 1;
    work->segmentColors[1].color.b >>= 1;
    work->segmentColors[2].color.r >>= 2;
    work->segmentColors[2].color.g >>= 2;
    work->segmentColors[2].color.b >>= 2;
    work->segmentColors[3].color.r >>= 1;
    work->segmentColors[3].color.g >>= 1;
    work->segmentColors[3].color.b >>= 1;
    innerScale = FINGERII_ENERGY_RING_DATA(self)->innerScale;
    radius = self->extra.size;
    height = ((signed char)self->spawn.settings.spawnSetting4 << 2) * radius /
             (FINGERII_ENERGY_RING_DATA(self)->currentSize << 2);
    blend = FINGERII_ENERGY_RING_DATA(self)->blend;
    g_ringLocalCorners[2].y = height;
    work->localCorners[0].y = height;
    g_ringLocalCorners[3].y = 0;
    work->localCorners[1].y = 0;
    work->segment = 0;
    do {
        gte_SetRotMatrix(&work->matrix.matrix);
        gte_SetTransMatrix(&work->matrix.matrix);
        if (work->segment == 0) {
            x = g_cosTable64[0] * radius >> 12;
            z = g_sinTable64[0] * radius >> 12;
            work->localCorners[0].x = x;
            work->localCorners[0].z = z;
            work->localCorners[1].x = x * innerScale >> 5;
            work->localCorners[1].z = z * innerScale >> 5;
            x = g_cosTable64[2] * radius >> 12;
            z = g_sinTable64[2] * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x * innerScale >> 5;
            work->localCorners[3].z = z * innerScale >> 5;
            for (work->corner = 0; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3c(work->modelData.corners);
            gte_rtpt();
        } else {
            x = g_cosTable64[(work->segment + 1) * 2 & 0x3f] * radius >> 12;
            z = g_sinTable64[(work->segment + 1) * 2 & 0x3f] * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x * innerScale >> 5;
            work->localCorners[3].z = z * innerScale >> 5;
            for (work->corner = 2; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv0(&work->modelData.corners[2]);
            gte_rtps();
        }
        gte_ldv0(&work->modelData.corners[3]);
        gte_stsxy3(&work->screenCorners[0], &work->screenCorners[1], &work->screenCorners[2]);
        gte_rtps();
        gte_stsxy(&work->screenCorners[3]);
        gte_avsz4();
        gte_stotz(&work->segmentDepth);
        if (work->segmentDepth >= 1 && work->segmentDepth <= (int)g_drawDistance) {
            packet = g_nextPacket;
            setlen(packet, 1);
            packet[0] = PACKET_TAG(packet + 2, 1);
            inverseBlend = 16 - blend;
            g_ringBlendCoords[0] = (g_ringScreenCoords[2] * blend + g_ringScreenCoords[0] * inverseBlend) >> 4;
            g_ringBlendCoords[1] = (g_ringScreenCoords[3] * blend + g_ringScreenCoords[1] * inverseBlend) >> 4;
            g_ringBlendCoords[2] = (g_ringScreenCoords[6] * blend + g_ringScreenCoords[4] * inverseBlend) >> 4;
            g_ringBlendCoords[3] = (g_ringScreenCoords[7] * blend + g_ringScreenCoords[5] * inverseBlend) >> 4;
            packet[1] = GPU_DRAW_MODE(0x3e, 1, 1);
            color = (work->segmentColors + (work->segment & 3))->word;
            nextColor = (work->segmentColors + (work->segment + 1 & 3))->word;
            packet += 2;
            CopyScreenPoint(&packet[2], &work->screenCorners[0].xy); /* frame interpolation */
            packet[4] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 1, &work->screenCorners[0].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[6], &work->screenCorners[2].xy); /* frame interpolation */
            packet[8] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 3, &work->screenCorners[2].xy, blend, 16); /* frame interpolation */
            packet[1] = 0x3a000000;
            packet[3] = color;
            packet[5] = 0;
            packet[7] = nextColor;
            packet[0] = PACKET_TAG(packet + 9, 8);
            packet += 9;
            packet[2] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 0, &work->screenCorners[0].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[4], &work->screenCorners[1].xy); /* frame interpolation */
            packet[6] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 2, &work->screenCorners[2].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[8], &work->screenCorners[3].xy); /* frame interpolation */
            packet[1] = color | 0x3a000000;
            packet[3] = 0;
            packet[5] = nextColor;
            packet[7] = 0;
            packet[0] = g_orderingTable[work->segmentDepth] | 0x8000000;
            g_orderingTable[work->segmentDepth] = PACKET_ADDRESS(g_nextPacket);
            packet += 9;
            g_nextPacket = packet;
        }
        work->segment++;
    } while (work->segment < 32);
}

/* 0x800FB928 */
void FingeriiEnergyRing_DrawKind3(Unit *self)
{
    uint32_t color;
    int radius;
    int height;
    int blend;
    int jitter;
    int inverseBlend;
    int x;
    int z;
    uint32_t *packet;
    EnergyRingDrawing *work = &g_energyRingDrawing;

    radius = self->extra.size;
    height = ((signed char)self->spawn.settings.spawnSetting4 << 2) * radius /
             (FINGERII_ENERGY_RING_DATA(self)->currentSize << 2);
    color = work->fade.word;
    blend = FINGERII_ENERGY_RING_DATA(self)->blend;
    g_ringLocalCorners[3].y = 0;
    work->localCorners[1].y = 0;
    work->segment = 0;
    g_ringLocalCorners[2].y = height;
    work->localCorners[0].y = height;
    do {
        jitter = (FINGERII_ENERGY_RING_DATA(self)->innerScale + (NEXT_RANDOM2() & 3)) & 0x1f;
        gte_SetRotMatrix(&work->matrix.matrix);
        gte_SetTransMatrix(&work->matrix.matrix);
        if (work->segment == 0) {
            x = RING_COS(0) * radius >> 12;
            z = RING_SIN(0) * radius >> 12;
            work->localCorners[0].x = x;
            work->localCorners[0].z = z;
            work->localCorners[1].x = x * jitter >> 5;
            work->localCorners[1].z = z * jitter >> 5;
            x = RING_COS(32) * radius >> 12;
            z = RING_SIN(32) * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x * jitter >> 5;
            work->localCorners[3].z = z * jitter >> 5;
            for (work->corner = 0; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3c(work->modelData.corners);
            gte_rtpt();
        } else {
            x = RING_COS((work->segment + 1) << 5 & 0xfff) * radius >> 12;
            z = RING_SIN((work->segment + 1) << 5 & 0xfff) * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x * jitter >> 5;
            work->localCorners[3].z = z * jitter >> 5;
            for (work->corner = 2; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv0(&work->modelData.corners[2]);
            gte_rtps();
        }
        gte_ldv0(&work->modelData.corners[3]);
        gte_stsxy3(&work->screenCorners[0], &work->screenCorners[1], &work->screenCorners[2]);
        gte_rtps();
        gte_stsxy(&work->screenCorners[3]);
        gte_avsz4();
        gte_stotz(&work->segmentDepth);
        if (work->segmentDepth >= 1 && work->segmentDepth <= (int)g_drawDistance) {
            packet = g_nextPacket;
            setlen(packet, 1);
            packet[0] = PACKET_TAG(packet + 2, 1);
            inverseBlend = 16 - blend;
            g_ringBlendCoords[0] = (g_ringScreenCoords[2] * blend + g_ringScreenCoords[0] * inverseBlend) >> 4;
            g_ringBlendCoords[1] = (g_ringScreenCoords[3] * blend + g_ringScreenCoords[1] * inverseBlend) >> 4;
            packet[1] = GPU_DRAW_MODE(0x3e, 1, 1);
            packet += 2;
            packet[2] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 0, &work->screenCorners[0].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[4], &work->screenCorners[1].xy); /* frame interpolation */
            packet[1] = color | 0x52000000;
            packet[3] = 0;
            packet[0] = g_orderingTable[work->segmentDepth] | 0x4000000;
            g_orderingTable[work->segmentDepth] = PACKET_ADDRESS(g_nextPacket);
            packet += 5;
            g_nextPacket = packet;
        }
        work->segment++;
    } while (work->segment < 128);
}

/* 0x800FBF80 */
void FingeriiEnergyRing_DrawKind4(Unit *self)
{
    uint32_t color;
    int radius;
    int height;
    int x;
    int z;
    uint32_t *packet;
    EnergyRingDrawing *work = &g_energyRingDrawing;

    color = work->fade.word;
    radius = self->extra.size;
    height = ((signed char)self->spawn.settings.spawnSetting4 << 2) * radius /
             (FINGERII_ENERGY_RING_DATA(self)->currentSize << 2);
    g_ringLocalCorners[3].y = 0;
    work->localCorners[1].y = 0;
    work->segment = 0;
    g_ringLocalCorners[2].y = height;
    work->localCorners[0].y = height;
    do {
        gte_SetRotMatrix(&work->matrix.matrix);
        gte_SetTransMatrix(&work->matrix.matrix);
        if (work->segment == 0) {
            x = g_cosTable64[0] * radius >> 12;
            z = g_sinTable64[0] * radius >> 12;
            work->localCorners[0].x = x;
            work->localCorners[0].z = z;
            work->localCorners[1].x = x >> 1;
            work->localCorners[1].z = z >> 1;
            x = g_cosTable64[2] * radius >> 12;
            z = g_sinTable64[2] * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x >> 1;
            work->localCorners[3].z = z >> 1;
            for (work->corner = 0; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3c(work->modelData.corners);
            gte_rtpt();
        } else {
            x = g_cosTable64[(work->segment + 1) * 2 & 0x3f] * radius >> 12;
            z = g_sinTable64[(work->segment + 1) * 2 & 0x3f] * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x >> 1;
            work->localCorners[3].z = z >> 1;
            for (work->corner = 2; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv0(&work->modelData.corners[2]);
            gte_rtps();
        }
        gte_ldv0(&work->modelData.corners[3]);
        gte_stsxy3(&work->screenCorners[0], &work->screenCorners[1], &work->screenCorners[2]);
        gte_rtps();
        gte_stsxy(&work->screenCorners[3]);
        gte_avsz4();
        gte_stotz(&work->segmentDepth);
        if (work->segmentDepth >= 1 && work->segmentDepth <= (int)g_drawDistance) {
            packet = g_nextPacket;
            setlen(packet, 1);
            packet[0] = PACKET_TAG(packet + 2, 1);
            packet[1] = GPU_DRAW_MODE(0x3e, 1, 1);
            g_ringBlendCoords[0] = (g_ringScreenCoords[0] + g_ringScreenCoords[2] * 7) >> 3;
            g_ringBlendCoords[1] = (g_ringScreenCoords[1] + g_ringScreenCoords[3] * 7) >> 3;
            g_ringBlendCoords[2] = (g_ringScreenCoords[4] + g_ringScreenCoords[6] * 7) >> 3;
            g_ringBlendCoords[3] = (g_ringScreenCoords[5] + g_ringScreenCoords[7] * 7) >> 3;
            packet += 2;
            CopyScreenPoint(&packet[2], &work->screenCorners[0].xy); /* frame interpolation */
            packet[4] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 1, &work->screenCorners[0].xy, 7, 8); /* frame interpolation */
            CopyScreenPoint(&packet[6], &work->screenCorners[2].xy); /* frame interpolation */
            packet[8] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 3, &work->screenCorners[2].xy, 7, 8); /* frame interpolation */
            packet[1] = 0x3a000000;
            packet[3] = color;
            packet[5] = 0;
            packet[7] = color;
            packet[0] = PACKET_TAG(packet + 9, 8);
            packet += 9;
            packet[2] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 0, &work->screenCorners[0].xy, 7, 8); /* frame interpolation */
            CopyScreenPoint(&packet[4], &work->screenCorners[1].xy); /* frame interpolation */
            packet[6] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 2, &work->screenCorners[2].xy, 7, 8); /* frame interpolation */
            CopyScreenPoint(&packet[8], &work->screenCorners[3].xy); /* frame interpolation */
            packet[1] = color | 0x3a000000;
            packet[3] = 0;
            packet[5] = color;
            packet[7] = 0;
            packet[0] = g_orderingTable[work->segmentDepth] | 0x8000000;
            g_orderingTable[work->segmentDepth] = PACKET_ADDRESS(g_nextPacket);
            packet += 9;
            g_nextPacket = packet;
        }
        work->segment++;
    } while (work->segment < 32);
}

/* 0x800FC5DC */
void FingeriiEnergyRing_DrawKind5(Unit *self)
{
    uint32_t color;
    uint32_t nextColor;
    int radius;
    int height;
    int x;
    int z;
    uint32_t *packet;
    EnergyRingDrawing *work = &g_energyRingDrawing;

    work->segmentColors[0].word = work->segmentColors[1].word = work->segmentColors[2].word =
        work->segmentColors[3].word = work->fade.word;
    work->segmentColors[1].color.r >>= 1;
    work->segmentColors[1].color.g >>= 1;
    work->segmentColors[1].color.b >>= 1;
    work->segmentColors[2].color.r >>= 2;
    work->segmentColors[2].color.g >>= 2;
    work->segmentColors[2].color.b >>= 2;
    work->segmentColors[3].color.r >>= 1;
    work->segmentColors[3].color.g >>= 1;
    work->segmentColors[3].color.b >>= 1;
    radius = self->extra.size;
    height = ((signed char)self->spawn.settings.spawnSetting4 << 2) * radius /
             (FINGERII_ENERGY_RING_DATA(self)->currentSize << 2);
    g_ringLocalCorners[3].y = 0;
    work->localCorners[1].y = 0;
    work->segment = 0;
    g_ringLocalCorners[2].y = height;
    work->localCorners[0].y = height;
    do {
        gte_SetRotMatrix(&work->matrix.matrix);
        gte_SetTransMatrix(&work->matrix.matrix);
        if (work->segment == 0) {
            x = g_cosTable64[0] * radius >> 12;
            z = g_sinTable64[0] * radius >> 12;
            work->localCorners[0].x = x;
            work->localCorners[0].z = z;
            work->localCorners[1].x = x >> 1;
            work->localCorners[1].z = z >> 1;
            x = g_cosTable64[2] * radius >> 12;
            z = g_sinTable64[2] * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x >> 1;
            work->localCorners[3].z = z >> 1;
            for (work->corner = 0; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3c(work->modelData.corners);
            gte_rtpt();
        } else {
            x = g_cosTable64[(work->segment + 1) * 2 & 0x3f] * radius >> 12;
            z = g_sinTable64[(work->segment + 1) * 2 & 0x3f] * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x >> 1;
            work->localCorners[3].z = z >> 1;
            for (work->corner = 2; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv0(&work->modelData.corners[2]);
            gte_rtps();
        }
        gte_ldv0(&work->modelData.corners[3]);
        gte_stsxy3(&work->screenCorners[0], &work->screenCorners[1], &work->screenCorners[2]);
        gte_rtps();
        gte_stsxy(&work->screenCorners[3]);
        gte_avsz4();
        gte_stotz(&work->segmentDepth);
        if (work->segmentDepth >= 1 && work->segmentDepth <= (int)g_drawDistance) {
            packet = g_nextPacket;
            setlen(packet, 1);
            packet[0] = PACKET_TAG(packet + 2, 1);
            packet[1] = GPU_DRAW_MODE(0x3e, 1, 1);
            g_ringBlendCoords[0] = (g_ringScreenCoords[2] + g_ringScreenCoords[0] * 3) >> 2;
            g_ringBlendCoords[1] = (g_ringScreenCoords[3] + g_ringScreenCoords[1] * 3) >> 2;
            g_ringBlendCoords[2] = (g_ringScreenCoords[6] + g_ringScreenCoords[4] * 3) >> 2;
            g_ringBlendCoords[3] = (g_ringScreenCoords[7] + g_ringScreenCoords[5] * 3) >> 2;
            color = (work->segmentColors + (work->segment & 3))->word;
            nextColor = (work->segmentColors + (work->segment + 1 & 3))->word;
            packet += 2;
            CopyScreenPoint(&packet[2], &work->screenCorners[0].xy); /* frame interpolation */
            packet[4] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 1, &work->screenCorners[0].xy, 1, 4); /* frame interpolation */
            CopyScreenPoint(&packet[6], &work->screenCorners[2].xy); /* frame interpolation */
            packet[8] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 3, &work->screenCorners[2].xy, 1, 4); /* frame interpolation */
            packet[1] = 0x3a000000;
            packet[3] = color;
            packet[5] = 0;
            packet[7] = nextColor;
            packet[0] = PACKET_TAG(packet + 9, 8);
            packet += 9;
            packet[2] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 0, &work->screenCorners[0].xy, 1, 4); /* frame interpolation */
            CopyScreenPoint(&packet[4], &work->screenCorners[1].xy); /* frame interpolation */
            packet[6] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 2, &work->screenCorners[2].xy, 1, 4); /* frame interpolation */
            CopyScreenPoint(&packet[8], &work->screenCorners[3].xy); /* frame interpolation */
            packet[1] = color | 0x3a000000;
            packet[3] = 0;
            packet[5] = nextColor;
            packet[7] = 0;
            packet[0] = g_orderingTable[work->segmentDepth] | 0x8000000;
            g_orderingTable[work->segmentDepth] = PACKET_ADDRESS(g_nextPacket);
            packet += 9;
            g_nextPacket = packet;
        }
        work->segment++;
    } while (work->segment < 32);
}

/* 0x800F71EC */
void UpdateFingeriiEnergyRing(Unit *self)
{
    uint32_t startSize;
    uint32_t age;
    uint32_t half;
    EnergyRingDrawing *work = &g_energyRingDrawing;

    if (self->state == 0) {
        startSize = FINGERII_ENERGY_RING_DATA(self)->growing;
        FINGERII_ENERGY_RING_DATA(self)->age = FINGERII_ENERGY_RING_DATA(self)->lifetime;
        self->extra.size = (uint16_t)FINGERII_ENERGY_RING_DATA(self)->growing << 2;
        if (startSize <= FINGERII_ENERGY_RING_DATA(self)->size) {
            FINGERII_ENERGY_RING_DATA(self)->currentSize = FINGERII_ENERGY_RING_DATA(self)->size;
            FINGERII_ENERGY_RING_DATA(self)->growing = 0;
        } else {
            FINGERII_ENERGY_RING_DATA(self)->currentSize = startSize;
            FINGERII_ENERGY_RING_DATA(self)->growing = 1;
        }
        if (FINGERII_ENERGY_RING_DATA(self)->currentSize == 0 || FINGERII_ENERGY_RING_DATA(self)->age == 0) {
            RemoveUnit(self);
            return;
        }
        self->state++;
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        gte_ldv0(&self->position);
        gte_rt();
        gte_stlvnl(&work->viewPosition);
        work->viewPosition.z >>= 2;
        if (work->viewPosition.z < (int)g_drawDistance) {
            work->matrix.packed.m00m01 = 4096;
            work->matrix.packed.m02m10 = 0;
            work->matrix.packed.m11m12 = 4096;
            work->matrix.packed.m20m21 = 0;
            work->matrix.packed.m22 = 4096;
            work->matrix.packed.translation.x = 0;
            work->matrix.packed.translation.y = 0;
            work->matrix.packed.translation.z = 0;
            work->modelData.rotation.x = (uint16_t)FINGERII_ENERGY_RING_DATA(self)->rotationX << 4;
            work->modelData.rotation.y = (uint16_t)FINGERII_ENERGY_RING_DATA(self)->rotationY << 4;
            work->modelData.rotation.z = (uint16_t)FINGERII_ENERGY_RING_DATA(self)->rotationZ << 4;
            if (FINGERII_ENERGY_RING_DATA(self)->orderYXZ == 0) {
                RotMatrixZXY((SVECTOR *)&work->modelData.rotation, &work->matrix.matrix);
            } else {
                RotMatrixYXZ((SVECTOR *)&work->modelData.rotation, &work->matrix.matrix);
            }
            half = FINGERII_ENERGY_RING_DATA(self)->lifetime >> 1;
            if (FINGERII_ENERGY_RING_DATA(self)->age > half) {
                age = FINGERII_ENERGY_RING_DATA(self)->lifetime - FINGERII_ENERGY_RING_DATA(self)->age;
            } else {
                age = FINGERII_ENERGY_RING_DATA(self)->age;
            }
            work->fade.word = 0;
            work->fade.color.r = FINGERII_ENERGY_RING_DATA(self)->red * age / half;
            work->fade.color.g = FINGERII_ENERGY_RING_DATA(self)->green * age / half;
            work->fade.color.b = FINGERII_ENERGY_RING_DATA(self)->blue * age / half;
            g_fingeriiEnergyRingVariants[self->variant](self);
        }
    }
    if (FINGERII_ENERGY_RING_DATA(self)->age == 0) {
        RemoveUnit(self);
        return;
    }
    FINGERII_ENERGY_RING_DATA(self)->age--;
    FINGERII_ENERGY_RING_DATA(self)->rotationY += FINGERII_ENERGY_RING_DATA(self)->spinSpeed;
    if (FINGERII_ENERGY_RING_DATA(self)->growing == 0) {
        if (self->extra.size < FINGERII_ENERGY_RING_DATA(self)->size * 4) {
            self->extra.size += FINGERII_ENERGY_RING_DATA(self)->sizeStep;
        }
    } else if (self->extra.size > FINGERII_ENERGY_RING_DATA(self)->size * 4) {
        self->extra.size -= FINGERII_ENERGY_RING_DATA(self)->sizeStep;
        if (self->extra.size < 0) {
            self->extra.size = 0;
        }
    }
    self->position.x += (signed char)self->spawn.settings.spawnSetting;
    self->position.y += (signed char)self->spawn.settings.spawnSetting2;
    self->position.z += (signed char)self->spawn.settings.spawnSetting3;
}

/* 0x800FE35C */
void FingeriiEnergyRing_DrawKind2(Unit *self)
{
    int innerScale;
    int blend;
    int radius;
    int x;
    int z;
    int height;
    uint32_t color;
    uint32_t nextColor;
    uint32_t *packet;
    EnergyRingDrawing *work = &g_energyRingDrawing;

    work->segmentColors[0].word = work->segmentColors[1].word = work->segmentColors[2].word =
        work->segmentColors[3].word = work->fade.word;
    work->segmentColors[1].color.r >>= 1;
    work->segmentColors[1].color.g >>= 1;
    work->segmentColors[1].color.b >>= 1;
    work->segmentColors[2].color.r >>= 2;
    work->segmentColors[2].color.g >>= 2;
    work->segmentColors[2].color.b >>= 2;
    work->segmentColors[3].color.r >>= 1;
    work->segmentColors[3].color.g >>= 1;
    work->segmentColors[3].color.b >>= 1;
    radius = self->extra.size;
    innerScale = FINGERII_ENERGY_RING_DATA(self)->innerScale;
    blend = FINGERII_ENERGY_RING_DATA(self)->blend;
    work->segment = 0;
    height = ((signed char)self->spawn.settings.spawnSetting4 << 2) * radius /
             (FINGERII_ENERGY_RING_DATA(self)->currentSize << 2);
    g_ringLocalCorners[3].y = 0;
    work->localCorners[1].y = 0;
    g_ringLocalCorners[2].y = height;
    work->localCorners[0].y = height;
    do {
        MATRIX *matrix = &work->matrix.matrix;

        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        if (work->segment == 0) {
            x = g_cosTable64[0] * radius >> 12;
            z = g_sinTable64[0] * radius >> 12;
            work->localCorners[0].x = x;
            work->localCorners[0].z = z;
            work->localCorners[1].x = x * innerScale >> 5;
            work->localCorners[1].z = z * innerScale >> 5;
            x = g_cosTable64[2] * radius >> 12;
            z = g_sinTable64[2] * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x * innerScale >> 5;
            work->localCorners[3].z = z * innerScale >> 5;
            for (work->corner = 0; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3c(work->modelData.corners);
            gte_rtpt();
        } else {
            x = g_cosTable64[(work->segment + 1) * 2 & 0x3f] * radius >> 12;
            z = g_sinTable64[(work->segment + 1) * 2 & 0x3f] * radius >> 12;
            work->localCorners[2].x = x;
            work->localCorners[2].z = z;
            work->localCorners[3].x = x * innerScale >> 5;
            work->localCorners[3].z = z * innerScale >> 5;
            for (work->corner = 2; work->corner < 4; work->corner++) {
                gte_ldv0(&work->localCorners[work->corner]);
                gte_rt();
                gte_stlvnl(&work->rotatedCorner);
                (work->modelData.corners + work->corner)->x = work->rotatedCorner.x + self->position.x;
                (work->modelData.corners + work->corner)->y = work->rotatedCorner.y + self->position.y;
                (work->modelData.corners + work->corner)->z = work->rotatedCorner.z + self->position.z;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv0(&work->modelData.corners[2]);
            gte_rtps();
        }
        gte_ldv0(&work->modelData.corners[3]);
        gte_stsxy3(&work->screenCorners[0], &work->screenCorners[1], &work->screenCorners[2]);
        gte_rtps();
        gte_stsxy(&work->screenCorners[3]);
        gte_avsz4();
        gte_stotz(&work->segmentDepth);
        if (work->segmentDepth >= 1 && work->segmentDepth <= (int)g_drawDistance) {
            packet = g_nextPacket;
            setlen(packet, 1);
            packet[0] = PACKET_TAG(packet + 2, 1);
            packet[1] = GPU_DRAW_MODE(0x3e, 1, 1);
            g_ringBlendCoords[0] = (g_ringScreenCoords[2] * blend + g_ringScreenCoords[0] * (16 - blend)) >> 4;
            g_ringBlendCoords[1] = (g_ringScreenCoords[3] * blend + g_ringScreenCoords[1] * (16 - blend)) >> 4;
            g_ringBlendCoords[2] = (g_ringScreenCoords[6] * blend + g_ringScreenCoords[4] * (16 - blend)) >> 4;
            g_ringBlendCoords[3] = (g_ringScreenCoords[7] * blend + g_ringScreenCoords[5] * (16 - blend)) >> 4;
            color = (work->segmentColors + (work->segment & 3))->word;
            nextColor = (work->segmentColors + (work->segment + 1 & 3))->word;
            packet += 2;
            CopyScreenPoint(&packet[2], &work->screenCorners[0].xy); /* frame interpolation */
            packet[4] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 1, &work->screenCorners[0].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[6], &work->screenCorners[2].xy); /* frame interpolation */
            packet[8] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 3, &work->screenCorners[2].xy, blend, 16); /* frame interpolation */
            packet[1] = 0x3a000000;
            packet[3] = color;
            packet[5] = 0;
            packet[7] = nextColor;
            packet[0] = PACKET_TAG(packet + 9, 8);
            packet += 9;
            packet[2] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 0, &work->screenCorners[0].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[4], &work->screenCorners[1].xy); /* frame interpolation */
            packet[6] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 2, &work->screenCorners[2].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[8], &work->screenCorners[3].xy); /* frame interpolation */
            packet[1] = color | 0x3a000000;
            packet[3] = 0;
            packet[5] = nextColor;
            packet[7] = 0;
            packet[0] = PACKET_TAG(packet + 9, 8);
            packet += 9;
            CopyScreenPoint(&packet[2], &work->screenCorners[0].xy); /* frame interpolation */
            packet[4] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 1, &work->screenCorners[0].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[6], &work->screenCorners[2].xy); /* frame interpolation */
            packet[8] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 3, &work->screenCorners[2].xy, blend, 16); /* frame interpolation */
            packet[1] = 0x3a000000;
            packet[3] = color;
            packet[5] = 0;
            packet[7] = nextColor;
            packet[0] = PACKET_TAG(packet + 9, 8);
            packet += 9;
            packet[2] = work->blendPoints[0].xy;
            HOOK_CORNER_BETWEEN(packet, 0, &work->screenCorners[0].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[4], &work->screenCorners[1].xy); /* frame interpolation */
            packet[6] = work->blendPoints[1].xy;
            HOOK_CORNER_BETWEEN(packet, 2, &work->screenCorners[2].xy, blend, 16); /* frame interpolation */
            CopyScreenPoint(&packet[8], &work->screenCorners[3].xy); /* frame interpolation */
            packet[1] = color | 0x3a000000;
            packet[3] = 0;
            packet[5] = nextColor;
            packet[7] = 0;
            packet[0] = g_orderingTable[work->segmentDepth] | 0x8000000;
            g_orderingTable[work->segmentDepth] = PACKET_ADDRESS(g_nextPacket);
            packet += 9;
            g_nextPacket = packet;
        }
        work->segment++;
    } while (work->segment < 32);
}

/* 0x800F96DC */
void StartRisingPuffsWhenVisible(Unit *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    RisingPuffData *puffs = RISING_PUFF_DATA(self);
    signed char i;
    if (IsPointHiddenFromCamera(self) == 0) {
        self->state = 1;
        for (i = 0; i < 4; i++) {
            puffs->heights[i] = self->position.y - g_risingPuffStartHeights[i];
            puffs->delays[i] = g_risingPuffStartTimers[i];
            puffs->frames[i] = g_risingPuffStartFramesLeft[i];
        }
        DrawRisingPuffSprites(self);
    }
}

/* 0x800F97A0 */
void DrawRisingPuffSprites(Unit *self)
{
    RisingPuffData *puffs;
    signed char i;
    int age, size;
    signed char frame;
    uint32_t textureU, textureV;
    EffectSprite *packet;

    puffs = RISING_PUFF_DATA(self);
    i = 0;
    if (IsPointHiddenFromCamera(self)) {
        self->state = 0;
        return;
    }
    for (; i < 4; i++) {
        if (puffs->delays[i] >= 0) {
            puffs->frames[i]--;
            age = 64 - puffs->frames[i];
            frame = age >> 3;
            textureU = g_risingPuffTextureU[frame];
            textureV = frame >= 4 ? 0x30 : 0;
            packet = (EffectSprite *)g_nextEffectPacket;
            FIEffectPlace(packet, i, puffs->delays[i] == 0); /* frame interpolation */
            g_nextEffectPacket += sizeof(EffectSprite) / sizeof(uint32_t);
            packet->colorCode = 0x2e101010;
            packet->xy = (uint16_t)self->position.x | (uint32_t)puffs->heights[i] << 16;
            packet->z = self->position.z;
            packet->uv0Clut = (textureV << 8) | 0x7c910000 | textureU;
            packet->uv1Tpage = (textureV << 8) | (0x2e0000 | (textureU + 0x2f));
            packet->uv2 = (textureV + 0x2f) << 8 | textureU;
            packet->uv3 = (textureV + 0x2f) << 8 | (textureU + 0x2f);
            if (textureU == 0 && textureV == 0)
                size = age * 8 + 48;
            else
                size = age * 2 + 48;
            packet->sizeAngle = size & 0xffff;
            packet->x3y3 = 0;
            puffs->heights[i] -= 8;
            /* The delay byte is read again, unsigned, for this test. */
            if ((puffs->delays[i] & 0xff) == 20) {
                puffs->heights[i] = self->position.y;
                puffs->delays[i] = 0;
                puffs->frames[i] = 64;
            } else {
                puffs->delays[i]++;
            }
        } else {
            puffs->delays[i]++;
        }
    }
}
