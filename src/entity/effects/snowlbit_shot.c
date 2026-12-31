#include "angles.h"
#include "cannon_fish_snowlbit.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_dispatch.h"
#include "entity_helpers.h"
#include "entity_state_dispatch.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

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

/* 0x800F21B4 */
void SnowlbitShot_DrawFlameLayers(SceneObject *self)
{
    MatrixBatteryShellData *data = MATRIX_BATTERY_SHELL_DATA(self);
    uint16_t size = data->size;
    AddFlameSprite(self, 0, size - (size >> 1), 0xf0000000, 0x22007f7f);
    size = data->size;
    AddFlameSprite(self, size - (size >> 2), size - (size >> 1), 0xf0000000, 0x22003f7f);
    size = data->size;
    AddFlameSprite(self, size, size - (size >> 2), 0xf0000000, 0x2200007f);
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
    SnowlbitShot_DrawFlameLayers(self);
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

extern SceneObjectFunc g_snowlbitShotStates[];

/* 0x800F1DB0 */
void UpdateSnowlbitShot(SceneObject *self)
{
    ENTITY_HANDLER(self, g_snowlbitShotStates, state)(self);
}

/* 0x800F1E54 */
void SnowlbitShot_FollowParentPart(SceneObject *self)
{
    SnowlbitShotData *data = SNOWLBIT_SHOT_DATA(self);
    EntityRotation parentAngles;
    LongVector fromParent;
    SnowlbitShot_DrawFlameLayers(self);
    data->size += 6;
    parentAngles.pitch = data->parent->rotation.pitch;
    parentAngles.heading = data->parent->rotation.heading;
    parentAngles.roll = data->parent->rotation.roll;
    fromParent = RotateVectorYXZ(&parentAngles, 0, -4096, -1536);
    self->position.components.x.value = data->parent->position.components.x.value + (uint32_t)fromParent.x;
    self->position.components.y.value =
        data->parent->position.components.y.value + (uint32_t)fromParent.y + (uint32_t)WORLD_UNITS(128);
    self->position.components.z.value = data->parent->position.components.z.value + (uint32_t)fromParent.z;
    if (data->parent->step != 2) {
        self->state = 2;
        return;
    }
    if (--data->timer == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            self->state = 2;
            return;
        }
        self->collisionShape = &g_snowlbitShotCollisionShape;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        self->entityCollision = 0;
        self->transparency = 0x22;
        self->rotation.heading = data->parent->rotation.heading;
        self->step = 1;
        data->timer = 60;
        data->size = 64;
    }
}

/* 0x800F2254 */
void AddFlameSprite(SceneObject *self, uint32_t width, int height, uint32_t color, uint32_t command)
{
    uint32_t *packet = g_nextEffectPacket;
    packet[1] = color;
    packet[3] = command;
    packet[2] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x10000;
    packet[0] = 0x4000;
    packet[5] = width | (uint32_t)height << 16;
    g_nextEffectPacket = packet + 6;
}
