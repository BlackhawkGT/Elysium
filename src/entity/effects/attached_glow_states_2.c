#include "attached_glow_states.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F67F4 */
void AttachedGlow_Init(Unit *unit)
{
    g_mapScaleShift = 0;
    ATTACHED_GLOW_DATA(unit)->timer = 0;
    unit->spawnFlags |= SPAWN_LATE_UPDATE;
    unit->state = 1;
}
