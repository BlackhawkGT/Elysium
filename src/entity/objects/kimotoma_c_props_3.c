#include "entity.h"
#include "entity_stats.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "entity_allocators.h"

/* 0x800ECAA8 */
void StageProps_Explode(Model *self)
{
    Model *explosion;
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->subtype = 0;
        explosion->variant = 0;
        explosion->spawnFlags |= 2;
        explosion->position = self->position;
        explosion->position.components.y.parts.units = self->position.components.y.parts.units - 90;
        explosion->spawn.values.spawnValue = 256;
        explosion->spawn.values.spawnValue2 = g_entityVariantStats[self->type]->attackDamage;
    }
    ClearCollisionLinksForOwner(self);
    RemoveModel(self);
}
