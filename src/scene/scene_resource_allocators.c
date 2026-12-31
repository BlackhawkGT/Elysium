#include "audio_listener.h"
#include "entity.h"
#include "entity_allocators.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_struct.h"
#include "saul_kada_group_triggers.h"
#include "scalar_types.h"
#include "scene_resource_allocators.h"

/* 0x800F1080 */
void SpawnExplosionAtShortPosition(short *position)
{
    Model *explosion = CreateCommonModel();
    if (explosion) {
        explosion->flags = 1;
        explosion->spawnFlags |= 2;
        explosion->type = 7;
        explosion->subtype = 0;
        explosion->variant = 0;
        explosion->position.components.x.value = (int)position[0] * 65536;
        explosion->position.components.y.value = (int)position[1] * 65536;
        explosion->position.components.z.value = (int)position[2] * 65536;
        explosion->spawn.values.spawnValue = position[3];
        explosion->spawn.values.spawnValue2 = 0;
    }
}
