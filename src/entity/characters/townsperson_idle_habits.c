#include "scalar_types.h"
#include "entity.h"
#include "entity_views.h"
#include "angles.h"
#include "game_functions.h"
#include "game_globals.h"
#include "random.h"
#include "townsperson.h"
#include "townsperson_data.h"
#include "character_functions.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "scene_entity_functions.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "townsperson_idle.h"
#include "stage_functions.h"

/* 0x800E8380 */
void Townsperson_StandStill(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    TownspersonData *data = TOWNSPERSON_DATA(self);
    if (!self->phase) {
        self->animation = 0;
        data->behavior = 6;
        data->lookMode = 1;
        ENTITY_START_PHASE(self, 1);
    }
    if (data->lookHoldTimer)
        data->lookHoldTimer = 60;
}

/* 0x800E8814 */
void Townsperson_WaitAndWatchPlayer(Actor *self)
{
    int distance;
    int angle;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    TownspersonData *data = TOWNSPERSON_DATA(self);
    EntityBody *player = &g_playerEntity;
    switch (self->subPhase) {
        case 0:
            self->animation = 0;
            data->behavior = 6;
            self->subPhase = 1;
            data->timer = g_townspersonWatchTimes[NEXT_RANDOM2() & 15];
        case 1:
            data->lookMode = 1;
            distance = GetEntityDistance((EntityBody *)self, player);
            if (distance < 256) {
                angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                angle = ShortestAngleDelta12(self->rotation.heading, angle);
                if ((uint32_t)(angle + 512) < 1024) {
                    self->subPhase = 2;
                }
            }
            break;
        case 2:
            data->lookMode = 2;
            distance = GetEntityDistance((EntityBody *)self, player);
            angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angle = ShortestAngleDelta12(self->rotation.heading, angle);
            if (distance > 384 || (uint32_t)(angle + 640) > 1280) {
                data->lookHoldTimer = 0;
                self->subPhase = 1;
            }
            break;
    }
    if (data->lookHoldTimer) {
        data->lookHoldTimer = 60;
    }
    if (--data->timer == 0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E7FB0 */
void Townsperson_RunIdleKind(Actor *self)
{
    g_townspersonIdleKinds[self->spawn.settings.spawnSetting2 & 7](self);
}
