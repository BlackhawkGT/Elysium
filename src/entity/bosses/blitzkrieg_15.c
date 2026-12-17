#include "blitzkrieg.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "midosu.h"
#include "midosu_collision.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "state_tables.h"
#include "math_macros.h"

/* 0x800F26EC */
void Blitzkrieg_TurnTowardPlayerOnSurface(Actor *self)
{
    int turnSpeed;
    switch (self->phase) {
        case 0:
            self->turnSpeed = 64;
            self->position.components.y.value = 0;
            self->headPitchData.speedLimit = 0;
            self->velocity.z = 0;
            self->acceleration.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase++;
            break;
        case 1:
            turnSpeed = self->turnSpeed;
            if (turnSpeed >=
                ABS(TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, self->turnSpeed))) {
                self->step = 11;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800EDBC8 */
uint32_t Midosu_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    MidosuData *data = MIDOSU_DATA(self);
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
        if ((data->wallBehavior & 0x40) != 0) {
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
    return 0;
}
