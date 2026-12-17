#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "glyde_bomb.h"
#include "long_vector_views.h"
#include "models_misc.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "struct_copies.h"

/* 0x800F70F8 */
void GlydeBomb_Carried(Model *self)
{
    Player *player = &g_player;
    GlydeBombData *data = GLYDE_BOMB_DATA(self);
    uint32_t result;
    LongVectorHalves throwVelocity;
    if (self->phase == 0) {
        data->flags = 0xd;
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -20, 0);
    result = GetLiftedEntityRelease(self);
    if (result != 0) {
        if (result == 1) {
            BuildOrientationFromVector(&throwVelocity.vector, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = throwVelocity.halves.y.low;
            self->velocity.z = throwVelocity.halves.z.low;
            data->flags = 3;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->flags = 1;
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        FallAndBounceGlydeBomb(self);
    }
}
