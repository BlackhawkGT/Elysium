#include "scalar_types.h"
#include "entity.h"
#include "entity_views.h"
#include "angles.h"
#include "character_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "townsperson.h"

/* 0x800E89F0 */
void Townsperson_LookAtPlayerWhenNear(Actor *self)
{
    int distance;
    int angle;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    TownspersonData *data = TOWNSPERSON_DATA(self);
    EntityBody *player = &g_playerEntity;
    switch (self->phase) {
        case 0:
            self->animation = 0;
            data->behavior = 6;
            ENTITY_START_PHASE(self, 1);
        case 1:
            data->lookMode = 1;
            distance = GetEntityDistance((EntityBody *)self, player);
            if (distance < 256) {
                angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                angle = ShortestAngleDelta12(self->rotation.heading, angle);
                if ((uint32_t)(angle + 512) < 1024) {
                    ENTITY_START_PHASE(self, 2);
                    break;
                }
            }
            if (data->lookTarget) {
                CheckFacingNearbyTarget(self, data);
            }
            break;
        case 2:
            data->lookMode = 2;
            distance = GetEntityDistance((EntityBody *)self, player);
            angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angle = ShortestAngleDelta12(self->rotation.heading, angle);
            if (distance > 384 || (uint32_t)(angle + 640) > 1280) {
                data->lookHoldTimer = 0;
                ENTITY_START_PHASE(self, 1);
            }
            break;
    }
    if (data->lookHoldTimer) {
        data->lookHoldTimer = 60;
    }
}
