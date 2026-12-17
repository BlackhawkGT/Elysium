#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_horokko.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800E80E8 */
void JumpingHorokko_DropToFloor(Actor *self)
{
    int landed;
    uint32_t random;
    if (self->phase == 0) {
        self->animation = 2;
        *(signed char *)&HOROKKO_DATA(self)->status = -0x3c;
        self->velocity.y = 64;
        self->acceleration.y = 64;
        self->velocity.z = 0;
        self->airborne = 1;
        ENTITY_START_PHASE(self, 1);
    }
    landed = Golbesh_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            self->velocity.z = -128;
            random = NEXT_RANDOM2();
            self->rotation.heading = (short)((random & 0xff) << 4);
            self->subPhase++;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            return;
        }
        SetStateFromVariantA(self);
        self->velocity.y = 0;
        self->airborne = 0;
    }
}
