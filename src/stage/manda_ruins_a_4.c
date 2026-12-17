#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "state_tables.h"
#include "entity_variant_dispatch.h"

extern SmallEntityFunc g_mandaRuinsASpawnerVariants[];

/* 0x800FF88C */
void MandaRuinsASpawner_RunVariant(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_mandaRuinsASpawnerVariants, variant)(self);
}
