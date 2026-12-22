#include "angles.h"
#include "balfura_geetz_gatz_data.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "galgalfummi.h"
#include "galgalfummi_arena_controller.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
void GalgalfummiArena_SpawnBalfura();
void GalgalfummiArena_SpawnOtomarn();


/* 0x800FFDF4 */
void GalgalfummiArenaController_SpawnEnemiesUntilCleared(SmallEntity *self)
{
    int flags, index, timer;
    if (!(self->spawn.settings.spawnSetting & GALGALFUMMI_ARENA_BALFURA_PRESENT)) {
        timer = self->spawn.settings.spawnSetting2 - 1;
        self->spawn.settings.spawnSetting2 = timer;
        if ((signed char)timer == 0)
            GalgalfummiArena_SpawnBalfura(self);
    }
    for (index = 0; index < 4; ++index) {
        flags = *(signed char *)&self->spawn.settings.spawnSetting;
        if (!(flags & (1 << (index + 4)))) {
            timer = self->spawn.settings.spawnSetting3 - 1;
            self->spawn.settings.spawnSetting3 = timer;
            if ((signed char)timer == 0)
                GalgalfummiArena_SpawnOtomarn(self, index);
            break;
        }
    }
    if (self->statsRow && (self->spawn.settings.spawnSetting & GALGALFUMMI_ARENA_BOSS_DEFEATED)) {
        SetGameFlag(FLAG_MOTHER_ZONE_A_AREA2_CLEARED);
        ++self->state;
    }
}

/* 0x800FFEE0 */
void GalgalfummiArenaController_RemoveWhenIdle(SmallEntity *self)
{
    if (!(*(signed char *)&self->spawn.settings.spawnSetting & 0xF1))
        RemoveSmallEntity(self);
}

extern SmallEntityFunc g_galgalfummiArenaControllerStates[];

/* 0x800FFB7C */
void UpdateGalgalfummiArenaController(SmallEntity *self)
{
    g_galgalfummiArenaControllerStates[self->state](self);
}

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
