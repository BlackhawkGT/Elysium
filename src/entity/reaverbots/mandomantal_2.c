#include "drache_ships.h"
#include "entity.h"
#include "entity_stats.h"
#include "game_functions.h"
#include "game_globals.h"
#include "mandomantal.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "world_functions.h"
#include "entity_allocators.h"

/* 0x800EE7D8 */
void Mandomantal_SpawnElectricBall(Actor *self)
{
    EntityStats *stats;
    MandomantalData *data;
    Model *model;
    data = MANDOMANTAL_DATA(self);
    if (0 != (signed char)data->phaseTimer) {
        return;
    }
    stats = g_entityStats[self->type] + self->statsRow;
    switch ((signed char)data->phase) {
        case 1:
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 0x5a;
                model->subtype = 0;
                model->spawnFlags |= 6;
                model->variant = 0;
                model->position.components.x.parts.units = self->acceleration.x;
                model->position.components.y.parts.units = self->acceleration.y;
                model->position.components.z.parts.units = self->acceleration.z;
                model->rotation.pitch = 0;
                model->rotation.heading = 0;
                model->rotation.roll = 0;
                model->spawn.settings.spawnSetting3 = stats->attackDamage;
                model->spawn.settings.spawnSetting4 = self->index;
            }
            data->phaseTimer += 96;
            break;
        case 2:
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 0x5a;
                model->subtype = 0;
                model->spawnFlags |= 6;
                model->variant = 4;
                model->position.components.x.parts.units = self->acceleration.x;
                model->position.components.y.parts.units = self->acceleration.y;
                model->position.components.z.parts.units = self->acceleration.z;
                model->rotation.pitch = 0;
                model->rotation.heading = 0;
                model->rotation.roll = 0;
                model->spawn.settings.spawnSetting3 = stats->attackDamage;
                model->spawn.settings.spawnSetting4 = self->index;
            }
            data->phaseTimer = (signed char)data->phaseTimer - 128;
            break;
        case 3:
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 0x5a;
                model->subtype = 0;
                model->spawnFlags |= 6;
                model->variant = 1;
                model->position.components.x.parts.units = self->pitchSpeed;
                model->position.components.y.parts.units = self->turnSpeed;
                model->position.components.z.parts.units = self->pitchAcceleration;
                model->rotation.pitch = 0;
                model->rotation.heading = 0;
                model->rotation.roll = 0;
                model->spawn.settings.spawnSetting3 = stats->shotDamage;
                model->spawn.settings.spawnSetting4 = self->index;
            }
            data->phaseTimer += 96;
            break;
    }
    data->phase = 0;
}
