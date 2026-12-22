#include "angles.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drill_bon.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sera_exploding_shot.h"
#include "sound_names.h"
#include "state_tables.h"
#include "weapon_functions.h"

/* 0x800F1BC4 */
int SeraExplodingShot_Init(SceneObject *self, ExplodingShotData *data)
{
    EntityBody *owner;
    EntityStats *stats;
    if (!AttachEntityModelDefault(self)) {
        RemoveObject(self);
        return 2;
    }
    self->flags |= ENTITY_VISIBLE;
    data->owner = self->spawn.owner;
    data->shrink = 0;
    SeraExplodingShot_AimPitchAtPlayer(self, data);
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    SCENE_OBJECT_DATA(self)->velocity.tail.zAndTypeWork = 0x1000;
    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
    MovePositionByRotation(&self->previousPosition, &data->aim, 0, 0, -self->velocity.z * 2);
    self->collisionShape = &g_seraExplodingShotCollisionShape;
    self->entityCollision = 0;
    self->scale.x = 384;
    self->scale.y = 384;
    self->scale.z = 384;
    self->tint = 0;
    data->fuse = 28;
    data->timer = 64;
    owner = data->owner;
    stats = g_entityStats[owner->type];
    data->attack = stats->stunDamage;
    data->hit.flags = 0;
    SetSecondaryMotionModeBits(self, 1, 1);
    PlaySoundAt(SOUND_SERA_EXPLODING_SHOT_FIRE, &self->position.coordinates);
    ++self->state;
    return 0;
}

/* 0x800F1F18 */
void SeraExplodingShot_SpawnGroundShockwaveAndRemove(SceneObject *self, ExplodingShotData *data)
{
    Model *spawned = CreateStageModel();
    if (spawned) {
        spawned->flags = 1;
        spawned->type = 0x11;
        spawned->variant = 2;
        spawned->spawnFlags |= 2;
        spawned->position.coordinates.x.value = self->position.coordinates.x.value;
        spawned->position.coordinates.y.value = 0;
        spawned->position.coordinates.z.value = self->position.coordinates.z.value;
        spawned->spawn.values.spawnValue = 256;
        *(signed char *)&spawned->spawn.settings.spawnSetting3 = (signed char)0x80;
        spawned->spawn.settings.spawnSetting4 = data->attack >> 1;
    }
    spawned = CreateCommonModel();
    if (spawned) {
        spawned->flags = 1;
        spawned->type = 7;
        spawned->variant = 0x22;
        spawned->spawnFlags |= 2;
        spawned->position.coordinates.x.value = self->position.coordinates.x.value;
        spawned->position.coordinates.y.value = 0;
        spawned->position.coordinates.z.value = self->position.coordinates.z.value;
        spawned->spawn.values.spawnValue = 192;
        spawned->spawn.values.spawnValue2 = data->attack >> 1;
    }
    PlaySoundAt(SOUND_SERA_EXPLODING_SHOT_SHOCKWAVE, &self->position.coordinates);
    RemoveObject(self);
}

/* 0x800F1D08 */
int SeraExplodingShot_ChargeWhileAiming(SceneObject *self, ExplodingShotData *data)
{
    uint32_t fade;
    data->shrink -= 4;
    SeraExplodingShot_AimPitchAtPlayer(self, data);
    data->fuse--;
    if (data->fuse != 0) {
        fade = 28 - data->fuse;
        if ((int)fade > 16) {
            fade = 16;
        }
        self->tint = fade | fade << 5 | fade << 10;
    } else {
        PlaySoundAt(SOUND_SERA_EXPLODING_SHOT_LAUNCH, &self->position.coordinates);
        self->state++;
    }
    return 0;
}

/* 0x800F1DB4 */
int SeraExplodingShot_FlyAtTarget(SceneObject *self, ExplodingShotData *data)
{
    struct {
        PaddedShortVector front;
        PaddedShortVector back;
    } points;
    self->previousPosition = self->position.coordinates;
    if (self->entityCollision != 0 || (data->hit.flags & HIT_TOUCH) || --data->timer == 0) {
        return 1;
    }
    MovePositionByRotation(&self->position.coordinates, &data->aim, 0, 0, self->velocity.z);
    points.front.x = self->position.components.x.parts.units;
    points.front.y = self->position.components.y.parts.units;
    points.front.z = self->position.components.z.parts.units;
    points.back.x = self->previousPosition.x.parts.units;
    points.back.y = self->previousPosition.y.parts.units;
    points.back.z = self->previousPosition.z.parts.units;
    points.front.x += points.front.x - points.back.x;
    points.front.y += points.front.y - points.back.y;
    points.front.z += points.front.z - points.back.z;
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    AddHitCapsule(&points.front.x, 12, &points.back.x, 12, &data->hit,
                  ((uint32_t)self->index << 24) | HIT_CLASS_ENEMY_ATTACK | 0x2000, (uint16_t)data->attack | HIT_ATTACK);
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    return 0;
}

typedef struct AimPoint {
    int x, y, z;
} AimPoint;

/* 0x800F201C */
void SeraExplodingShot_AimPitchAtPlayer(SceneObject *self, ExplodingShotData *data)
{
    Player *player = &g_player;
    EntityPosition start;
    EntityPosition target;
    PartPosition *partPosition;
    uint16_t ownerHeading;
    int16_t sideHeading;
    partPosition = GetModelPartPosition(data->owner, 1);
    ownerHeading = (uint16_t)data->owner->rotation.heading & ANGLE_MASK;
    sideHeading = ownerHeading + self->variant * 384 - 768 & ANGLE_MASK;
    start.x.value = (uint32_t)(partPosition->x + ((rcossin_tbl[ownerHeading * 2] - rcossin_tbl[sideHeading * 2]) >> 4))
                    << 16;
    start.y.value = (uint32_t)(partPosition->y + data->shrink - 128) << 16;
    start.z.value =
        (uint32_t)(partPosition->z + (((rcossin_tbl + 1)[ownerHeading * 2] - (rcossin_tbl + 1)[sideHeading * 2]) >> 4))
        << 16;
    target.x.value = player->position.components.x.value;
    target.y.value = 0;
    target.z.value = player->position.components.z.value;
    data->aim.pitch = -GetPitchTo(&target, &start);
    data->aim.heading = ownerHeading;
    data->aim.roll = 0;
    self->position.coordinates = start;
    self->rotation.pitch = data->aim.pitch + 1024;
    self->rotation.heading = data->aim.heading;
    self->rotation.roll = 0;
}

/* 0x800F1ACC */
void UpdateSeraExplodingShot(SceneObject *self)
{
    ExplodingShotData *data = (ExplodingShotData *)&self->data;
    int result = g_seraExplodingShotStates[self->state](self, data);
    int collision;
    switch (result) {
        case 0:
            collision = TestEntityMapCollision((EntityBody *)self);
            if (collision < 0) {
                QueueMapPieceHit(collision, data->attack << 4);
                MoveEntityWithMapCollision((EntityBody *)self);
                SeraExplodingShot_SpawnGroundShockwaveAndRemove(self, data);
                return;
            }
            if (!(self->variant & 0x80))
                QueueCollisionBody(self);
            break;
        case 1:
            SeraExplodingShot_SpawnGroundShockwaveAndRemove(self, data);
            return;
        case 2:
            RemoveObject(self);
            return;
    }
}

SeraExplodingShotStateFunc g_seraExplodingShotStates[3] = {
    SeraExplodingShot_Init,
    SeraExplodingShot_ChargeWhileAiming,
    SeraExplodingShot_FlyAtTarget,
};
