#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "kimotoma_c_prop_steps.h"
#include "player_struct.h"
#include "struct_copies.h"

/* 0x800EC8FC */
void KimotomaCProps_HeldByPlayer(Model *self)
{
    int release;
    LongVector orientation;
    PropData *data = PROP_DATA(self);
    Player *player = &g_player;
    if (self->phase == 0) {
        data->liftFlagsData.lift.liftFlags = 1;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -16, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&orientation, 0, -256, -768);
            self->velocity.x = 0;
            self->velocity.y = orientation.y;
            self->velocity.z = orientation.z;
            data->liftFlagsData.lift.liftFlags = 2;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->liftFlagsData.lift.liftFlags = 0;
        }
        self->acceleration.y = 64;
        {
            uint16_t playerHeading = player->rotation.heading;
            self->rotation.heading = playerHeading;
            self->moveHeading = playerHeading;
        }
        self->airborne = 1;
        self->entityCollision = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        FallStagePropUntilHit(self);
    }
}
