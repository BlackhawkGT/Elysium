#include "balfura_geetz_gatz_data.h"
#include "common_unit_work.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "galgalfummi.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "scalar_types.h"
#include "state_tables.h"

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
