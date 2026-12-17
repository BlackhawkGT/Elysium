#include "balfura_geetz_gatz_data.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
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
#include "entity_allocators.h"

/* 0x800FFBB8 */
void GalgalfummiArenaController_SpawnBossAndOtomarns(SmallEntity *self)
{
    Model *model;
    Actor **children = (Actor **)&self->data;
    int i;
    for (i = 0; i < 4; ++i) {
        model = CreateStageModel();
        if (model) {
            uint8_t flags = model->spawnFlags;
            model->flags = 3;
            model->type = 0x35;
            model->subtype = 0;
            model->variant = (uint8_t)i;
            model->statsRow = self->statsRow;
            model->spawnFlags = flags | 2;
            model->spawn.spawnSettings = 0;
            model->position.components.x.parts.units = 512;
            model->position.components.y.parts.units = 32 - i * 32;
            model->position.components.z.parts.units = 0;
            model->rotation.heading = i * 1024;
            OTOMARN_DATA(model)->spawner = self;
        }
    }
    children[1] = CreateActor();
    if (children[1]) {
        children[1]->flags = 3;
        children[1]->type = 0x3e;
        children[1]->subtype = 0;
        children[1]->variant = 0;
        children[1]->statsRow = self->statsRow;
        children[1]->spawnFlags |= 2;
        children[1]->spawn.spawnSettings = 0;
        children[1]->position.components.x.parts.units = 512;
        children[1]->position.components.y.parts.units = -4096;
        children[1]->position.components.z.parts.units = 0;
        children[1]->rotation.heading = 0;
        BALFURA_DATA(children[1])->parent = self;
    }
    children[0] = CreateActor();
    if (children[0]) {
        children[0]->flags = 3;
        children[0]->type = 0x2b;
        children[0]->variant = 0;
        children[0]->statsRow = self->statsRow;
        children[0]->spawnFlags |= 2;
        children[0]->spawn.spawnSettings = 0;
        children[0]->position.components.x.parts.units = 1536;
        children[0]->position.components.y.parts.units = -384;
        children[0]->position.components.z.parts.units = -1024;
        children[0]->rotation.heading = 2048;
        GALGALFUMMI_DATA(children[0])->spawner = self;
        GALGALFUMMI_DATA(children[0])->linkedEntity = children[1];
    }
    *(signed char *)&self->spawn.settings.spawnSetting = 0xf1;
    *(signed char *)&self->spawn.settings.spawnSetting2 = 0xf0;
    *(signed char *)&self->spawn.settings.spawnSetting3 = 0xf0;
    ++self->state;
}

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
