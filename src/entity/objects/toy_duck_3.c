#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_props.h"
#include "object_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "toy_duck_functions.h"
#include "toy_duck_steps.h"
#include "sound_names.h"

/* 0x800EEC94 */
void ToyDuck_KnockedFlying(Model *self)
{
    int landed;
    ToyDuckData *data = TOY_DUCK_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->flags = 0x4a;
            data->stopped = 0;
            ClearCollisionLinksForOwner(self);
            data->heading = data->nextHeading;
            self->rotation.pitch = 0;
            self->rotation.roll = 0;
            self->airborne = 1;
            self->velocity.x = 0;
            self->velocity.y = -768;
            self->velocity.z = 64000;
            self->acceleration.x = 0;
            self->acceleration.y = 64;
            self->acceleration.z = 64;
            PlaySoundAt(SOUND_TOY_DUCK_HIT, &self->position.coordinates);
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

/* 0x800EE704 */
void ToyDuck_RunStep(Model *self)
{
    int hit;
    ToyDuckData *data = TOY_DUCK_DATA(self);
    if ((data->flags & 2) == 0) {
        hit = CheckToyDuckHit(self);
        if (IsPlayerStandingOnEntity(self) != 0) {
            if (hit > 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
        } else if (hit > 0) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        } else if (hit < 0 && data->hitCooldown == 0) {
            data->hitCooldown = 8;
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (data->hitCooldown != 0) {
        data->hitCooldown--;
    }
    if (ToyDuck_BounceOffCollision(self) != 0 && data->hitCooldown == 0) {
        data->hitCooldown = 8;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    g_toyDuckSteps[self->step](self);
    if (ToyDuck_MoveWithCollision(self) != 0) {
        self->airborne = 1;
        if ((data->flags & 8) == 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
}

ModelFunc g_toyDuckSteps[6] = {
    ToyDuck_Stop,          ToyDuck_Rest,          ToyDuck_GlideWhenHitWhileRidden,
    ToyDuck_FallAndBounce, ToyDuck_HopWhenBumped, ToyDuck_KnockedFlying,
};
