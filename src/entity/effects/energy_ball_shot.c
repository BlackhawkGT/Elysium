#include "angles.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_helpers.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "homing_energy_ball.h"
#include "object_effect_records.h"
#include "packet_tags.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800FD824 */
CollisionShape g_energyBallShotCollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x800F4DB0 */
void EnergyBallShot_Fly(SceneObject *self)
{
    HitRecord *hit;
    EffectSprite *packet;
    ShortVector center;
    EnergyShotData *data = (EnergyShotData *)&self->data;

    hit = (HitRecord *)data;
    MoveEntityByRotation((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if (self->spawn.values.spawnValue > 0 && --self->spawn.values.spawnValue == 0) {
        HomingEnergyBall_SpawnBurst(self, 1);
        ENTITY_START_STATE(self, 2);
        return;
    }
    if (CheckShieldArmBlockAndSpawnFlash((EntityBody *)self, 32) != 0) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    if (TestEntityMapCollision(self) < 0) {
        HomingEnergyBall_SpawnBurst(self, 0);
        ENTITY_START_STATE(self, 2);
        return;
    }
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    if ((hit->flags & HIT_TOUCH) != 0) {
        HomingEnergyBall_SpawnExplosion(self);
        ENTITY_START_STATE(self, 2);
        return;
    }
    hit->x = self->previousPosition.x.parts.units;
    hit->z = self->previousPosition.z.parts.units;
    hit->flags = 0;
    AddHitSphere(&center.x, hit, (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x600006),
                 *(signed char *)&self->spawn.settings.spawnSetting3 | HIT_ATTACK);
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = 0x2e808080;
    packet->xy = (uint32_t)(uint16_t)self->position.components.y.parts.units << 16 |
                 (uint16_t)self->position.components.x.parts.units;
    packet->z = self->position.components.z.parts.units;
    packet->uv0Clut = 0x7d1060e0;
    packet->uv1Tpage = 0x2f60ff;
    packet->uv2 = 0x7fe0;
    packet->uv3 = 0x7fff;
    packet->sizeAngle = (uint32_t)(uint16_t)data->spin << 16 | 0x2d;
    packet->x3y3 = 0;
    g_nextEffectPacket = (uint32_t *)(packet + 1);
    data->spin += 256;
}

/* 0x800F4D1C */
void EnergyBallShot_Init(SceneObject *self)
{
    EnergyShotData *data = ENERGY_SHOT_DATA(self);
    uint32_t seed;
    ENTITY_START_STATE(self, 1);
    self->collisionShape = &g_energyBallShotCollisionShape;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    seed = NEXT_RANDOM_SEED2(g_randomSeed);
    data->hit.flags = 0;
    g_randomSeed = seed;
    data->spin = (short)((seed & 0x1f) << 7);
    PlaySoundAt(SOUND_ENERGY_BALL_SHOT, &self->position.coordinates);
}

extern SceneObjectFunc g_energyBallShotStates[];

/* 0x800F4CA0 */
void UpdateEnergyBallShot(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_energyBallShotStates[self->state](self);
}
