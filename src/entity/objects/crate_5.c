#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "long_vector_views.h"
#include "object_functions.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800F70B0 */
void Crate_HoldUntilThrown(Model *self)
{
    uint16_t playerHeading;
    uint32_t release;
    LongVectorHalves orientation;
    Player *player = &g_player;
    if (self->phase == 0) {
        self->travelHeadingData.collisionMode = 0x49;
        self->spawn.settings.spawnSetting2 = 1;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -16, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&orientation.vector, 0, -256, -768);
            self->velocity.x = 0;
            self->velocity.y = orientation.halves.y.low;
            self->velocity.z = orientation.halves.z.low;
            self->travelHeadingData.collisionMode = 99;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            self->travelHeadingData.collisionMode = 0x61;
        }
        self->acceleration.y = 64;
        playerHeading = player->rotation.heading;
        self->rotation.heading = player->rotation.heading;
        self->moveHeading = playerHeading;
        self->airborne = 1;
        self->pitchSpeed = 16;
        self->entityCollision = 0;
        self->targetZData.contacts = 0;
        self->spawn.settings.spawnSetting4 = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Crate_TumbleAndLand(self);
    }
}
