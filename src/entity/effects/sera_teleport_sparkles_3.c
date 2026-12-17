#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_misc.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sera_teleport_sparkles.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800ED3E4 */
void SeraTeleportSparkles_Init(Model *self, SparkleSet *data)
{
    uint32_t i;
    uint32_t random;
    data->done = 0;
    data->count = 1;
    for (i = 0; i < 16; i++) {
        random = NEXT_RANDOM2();
        data->sparkles[i].x = (random & 0x1f) + self->position.components.x.parts.units - 16;
        random = NEXT_RANDOM2();
        data->sparkles[i].y = self->position.components.y.parts.units - (random & 0xff);
        random = NEXT_RANDOM2();
        data->sparkles[i].z = (random & 0x1f) + self->position.components.z.parts.units - 16;
        random = NEXT_RANDOM2();
        data->sparkles[i].angle = random & 0xfff;
        random = NEXT_RANDOM2();
        data->sizes[i] = (random & 3) + 2;
        random = NEXT_RANDOM2();
        data->timer[i] = (random & 0xf) + 24;
    }
    DrawSeraTeleportSparkles(self, data);
    self->state++;
}
