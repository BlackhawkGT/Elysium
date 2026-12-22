#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_helpers.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "map_piece.h"
#include "packet_tags.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "weapon_functions.h"

typedef struct PhaseVector {
    int16_t x, y, z, pad;
} PhaseVector;

/* 0x801038D8 */
CollisionShape g_appoAndDahShotCollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x800F914C */
void AppoAndDahShot_Init(SceneObject *self)
{
    EnergyShotData *data = ENERGY_SHOT_DATA(self);
    uint32_t seed;
    ENTITY_START_STATE(self, 1);
    self->collisionShape = &g_appoAndDahShotCollisionShape;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    seed = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = seed;
    data->spin = (short)((seed & 0x1f) << 7);
    self->acceleration.y = 0;
}

/* 0x800F91C0 */
void AppoAndDahShot_Fly(SceneObject *self)
{
    PhaseVector position;
    EnergyShotData *data = ENERGY_SHOT_DATA(self);
    uint32_t *packet;
    int16_t velocityY;
    int16_t accelerationY;
    unsigned frame;
    MoveEntityByRotation((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    velocityY = self->velocity.y;
    accelerationY = self->acceleration.y;
    frame = g_frameCounter;
    self->velocity.y = velocityY + accelerationY;
    if (frame & 1)
        self->acceleration.y++;
    if (self->spawn.values.spawnValue > 0) {
        --(*(uint16_t *)&self->spawn.values.spawnValue);
        if (!(short)self->spawn.values.spawnValue) {
            ENTITY_START_STATE(self, 2);
            return;
        }
    }
    if (CheckShieldArmBlockAndSpawnFlash((EntityBody *)self, 32) || TestEntityMapCollision(self) < 0 ||
        (data->hit.flags & (HIT_TOUCH | HIT_BODY))) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    data->hit.x = *(uint16_t *)&self->previousPosition.x.parts.units;
    data->hit.z = *(uint16_t *)&self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    AddHitSphere(&position.x, &data->hit, ((uint32_t)self->index << 24) | (HIT_RECORD_ATTACKER_DIRECTION | 0xc00006),
                 *(signed char *)&self->spawn.settings.spawnSetting3 | HIT_ATTACK);
    packet = g_nextEffectPacket;
    packet[1] = 0x2c808080;
    packet[2] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet[4] = self->position.components.z.parts.units;
    packet[3] = 0x7d5080e0;
    packet[5] = 0xf80ff;
    packet[7] = 0x9fe0;
    packet[9] = 0x9fff;
    packet[6] = 8;
    packet[8] = 0;
    g_nextEffectPacket += 10;
}

extern SceneObjectFunc g_appoAndDahShotStates[];

/* 0x800F90D0 */
void UpdateAppoAndDahShot(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_appoAndDahShotStates[self->state](self);
}
