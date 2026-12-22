#include "effects_small.h"
#include "entity.h"
#include "entity_variant_dispatch.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_struct.h"
#include "saul_kada_group_triggers.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "state_tables.h"
#include "world_functions.h"

/* 0x800F7728 */
void SpawnTriggerGroup5Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(5);
        trigger->step = 1;
    }
}

/* 0x800F78D4 */
void SpawnTriggerGroup6Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(6);
        trigger->step = 1;
    }
}

/* 0x800F6B84 */
void SpawnTriggerGroup0Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(0);
        trigger->step = 1;
    }
}

/* 0x800F6BC4 */
void SpawnTriggerGroup3Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(3);
        trigger->step = 1;
    }
}
