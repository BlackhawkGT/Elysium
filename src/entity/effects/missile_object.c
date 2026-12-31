#include "angles.h"
#include "audio_state.h"
#include "common_model_functions.h"
#include "common_unit_work.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "explosion_particles.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "items.h"
#include "machine_gun_shell_casing_states.h"
#include "missile_object_functions.h"
#include "models_misc.h"
#include "object_removed_at_floor.h"
#include "pickup_states.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "random.h"
#include "rotating_ice_blade_functions.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "small_actors.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_units.h"
#include <INLINE_C.H>

/* 0x80101498 */
CollisionShape g_missileObjectCollisionShape = { -32, 32, -224, 0, -32, 32 };

/* 0x800F32C0 */
void MissileObject_FlyAndExplode(SceneObject *missile, struct LinkedMissileData *missileData)
{
    EntityRotation *rotation = &missile->rotation;
    SceneObject *explosion;
    ShortVector center;

    missile->previousPosition = missile->position.coordinates;
    SAVE_PREVIOUS_FACING(missile);
    MovePositionByRotation(&missile->position.coordinates, rotation, 0, 0, -(int)missile->velocity.z);
    missileData->timer--;
    if (missileData->timer == 0 || missile->position.components.y.value > 0 ||
        (missileData->hit.flags & HIT_TOUCH) != 0) {
        explosion = CreateStageObject();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 2;
            explosion->spawnFlags |= 2;
            explosion->subtype = 0;
            explosion->variant = 0;
            explosion->position.coordinates = missile->position.coordinates;
            explosion->spawn.owner = missileData->owner;
        }
        EmitTexturedScreenPrimitive(0x4200ffff);
        PlaySoundAt(SOUND_SERA_MISSILE_EXPLODE, &missile->position.coordinates);
        missileData->timer = 4;
        missile->state++;
    } else {
        center.x = missile->position.components.x.parts.units;
        center.y = missile->position.components.y.parts.units;
        center.z = missile->position.components.z.parts.units;
        missileData->hit.flags = 0;
        missileData->hit.x = missile->previousPosition.x.parts.units;
        missileData->hit.z = missile->previousPosition.z.parts.units;
        AddHitSphere(&center.x, &missileData->hit, (uint32_t)(uint8_t)missile->index << 24 | HIT_CLASS_ENEMY_ATTACK | 8,
                     HIT_ATTACK);
        missile->airborne = 1;
        missile->onEntity = 0;
        missile->groundEntity = 0;
        if (missileData->owner->life < 0) {
            RemoveObject(missile);
            return;
        }
    }
}

/* 0x800F2CEC */
uint32_t SpinningMissile_AimFromModelPart(SceneObject *missile, struct SpinningMissileData *missileData)
{
    int heading;
    uint32_t nextSeed;
    uint8_t variant;
    EntityPosition target;
    WorldPoint partSpot;

    if (AttachEntityModelDefault(missile) == 0) {
        return 1;
    }
    missile->flags |= ENTITY_VISIBLE;
    missileData->owner = missile->spawn.owner;
    GetModelPartXZ(&partSpot, missile, missileData);
    *(WorldPoint *)&missile->position.coordinates = partSpot;
    {
        Player *player = &g_player;
        target.x.value = player->position.coordinates.x.value;
        target.y.value = player->position.coordinates.y.value - WORLD_UNITS(128);
        target.z.value = player->position.coordinates.z.value;
    }
    missileData->flightRotation.pitch = 0;
    heading = GetHeadingTo(&target, &missile->position.coordinates) - 128;
    variant = missile->variant;
    missileData->flightRotation.heading = heading + ((uint16_t)(variant >> 4) << 8) + ((variant & 0xf) - 1) * 112;
    missileData->flightRotation.roll = 0;
    missile->rotation.pitch = 0;
    nextSeed = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = nextSeed;
    missile->rotation.heading = (uint16_t)nextSeed & ANGLE_MASK;
    missile->rotation.roll = 0;
    missile->velocity.x = 0;
    missile->velocity.y = 0;
    missile->velocity.z = -1664;
    *(WorldPoint *)&missile->previousPosition = *(WorldPoint *)&missile->position.coordinates;
    MovePositionByRotation(&missile->previousPosition, &missileData->flightRotation, 0, 0, -missile->velocity.z * 2);
    missile->collisionShape = &g_missileObjectCollisionShape;
    missile->entityCollision = 0;
    missileData->timer = 128;
    missileData->reserved02 = 0;
    missileData->hit.flags = 0;
    SetSecondaryMotionModeBits(missile, 1, 1);
    missile->state++;
    return 0;
}

/* 0x800F3104 */
void MissileObject_LaunchAtPlayer(SceneObject *missile, struct LinkedMissileData *missileData)
{
    EntityPosition *position;
    void *owner;
    Model *glow;
    PartPosition *firstPart;
    PartPosition *secondPart;
    uint32_t pitch;
    uint32_t heading;
    EntityPosition target;
    uint32_t i;

    i = 0;
    do {
        glow = CreateStageModel();
        if (glow != 0) {
            glow->flags = 1;
            glow->type = 0x5e;
            glow->subtype = 0;
            glow->variant = i;
            glow->spawnFlags |= 6;
            glow->spawn.owner = (EntityBody *)missile;
        }
        i++;
    } while (i < 3);
    owner = missile->spawn.owner;
    missileData->owner = owner;
    {
        Player *player = &g_player;
        target.x.value = player->position.coordinates.x.value;
        target.y.value = player->position.coordinates.y.value - WORLD_UNITS(128);
        target.z.value = player->position.coordinates.z.value;
    }
    firstPart = GetModelPartPosition(missileData->owner, 3);
    secondPart = GetModelPartPosition(missileData->owner, 6);
    position = &missile->position.coordinates;
    position->x.value = ((int)firstPart->x + (int)secondPart->x) * 0x8000;
    missile->position.components.y.value = ((int)firstPart->y + (int)secondPart->y) * 0x8000;
    missile->position.components.z.value = ((int)firstPart->z + (int)secondPart->z) * 0x8000;
    pitch = GetPitchTo(&target, position);
    missile->rotation.pitch = ANGLE_180 - (short)pitch;
    heading = GetHeadingTo(&target, position);
    missile->rotation.heading = (short)heading;
    missile->rotation.roll = 0;
    missile->velocity.x = 0;
    missile->velocity.y = 0;
    missile->velocity.z = 768;
    missile->previousPosition = missile->position.coordinates;
    MovePositionByRotation(&missile->previousPosition, &missile->rotation, 0, 0, missile->velocity.z * 2);
    missileData->hit.flags = 0;
    missileData->timer = 96;
    missileData->reserved02 = 0;
    PlaySoundAt(SOUND_SERA_MISSILE_LAUNCH, position);
    missile->state++;
}

/* 0x800F2E94 */
uint32_t SpinningMissile_FlySpinning(SceneObject *missile, struct SpinningMissileData *missileData)
{
    PaddedShortVector from;
    PaddedShortVector to;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    missile->previousPosition = missile->position.coordinates;
    SAVE_PREVIOUS_FACING(missile);
    if (missile->entityCollision == 0) {
        if ((missileData->hit.flags & HIT_TOUCH) == 0) {
            if (--missileData->timer != 0) {
                missile->rotation.heading += 128;
                MovePositionByRotation(&missile->position.coordinates, &missileData->flightRotation, 0, 0,
                                       missile->velocity.z);
                if (CheckShieldArmBlockAndSpawnFlash((EntityBody *)missile, 96) == 0) {
                    from.x = missile->position.components.x.parts.units;
                    from.y = missile->position.components.y.parts.units;
                    from.z = missile->position.components.z.parts.units;
                    to.x = missile->position.components.x.parts.units;
                    to.y = missile->position.components.y.parts.units - 768;
                    to.z = missile->position.components.z.parts.units;
                    missileData->hit.flags = 0;
                    missileData->hit.x = missile->previousPosition.x.parts.units;
                    missileData->hit.z = missile->previousPosition.z.parts.units;
                    AddHitCapsule(&from.x, 24, &to.x, 24, &missileData->hit, (uint32_t)missile->index << 24 | 0x603000,
                                  g_entityStats[missileData->owner->type]->stunDamage | HIT_ATTACK);
                    missile->airborne = 1;
                    missile->onEntity = 0;
                    missile->groundEntity = 0;
                    return 0;
                }
            }
        }
    }
    return 1;
}

SpinningMissileStateFunc g_spinningMissileStates[2] = {
    SpinningMissile_AimFromModelPart,
    SpinningMissile_FlySpinning,
};

/* 0x800F2C74 */
void UpdateSpinningMissile(SceneObject *object)
{
    int result;
    result = g_spinningMissileStates[object->state](object, &object->data.spinningMissile);
    switch (result) {
        case 0:
            result = GetEntityFloorHeight((EntityBody *)object);
            if (result > 0) {
                RemoveObject(object);
            }
            break;
        case 1:
            RemoveObject(object);
            return;
    }
}

/* 0x800F3040 */
void *GetModelPartXZ(void *out, SceneObject *object, struct SpinningMissileData *work)
{
    EffectPosition pos;
    PartPosition *slot;
    if (object->variant >> 4)
        slot = GetModelPartPosition(*(void **)&work->owner, 3);
    else
        slot = GetModelPartPosition(*(void **)&work->owner, 6);
    pos.x = (uint32_t)(int)slot->x << 16;
    pos.y = 0;
    pos.z = (uint32_t)(int)slot->z << 16;
    *(EffectPosition *)out = pos;
    return out;
}

extern MissileObjectFunc g_missileObjectStates[];

/* 0x800F30C8 */
void UpdateMissileObject(SceneObject *self)
{
    g_missileObjectStates[self->state](self, &self->data.linkedMissile);
}
