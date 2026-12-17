#include "scene_entity_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "world_functions.h"

/* 0x800EDBC4 */
void Apple_CarryUntilThrown(Model *self)
{
    uint32_t release;
    LongVector orientation;
    AppleData *data = APPLE_DATA(self);
    Player *player = &g_player;
    PlaceLiftedEntity((struct EntityBody *)self, 0, -14, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&orientation, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = orientation.y;
            self->velocity.z = orientation.z;
            data->flags |= APPLE_THROWN;
        } else {
            self->velocity.y = -512;
            self->velocity.x = 0;
            self->velocity.z = -256;
        }
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->spawn.values.spawnValue2 = 256;
        ENTITY_START_STATE(self, 1);
        Apple_FallAndBounce(self);
    }
}

/* 0x800EDCD0 */
void Apple_ClaimNearbyLinks(Model *self)
{
    uint8_t *links;
    EntityHeader *linked;
    int currentDistance;
    int i;
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        links = &((EntityHeader *)GetEntityByHandle(self->spawn.settings.spawnSetting))->spawn.settings.spawnSetting;
        for (i = 0; i < 4; i++) {
            if (*links != 0) {
                linked = GetEntityByHandle(*links);
                if (linked->spawn.settings.spawnSetting != 0) {
                    if (linked->spawn.settings.spawnSetting != self->index) {
                        currentDistance = GetEntityDistance((struct EntityBody *)linked,
                                                            GetEntityByHandle(linked->spawn.settings.spawnSetting));
                        if (currentDistance >
                            GetEntityDistance((struct EntityBody *)linked, (struct EntityBody *)self)) {
                            linked->spawn.settings.spawnSetting = self->index;
                        }
                    }
                } else {
                    linked->spawn.settings.spawnSetting = self->index;
                }
            }
            links++;
        }
    }
}
