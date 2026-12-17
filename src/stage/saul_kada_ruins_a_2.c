#include "bal_kacche_trigger.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_struct.h"
#include "saul_kada_group_triggers.h"
#include "scalar_types.h"
#include "world_functions.h"

/* 0x800F68C4 */
void SaulKadaRuinsA_StartGroup1Or2ByZ(SmallEntity *trigger)
{
    Player *player = &g_player;
    if (!trigger->step) {
        if (SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet) {
            if (player->position.components.z.parts.units < 2560) {
                SpawnTriggerGroup(1);
                trigger->step = 1;
                return;
            }
            SpawnTriggerGroup(2);
        }
        trigger->step = 1;
    }
}

/* 0x800F6930 */
void SaulKadaRuinsA_StartGroup3Or4(SmallEntity *trigger)
{
    if (!trigger->step) {
        if (SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet) {
            SpawnTriggerGroup(4);
            trigger->step = 1;
            return;
        }
        SpawnTriggerGroup(3);
        trigger->step = 1;
    }
}
