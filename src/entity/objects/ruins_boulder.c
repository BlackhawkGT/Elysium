#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "sound_names.h"

/* 0x800F8B1C */
void RuinsBoulder_WaitForFlag(Model *self)
{
    if (IsGameFlagSet((uint16_t)self->spawn.values.spawnValue2)) {
        ENTITY_START_STATE(self, 2);
        PlaySoundAt(SOUND_RUINS_BOULDER_REMOVE, &self->position.coordinates);
    }
    QueueCollisionProbe(self, 1, 0, 0);
}

/* 0x800F8B74 */
void RuinsBoulder_Remove(Model *self)
{
    ClearCollisionLinksForOwner(self);
    RemoveModel(self);
}
