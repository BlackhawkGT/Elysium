#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "event_scene.h"
#include "random.h"
#include "entity_allocators.h"
#include "sound_names.h"

/* 0x800F0758 */
void BonneDrache_SaulKada_FlyInUntilNearPlayer(Model *self)
{
    int distanceToPlayer;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    if (self->phase == 0) {
        ResetBonneDracheMotion(self);
        data->statusData.bytes.status = 0x20;
        data->flags |= BONNE_DRACHE_NO_WALL_COLLISION;
        self->velocity.z = -3072;
        ENTITY_START_PHASE(self, 1);
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    distanceToPlayer = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (distanceToPlayer < 7000) {
        self->step = 12;
        ENTITY_RESET_PHASE(self);
        PlaySoundAt(SOUND_BONNE_DRACHE_FLYBY, &self->position.coordinates);
    }
}

/* 0x800EFD50 */
void BonneDrache_Pokte_HoverThenRise(Model *self, BonneDracheData *data, EventScene *scene)
{
    Unit *particle;
    int i;
    int radius;
    int angle;
    if (scene->actorTimeData.actor.actorTime == 0) {
        self->step = 0;
        self->phase = 0;
    }
    switch (self->step) {
        case 0:
            data->work.hover.bobPhase = 0;
            self->velocity.y = 0;
            self->step++;
        case 1:
            self->position.components.y.parts.units =
                data->work.hover.baseHeight -
                (short)((g_sinTable64[(data->work.hover.bobPhase >> 1) & 0x3f] * 32) >> 12);
            if ((signed char)self->spawn.settings.spawnSetting != 0 && (short)data->work.hover.bobPhase == 0) {
                self->spawn.settings.spawnSetting = 0;
                data->work.hover.countdown = 4;
                self->step++;
            } else {
                data->work.hover.bobPhase = (data->work.hover.bobPhase + 1) & 0x7f;
            }
            break;
        case 2:
            self->velocity.y += 8;
            if (self->velocity.y >= 256) {
                self->velocity.y = 256;
                self->step++;
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, -self->velocity.y, 0);
    if (data->work.hover.countdown > 0) {
        for (i = 0; i < 4; i++) {
            particle = CreateCommonUnit();
            if (particle != 0) {
                particle->type = 3;
                particle->subtype = 0;
                particle->flags |= 1;
                particle->variant = 10;
                angle = i * 1024 + data->work.hover.countdown * 512;
                radius = (NEXT_RANDOM2() & 0x1f) + 180;
                *(uint16_t *)&particle->spawn.values.spawnValue = angle;
                angle = (angle >> 6) + (NEXT_RANDOM2() & 7);
                particle->position.x =
                    (short)((g_sinTable64[angle & 0x3f] * radius) >> 12) + self->position.components.x.parts.units;
                particle->position.y = (NEXT_RANDOM2() & 3) | -0xc0;
                particle->position.z =
                    self->position.components.z.parts.units - (short)((g_cosTable64[angle & 0x3f] * radius) >> 12);
            }
        }
        data->work.hover.countdown--;
    }
}

/* 0x800EF9B4 */
void BonneDrache_Pokte_DescendAndHover(Model *self, BonneDracheData *data)
{
    Unit *particle;
    int i;
    int radius;
    int angle;
    switch (self->step) {
        case 0:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            if (self->position.components.y.parts.units >= data->work.hover.topHeight) {
                self->step++;
            }
            break;
        case 1:
            self->velocity.y -= 8;
            if (self->velocity.y <= 64) {
                self->velocity.y = 64;
                if (self->phase == 0 && self->position.components.y.parts.units >= data->work.hover.baseHeight - 96) {
                    data->work.hover.countdown = 4;
                    self->phase++;
                }
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            if (self->position.components.y.parts.units >= data->work.hover.baseHeight) {
                self->step++;
                self->position.components.y.parts.units = data->work.hover.baseHeight;
                data->work.hover.bobPhase = 0;
            }
            break;
        case 2:
            self->position.components.y.parts.units =
                data->work.hover.baseHeight - ((g_sinTable64[(data->work.hover.bobPhase >> 1) & 0x3f] * 32) >> 12);
            if ((signed char)self->spawn.settings.spawnSetting != 0 && (short)data->work.hover.bobPhase == 0) {
                self->spawn.settings.spawnSetting = 0;
                self->step++;
                self->velocity.y = 0;
            } else {
                data->work.hover.bobPhase = (data->work.hover.bobPhase + 1) & 0x7f;
            }
            break;
    }
    if (data->work.hover.countdown > 0) {
        for (i = 0; i < 4; i++) {
            particle = CreateCommonUnit();
            if (particle != 0) {
                particle->type = 3;
                particle->subtype = 0;
                particle->flags |= 1;
                particle->variant = 10;
                angle = i * 1024 + data->work.hover.countdown * 512;
                radius = (NEXT_RANDOM2() & 0x1f) + 180;
                *(uint16_t *)&particle->spawn.values.spawnValue = angle;
                angle = (angle >> 6) + (NEXT_RANDOM2() & 7);
                particle->position.x =
                    ((g_sinTable64[angle & 0x3f] * radius) >> 12) + self->position.components.x.parts.units;
                particle->position.y = (NEXT_RANDOM2() & 3) | -0xc0;
                particle->position.z =
                    self->position.components.z.parts.units - ((g_cosTable64[angle & 0x3f] * radius) >> 12);
            }
        }
        data->work.hover.countdown--;
    }
}
