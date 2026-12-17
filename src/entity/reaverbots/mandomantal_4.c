#include "entity.h"
#include "game_functions.h"
#include "reaverbot_functions.h"
#include "reaverbots_small.h"

/* 0x800EE684 */
uint32_t Mandomantal_MoveWithCollision(Actor *self)
{
    MandomantalData *data = MANDOMANTAL_DATA(self);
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
            data->contact |= MANDOMANTAL_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= MANDOMANTAL_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->contact |= MANDOMANTAL_HIT_FLOOR_OR_CEILING;
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= MANDOMANTAL_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= MANDOMANTAL_CONTACT_WALL_Z;
            }
        }
    }
    return 0;
}
