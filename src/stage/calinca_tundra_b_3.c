#include "calinca_tundra_stage.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "encounters.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "random.h"
#include "scalar_types.h"
#include "stage_functions.h"
#include "world_functions.h"
#include "main_resource_slots.h"

/* 0x800F4B98 */
void CalincaTundraBSpawner_ResetPicksAndEnableWhileXBelow1792(SmallEntity *self)
{
    switch (self->step) {
        case 0:
            g_stageEncounters->picks = g_calincaTundraBEncounterPicks;
            if (g_playerPosX.parts.units < 1792) {
                SetSpawnerKindsEnabled(2, 1);
                self->step = 1;
            }
            break;
        case 1:
            if (g_playerPosX.parts.units > 1792) {
                SetSpawnerKindsEnabled(2, 0);
                self->step = 0;
                return;
            }
            break;
    }
}
