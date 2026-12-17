#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "main_resource_sound_dispatch.h"
#include "models_misc.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "struct_copies.h"
#include "units.h"
#include "world_units.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "position_math_functions.h"

/* 0x800EE518 */
Unit *MatrixBatteryShell_SpawnSmokePuffAhead(SceneObject *self)
{
    Unit *puff;
    LongVector ahead;
    puff = CreateCommonUnit();
    if (puff != 0) {
        ahead = RotateVectorYXZ(&self->rotation, 0, 0, 1024);
        puff->flags = 1;
        puff->type = 0;
        puff->variant = 3;
        puff->spawnFlags |= 2;
        puff->position.x = (self->position.components.x.value + ahead.x) >> 16;
        puff->position.y = (self->position.components.y.value + ahead.y) >> 16;
        puff->position.z = (self->position.components.z.value + ahead.z) >> 16;
        puff->spawn.values.spawnValue = 192;
    }
    return puff;
}

typedef struct FixedPosition {
    uint32_t x, y, z;
} FixedPosition;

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
