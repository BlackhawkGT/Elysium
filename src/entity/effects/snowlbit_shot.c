#include "angles.h"
#include "cannon_fish_snowlbit.h"
#include "effect_functions.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "hit_record.h"
#include "player.h"
#include "struct_copies.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_dispatch.h"
#include "position_math_functions.h"

/* 0x800F1DEC */
void SnowlbitShot_Init(SceneObject *self)
{
    SnowlbitShotData *data = SNOWLBIT_SHOT_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    data->timer = 20;
    data->size = 0;
    self->state = 1;
    self->step = 0;
}

/* 0x800F1FBC */
void SnowlbitShot_SpinAndFly(SceneObject *self)
{
    short point[4];
    EntityPosition *position;
    int damage;
    int collision;
    SnowlbitShotData *data = SNOWLBIT_SHOT_DATA(self);
    position = &self->position.coordinates;
    self->rotation.roll = (self->rotation.roll + 256) & ANGLE_MASK;
    MovePositionByRotation(position, &self->rotation, 0, 0, self->velocity.z);
    MatrixBatteryShell_DrawFlameLayers(self);
    damage = self->spawn.values.spawnValue;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    point[0] = self->position.components.x.parts.units;
    point[1] = self->position.components.y.parts.units;
    point[2] = self->position.components.z.parts.units;
    collision = TestEntityMapCollision((EntityBody *)self);
    if (collision < 0 || (data->hit.flags & HIT_TOUCH) != 0) {
        QueueMapPieceHit(collision, damage);
        RemoveObject(self);
        return;
    }
    if (--data->timer == 0) {
        self->state = 2;
        return;
    }
    self->previousPosition = *position;
    SAVE_PREVIOUS_FACING(self);
    AddHitSphere(point, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400008),
                 damage | (HIT_ATTACK | HIT_KNOCKDOWN));
}

extern SceneObjectFunc g_snowlbitShotFlightSteps[];

/* 0x800F1E18 */
void SnowlbitShot_RunFlightStep(SceneObject *self)
{
    ENTITY_HANDLER(self, g_snowlbitShotFlightSteps, step)(self);
}
