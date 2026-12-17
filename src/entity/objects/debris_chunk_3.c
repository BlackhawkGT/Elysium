#include "callbacks_entity.h"
#include "character_functions.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "object_functions.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "entity_allocators.h"

/* 0x800F6B24 */
void DebrisChunk_SpawnSmokePuff(Model *self)
{
    Unit *puff;
    uint32_t seed;
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 0;
        puff->spawnFlags |= 5;
        puff->variant = 3;
        puff->position.x = self->position.components.x.parts.units;
        puff->position.y = self->position.components.y.parts.units;
        puff->position.z = self->position.components.z.parts.units;
        seed = NEXT_RANDOM2();
        puff->spawn.values.spawnValue = (self->scale.x >> 5) + (seed & 0x1f);
    }
}
