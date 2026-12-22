#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_sprite.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gemeinschaft_energy_ball_init.h"
#include "gemeinschaft_energy_ball_motion.h"
#include "gemeinschaft_energy_ball_states.h"
#include "gemeinschaft_energy_ball_work.h"
#include "libgte.h"
#include "map_piece.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "position_math_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "state_tables.h"

typedef struct ExtendedPosition {
    uint32_t x, y, z;
} ExtendedPosition;

/* 0x800F9598 */
void UpdateGemeinschaftEnergyBall(Model *self)
{
    *(ExtendedPosition *)&self->previousPosition = *(ExtendedPosition *)&self->position;
    g_gemeinschaftEnergyBallStates[self->state](self);
}

/* 0x800F9CA0 */
void GemeinschaftEnergyBall_DrawRingThenRemove(Model *self)
{
    if ((signed char)GEMEINSCHAFT_ENERGY_BALL_WORK(self)->ringRadius > 20)
        RemoveModel(self);
    else
        GemeinschaftEnergyBall_DrawSpriteRing(self);
}

/* 0x800F9750 */
void GemeinschaftEnergyBall_FadeInAndShootAtPlayer(Model *self)
{
    void *object;
    SVECTOR point;
    SVECTOR spot;
    EntityRotation angles;
    GemeinschaftEnergyBallMatrix matrix;
    EntityPosition moved;
    GemeinschaftEnergyBallData *data;
    GemeinschaftEnergyBallWork *work;
    EntityStats *stats;
    EntityPosition *position;
    int hitFlags;
    data = (GemeinschaftEnergyBallData *)&self->data;
    work = GEMEINSCHAFT_ENERGY_BALL_WORK(self);
    stats = g_entityVariantStats[self->type];
    object = g_secondStageEntity.bytes;
    if (self->step == 0) {
        signed char i;
        if (data->size < 256) {
            data->size += 6;
            if (data->size > 256) {
                data->size = 256;
                self->step++;
            }
        }
        FIEffectPlace(g_nextEffectPacket, 5, 0); /* frame interpolation */
        GemeinschaftEnergyBall_DrawSprite(self);
        i = 0;
        for (; i < 5; i++) {
            if ((signed char)work->delays[i] != 0) {
                work->delays[i]--;
            } else {
                if (work->values.sprites.distances[i] == 0) {
                    work->values.sprites.distances[i] = 384;
                    work->values.sprites.spriteSizes[i] = (NEXT_RANDOM2() & 0xf) + 32;
                } else {
                    work->values.sprites.distances[i] -= 32;
                    if (work->values.sprites.distances[i] < 0)
                        work->values.sprites.distances[i] = 0;
                }
                moved.z.value = 0;
                moved.y.value = 0;
                moved.x.value = 0;
                angles.roll = 0;
                angles.pitch = 0;
                angles.heading = work->values.sprites.yawAngles[i];
                angles.pitch = work->values.sprites.pitchAngles[i];
                MovePositionByRotation(&moved, &angles, 0, 0, work->values.sprites.distances[i] * -16);
                spot.x = moved.x.parts.units;
                spot.y = moved.y.parts.units;
                spot.z = moved.z.parts.units;
                point.z = 0;
                point.x = 0;
                point.y = self->rotation.heading;
                matrix.words.v[0] = 4096;
                matrix.words.v[1] = 0;
                matrix.words.v[2] = 4096;
                matrix.words.v[3] = 0;
                matrix.words.v[4] = 4096;
                matrix.words.v[5] = 0;
                matrix.words.v[6] = 0;
                matrix.words.v[7] = 0;
                RotMatrix(&point, &matrix.matrix);
                ApplyMatrixSV(&matrix.matrix, &spot, &point);
                point.x += self->position.components.x.parts.units;
                point.y += self->position.components.y.parts.units;
                point.z += self->position.components.z.parts.units;
                FIEffectPlace(g_nextEffectPacket, i, work->values.sprites.distances[i] == 0x180); /* frame interpolation */
                GemeinschaftEnergyBall_DrawSpriteAt(self, (const signed short *)&point, i);
            }
        }
    } else {
        if (CheckShieldArmBlockAndSpawnFlash((EntityBody *)self, 107) != 0) {
            self->state = 2;
            GemeinschaftEnergyBall_DrawSprite(self);
            PlaySoundAt(SOUND_GEMEINSCHAFT_ENERGY_BALL_BURST, &self->position.coordinates);
            return;
        }
        if ((data->hit.flags & HIT_TOUCH) != 0) {
            self->state = 2;
            GemeinschaftEnergyBall_DrawSprite(self);
            PlaySoundAt(SOUND_GEMEINSCHAFT_ENERGY_BALL_BURST, &self->position.coordinates);
            return;
        }
        if ((signed char)IsInFacingArc((EntityBody *)self, &g_player.position.coordinates, 1024) != 0) {
            if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) > 512) {
                short heading;
                int pitch;
                position = &self->position.coordinates;
                moved = g_player.position.coordinates;
                heading = GetHeadingTo(&moved, position);
                TurnEntityToward((EntityBody *)self, heading, 32);
                pitch = ANGLE_180 - GetPitchTo(&g_player.position.coordinates, position);
                if ((short)(pitch - self->rotation.pitch) > 0) {
                    self->rotation.pitch += 16;
                } else {
                    self->rotation.pitch -= 16;
                }
                if (self->velocity.z < -1536) {
                    self->velocity.z = -1536;
                } else {
                    self->velocity.z -= 384;
                }
            } else {
                if (self->velocity.z < -1536) {
                    self->velocity.z = -1536;
                } else {
                    self->velocity.z -= 384;
                }
            }
        } else {
            if (self->velocity.z < -1536) {
                self->velocity.z = -1536;
            } else {
                self->velocity.z -= 384;
            }
            if (work->collisionTimer != 0) {
                work->collisionTimer--;
            } else {
                self->state = 2;
            }
        }
        position = &self->position.coordinates;
        MovePositionByRotation(position, &self->rotation, 0, 0, self->velocity.z);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        point.x = self->position.components.x.parts.units;
        point.y = self->position.components.y.parts.units;
        point.z = self->position.components.z.parts.units;
        hitFlags = HIT_NO_LOCK_ON | HIT_CLASS_ENEMY_ATTACK;
        AddHitSphere(&point.x, &data->hit,
                     ((uint32_t)self->index << 24) | (((uint32_t)stats->hitStrength << 9) | hitFlags) | 0x1a,
                     stats->contactDamage | HIT_ATTACK);
        if (TestEntityMapCollision(self) < 0) {
            self->state = 2;
            GemeinschaftEnergyBall_DrawSprite(self);
            PlaySoundAt(SOUND_GEMEINSCHAFT_ENERGY_BALL_BURST, position);
            return;
        }
        if (self->entityCollision != 0) {
            self->state = 2;
            AddEntityLife(object, -stats->contactDamage);
            GemeinschaftEnergyBall_DrawSprite(self);
            PlaySoundAt(SOUND_GEMEINSCHAFT_ENERGY_BALL_BURST, position);
            return;
        }
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        point.x = self->position.components.x.parts.units;
        point.y = self->position.components.y.parts.units;
        point.z = self->position.components.z.parts.units;
        AddHitSphere(&point.x, &data->hit,
                     ((uint32_t)self->index << 24) | (((uint32_t)stats->hitStrength << 9) | hitFlags) | 0x1a,
                     stats->contactDamage | HIT_ATTACK);
        GemeinschaftEnergyBall_DrawSprite(self);
    }
    QueueCollisionBody(self);
}

/* 0x800F9D58 */
void GemeinschaftEnergyBall_DrawSpriteAt(Model *self, const int16_t *position, signed char index)
{
    EffectSprite *packet = (EffectSprite *)g_nextEffectPacket;
    unsigned z;
    packet->colorCode = GEMEINSCHAFT_ENERGY_BALL_DATA(self)->colorCode;
    packet->xy = ((uint32_t)(uint16_t)position[1] << 16) | (uint16_t)position[0];
    z = position[2] & 0xffff;
    packet->uv0Clut = 0x7d902020;
    packet->z = z;
    packet->uv1Tpage = 0x2f203f;
    packet->uv2 = 0x3f20;
    packet->uv3 = 0x3f3f;
    packet->sizeAngle = GEMEINSCHAFT_ENERGY_BALL_WORK(self)->values.sprites.spriteSizes[index];
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}

/* 0x800F9CE4 */
void GemeinschaftEnergyBall_DrawSprite(Model *self)
{
    unsigned z;
    EffectSprite *packet;
    GemeinschaftEnergyBallData *data = GEMEINSCHAFT_ENERGY_BALL_DATA(self);
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = data->colorCode;
    packet->xy = ((uint32_t)(uint16_t)self->position.coordinates.y.parts.units << 16 |
                  (uint16_t)self->position.coordinates.x.parts.units);
    z = (uint16_t)self->position.coordinates.z.parts.units;
    packet->uv0Clut = 0x7d902020;
    packet->z = z;
    packet->uv1Tpage = 0x2f203f;
    packet->uv2 = 0x3f20;
    packet->uv3 = 0x3f3f;
    packet->sizeAngle = data->size;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}

/* 0x800F9DD4 */
void GemeinschaftEnergyBall_DrawSpriteRing(Model *self)
{
    signed char i;
    int radius;
    int cosine;
    uint16_t width;
    short x;
    short y;
    short z;
    EffectSprite *packet;
    GemeinschaftEnergyBallData *data = GEMEINSCHAFT_ENERGY_BALL_DATA(self);
    GemeinschaftEnergyBallWork *work = GEMEINSCHAFT_ENERGY_BALL_WORK(self);
    for (i = 0; i < 16; i++) {
        width = 48 - (i << 1);
        cosine = rcos(g_gemeinschaftEnergyBallRingAngles[i] + data->ringAngle);
        radius = work->ringRadius - 1;
        x = (cosine * radius >> g_gemeinschaftEnergyBallRingShifts[i]) + self->position.components.x.parts.units;
        y = (g_gemeinschaftEnergyBallRingHeights[i] << 4) * radius + self->position.components.y.parts.units;
        z = (rsin(g_gemeinschaftEnergyBallRingAngles[i] + data->ringAngle) * (work->ringRadius - 1) >>
             g_gemeinschaftEnergyBallRingShifts[i]) +
            self->position.components.z.parts.units;
        packet = (EffectSprite *)g_nextEffectPacket;
        packet->colorCode = data->colorCode;
        packet->xy = (uint32_t)(uint16_t)y << 16 | (uint16_t)x;
        packet->uv0Clut = 0x7d902020;
        packet->z = (uint16_t)z;
        packet->uv1Tpage = 0x2f203f;
        packet->uv2 = 0x3f20;
        packet->uv3 = 0x3f3f;
        packet->sizeAngle = width;
        packet->x3y3 = 0;
        g_nextEffectPacket = (uint32_t *)(packet + 1);
    }
    work->ringRadius++;
}

/* 0x800FDA98 */
CollisionShape g_gemeinschaftEnergyBallCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800F95EC */
void GemeinschaftEnergyBall_Init(Model *self)
{
    signed char i;
    GemeinschaftEnergyBallWork *work = GEMEINSCHAFT_ENERGY_BALL_WORK(self);
    GemeinschaftEnergyBallData *data = (GemeinschaftEnergyBallData *)&self->data;
    data->size = 0;
    data->colorCode = 0x2e808080;
    self->collisionShape = &g_gemeinschaftEnergyBallCollisionShape;
    self->state++;
    i = 0;
    do {
        work->delays[i] = i << 1;
        work->values.sprites.spriteSizes[i] = (short)((NEXT_RANDOM2() & 0xf) + 32);
        work->values.sprites.yawAngles[i] = (i * 256 + ANGLE_315) & ANGLE_MASK;
        work->values.sprites.pitchAngles[i] = (short)((NEXT_RANDOM2() & 0x1ff) - 255);
        work->values.sprites.distances[i] = 384;
        i++;
    } while (i < 5);
    work->ringRadius = 1;
    data->ringAngle = NEXT_RANDOM2() & ANGLE_MASK;
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    work->collisionTimer = 60;
    GemeinschaftEnergyBall_FadeInAndShootAtPlayer(self);
    PlaySoundAt(SOUND_GEMEINSCHAFT_ENERGY_BALL_APPEAR, &self->position.coordinates);
}
