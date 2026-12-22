#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_helpers.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "homing_orb_collision.h"
#include "hover_gustaff_lock_on.h"
#include "hover_gustaff_missile_calls.h"
#include "hover_gustaff_missile_data.h"
#include "janfoden_bomb.h"
#include "map_piece.h"
#include "model_matrix_work.h"
#include "packet_tags.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "screen_fade_tasks.h"
#include "sky_effects.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "state_tables.h"
#include "world_units.h"
#include <INLINE_C.H>

/* 0x800F6908 */
CollisionShape g_wojigaironHomingOrbCollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x80106FB8 */
CollisionShape g_hoverGustaffLockOnCollisionShape = { -96, 96, -64, 0, -96, 96 };

/* 0x800EDD04 */
void WojigaironHomingOrb_Init(SceneObject *self)
{
    EntityPosition target;
    HomingOrbData *data = (HomingOrbData *)&self->data;

    target.x.value = g_player.position.components.x.value;
    target.y.value = g_player.position.components.y.value - WORLD_UNITS(128);
    target.z.value = g_player.position.components.z.value;
    data->distance = GetDistanceXZ(&target, &self->position.coordinates);
    data->hit.flags = 0;
    data->timer = 400;
    data->frame = 0;
    data->speed = self->velocity.z;
    data->spin = 0;
    data->brightness = -128;
    data->fade = 128;
    self->collisionShape = &g_wojigaironHomingOrbCollisionShape;
    self->spawn.values.spawnValue2 = 0;
    QueueTintedQuadAtObject(self);
    self->state = 1;
    data->waveStep = NEXT_RANDOM2() & 0xbf;
}

/* 0x800FAF48 */
void HoverGustaffLockOn_DrawNearPlayerForTime(SceneObject *self)
{
    HoverGustaffLockOnData *data = HOVER_GUSTAFF_LOCK_ON_DATA(self);
    HoverGustaffLockOn_DrawNearPlayer(self);
    --data->timer;
    if (!data->timer)
        self->state = 3;
}

/* 0x800FB030 */
void HoverGustaffLockOn_DrawNearPlayer(SceneObject *self)
{
    LongVector projected;
    LongVector scaledPosition;
    PaddedShortVector vertices[3];
    ScreenPoint screen;
    EntityPosition position;
    int flags;
    uint32_t *packet, *firstPacket, *bucket;
    uint32_t *spritePacket;
    ReticlePiece *flare;
    int i, angle, left, right, shift;
    int radius;
    int16_t wave;
    int innerRadius;
    uint32_t drawMode;
    MatrixCopy *matrix;
    uint32_t color, outerColor;
    position = g_player.position.coordinates;
    position.y.parts.units -= 90;
    vertices[0].x = position.x.parts.units;
    vertices[0].y = position.y.parts.units;
    vertices[0].z = position.z.parts.units;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(vertices);
    gte_rt();
    gte_stlvnl(&projected);
    if (projected.z > g_pointDrawDistance * 4 || projected.z < 48)
        return;
    gte_rtps_b();
    gte_stflg(&flags);
    if (flags < 0)
        return;
    gte_stsxy(&screen);
    if (!IN_WIDE_RANGE(screen.x, 352, 1024) || (uint16_t)(screen.y + 136) > 1024) /* widescreen */
        return;
    /* Dead code - these values are never read. */
    scaledPosition.x = position.x.value << 16;
    scaledPosition.y = position.y.value << 16;
    scaledPosition.z = position.z.value << 16;
    packet = g_nextPacket;
    firstPacket = packet;
    spritePacket = g_nextEffectPacket;
    flare = g_hoverGustaffLockOnFlares;
    for (i = 0; i < 8; i++, flare++) {
        color = flare->color;
        outerColor = flare->outerColor;
        spritePacket[1] = color | 0xf0000000;
        spritePacket[3] = outerColor | 0x22000000;
        spritePacket[2] = *(uint32_t *)&vertices[0];
        spritePacket[4] = (uint16_t)vertices[0].z | 0x1000000;
        spritePacket[5] = flare->innerSize | ((uint32_t)flare->size << 16);
        *spritePacket = flare->startAngle | (flare->endAngle << 8);
        spritePacket += 6;
    }
    g_nextEffectPacket = spritePacket;
    matrix = &g_identityMatrix;
    matrix->v[0] = 4096;
    matrix->v[1] = 0;
    matrix->v[2] = 4096;
    matrix->v[3] = 0;
    matrix->v[4] = 4096;
    matrix->v[5] = 0;
    matrix->v[6] = 0;
    matrix->v[7] = 0;
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    innerRadius = 16;
    wave = g_sinTable64[g_frameCounter & 0x3f];
    radius = ((wave < 0 ? -wave : wave) >> 6) + 24;
    drawMode = 0xe1000220;
    color = 0xc0;
    outerColor = 0xc000;
    for (i = 8; i <= 56; i += 16) {
        packet[1] = drawMode;
        packet[2] = 0;
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet += 3;
        angle = i & 0x3f;
        left = (angle - 2) & 0x3f;
        right = (angle + 2) & 0x3f;
        shift = 12 - g_mapScaleShift;
        vertices[0].x = (radius * g_cosTable64[left] >> shift) + projected.x;
        vertices[0].y = (radius * g_sinTable64[left] >> shift) + projected.y;
        vertices[1].x = ((innerRadius * g_cosTable64[angle]) >> shift) + projected.x;
        vertices[1].y = ((innerRadius * g_sinTable64[angle]) >> shift) + projected.y;
        vertices[2].x = (radius * g_cosTable64[angle] >> shift) + projected.x;
        vertices[2].y = (radius * g_sinTable64[angle] >> shift) + projected.y;
        vertices[0].z = vertices[1].z = vertices[2].z = projected.z;
        gte_ldv3c(vertices);
        packet[1] = color | 0x3a000000;
        gte_rtpt_b();
        packet[7] = packet[5] = packet[3] = color;
        gte_stsxy3_g4(packet);
        vertices[0].x = (radius * g_cosTable64[right] >> shift) + projected.x;
        vertices[0].y = (radius * g_sinTable64[right] >> shift) + projected.y;
        gte_ldv0(vertices);
        gte_rtps();
        packet[0] = PACKET_TAG(packet + 9, 8);
        gte_stsxy(packet + 8);
        packet += 9;
        packet[1] = 0xe1000240;
        packet[2] = 0;
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet += 3;
        packet[1] = outerColor | 0x3a000000;
        packet[7] = packet[5] = packet[3] = outerColor;
        packet[2] = packet[-7];
        packet[4] = packet[-5];
        packet[6] = packet[-3];
        packet[8] = packet[-1];
        packet[0] = PACKET_TAG(packet + 9, 8);
        packet += 9;
    }
    g_nextPacket = packet;
    bucket = g_orderingTable + 1;
    packet[-9] = *bucket | 0x8000000;
    *bucket = PACKET_ADDRESS(firstPacket);
}

/* 0x800FB5F8 */
void HoverGustaffLockOn_DrawSpinningSprites(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    PaddedShortVector spot;
    LongVector fromOwner;
    EffectPacket *packet;
    HoverGustaffLockOnData *data = HOVER_GUSTAFF_LOCK_ON_DATA(self);
    int i;
    int color = 0xc0;
    packet = (EffectPacket *)g_nextEffectPacket;
    if (++data->frame >= 8) {
        data->frame = 0;
    }
    for (i = 0; i < 8; i++) {
        fromOwner = RotateVectorYXZ(&data->owner->rotation, 0, 0, -(data->frame << 10) - (i << 13));
        spot.x = (short)(fromOwner.x >> 16) + data->owner->position.components.x.parts.units;
        spot.y = (short)(fromOwner.y >> 16) + data->owner->position.components.y.parts.units;
        spot.z = (short)(fromOwner.z >> 16) + data->owner->position.components.z.parts.units;
        packet->c = color | 0xf0000000;
        packet->mode = color;
        packet->xy = *(uint32_t *)&spot.x;
        packet->z = (uint16_t)spot.z;
        packet->tex = 0x80000;
        packet->tag = 0x4000;
        packet++;
    }
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800FAA88 */
void UpdateHoverGustaffLockOn_SaulKadaRuins(SceneObject *self)
{
    g_hoverGustaffLockOnSaulKadaRuinsVariantStates[self->variant][self->state](self);
}

/* 0x800FAAD4 */
void HoverGustaffLockOn_SaulKadaRuins_Init(SceneObject *self)
{
    HoverGustaffLockOnData *data;
    self->flags |= ENTITY_VISIBLE;
    self->collisionShape = &g_hoverGustaffLockOnCollisionShape;
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->spawn.spawnSettings = 0;
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = -3072;
    data = HOVER_GUSTAFF_LOCK_ON_DATA(self);
    data->timer = 0;
    data->frame = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    self->state = 1;
}

/* 0x800FAB40 */
void HoverGustaffLockOn_SaulKadaRuins_WaitForPlayer(SceneObject *self)
{
    uint32_t isInFacingBox;
    EntityMatrix rotation;
    ShortVector position;
    ShortVector playerSpot;
    Player *player = &g_player;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    playerSpot.x = player->position.components.x.parts.units;
    playerSpot.y = player->position.components.y.parts.units - 100;
    playerSpot.z = player->position.components.z.parts.units;
    /* The math calls use only the rotation part of this matrix. */
    RotMatrixYXZ((SVECTOR *)&HOVER_GUSTAFF_LOCK_ON_DATA(self)->owner->rotation, &rotation);
    isInFacingBox = IsInFacingBox((short *)&position, (short *)&playerSpot, (uint16_t *)&rotation, 4096, 128);
    if ((short)isInFacingBox != 0) {
        self->spawn.settings.spawnSetting = 1;
        self->state = 2;
        return;
    }
    HoverGustaffLockOn_DrawSpinningSprites(self);
}

/* 0x800FAF98 */
void HoverGustaffLockOn_Remove(SceneObject *self)
{
    RemoveObject(self);
}

/* 0x800FACBC */
void HoverGustaffLockOn_SaulKadaRuins_HomeInOnPlayer(SceneObject *self)
{
    EntityPosition *position;
    HoverGustaffMissileData *data;
    short pitch;
    ShortVector point;
    ResidualVector leftPoint;
    ResidualVector rightPoint;
    EntityPosition target;

    data = HOVER_GUSTAFF_MISSILE_DATA(self);
    target = g_player.position.coordinates;
    target.y.parts.units -= 90;
    position = &self->position.coordinates;
    self->rotation.heading += ShortestAngleDelta12(self->rotation.heading, (short)GetHeadingTo(&target, position));
    pitch = ANGLE_180 - GetPitchTo(&target, position);
    self->rotation.pitch += ShortestAngleDelta12(self->rotation.pitch, pitch);
    MovePositionByRotation(position, &self->rotation, 0, 0, self->velocity.z);
    if (g_frameCounter & 1) {
        HoverGustaffMissile_SpawnSmokePuff(self, 128);
    }
    if (data->modes.homing.hit.flags & HIT_TOUCH) {
        self->spawn.settings.spawnSetting = 2;
        self->state = 2;
        self->flags &= ~ENTITY_VISIBLE;
        data->modes.homing.timer = 600;
        PlaySoundAt(SOUND_HOVER_GUSTAFF_MISSILE_HIT, position);
        return;
    }
    /* Dead code - this copy of the position is never read. */
    point.x = self->position.components.x.parts.units;
    point.y = self->position.components.y.parts.units;
    point.z = self->position.components.z.parts.units;
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        self->spawn.settings.spawnSetting = 1;
        self->state = 3;
        return;
    }
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    leftPoint = MakeHeadingVectorXZ(self->rotation.heading, 64);
    leftPoint.x += self->position.components.x.parts.units;
    leftPoint.y = self->position.components.y.parts.units;
    leftPoint.z += self->position.components.z.parts.units;
    rightPoint = MakeHeadingVectorXZ(self->rotation.heading, -64);
    rightPoint.x += self->position.components.x.parts.units;
    rightPoint.y = self->position.components.y.parts.units;
    rightPoint.z += self->position.components.z.parts.units;
    data->modes.homing.hit.x = self->previousPosition.x.parts.units;
    data->modes.homing.hit.z = self->previousPosition.z.parts.units;
    data->modes.homing.hit.flags = 0;
    AddHitCapsule(&leftPoint.x, 8, &rightPoint.x, 8, &data->modes.homing.hit,
                  (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x602000), HIT_ATTACK);
}
