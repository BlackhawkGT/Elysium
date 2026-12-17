#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_horokko.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "struct_copies.h"

/* 0x800E8B18 */
void JumpingHorokko_LeapAtPlayer(Actor *self)
{
    EntityPosition target;
    HorokkoData *data = HOROKKO_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            data->status = 0x48;
            self->acceleration.y = 64;
            *(short *)&self->phase = 1;
            self->animation = 0;
            data->extra.timer = 30;
        case 1:
            self->rotation.heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            if (--data->extra.timer == 0) {
                *(short *)&self->phase = 2;
                ResetScale(self);
            }
            break;
        case 2:
            *(short *)&self->phase = 3;
            self->animation = 2;
            self->rotation.heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            *(int *)&self->velocity = 0;
            self->velocity.x = 0;
            target = player->position.coordinates;
            target.y.value = self->position.components.y.value;
            self->velocity.y = CalcArcSpeedY(&self->position.coordinates, &target, 768, 64, 1024);
            self->velocity.z = -768;
            self->airborne = 1;
        case 3:
            data->status |= HOROKKO_ATTACKING;
            if (Golbesh_FallAndBounce(self, (int)self->rotation.heading) != 0) {
                SetStateFromVariantA(self);
                self->airborne = 0;
                self->velocity.y = 0;
            }
    }
    g_attackClaimFlagsStorage.frames.current |= 1;
}
