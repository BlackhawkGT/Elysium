#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "state_tables.h"
#include "units.h"
#include "entity_dispatch.h"
#include "effect_functions.h"

extern UnitFunc g_motherZoneDSpriteAnimationVariants[];

/* 0x800F5034 */
void UpdateMotherZoneDUnit(Unit *self)
{
    ENTITY_HANDLER(self, g_motherZoneDSpriteAnimationVariants, variant)(self);
}

extern UnitFunc g_seraFirstFormSparkleMotherZoneDVariants[];

/* 0x800F4D44 */
void UpdateSeraFirstFormSparkle_MotherZoneD(Unit *self)
{
    ENTITY_HANDLER(self, g_seraFirstFormSparkleMotherZoneDVariants, variant)(self);
}
