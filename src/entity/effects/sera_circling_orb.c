#include "angles.h"
#include "world_units.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "main_resource_sound_dispatch.h"
#include "player_record.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sera_circling_orb.h"
#include "state_tables.h"
#include "entity_stats.h"
#include "gameplay_state.h"
#include "player.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "position_math_functions.h"

/* 0x800F12D8 */
int SeraCirclingOrb_ApplyDamage(SceneObject *self, SeraCirclingOrbData *data)
{
    int result;
    int damage = data->hit.flags & HIT_DAMAGE;
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0 && damage != 0) {
        result = 1;
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (((int (*)(void *, int))AddEntityLife)(self, -damage))
            result = -1;
    } else
        result = 0;
    return result;
}

/* 0x800F0D48 */
int SeraCirclingOrb_OrbitAndBrighten(SceneObject *self, SeraCirclingOrbData *data)
{
    int shade;
    data->angles.heading += 32;
    self->rotation.heading -= 64;
    SeraCirclingOrb_PlaceAroundParent(self, data);
    data->glow++;
    if (data->glow < 32) {
        shade = data->glow >> 1;
        self->tint = shade | shade << 5 | shade << 10;
    } else {
        SetSecondaryMotionModeBits(self, 0, 0);
        self->tint = ENTITY_TINT_NORMAL;
        data->angles.heading = -(data->angles.heading + 1024U) & ANGLE_MASK;
        self->state++;
    }
    if (data->owner->life < 0) {
        self->state = 3;
    }
    return 0;
}

/* 0x800F0FAC */
int SeraCirclingOrb_FadeOut(SceneObject *self, SeraCirclingOrbData *data)
{
    int32_t shade;
    data->glow--;
    if (data->glow != 0) {
        shade = data->glow >> 1;
        self->tint = shade | shade << 5 | shade << 10;
        return 0;
    }
    return 2;
}

/* 0x800F0FEC */
void SeraCirclingOrb_SpawnExplosionAndRemove(SceneObject *self)
{
    Model *smoke = CreateCommonModel();
    if (smoke) {
        smoke->spawnFlags |= 2;
        smoke->flags = 1;
        smoke->type = 7;
        smoke->variant = 0;
        smoke->position = self->position;
        smoke->spawn.values.spawnValue = 192;
        smoke->spawn.values.spawnValue2 = 8;
    }
    RemoveObject(self);
}

/* 0x800F1068 */
void SeraCirclingOrb_PlaceAroundParent(SceneObject *self, SeraCirclingOrbData *data)
{
    int16_t value = ((int16_t *)rcossin_tbl)[(data->angles.heading & ANGLE_MASK) * 2 + 1];
    self->position.components.x.value = data->owner->position.components.x.value + ((uint32_t)value * 7 << 9);
    self->position.components.y.value = data->owner->position.components.y.value - WORLD_UNITS(256);
    value = rcossin_tbl[(data->angles.heading & ANGLE_MASK) * 2];
    self->position.components.z.value = data->owner->position.components.z.value + ((uint32_t)value * 7 << 9);
}

/* 0x800F0BD0 */
int SeraCirclingOrb_Init(SceneObject *self, SeraCirclingOrbData *data)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    if (AttachEntityModelDefault(self) == 0) {
        return 2;
    }
    self->flags |= ENTITY_VISIBLE;
    data->owner = self->spawn.owner;
    data->angles.pitch = 0;
    data->angles.heading = self->variant << 9;
    data->angles.roll = 0;
    *(uint32_t *)&self->rotation = 0;
    *(uint32_t *)&self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    if (g_gameplayState.difficulty < 2) {
        *(uint32_t *)&self->velocity.z = -256;
    } else if (g_gameplayState.difficulty < 3) {
        *(uint32_t *)&self->velocity.z = -320;
    } else {
        *(uint32_t *)&self->velocity.z = -384;
    }
    SeraCirclingOrb_PlaceAroundParent(self, data);
    self->previousPosition = self->position.coordinates;
    MovePositionByRotation(&self->previousPosition, &data->angles, 0, 0, -self->velocity.z << 1);
    self->life = 32;
    self->maxLife = 32;
    self->collisionShape = &g_seraCirclingOrbCollisionShape;
    self->entityCollision = 0;
    data->lifetime = 208 - (self->variant << 2);
    data->attack = g_entityStats[data->owner->type]->attackDamage;
    data->hit.flags = 0;
    self->tint = 0;
    SetSecondaryMotionModeBits(self, 1, 0);
    PlaySoundAt(SOUND_MISSILE_LAUNCH, &self->position.coordinates);
    data->glow = 0;
    ++self->state;
    return 0;
}
