#include "callbacks_entity.h"
#include "cannon_fish_snowlbit.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "nino_ruins_fish_scales.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "wrapped_weapon_updates.h"

/* 0x800EF480 */
uint32_t NinoRuinsFish_MoveWithCollision(Actor *self)
{
    NinoRuinsFishData *data = NINO_RUINS_FISH_DATA(self);
    int result;
    uint32_t collision;
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= 1;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= 2;
        }
        if ((data->status & NINO_RUINS_FISH_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->contact |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= 1;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= 2;
            }
        }
    }
    QueueCollisionBody(self);
    return 0;
}
