#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "scalar_types.h"
#include "stage_event_state.h"

/* 0x800E7C10 */
void UpdateFlutterA_Deck_Story2To20(void)
{
    int flagSet;
    if (g_upgradeCostLevel != 0) {
        flagSet = IsGameFlagSet(FLAG_ROLL_IN_BATHROOM);
        if (flagSet != 0) {
            ClearGameFlag(FLAG_ROLL_IN_BATHROOM);
        }
    }
    if (g_upgradeCostLevel == 2) {
        flagSet = IsGameFlagSet(FLAG_ROLL_BEHAVIOR_TALK_DONE);
        if (flagSet == 0) {
            SetGameFlag(FLAG_ROLL_STAYS_IN_HER_ROOM);
            return;
        }
        flagSet = IsGameFlagSet(FLAG_ROLL_STAYS_IN_HER_ROOM);
        if (flagSet != 0) {
            ClearGameFlag(FLAG_ROLL_STAYS_IN_HER_ROOM);
            return;
        }
    } else {
        flagSet = IsGameFlagSet(FLAG_ROLL_STAYS_IN_HER_ROOM);
        if (flagSet != 0) {
            ClearGameFlag(FLAG_ROLL_STAYS_IN_HER_ROOM);
        }
    }
}
