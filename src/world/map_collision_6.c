#include "model_matrix_work.h"
#include "frame_counter.h"
#include "ps1_libc.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "angles.h"
#include "animation_playback.h"
#include "electric_ball.h"
#include "item_ids.h"
#include "lock_on_reticle.h"
#include "libgte.h"
#include "libgpu.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "sine_cosine_table.h"
#include "sky_effects.h"
#include "weapon_functions.h"
#include <INLINE_C.H>

/* 0x8003BC68 */
void DrawLockOnReticle(void)
{
    Player *player = &g_player;
    VECTOR viewPoint;
    ModelPartMatrixCopy *matrix;
    EntityPosition playerPoint;
    SVECTOR points[3];
    SVECTOR sxy;
    int flag;
    int lockOnTimer;
    int shift;
    int endAngle;
    if (player->lockOnIndex != 0 && g_eventSceneFlags == 0) {
        lockOnTimer = player->lockOnSoundTimer;
        if (lockOnTimer <= 0) {
            points[0].x = player->lockOnAimPoint.x << g_mapScaleShift;
            points[0].y = player->lockOnAimPoint.y << g_mapScaleShift;
            points[0].z = player->lockOnAimPoint.z << g_mapScaleShift;
        } else {
            points[0].x =
                (player->lockOnAimPoint.x + lockOnTimer * (g_cameraState.position.x - player->lockOnAimPoint.x) / 8)
                << g_mapScaleShift;
            points[0].y =
                (player->lockOnAimPoint.y + lockOnTimer * (g_cameraState.position.y - player->lockOnAimPoint.y) / 8)
                << g_mapScaleShift;
            points[0].z =
                (player->lockOnAimPoint.z + lockOnTimer * (g_cameraState.position.z - player->lockOnAimPoint.z) / 8)
                << g_mapScaleShift;
        }
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        gte_ldv0(&points[0]);
        gte_rt();
        gte_stlvnl(&viewPoint);
        if (viewPoint.z <= g_pointDrawDistance * 4 && viewPoint.z >= 48) {
            gte_rtps_b();
            gte_stflg(&flag);
            if (flag >= 0) {
                gte_stsxy(&sxy);
                if (IN_WIDE_RANGE(sxy.x, 352, 1024) && (uint16_t)(sxy.y + 136) <= 1024) { /* widescreen */
                    uint32_t colorMask;
                    uint32_t mode;
                    uint32_t color;
                    int outerRadius;
                    int innerRadius;
                    int angle;
                    uint32_t tag;
                    uint32_t *start;
                    EffectPacket *effectPacket;
                    uint32_t *packet;
                    uint32_t *ot;
                    ReticlePiece *piece;
                    int i;
                    int startAngle;
                    uint32_t outerColor;
                    shift = g_mapScaleShift + 16;
                    playerPoint.x.value = player->lockOnAimPoint.x << shift;
                    playerPoint.y.value = player->lockOnAimPoint.y << shift;
                    playerPoint.z.value = player->lockOnAimPoint.z << shift;
                    /* Out of buster range, the mask keeps only the red part of the color. */
                    colorMask = GetDistance3D(&player->position.coordinates, &playerPoint) >
                                        GetWeaponRange(player, ITEM_MEGA_BUSTER) * 128 + 64
                                    ? 0xff
                                    : 0xffff;
                    piece = g_specialWeaponReticlePieces;
                    tag = (g_frameCounter & 0x1f) << 17;
                    start = g_nextPacket;
                    packet = start;
                    effectPacket = (EffectPacket *)g_nextEffectPacket;
                    if (player->specialWeaponMode) {
                        for (i = 0; i < 8; i++, piece++) {
                            color = piece->color;
                            outerColor = piece->outerColor;
                            if (lockOnTimer > 0) {
                                color >>= 2;
                                outerColor >>= 2;
                            }
                            effectPacket->c = color | 0xf0000000;
                            memcpy(&effectPacket->xy, &points[0], sizeof(effectPacket->xy));
                            effectPacket->mode = outerColor | 0x22000000;
                            FIEffectColorsJumped(effectPacket, 1); /* frame interpolation */
                            effectPacket->z = (uint16_t)points[0].z | 0x1000000;
                            effectPacket->tex = piece->innerSize | piece->size << 16;
                            effectPacket->tag = (piece->startAngle | piece->endAngle << 8) | tag;
                            effectPacket++;
                        }
                        g_nextEffectPacket = (uint32_t *)effectPacket;
                        innerRadius = 112;
                        outerRadius = 144;
                        if (lockOnTimer > 0) {
                            mode = 0xe1000260;
                            color = colorMask & 0xa0a0;
                        } else {
                            mode = 0xe1000220;
                            color = colorMask & 0xe0e0;
                        }
                    } else {
                        innerRadius = 96;
                        outerRadius = 128;
                        if (lockOnTimer > 0) {
                            mode = 0xe1000260;
                            color = 0xa0a000;
                        } else {
                            mode = 0xe1000220;
                            color = 0xe0e000;
                        }
                    }
                    FILockOnArrows(&points[0], innerRadius, outerRadius, mode, color, start); /* frame interpolation */
                    matrix = (ModelPartMatrixCopy *)&g_modelViewMatrix;
                    matrix->copy.v[0] = 4096;
                    matrix->copy.v[1] = 0;
                    matrix->copy.v[2] = 4096;
                    matrix->copy.v[3] = 0;
                    matrix->copy.v[4] = 4096;
                    matrix->copy.v[5] = 0;
                    matrix->copy.v[6] = 0;
                    matrix->copy.v[7] = 0;
                    gte_SetRotMatrix(&matrix->matrix);
                    gte_SetTransMatrix(&matrix->matrix);
                    for (i = 0; i < 4; i++) {
                        ((DR_TPAGE *)packet)->code[0] = mode;
                        ((DR_TPAGE *)packet)->tag = PACKET_TAG(packet + 2, 1);
                        packet += 2;
                        angle = i << 10;
                        startAngle = angle - 112;
                        endAngle = angle + 112;
                        shift = 12 - g_mapScaleShift;
                        points[0].x = (outerRadius * g_sinCosPairs[startAngle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[0].y = (outerRadius * g_sinCosPairs[startAngle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        points[1].x = (innerRadius * g_sinCosPairs[angle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[1].y = (innerRadius * g_sinCosPairs[angle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        points[2].x = (outerRadius * g_sinCosPairs[angle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[2].y = (outerRadius * g_sinCosPairs[angle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        points[2].z = viewPoint.z;
                        points[1].z = viewPoint.z;
                        points[0].z = viewPoint.z;
                        gte_ldv3c(points);
                        gte_rtpt();
                        GPU_PACKET_FIELD(packet, POLY_G4, r0) = color | 0x3a000000;
                        GPU_PACKET_FIELD(packet, POLY_G4, r1) = color;
                        GPU_PACKET_FIELD(packet, POLY_G4, r2) = color;
                        GPU_PACKET_FIELD(packet, POLY_G4, r3) = color;
                        gte_stsxy3_g4(packet);
                        points[0].x = (outerRadius * g_sinCosPairs[endAngle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[0].y = (outerRadius * g_sinCosPairs[endAngle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        gte_ldv0(&points[0]);
                        gte_rtps();
                        packet[0] = PACKET_TAG(packet + 9, 8);
                        gte_stsxy(&packet[8]);
                        packet += 9;
                    }
                    g_nextPacket = packet;
                    ot = &g_orderingTable[1];
                    packet[-9] = *ot | 0x8000000;
                    *ot = PACKET_ADDRESS(start);
                }
            }
        }
    }
}
