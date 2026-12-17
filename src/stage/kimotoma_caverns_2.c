#include "cavern_stages.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "world_functions.h"

/* 0x800E7488 */
void UpdateKimotomaCaverns(void)
{
    g_kimotomaCavernsAreaUpdates[g_currentArea](&g_stageEventState);
    g_ticksPerFrame = UnderwaterFrameTicks(); /* PSP options */
    g_playerUnderwater = 1;
}
