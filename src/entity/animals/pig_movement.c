#include "flag_names.h"
#include "pig_movement.h"
#include "entity.h"
#include "carryable_actor_data.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"

/* 0x800EAF28 */
uint32_t Pig_MoveWithCollision(Actor *self)
{
    int floorY;
    CarryableActorData *data = PIG_DATA(self);
    QueueCollisionBody(self);
    self->mapCollision = 0;
    floorY = TestEntityMapCollision((EntityBody *)self);
    if (floorY < 0) {
        self->mapCollision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)self->mapCollision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((self->mapCollision & COLLISION_WALL) != 0 &&
            (data->headingData.bytes.status & PIG_BOUNCES_OFF_WALLS) != 0) {
            ReflectAnglesOnCollision(&self->rotation, self->mapCollision);
            data->headingData.bytes.status &= ~PIG_BOUNCES_OFF_WALLS;
            self->velocity.z >>= 1;
        }
        if ((self->mapCollision & COLLISION_CEILING) != 0 && self->velocity.y < 0) {
            self->velocity.y = -(self->velocity.y >> 2);
        }
    }
    floorY = GetEntityFloorHeight((EntityBody *)self);
    if ((signed char)self->airborne != 0) {
        if (self->velocity.y > 0 && self->position.components.y.parts.units >= floorY) {
            self->velocity.y = 0;
            self->position.components.y.parts.units = (short)floorY;
            self->airborne = 0;
        } else {
            self->velocity.y += self->acceleration.y;
        }
    } else {
        if (floorY - self->position.components.y.parts.units > 16) {
            data->headingData.bytes.status |= PIG_BOUNCES_OFF_WALLS;
            self->airborne = 1;
            return 0xffffffff;
        }
        self->position.components.y.value = (uint32_t)floorY << 16;
    }
    return 0;
}

/* 0x800EACF8 */
void WakePigNearPlayer(Actor *self)
{
    int outOfView;
    outOfView = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 1408, 1024);
    if (outOfView == 0 && self->variant != 2) {
        self->step = 4;
        self->phase = 0;
    }
}
