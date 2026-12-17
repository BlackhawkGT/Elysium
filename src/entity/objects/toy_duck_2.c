#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "models_props.h"
#include "object_functions.h"
#include "toy_duck_steps.h"

/* 0x800EEB0C */
void ToyDuck_HopWhenBumped(Model *self)
{
    int landed;
    int speed;
    ToyDuckData *data = TOY_DUCK_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->flags = 0x48;
            data->stopped = 0;
            ClearCollisionLinksForOwner(self);
            data->heading = data->nextHeading;
            speed = self->velocity.z;
            self->rotation.pitch = 0;
            self->rotation.roll = 0;
            self->airborne = 1;
            if ((speed < 0 ? -speed : speed) < 672) {
                self->velocity.z = -672;
            } else {
                self->velocity.z = -(self->velocity.z < 0 ? -self->velocity.z : self->velocity.z);
            }
            self->velocity.x = 0;
            self->velocity.y = -256;
            self->acceleration.x = 0;
            self->acceleration.y = 64;
            self->acceleration.z = 64;
            break;
        case 1:
            landed = MoveToyDuckWithBounce(self, data->heading);
            if (landed == 0) {
                return;
            }
            self->velocity.z <<= 1;
            self->airborne = 0;
            self->velocity.y = 0;
            data->flags &= ~8;
            self->phase++;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, data->heading, 0, 0, self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (self->velocity.z >= 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}
