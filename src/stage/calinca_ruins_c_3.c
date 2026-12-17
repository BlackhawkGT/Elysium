#include "entity.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "message_ids.h"
#include "scalar_types.h"
#include "main_resource_update_values.h"

/* 0x800E7BC0 */
void UpdateCalincaRuinsC_Area6(StageEventState *state)
{
    SmallEntity *spawned;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            FadeAudioChannelsToLevel(4, 273, 0, 0);
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            state->step = 2;
            if (!IsGameFlagSet(FLAG_CALINCA_RUINS_C_AREA6_SCENE_SEEN)) {
                state->step = 1;
                ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS,
                                   POOLS_REMOVE);
                SetGameFlag(FLAG_CALINCA_RUINS_C_AREA6_SCENE_SEEN);
                StartEventScene(EVENT_SCENE_CALINCA_RUINS_49);
                return;
            }
            break;
        case 1:
            if (g_eventSceneFlags == 0) {
                state->step++;
                return;
            }
            break;
        case 2:
            state->step++;
            SpawnStageEntities(g_calincaRuinsCArea6Entities, 4);
            if (!IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_16_SHOWN)) {
                SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_16_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_UNDERGROUND_PLACE);
                return;
            }
            break;
        case 3:
            if (!IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_22_SHOWN) &&
                IsGameFlagSet(FLAG_CALINCA_RUINS_C_KEYHOLES_EXAMINED)) {
                SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_22_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_THREE_KEYHOLES);
                spawned = SpawnCalincaMessageTrigger(0xe, MESSAGE_CALINCA_RUINS_C_CARRY_KEY_REAVERBOT);
                if (spawned != 0) {
                    spawned->position.x = 600; /* frames for ShowMessageAfterDelay to wait */
                }
            }
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_LAST_ROOM_KEY_1) &&
                IsGameFlagSet(ITEM_FLAG_BASE + ITEM_LAST_ROOM_KEY_2) &&
                IsGameFlagSet(ITEM_FLAG_BASE + ITEM_LAST_ROOM_KEY_3)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(4));
            }
    }
}
