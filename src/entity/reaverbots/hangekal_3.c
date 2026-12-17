#include "long_vector_views.h"
#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "menu_data.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F1E88 */
void Hangekal_Carried(Actor *self, HangekalData *data)
{
    short wiggleTimer;
    int release;
    uint32_t random;
    LongVectorHalves throwVelocity;
    Player *player = &g_player;
    if (self->phase == 0) {
        self->animation = 2;
        random = g_randomSeed;
        random = g_randomSeed = (random * 2 + (random >> 31) + 1) ^ RANDOM_SEED_XOR;
        data->timer = (random & 7) + 12;
        self->phase++;
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    wiggleTimer = (short)((uint16_t)data->timer - 1);
    data->timer = wiggleTimer;
    if (wiggleTimer == -1) {
        random = g_randomSeed;
        random = g_randomSeed = (random * 2 + (random >> 31) + 1) ^ RANDOM_SEED_XOR;
        data->timer = (random & 7) + 12;
    }
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->status = data->status & ~HANGEKAL_CARRIED;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity.vector, 0, -576, -1024);
            self->velocity.y = throwVelocity.halves.y.low;
            self->velocity.z = throwVelocity.halves.z.low;
            data->status |= HANGEKAL_THROWN;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
        }
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Hangekal_MoveWithWallBounce(self, data);
    }
}
