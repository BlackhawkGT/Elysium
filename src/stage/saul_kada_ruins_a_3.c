#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_macros.h"
#include "scalar_types.h"

/* 0x800F6984 */
void SaulKadaRuinsA_StartGroup5ByFlags(SmallEntity *trigger)
{
    if (!trigger->step) {
        if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_ELEVATOR_POWERED) &&
            !IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_DOOR_9_UNLOCKED))
            SpawnTriggerGroup(5);
        trigger->step = 1;
    }
}
