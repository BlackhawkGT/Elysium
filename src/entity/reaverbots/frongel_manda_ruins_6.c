#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "frongel.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sera.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"

/* 0x800F9840 */
uint32_t Frongel_Variant1_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    FrongelData *data = FRONGEL_DATA(self);
    data->moveEvents = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->moveEvents |= 1;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->moveEvents |= 2;
        }
        if ((data->swingBits & FRONGEL_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->moveEvents |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->moveEvents |= 1;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->moveEvents |= 2;
            }
        }
    }
    QueueCollisionBody(self);
    result = GetEntityFloorHeight(self);
    if ((signed char)self->airborne == 0) {
        if (16 < result - self->position.components.y.parts.units) {
            data->moveEvents |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
    }
    if (((data->swingBits & FRONGEL_BOUNCES) == 0) && ((collision & COLLISION_FLOOR) != 0)) {
        data->moveEvents |= 4;
    }
    return 0;
}
