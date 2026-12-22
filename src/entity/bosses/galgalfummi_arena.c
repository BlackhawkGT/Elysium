#include "balfura_geetz_gatz_data.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_allocators.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "galgalfummi.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_props.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x80100010 */
void GalgalfummiArena_SpawnOtomarn(SmallEntity *self, unsigned index)
{
    Model *model = CreateStageModel();
    if (model) {
        model->flags = 3;
        model->type = 0x35;
        model->subtype = 0;
        model->variant = (uint8_t)index;
        model->statsRow = self->statsRow;
        model->spawnFlags |= 2;
        model->spawn.spawnSettings = 1;
        model->position.components.x.parts.units = 512;
        model->position.components.y.parts.units = 64;
        model->position.components.z.parts.units = 0;
        model->rotation.heading = index << 10;
        OTOMARN_DATA(model)->spawner = self;
    }
    {
        /* Callers pass indices 0 to 3. */

        uint8_t childBit = (uint8_t)(1u << (index + 4));
        uint8_t flags = self->spawn.settings.spawnSetting;
        *(signed char *)&self->spawn.settings.spawnSetting3 = -0x10;
        self->spawn.settings.spawnSetting = flags | childBit;
    }
}

/* 0x800FFF14 */
void GalgalfummiArena_SpawnBalfura(SmallEntity *spawner)
{
    Actor **data = (Actor **)&spawner->data;
    Actor *newChild;
    newChild = CreateActor();
    data[1] = newChild;
    if (newChild != 0) {
        newChild->flags = 3;
        data[1]->type = 0x3e;
        data[1]->subtype = 0;
        data[1]->variant = 0;
        data[1]->statsRow = spawner->statsRow;
        data[1]->spawnFlags |= 2;
        data[1]->spawn.spawnSettings = 0;
        *(uint16_t *)&data[1]->position.components.x.parts.units = 512;
        data[1]->position.components.y.parts.units = -4096;
        *(uint16_t *)&data[1]->position.components.z.parts.units = 0;
        *(uint16_t *)&data[1]->rotation.heading = 0;
        BALFURA_DATA(data[1])->parent = spawner;
        GALGALFUMMI_DATA(data[0])->linkedEntity = data[1];
    }
    *(signed char *)&spawner->spawn.settings.spawnSetting2 = -0x10;
    spawner->spawn.settings.spawnSetting |= GALGALFUMMI_ARENA_BALFURA_PRESENT;
}
