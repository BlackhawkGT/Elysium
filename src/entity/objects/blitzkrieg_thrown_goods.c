#include "angles.h"
#include "animation_playback.h"
#include "animation_pose_build.h"
#include "blitzkrieg_missile_aim.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera_orbit.h"
#include "character_functions.h"
#include "colors.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"
#include "hit_record.h"
#include "map_piece.h"
#include "map_render_state.h"
#include "object_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "rainbow_draw.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "screen_fade_tasks.h"
#include "sera.h"
#include "ps1_libgte.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "thrown_goods_spin_work.h"
#include "world_functions.h"
#include <INLINE_C.H>

/* 0x800F8320 */
void SetBlitzkriegThrownGoodsHitSphere(Model *self)
{
    HitRecord *hitResult = g_thrownGoodsData;
    hitResult->x = self->previousPosition.x.parts.units;
    hitResult->z = self->previousPosition.z.parts.units;
    hitResult->flags = 0;
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.parts.x, hitResult,
                 ((unsigned)self->index << 24) | (HIT_CLASS_ENEMY_ATTACK | HIT_NO_LOCK_ON | 8),
                 self->spawn.settings.spawnSetting | 0xff900000);
}

/* 0x800F7ED0 */
void BlitzkriegThrownGoods_Init(Model *self)
{
    int attached;
    uint32_t random;
    uint16_t pitch;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = &g_thrownGoodsCollisionShape;
    self->extraCollisionShapeCount = 0;
    self->flags |= ENTITY_VISIBLE;
    self->entityCollision = 0;
    self->extraCollisionShapes = 0;
    random = NEXT_RANDOM_SEED2(g_randomSeed);
    pitch = random & ANGLE_MASK;
    g_randomSeed = random;
    self->pitchSpeed = pitch;
    self->turnSpeed = (random >> 12) & ANGLE_MASK;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F8254 */
void BlitzkriegThrownGoods_SpinAndDrawRing(Model *self)
{
    ((ThrownGoodsSpinWork *)&self->velocity)->phase += 291;
    DrawHorizontalRing(self);
}

/* 0x800F8154 */
void BlitzkriegThrownGoods_PuffAndRemove(Model *self)
{
    Unit *puff;
    uint32_t seed;
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 0;
        puff->spawnFlags |= 5;
        puff->variant = 3;
        puff->position.x = self->position.components.x.parts.units;
        puff->position.y = self->position.components.y.parts.units;
        puff->position.z = self->position.components.z.parts.units;
        seed = NEXT_RANDOM2();
        puff->spawn.values.spawnValue = (seed & 0x1f) + 32;
    }
    RemoveModel(self);
}

/* 0x800F8280 */
void BlitzkriegThrownGoods_RingPuffAndRemove(Model *self)
{
    Unit *puff;
    uint32_t seed;
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 0;
        puff->spawnFlags |= 5;
        puff->variant = 3;
        puff->position.x = self->position.components.x.parts.units;
        puff->position.y = self->position.components.y.parts.units;
        puff->position.z = self->position.components.z.parts.units;
        seed = NEXT_RANDOM2();
        puff->spawn.values.spawnValue = (seed & 0x1f) + 32;
    }
    RemoveModel(self);
}

extern ModelFunc *g_blitzkriegThrownGoodsStates[];

/* 0x800F7E38 */
void UpdateBlitzkriegThrownGoods(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_thrownGoodsData = (HitRecord *)&self->data;
    g_blitzkriegThrownGoodsStates[self->subtype][self->state](self);
}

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

/* 0x800F7F90 */
void BlitzkriegThrownGoods_TumbleAndBounce(Model *self)
{
    Unit *puff;
    int collision;
    EntityRotation angles; /* Only the heading is used. */
    uint32_t seed;
    if ((g_thrownGoodsData->flags & (HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
        ENTITY_START_STATE(self, 2);
        self->flags &= ~ENTITY_VISIBLE;
        return;
    }
    self->rotation.pitch += self->pitchSpeed;
    self->rotation.roll += self->turnSpeed;
    self->velocity.y += self->acceleration.y;
    {
        ResidualVector step = MakeHeadingVectorXZ(self->rotation.heading, (short)-self->velocity.z);
        g_workPoint.parts = step;
    }
    self->position.components.x.value += g_workPoint.parts.x * 4096;
    self->position.components.y.value += self->velocity.y * 4096;
    self->position.components.z.value += g_workPoint.parts.z * 4096;
    if (TestEntityMapCollision(self) < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((collision & COLLISION_FLOOR) != 0) {
            ENTITY_START_STATE(self, 2);
            self->flags &= ~ENTITY_VISIBLE;
            return;
        }
        angles.heading = self->rotation.heading;
        ReflectAnglesOnCollision(&angles, collision);
        self->rotation.heading = angles.heading;
        puff = CreateCommonUnit();
        if (puff != 0) {
            puff->flags = 1;
            puff->type = 0;
            puff->spawnFlags |= 5;
            puff->variant = 3;
            puff->position.x = self->position.components.x.parts.units;
            puff->position.y = self->position.components.y.parts.units;
            puff->position.z = self->position.components.z.parts.units;
            seed = NEXT_RANDOM2();
            puff->spawn.values.spawnValue = (seed & 0x1f) + 32;
        }
    }
    SetBlitzkriegThrownGoodsHitSphere(self);
}
