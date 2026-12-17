#include "ps1_libgte.h"
#include "animation_playback.h"
#include "blitzkrieg_missile_aim.h"
#include "callbacks_entity.h"
#include "camera_orbit.h"
#include "colors.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "map_render_state.h"
#include "packet_tags.h"
#include "player.h"
#include "rainbow_draw.h"
#include "random.h"
#include "scalar_types.h"
#include "screen_fade_tasks.h"
#include "state_tables.h"
#include <INLINE_C.H>
void BlitzkriegThrownGoods_SpinAndDrawRing();


/* 0x800F81F4 */
void BlitzkriegThrownGoods_StartWithRandomAngle(Model *self)
{
    uint8_t oldFlags;
    uint32_t seed;
    oldFlags = self->flags;
    ENTITY_START_STATE(self, 1);
    self->flags = oldFlags & ~ENTITY_VISIBLE;
    seed = NEXT_RANDOM2();
    self->travelHeadingData.spinAngle = seed & 0xfff;
    BlitzkriegThrownGoods_SpinAndDrawRing(self);
}

#define HORIZONTAL_RING_BLUE_COLOR 0x802020
#define HORIZONTAL_RING_FADE_COLOR 0x806060

/* 0x800F83A4 */
void DrawHorizontalRing(Model *model)
{
    SVECTOR rimPoints[18];
    ScreenPoint scr[18];
    RainbowPoint center[2];
    int a, i;
    int z;
    uint32_t *orderingTable, *packet;
    uint32_t c0, c1;
    int lightningHeadColor, lightningFarColor, lightningNearColor, lightningTipColor;
    int k;
    int radius;
    uint32_t *seed;
    uint32_t seedXor;
    const int16_t *cosine, *sine;
    g_blitzkriegRotatedPoint.x = model->position.components.x.parts.units;
    g_blitzkriegRotatedPoint.y = model->position.components.y.parts.units;
    g_blitzkriegRotatedPoint.z = model->position.components.z.parts.units;
    for (i = 0; i < 8; i++) {
        g_workPoint.point.z = (rcossin_tbl + 1)[(model->travelHeadingData.spinAngle + (i << 8) & 0xfff) * 2] *
                                  model->spawn.values.spawnValue >>
                              12;
        g_workPoint.point.x =
            rcossin_tbl[(model->travelHeadingData.spinAngle + (i << 8) & 0xfff) * 2] * model->spawn.values.spawnValue >>
            12;
        rimPoints[i].x = g_workPoint.point.x;
        rimPoints[i].y = 0;
        rimPoints[i].z = g_workPoint.point.z;
        rimPoints[i + 8].x = -g_workPoint.point.x;
        rimPoints[i + 8].y = 0;
        rimPoints[i + 8].z = -g_workPoint.point.z;
    }
    rimPoints[16] = rimPoints[0];
    MulMatrix0(&g_viewMatrix, &model->matrix, &g_modelViewMatrix);
    ApplyMatrix(&g_viewMatrix, &g_blitzkriegRotatedPoint, &g_workVector);
    g_modelViewMatrix.translation[0] = g_viewMatrix.translation[0] + g_workVector.x;
    g_modelViewMatrix.translation[1] = g_viewMatrix.translation[1] + g_workVector.y;
    g_modelViewMatrix.translation[2] = g_viewMatrix.translation[2] + g_workVector.z;
    SetRotMatrix(&g_modelViewMatrix);
    SetTransMatrix(&g_modelViewMatrix);
    g_workPoint.point.x = 0;
    g_workPoint.point.y = 0;
    g_workPoint.point.z = 0;
    gte_ldv0(&g_workPoint.point);
    gte_rtps();
    gte_stflg(&a);
    if (a >= 0) {
        gte_stsxy(center);
        gte_stszotz(&z);
        if (z <= (int)g_drawDistance && z >= (int)g_nearDrawDistance) {
            orderingTable = g_orderingTable + z;
            for (i = 0; i < 17; i += 3) {
                gte_ldv3c(&rimPoints[i]);
                gte_rtpt();
                gte_stflg(&a);
                gte_stsxy3c(&scr[i]);
            }
            CopyScreenPoint(&scr[16], &scr[0]); /* frame interpolation */
            packet = g_nextPacket;
            for (i = 0; i < 16; i++) {
                k = i & 7;
                if (k == 0) {
                    c0 = HORIZONTAL_RING_BLUE_COLOR;
                    c1 = COLOR_NEUTRAL;
                } else if (k == 1) {
                    c0 = COLOR_NEUTRAL;
                    c1 = COLOR_NEUTRAL;
                } else if (k == 2) {
                    c0 = COLOR_NEUTRAL;
                    c1 = HORIZONTAL_RING_BLUE_COLOR;
                } else {
                    c0 = HORIZONTAL_RING_BLUE_COLOR;
                    c1 = HORIZONTAL_RING_BLUE_COLOR;
                }
                packet[1] = c0 | 0x3a000000;
                packet[3] = c1;
                packet[5] = c0;
                packet[7] = c1;
                CopyScreenPoint(&packet[2], &scr[i]); /* frame interpolation */
                CopyScreenPoint(&packet[4], &scr[i + 1]); /* frame interpolation */
                CopyScreenPoint(&packet[6], &center[0].packed); /* frame interpolation */
                CopyScreenPoint(&packet[8], &center[0].packed); /* frame interpolation */
                packet[0] = *orderingTable | 0x8000000;
                *orderingTable = PACKET_ADDRESS(packet);
                packet += 9;
            }
            radius = ProjectRenderVector(&g_blitzkriegRotatedPoint.x, model->spawn.values.spawnValue, (short *)&i);
            radius >>= 1;
            seed = &g_randomSeed;
            seedXor = RANDOM_SEED_XOR;
            cosine = rcossin_tbl + 1;
            sine = cosine - 1;
            lightningHeadColor = 0x5ec09090;
            lightningNearColor = HORIZONTAL_RING_FADE_COLOR;
            lightningFarColor = 0x403030;
            lightningTipColor = 0;
            for (i = 0; i < 4; i++) {
                a = (*seed = (*seed * 2 + (*seed >> 31) + 1) ^ seedXor) & 0xfff;
                scr[0].x = (cosine[(a & 0xfff) * 2] * radius >> 12) + center[0].components.x;
                scr[0].y = (sine[(a & 0xfff) * 2] * radius >> 12) + center[0].components.y;
                a += ((*seed >> 12) & 0x7ff) - 1024;
                scr[1].x = (cosine[(a & 0xfff) * 2] * radius >> 12) + scr[0].x;
                scr[1].y = (sine[(a & 0xfff) * 2] * radius >> 12) + scr[0].y;
                a += ((*seed = (*seed * 2 + (*seed >> 31) + 1) ^ seedXor) & 0x7ff) - 1024;
                scr[2].x = (cosine[(a & 0xfff) * 2] * radius >> 12) + scr[1].x;
                scr[2].y = (sine[(a & 0xfff) * 2] * radius >> 12) + scr[1].y;
                a += ((*seed >> 11) & 0x7ff) - 1024;
                scr[3].x = (cosine[(a & 0xfff) * 2] * radius >> 12) + scr[2].x;
                scr[3].y = (sine[(a & 0xfff) * 2] * radius >> 12) + scr[2].y;
                PRIM_RGBC((LINE_G4 *)packet) = lightningHeadColor;
                PRIM_VERTEX_COLOR((LINE_G4 *)packet, 1) = lightningNearColor;
                PRIM_VERTEX_COLOR((LINE_G4 *)packet, 2) = lightningFarColor;
                PRIM_VERTEX_COLOR((LINE_G4 *)packet, 3) = lightningTipColor;
                PRIM_XY((LINE_G4 *)packet, 0) = *(uint32_t *)&scr[0];
                PRIM_XY((LINE_G4 *)packet, 1) = *(uint32_t *)&scr[1];
                PRIM_XY((LINE_G4 *)packet, 2) = *(uint32_t *)&scr[2];
                PRIM_XY((LINE_G4 *)packet, 3) = *(uint32_t *)&scr[3];
                HookCornersMadeFrom(packet, 15, center); /* frame interpolation */
                ((LINE_G4 *)packet)->pad = 0x55555555;
                packet[0] = *orderingTable | 0x9000000;
                *orderingTable = PACKET_ADDRESS(packet);
                packet += 10;
            }
            ((PacketLinkTag *)packet)->len = 1;
            packet[1] = GPU_DRAW_MODE(0x3e, 1, 1);
            packet[0] = *orderingTable | 0x1000000;
            *orderingTable = PACKET_ADDRESS(packet);
            packet += 2;
            g_nextPacket = packet;
        }
    }
}
