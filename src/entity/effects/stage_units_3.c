#include "ps1_libgte.h"
#include "animation_playback.h"
#include "camera.h"
#include "camera_orbit.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "hit_record.h"
#include "libgpu.h"
#include "libgte.h"
#include "packet_tags.h"
#include "player.h"
#include "random.h"
#include "fingerii_charge_arcs.h"
#include "fingerii_energy_ring.h"
#include "sound_names.h"
#include <INLINE_C.H>
#include "entity_allocators.h"

/* 0x800F7868 */
void UpdateFingeriiChargeArcs(Unit *self)
{
    int segmentLength;
    int j;
    int i;
    int k;
    int reach;
    int width;
    int fade;
    int direction;
    int boltLength;
    Unit *spark;
    uint8_t state;
    uint32_t *firstPacket;
    uint32_t *packet;
    FingeriiArcDrawing *work = &g_fingeriiArcDrawing;

    work->baseColor.word = 0x6080c0;
    if (self->step == 0) {
        switch (self->state) {
            case 0:
                self->spawn.settings.spawnSetting4 = 3;
                self->phase = 16;
                self->subPhase = 8;
                for (j = 0; j < 3; j++) {
                    spark = CreateStageUnit();
                    if (spark != 0) {
                        spark->flags = 3;
                        spark->type = 0xd;
                        spark->spawnFlags |= 6;
                        spark->subtype = 0;
                        spark->variant = 0;
                        spark->statsRow = 0;
                        *(uint32_t *)&spark->spawn.spawnSettings = 0;
                        FINGERII_ENERGY_RING_DATA(spark)->rotationX = NEXT_RANDOM2();
                        FINGERII_ENERGY_RING_DATA(spark)->rotationY = NEXT_RANDOM2();
                        FINGERII_ENERGY_RING_DATA(spark)->rotationZ = NEXT_RANDOM2();
                        FINGERII_ENERGY_RING_DATA(spark)->spinSpeed = 16;
                        FINGERII_ENERGY_RING_DATA(spark)->lifetime = 8;
                        FINGERII_ENERGY_RING_DATA(spark)->growing = 80;
                        FINGERII_ENERGY_RING_DATA(spark)->size = 8;
                        FINGERII_ENERGY_RING_DATA(spark)->sizeStep = 36;
                        FINGERII_ENERGY_RING_DATA(spark)->red = work->baseColor.rgb.r >> 1;
                        FINGERII_ENERGY_RING_DATA(spark)->green = work->baseColor.rgb.g >> 1;
                        FINGERII_ENERGY_RING_DATA(spark)->blue = work->baseColor.rgb.b >> 1;
                        FINGERII_ENERGY_RING_DATA(spark)->innerScale = 24;
                        FINGERII_ENERGY_RING_DATA(spark)->blend = 12;
                        FINGERII_ENERGY_RING_DATA(spark)->orderYXZ = 0;
                        *(PaddedShortVector *)&spark->position = *(PaddedShortVector *)&self->position;
                    }
                }
                HIT_RECORD_DATA(self)->x = self->position.x;
                HIT_RECORD_DATA(self)->z = self->position.z;
                work->workVector.x = self->position.x << 16;
                work->workVector.y = self->position.y << 16;
                work->workVector.z = self->position.z << 16;
                PlaySoundAt(SOUND_FINGERII_CHARGE, (EntityPosition *)&work->workVector);
                break;
            case 1:
                self->subPhase = 7;
                break;
            case 2:
                break;
            case 3:
                self->subPhase = 8;
                break;
        }
        self->step = 1;
    }
    if (self->flags & ENTITY_VISIBLE) {
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        gte_ldv0(&self->position);
        gte_rt();
        gte_stlvnl(&work->points.view.viewCenter);
        work->points.view.viewCenter.z >>= 2;
        if (work->points.view.viewCenter.z < g_drawDistance) {
            work->glowColor.word = 0;
            work->glowColor.rgb.r = (g_sinTable64[self->phase & 0x3f] >> 6) + 96;
            work->glowColor.rgb.g = (g_cosTable64[(self->phase >> 1) & 0x3f] >> 6) + 96;
            work->glowColor.rgb.b = (g_sinTable64[self->phase >> 2] >> 6) + 96;
            BeginFIChargeArcs(self, (signed char)self->spawn.settings.spawnSetting4 * 16, self->phase, work->glowColor.word); /* frame interpolation */
            if (self->state == 1 || self->state == 2) {
                boltLength = (signed char)self->spawn.settings.spawnSetting4 * 16;
                segmentLength = boltLength / 7;
                for (j = 0; j < 3; j++) {
                    AddFIChargeArcBolt(g_randomSeed); /* frame interpolation */
                    work->firstColor.word = work->secondColor.word = work->baseColor.word;
                    work->secondColor.rgb.r -= 8;
                    work->secondColor.rgb.g -= 8;
                    work->secondColor.rgb.b -= 8;
                    direction = (j + self->phase) & 7;
                    work->boltAngles.x = 512 - (NEXT_RANDOM2() & 0x3ff) + ((direction < 4) ? 512 : 2560);
                    work->boltAngles.y = ((direction & 3) << 10) + 768 - (NEXT_RANDOM2() & 0x1ff);
                    work->boltAngles.z = 128 - (NEXT_RANDOM2() & 0xff);
                    work->matrix.words[0] = 4096;
                    work->matrix.words[1] = 0;
                    work->matrix.words[2] = 4096;
                    work->matrix.words[3] = 0;
                    work->matrix.words[4] = 4096;
                    work->matrix.matrix.translation[0] = 0;
                    work->matrix.matrix.translation[1] = 0;
                    work->matrix.matrix.translation[2] = 0;
                    RotMatrixYXZ_gte(&work->boltAngles, &work->matrix.matrix);
                    gte_SetRotMatrix(&work->matrix.matrix);
                    gte_SetTransMatrix(&work->matrix.matrix);
                    width = 2;
                    work->points.vertices[0].x = -width;
                    work->points.vertices[0].y = 0;
                    work->points.vertices[0].z = 32;
                    work->points.vertices[1].x = 0;
                    work->points.vertices[1].y = -width;
                    work->points.vertices[1].z = 32;
                    work->points.vertices[2].x = 0;
                    work->points.vertices[2].y = width;
                    work->points.vertices[2].z = 32;
                    work->points.vertices[3].x = width;
                    work->points.vertices[3].y = 0;
                    work->points.vertices[3].z = 32;
                    work->points.vertices[4].x = 0;
                    work->points.vertices[4].y = 0;
                    work->points.vertices[4].z = 32;
                    for (k = 0; k < 5; k++) {
                        gte_ldv0(&work->points.vertices[k]);
                        gte_rt();
                        gte_stlvnl(&work->workVector);
                        work->points.vertices[k].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
                        work->points.vertices[k].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
                        work->points.vertices[k].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
                    }
                    gte_SetRotMatrix(&g_viewMatrix);
                    gte_SetTransMatrix(&g_viewMatrix);
                    gte_ldv3(&work->points.vertices[0], &work->points.vertices[1], &work->points.vertices[2]);
                    gte_rtpt();
                    gte_ldv0(&work->points.vertices[3]);
                    gte_stsxy3(&work->screenPoints[0], &work->screenPoints[1], &work->screenPoints[2]);
                    gte_rtps();
                    gte_stsxy(&work->screenPoints[3]);
                    gte_avsz4();
                    gte_stotz(&work->previousDepth);
                    gte_ldv0(&work->points.vertices[4]);
                    gte_rtps();
                    gte_stsxy(&work->screenPoints[4]);
                    for (i = 0; i < 6; i++) {
                        NEXT_RANDOM2();
                        work->segmentAngles.x = ((128 - (g_randomSeed & 0xff)) >> (i >> 1)) + work->boltAngles.x;
                        NEXT_RANDOM2();
                        work->segmentAngles.y = ((64 - (g_randomSeed & 0x7f)) >> (i >> 1)) + work->boltAngles.y;
                        NEXT_RANDOM2();
                        work->segmentAngles.z = ((32 - (g_randomSeed & 0x3f)) >> (i >> 1)) + work->boltAngles.z;
                        work->matrix.words[0] = 4096;
                        work->matrix.words[1] = 0;
                        work->matrix.words[2] = 4096;
                        work->matrix.words[3] = 0;
                        work->matrix.words[4] = 4096;
                        work->matrix.matrix.translation[0] = 0;
                        work->matrix.matrix.translation[1] = 0;
                        work->matrix.matrix.translation[2] = 0;
                        RotMatrixYXZ_gte(&work->segmentAngles, &work->matrix.matrix);
                        gte_SetRotMatrix(&work->matrix.matrix);
                        gte_SetTransMatrix(&work->matrix.matrix);
                        if (i != 5) {
                            reach = (i + 1) * segmentLength - (NEXT_RANDOM2() & 0xf) + 40;
                        } else {
                            reach = boltLength;
                        }
                        width = (NEXT_RANDOM2() & 7) + 5 + i;
                        work->points.vertices[5].x = -width;
                        work->points.vertices[5].y = 0;
                        work->points.vertices[5].z = reach;
                        work->points.vertices[6].x = 0;
                        work->points.vertices[6].y = -width;
                        work->points.vertices[6].z = reach;
                        work->points.vertices[7].x = 0;
                        work->points.vertices[7].y = width;
                        work->points.vertices[7].z = reach;
                        work->points.vertices[8].x = width;
                        work->points.vertices[8].y = 0;
                        work->points.vertices[8].z = reach;
                        work->points.vertices[9].x = 0;
                        work->points.vertices[9].y = 0;
                        work->points.vertices[9].z = reach;
                        for (k = 5; k < 10; k++) {
                            gte_ldv0(&work->points.vertices[k]);
                            gte_rt();
                            gte_stlvnl(&work->workVector);
                            work->points.vertices[k].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
                            work->points.vertices[k].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
                            work->points.vertices[k].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
                        }
                        gte_SetRotMatrix(&g_viewMatrix);
                        gte_SetTransMatrix(&g_viewMatrix);
                        gte_ldv0(&work->points.vertices[9]);
                        gte_rtps();
                        gte_stsxy(&work->screenPoints[9]);
                        if (CHARGE_ARC_SCREEN_Y(4) < CHARGE_ARC_SCREEN_Y(9)) {
                            if (CHARGE_ARC_SCREEN_Y(4) > 240) {
                                goto next;
                            }
                        } else if (CHARGE_ARC_SCREEN_Y(4) < 0) {
                            goto next;
                        }
                        if (CHARGE_ARC_SCREEN_X(4) < CHARGE_ARC_SCREEN_X(9)) {
                            if (CHARGE_ARC_SCREEN_X(4) > 320) {
                                goto next;
                            }
                        } else if (CHARGE_ARC_SCREEN_X(4) < 0) {
                            goto next;
                        }
                        gte_ldv3(&work->points.vertices[5], &work->points.vertices[6], &work->points.vertices[7]);
                        gte_rtpt();
                        gte_ldv0(&work->points.vertices[8]);
                        gte_stsxy3(&work->screenPoints[5], &work->screenPoints[6], &work->screenPoints[7]);
                        gte_rtps();
                        gte_stsxy(&work->screenPoints[8]);
                        gte_avsz4();
                        gte_stotz(&work->segmentDepth);
                        work->averageDepth = (work->previousDepth + work->segmentDepth) >> 1;
                        if (work->averageDepth >= 1) {
                            packet = g_nextPacket;
                            setDrawTPage(packet, 1, 1, 0x3e);
                            packet[0] = PACKET_TAG(packet + 2, 1);
                            packet += 2;
                            CopyScreenPoint(&packet[2], &work->screenPoints[0]); /* frame interpolation */
                            CopyScreenPoint(&packet[4], &work->screenPoints[5]); /* frame interpolation */
                            CopyScreenPoint(&packet[6], &work->screenPoints[4]); /* frame interpolation */
                            CopyScreenPoint(&packet[8], &work->screenPoints[9]); /* frame interpolation */
                            packet[1] = 0x3a000000;
                            packet[3] = 0;
                            packet[5] = work->firstColor.word;
                            packet[7] = work->secondColor.word;
                            packet[0] = PACKET_TAG(packet + 9, 8);
                            packet += 9;
                            CopyScreenPoint(&packet[2], &work->screenPoints[4]); /* frame interpolation */
                            CopyScreenPoint(&packet[4], &work->screenPoints[9]); /* frame interpolation */
                            CopyScreenPoint(&packet[6], &work->screenPoints[3]); /* frame interpolation */
                            CopyScreenPoint(&packet[8], &work->screenPoints[8]); /* frame interpolation */
                            packet[1] = work->firstColor.word | 0x3a000000;
                            packet[3] = work->secondColor.word;
                            packet[5] = 0;
                            packet[7] = 0;
                            packet[0] = PACKET_TAG(packet + 9, 8);
                            packet += 9;
                            CopyScreenPoint(&packet[2], &work->screenPoints[1]); /* frame interpolation */
                            CopyScreenPoint(&packet[4], &work->screenPoints[6]); /* frame interpolation */
                            CopyScreenPoint(&packet[6], &work->screenPoints[4]); /* frame interpolation */
                            CopyScreenPoint(&packet[8], &work->screenPoints[9]); /* frame interpolation */
                            packet[1] = 0x3a000000;
                            packet[3] = 0;
                            packet[5] = work->firstColor.word;
                            packet[7] = work->secondColor.word;
                            packet[0] = PACKET_TAG(packet + 9, 8);
                            packet += 9;
                            CopyScreenPoint(&packet[2], &work->screenPoints[4]); /* frame interpolation */
                            CopyScreenPoint(&packet[4], &work->screenPoints[9]); /* frame interpolation */
                            CopyScreenPoint(&packet[6], &work->screenPoints[2]); /* frame interpolation */
                            CopyScreenPoint(&packet[8], &work->screenPoints[7]); /* frame interpolation */
                            packet[1] = work->firstColor.word | 0x3a000000;
                            packet[3] = work->secondColor.word;
                            packet[5] = 0;
                            packet[7] = 0;
                            packet[0] = g_orderingTable[work->averageDepth] | 0x8000000;
                            packet += 9;
                            g_orderingTable[work->averageDepth] = PACKET_ADDRESS(g_nextPacket);
                            g_nextPacket = packet;
                        }
                        CopyScreenPoint(&work->screenPoints[0], &work->screenPoints[5]); /* frame interpolation */
                        CopyScreenPoint(&work->screenPoints[1], &work->screenPoints[6]); /* frame interpolation */
                        CopyScreenPoint(&work->screenPoints[2], &work->screenPoints[7]); /* frame interpolation */
                        CopyScreenPoint(&work->screenPoints[3], &work->screenPoints[8]); /* frame interpolation */
                        CopyScreenPoint(&work->screenPoints[4], &work->screenPoints[9]); /* frame interpolation */
                        work->previousDepth = work->segmentDepth;
                        work->firstColor.word = work->secondColor.word;
                        work->secondColor.rgb.r -= 8;
                        work->secondColor.rgb.g -= 8;
                        work->secondColor.rgb.b -= 8;
                    }
                    work->matrix.words[0] = 4096;
                    work->matrix.words[1] = 0;
                    work->matrix.words[2] = 4096;
                    work->matrix.words[3] = 0;
                    work->matrix.words[4] = 4096;
                    work->matrix.matrix.translation[0] = 0;
                    work->matrix.matrix.translation[1] = 0;
                    work->matrix.matrix.translation[2] = 0;
                    RotMatrixYXZ_gte(&work->segmentAngles, &work->matrix.matrix);
                    gte_SetRotMatrix(&work->matrix.matrix);
                    gte_SetTransMatrix(&work->matrix.matrix);
                    work->nextRingVertex.z = 0;
                    work->firstRingVertex.z = 0;
                    work->points.vertices[1] = work->points.vertices[3] = work->points.vertices[9];
                    for (i = 0; i < 8; i++) {
                        gte_SetRotMatrix(&work->matrix.matrix);
                        gte_SetTransMatrix(&work->matrix.matrix);
                        if (i == 0) {
                            work->firstRingVertex.x = g_cosTable64[0] >> 6;
                            work->firstRingVertex.y = -(g_sinTable64[0] >> 6);
                            gte_ldv0(&work->firstRingVertex);
                            gte_rt();
                            work->nextRingVertex.x = g_cosTable64[8] >> 6;
                            work->nextRingVertex.y = -(g_sinTable64[8] >> 6);
                            gte_stlvnl(&work->workVector);
                            work->points.vertices[0].x = (short)work->workVector.x + work->points.vertices[1].x;
                            work->points.vertices[0].y = (short)work->workVector.y + work->points.vertices[1].y;
                            work->points.vertices[0].z = (short)work->workVector.z + work->points.vertices[1].z;
                            gte_ldv0(&work->nextRingVertex);
                            gte_rt();
                            gte_stlvnl(&work->workVector);
                            work->points.vertices[2].x = (short)work->workVector.x + work->points.vertices[1].x;
                            work->points.vertices[2].y = (short)work->workVector.y + work->points.vertices[1].y;
                            work->points.vertices[2].z = (short)work->workVector.z + work->points.vertices[1].z;
                            gte_SetRotMatrix(&g_viewMatrix);
                            gte_SetTransMatrix(&g_viewMatrix);
                            gte_ldv3c(work->points.vertices);
                            gte_rtpt();
                        } else {
                            work->nextRingVertex.x = g_cosTable64[((i + 1) * 8) & 0x3f] >> 6;
                            work->nextRingVertex.y = -(g_sinTable64[((i + 1) * 8) & 0x3f] >> 6);
                            gte_ldv0(&work->nextRingVertex);
                            gte_rt();
                            gte_stlvnl(&work->workVector);
                            work->points.vertices[2].x = (short)work->workVector.x + work->points.vertices[1].x;
                            work->points.vertices[2].y = (short)work->workVector.y + work->points.vertices[1].y;
                            work->points.vertices[2].z = (short)work->workVector.z + work->points.vertices[1].z;
                            gte_SetRotMatrix(&g_viewMatrix);
                            gte_SetTransMatrix(&g_viewMatrix);
                            gte_ldv0(&work->points.vertices[2]);
                            gte_rtps();
                        }
                        gte_ldv0(&work->points.vertices[3]);
                        gte_stsxy3(&work->screenPoints[0], &work->screenPoints[1], &work->screenPoints[2]);
                        gte_rtps();
                        gte_stsxy(&work->screenPoints[3]);
                        gte_avsz4();
                        gte_stotz(&work->previousDepth);
                        if (work->previousDepth >= 1) {
                            packet = g_nextPacket;
                            setDrawTPage(packet, 1, 1, 0x3e);
                            packet[0] = PACKET_TAG(packet + 2, 1);
                            packet += 2;
                            CopyScreenPoint(&packet[2], &work->screenPoints[0]); /* frame interpolation */
                            CopyScreenPoint(&packet[4], &work->screenPoints[1]); /* frame interpolation */
                            CopyScreenPoint(&packet[6], &work->screenPoints[2]); /* frame interpolation */
                            packet[1] = 0x32000000;
                            packet[3] = work->glowColor.word;
                            packet[5] = 0;
                            packet[0] = g_orderingTable[work->previousDepth] | 0x6000000;
                            firstPacket = g_nextPacket;
                            packet += 7;
                            g_nextPacket = packet;
                            g_orderingTable[work->previousDepth] = PACKET_ADDRESS(firstPacket);
                        }
                    }
                next:;
                }
                NEXT_RANDOM2();
                if ((g_randomSeed & 3) == 0) {
                    work->workVector.x = self->position.x << 16;
                    work->workVector.y = self->position.y << 16;
                    work->workVector.z = self->position.z << 16;
                    PlaySoundAt(SOUND_FINGERII_CHARGE_ARC, (EntityPosition *)&work->workVector);
                }
            }
            work->glowColor.rgb.r >>= 1;
            work->glowColor.rgb.g >>= 1;
            work->glowColor.rgb.b >>= 1;
            if (self->state == 0) {
                fade = 8 - self->subPhase;
                work->glowColor.rgb.r = work->glowColor.rgb.r * fade / 8;
                work->glowColor.rgb.g = work->glowColor.rgb.g * fade / 8;
                work->glowColor.rgb.b = work->glowColor.rgb.b * fade / 8;
            } else if (self->state == 3) {
                work->glowColor.rgb.r = (uint32_t)(work->glowColor.rgb.r * self->subPhase) >> 3;
                work->glowColor.rgb.g = (uint32_t)(work->glowColor.rgb.g * self->subPhase) >> 3;
                work->glowColor.rgb.b = (uint32_t)(work->glowColor.rgb.b * self->subPhase) >> 3;
            }
            boltLength = ((signed char)self->spawn.settings.spawnSetting4 + 2) * 16;
            work->matrix.words[0] = 4096;
            work->matrix.words[1] = 0;
            work->matrix.words[2] = 4096;
            work->matrix.words[3] = 0;
            work->matrix.words[4] = 4096;
            work->matrix.matrix.translation[0] = 0;
            work->matrix.matrix.translation[1] = 0;
            work->matrix.matrix.translation[2] = 0;
            work->boltAngles.x = g_cameraState.rotation.angles.pitch;
            work->boltAngles.y = g_cameraState.rotation.angles.yaw;
            work->boltAngles.z = (NEXT_RANDOM2() * 2) & 0xfff;
            RotMatrixYXZ(&work->boltAngles, &work->matrix.matrix);
            FIChargeArcsBall(boltLength, &work->boltAngles, work->glowColor.word); /* frame interpolation */
            work->nextRingVertex.z = 0;
            work->firstRingVertex.z = 0;
            work->points.vertices[1].x = (work->points.vertices + 3)->x = self->position.x << g_mapScaleShift;
            work->points.vertices[1].y = (work->points.vertices + 3)->y = self->position.y << g_mapScaleShift;
            work->points.vertices[1].z = (work->points.vertices + 3)->z = self->position.z << g_mapScaleShift;
            gte_SetRotMatrix(&work->matrix.matrix);
            gte_SetTransMatrix(&work->matrix.matrix);
            work->points.vertices[0].x = 0;
            work->points.vertices[0].y = 0;
            work->points.vertices[0].z = -280;
            gte_ldv0(work->points.vertices);
            gte_rt();
            gte_stlvnl(&work->workVector);
            work->points.vertices[0].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
            work->points.vertices[0].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
            work->points.vertices[0].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv0(work->points.vertices);
            gte_rtps();
            gte_stszotz(&work->segmentDepth);
            for (j = 0; j < 16; j++) {
                gte_SetRotMatrix(&work->matrix.matrix);
                gte_SetTransMatrix(&work->matrix.matrix);
                if (j == 0) {
                    work->firstRingVertex.x = g_cosTable64[0] * boltLength >> 12;
                    work->firstRingVertex.y = -(g_sinTable64[0] * boltLength >> 12);
                    gte_ldv0(&work->firstRingVertex);
                    gte_rt();
                    work->nextRingVertex.x = g_cosTable64[4] * boltLength >> 12;
                    work->nextRingVertex.y = -(g_sinTable64[4] * boltLength >> 12);
                    gte_stlvnl(&work->workVector);
                    work->points.vertices[0].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
                    work->points.vertices[0].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
                    work->points.vertices[0].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
                    gte_ldv0(&work->nextRingVertex);
                    gte_rt();
                    gte_stlvnl(&work->workVector);
                    work->points.vertices[2].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
                    work->points.vertices[2].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
                    work->points.vertices[2].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
                    gte_SetRotMatrix(&g_viewMatrix);
                    gte_SetTransMatrix(&g_viewMatrix);
                    gte_ldv3c(work->points.vertices);
                    gte_rtpt();
                } else {
                    work->nextRingVertex.x = g_cosTable64[((j + 1) * 4) & 0x3f] * boltLength >> 12;
                    work->nextRingVertex.y = -(g_sinTable64[((j + 1) * 4) & 0x3f] * boltLength >> 12);
                    gte_ldv0(&work->nextRingVertex);
                    gte_rt();
                    gte_stlvnl(&work->workVector);
                    work->points.vertices[2].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
                    work->points.vertices[2].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
                    work->points.vertices[2].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
                    gte_SetRotMatrix(&g_viewMatrix);
                    gte_SetTransMatrix(&g_viewMatrix);
                    gte_ldv0(&work->points.vertices[2]);
                    gte_rtps();
                }
                gte_ldv0(&work->points.vertices[3]);
                gte_stsxy3(&work->screenPoints[0], &work->screenPoints[1], &work->screenPoints[2]);
                gte_rtps();
                gte_stsxy(&work->screenPoints[3]);
                gte_avsz4();
                gte_stotz(&work->previousDepth);
                work->previousDepth = (work->previousDepth + work->segmentDepth) >> 1;
                if (work->previousDepth >= 1) {
                    packet = g_nextPacket;
                    setDrawTPage(packet, 1, 1, 0x3e);
                    packet[0] = PACKET_TAG(packet + 2, 1);
                    packet += 2;
                    CHARGE_ARC_SCREEN_X(4) = (CHARGE_ARC_SCREEN_X(0) * 15 + CHARGE_ARC_SCREEN_X(1)) >> 4;
                    CHARGE_ARC_SCREEN_Y(4) = (CHARGE_ARC_SCREEN_Y(0) * 15 + CHARGE_ARC_SCREEN_Y(1)) >> 4;
                    CHARGE_ARC_SCREEN_X(5) = (CHARGE_ARC_SCREEN_X(2) * 15 + CHARGE_ARC_SCREEN_X(3)) >> 4;
                    CHARGE_ARC_SCREEN_Y(5) = (CHARGE_ARC_SCREEN_Y(2) * 15 + CHARGE_ARC_SCREEN_Y(3)) >> 4;
                    CopyScreenPoint(&packet[2], &work->screenPoints[0]); /* frame interpolation */
                    HOOK_CORNER_BETWEEN(packet, 1, &work->screenPoints[0], 1, 16); /* frame interpolation */
                    HOOK_CORNER_BETWEEN(packet, 3, &work->screenPoints[2], 1, 16); /* frame interpolation */
                    packet[4] = work->screenPoints[4];
                    CopyScreenPoint(&packet[6], &work->screenPoints[2]); /* frame interpolation */
                    packet[8] = work->screenPoints[5];
                    packet[1] = 0x3a000000;
                    packet[3] = work->glowColor.word;
                    packet[5] = 0;
                    packet[7] = work->glowColor.word;
                    packet[0] = PACKET_TAG(packet + 9, 8);
                    packet += 9;
                    packet[2] = work->screenPoints[4];
                    CopyScreenPoint(&packet[4], &work->screenPoints[1]); /* frame interpolation */
                    HOOK_CORNER_BETWEEN(packet, 0, &work->screenPoints[0], 1, 16); /* frame interpolation */
                    HOOK_CORNER_BETWEEN(packet, 2, &work->screenPoints[2], 1, 16); /* frame interpolation */
                    packet[6] = work->screenPoints[5];
                    packet[1] = work->glowColor.word | 0x32000000;
                    packet[3] = 0;
                    packet[5] = work->glowColor.word;
                    packet[0] = g_orderingTable[work->previousDepth] | 0x6000000;
                    g_orderingTable[work->previousDepth] = PACKET_ADDRESS(g_nextPacket);
                    packet += 7;
                    g_nextPacket = packet;
                }
            }
        }
    }
    EndFIChargeArcs(); /* frame interpolation */
    if (self->state == 1 || self->state == 2) {
        AddHitSphere(&self->position.x, HIT_RECORD_DATA(self),
                     (self->index << 24) | 0x680000 | ((signed char)self->spawn.settings.spawnSetting4 << 2),
                     self->extra.damage | HIT_ATTACK);
        HIT_RECORD_DATA(self)->flags = 0;
        HIT_RECORD_DATA(self)->x = self->position.x;
        HIT_RECORD_DATA(self)->z = self->position.z;
    }
    state = self->state;
    self->phase++;
    if (state == 2) {
        if ((signed char)self->spawn.settings.spawnSetting == 0) {
            self->state = 3;
            self->step = 0;
        }
    } else if (self->subPhase == 0) {
        self->state = state + 1;
        self->step = 0;
    } else {
        if (state == 1) {
            self->spawn.settings.spawnSetting4 += 2;
        }
        self->subPhase--;
    }
    if (self->state == 4) {
        RemoveUnit(self);
    } else {
        self->spawn.settings.spawnSetting = 0;
    }
}
