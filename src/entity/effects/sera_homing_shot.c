#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "math_macros.h"
#include "menu_data.h"
#include "player_data.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "sera_homing_shot_update.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"

/* 0x800F1744 */
void SeraHomingShot_SpawnExplosionAndRemove(SceneObject *self)
{
    Model *explosion = CreateCommonModel();
    if (explosion) {
        explosion->spawnFlags |= 2;
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 1;
        explosion->position.coordinates = self->position.coordinates;
        explosion->spawn.values.spawnValue = 192;
        explosion->spawn.values.spawnValue2 = 8;
    }
    RemoveObject(self);
}

/* 0x800F17C0 */
EntityPosition SeraHomingShot_ExtendPartPoints(void *self, HomingShotData *data)
{
    EntityPosition middle;
    PartPosition *innerPart;
    PartPosition *outerPart;
    ShortVector firstTip;
    ShortVector secondTip;
    innerPart = GetModelPartPosition(data->owner, 3);
    outerPart = GetModelPartPosition(data->owner, 4);
    firstTip.x = outerPart->x - (innerPart->x - outerPart->x);
    firstTip.y = outerPart->y - (innerPart->y - outerPart->y);
    firstTip.z = outerPart->z - (innerPart->z - outerPart->z);
    innerPart = GetModelPartPosition(data->owner, 6);
    outerPart = GetModelPartPosition(data->owner, 7);
    secondTip.x = outerPart->x - (innerPart->x - outerPart->x);
    secondTip.y = outerPart->y - (innerPart->y - outerPart->y);
    secondTip.z = outerPart->z - (innerPart->z - outerPart->z);
    middle.x.value = (uint32_t)(firstTip.x + secondTip.x) << 15;
    middle.y.value = (uint32_t)(firstTip.y + secondTip.y) << 15;
    middle.z.value = (uint32_t)(firstTip.z + secondTip.z) << 15;
    return middle;
}

/* 0x800F1920 */
void SeraHomingShot_TurnTowardPlayer(SceneObject *self, EntityRotation *rotation, int step)
{
    EntityPosition target;
    int heading, pitch, maxTurn, turn;
    target.x.value = g_player.position.components.x.value;
    target.y.value = g_player.position.components.y.value - 0x800000;
    target.z.value = g_player.position.components.z.value;
    heading = GetHeadingTo(&target, &self->position.coordinates);
    pitch = 2048 - GetPitchTo(&target, &self->position.coordinates);
    maxTurn = step;
    if (maxTurn < 0)
        maxTurn = -maxTurn;
    if (maxTurn > ABS(turn = ShortestAngleDelta12(heading, rotation->heading)))
        rotation->heading = heading;
    else if (turn > 0)
        rotation->heading -= step;
    else
        rotation->heading += step;
    maxTurn >>= 1;
    if (maxTurn > ABS(turn = ShortestAngleDelta12(pitch, rotation->pitch))) {
        rotation->pitch = pitch;
        return;
    }
    if (turn > 0)
        rotation->pitch -= step >> 1;
    else
        rotation->pitch += step >> 1;
}

/* 0x800F15E0 */
int SeraHomingShot_HomeOnPlayer(SceneObject *self, HomingShotData *data)
{
    int16_t position[3];
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    self->rotation.pitch += 128;
    self->rotation.heading += 128;
    if (self->entityCollision || (data->hit.flags & HIT_TOUCH))
        return 1;
    --data->timer;
    if (data->timer) {
        SeraHomingShot_TurnTowardPlayer(self, &data->angles, data->timer + 8);
        MovePositionByRotation(&self->position.coordinates, &data->angles, 0, 0, self->velocity.z);
        if (CheckShieldArmBlockAndSpawnFlash((EntityBody *)self, 64))
            return 2;
        position[0] = self->position.components.x.parts.units;
        position[1] = self->position.components.y.parts.units;
        position[2] = self->position.components.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        AddHitSphere(position, &data->hit, (uint32_t)self->index << 24 | HIT_CLASS_ENEMY_ATTACK | 0x10,
                     data->attack | HIT_ATTACK);
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        return 0;
    }
    return 1;
}

/* 0x800F135C */
void UpdateSeraHomingShot(SceneObject *self)
{
    HomingShotData *shotData = (HomingShotData *)&self->data;
    int result = g_seraHomingShotStates[self->state](self, shotData);
    int collision;
    switch (result) {
        case 0:
            collision = TestEntityMapCollision((EntityBody *)self);
            if (collision < 0) {
                QueueMapPieceHit(collision, shotData->attack << 4);
                MoveEntityWithMapCollision((EntityBody *)self);
                SeraHomingShot_SpawnExplosionAndRemove(self);
                return;
            }
            if (!(self->variant & 0x80))
                QueueCollisionBody(self);
            break;
        case 1:
            SeraHomingShot_SpawnExplosionAndRemove(self);
            return;
        case 2:
            RemoveObject(self);
            return;
    }
}

/* 0x800F1450 */
int SeraHomingShot_Init(SceneObject *self, HomingShotData *data)
{
    EntityPosition target;
    EntityPosition out;
    EntityPosition *pos;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveObject(self);
        return 2;
    }
    self->flags |= ENTITY_VISIBLE;
    data->owner = self->spawn.owner;
    out = SeraHomingShot_ExtendPartPoints(self, data);
    pos = &self->position.coordinates;
    *pos = out;
    target.x.value = g_player.position.components.x.value;
    target.y.value = g_player.position.components.y.value - WORLD_UNITS(128);
    target.z.value = g_player.position.components.z.value;
    data->angles.pitch = ANGLE_180 - GetPitchTo(&target, pos);
    data->angles.heading = data->owner->rotation.heading + self->variant * 512 - 1024;
    data->angles.roll = 0;
    *(uint32_t *)&self->rotation = 0;
    *(uint32_t *)&self->rotation.roll = 0;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    SCENE_OBJECT_DATA(self)->velocity.tail.zAndTypeWork = 0xfffffc00;
    *(FixedPosition *)&self->previousPosition = *(FixedPosition *)&self->position;
    MovePositionByRotation(&self->previousPosition, &data->angles, 0, 0, -self->velocity.z * 2);
    self->collisionShape = &g_seraHomingShotCollisionShape;
    self->entityCollision = 0;
    data->timer = 64;
    data->attack = g_entityStats[data->owner->type]->attackDamage;
    data->hit.flags = 0;
    SetSecondaryMotionModeBits(self, 1, 1);
    self->state++;
    return 0;
}
