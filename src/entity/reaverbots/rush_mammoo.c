#include "actor_animation_status.h"
#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "mammoo.h"
#include "mammoo_combat.h"
#include "math_macros.h"
#include "rush_mammoo_charge.h"
#include "rush_mammoo_reactions.h"
#include "angles.h"
#include "game_globals.h"
#include "random.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F20B0 */
void RushMammoo_CryAndCharge(Actor *self)
{
    int footing;
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 9;
            self->velocity.z = 0;
            self->turnSpeed = 80;
            data->goalHeading = data->headingToPlayer;
            self->phase++;
            break;
        case 1:
            /* The turning call runs twice. */
            if (ABS(TurnEntityToward((struct EntityBody *)self, (uint32_t)data->goalHeading, (int)self->turnSpeed)) <=
                self->turnSpeed) {
                self->rotation.heading = data->goalHeading;
                data->status &= ~0x10u;
                self->animation = 14;
                PlaySoundAt(SOUND_RUSH_MAMMOO_CHARGE, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 2:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                data->timer = 60;
                self->animation = 28;
                self->velocity.z = -1440;
                self->phase++;
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            data->timer--;
            if ((data->timer == 0) || ((data->status & (RUSH_MAMMOO_PLAYER_AHEAD | RUSH_MAMMOO_PLAYER_BESIDE)) == 0)) {
                data->status &= ~0x30u;
                self->velocity.z = 0;
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
    }
    footing = RushMammoo_StickToFloor(self, 2);
    if (footing == 2) {
        self->velocity.z = 0;
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0CF4 */
void SpawnScatteredDebris(Actor *self)
{
    uint16_t angle;
    Model *debris;
    Unit *dust;
    uint32_t random;
    random = NEXT_RANDOM2();
    angle = (uint16_t)((random & 0x3ff) - ANGLE_45) + self->rotation.heading;
    g_workPoint.parts = MakeHeadingVectorXZ((short)angle, 128);
    g_workPoint.parts.x += ((g_randomSeed >> 10) & 0x3f) - 31;
    g_workPoint.parts.z += ((g_randomSeed >> 16) & 0x3f) - 31;
    debris = CreateStageModel();
    if (debris != 0) {
        debris->flags = 1;
        debris->type = 0x20;
        debris->spawnFlags |= 2;
        debris->variant = angle & 1;
        debris->position.components.x.value = (self->position.components.x.parts.units + g_workPoint.parts.x) << 16;
        debris->position.components.z.value = (self->position.components.z.parts.units + g_workPoint.parts.z) << 16;
        random = NEXT_RANDOM2();
        debris->velocity.y = -2048 - (random & 0x3ff);
        debris->velocity.z = -256 - ((random >> 10) & 0x1ff);
        debris->scale.x = debris->scale.y = debris->scale.z = ((random >> 19) & 0x7ff) + 1024;
        random = (NEXT_RANDOM2() & 0x1f) - 128;
        debris->position.components.y.value =
            (self->position.components.y.parts.units + random - (debris->scale.x >> 6)) << 16;
        debris->acceleration.y = 192;
        debris->rotation.heading = (angle + ANGLE_180) & ANGLE_MASK;
    }
    dust = CreateCommonUnit();
    if (dust != 0) {
        dust->flags = 1;
        dust->type = 0;
        dust->spawnFlags |= 5;
        dust->variant = 3;
        /* When no model was free, debris is NULL and these reads hit low memory. */
        dust->position.x = debris != 0 ? debris->position.components.x.parts.units : 0;
        dust->position.y = debris != 0 ? debris->position.components.y.parts.units : 0;
        dust->position.z = debris != 0 ? debris->position.components.z.parts.units : 0;
        dust->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 0x100;
    }
}
