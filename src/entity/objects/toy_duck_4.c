#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "models_props.h"
#include "object_functions.h"
#include "toy_duck_steps.h"

/* 0x800EEA68 */
void ToyDuck_FallAndBounce(Model *self)
{
    int landed;
    ToyDuckData *data = TOY_DUCK_DATA(self);
    switch (self->phase) {
        case 0:
            data->flags = 0x4b;
            *(volatile uint8_t *)(&self->phase) = 1;
            data->stopped = 0;
            ClearCollisionLinksForOwner(self);
            self->acceleration.y = 64;
            break;
        case 1:
            break;
        default:
            return;
    }
    landed = MoveToyDuckWithBounce(self, data->heading);
    if (landed != 0) {
        self->airborne = 0;
        *(volatile uint16_t *)(&self->velocity.y) = 0;
        *(volatile uint16_t *)(&data->nextHeading) = data->heading;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}
