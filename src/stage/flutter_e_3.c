#include "callbacks.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_fire.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_ids.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "world_functions.h"
#include "player.h"

/* 0x800E78A4 */
void UpdateFlutterE_Kitchen(StageEventState *state)
{
    switch (state->step) {
        case 3:
            return;
        case 0:
            g_flutterFireCounters->firesBurning = 0;
            g_flutterFireCounters->extraFireTrigger = 0;
            g_flutterFireCounters->idleTimer = 0;
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            SetGameFlag(FLAG_DOOR_LOCKED(3));
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SpawnStageEntities(g_flutterEKitchenFires, 5);
            g_flutterFireCounters->firesBurning = 5;
            SpawnStageEntities(g_flutterEKitchenData, 1);
            SpawnStageEntities(g_flutterEKitchenDialogueTrigger, 1);
            SetGameFlag(0x681);
            g_flutterFireCounters->dataFlags = 1;
            state->step++;
        case 1:
            if (IsGameFlagSet(0x681) == 0) {
                g_flutterFireCounters->dataFlags = 0;
                state->step++;
            }
            break;
        case 2:
            if (TickTimerUntilDialogueEnds(&g_flutterFireCounters->kitchenTimer, 5400) != 0) {
                StartEventScene(EVENT_SCENE_FLUTTER_0D);
                return;
            }
            if (g_flutterFireCounters->kitchenTimer == 2700) {
                g_flutterFireCounters->idleTimer = 0;
                ShowFlutterFireMessage(MESSAGE_FLUTTER_E_SPRINKLERS_SOON);
                return;
            }
            if (g_flutterFireCounters->kitchenTimer == 4050) {
                g_flutterFireCounters->idleTimer = 0;
                ShowFlutterFireMessage(MESSAGE_FLUTTER_E_ALMOST_DONE);
                return;
            }
            if (CheckFlutterIdleTimeout(state) != 0) {
                ShowFlutterFireMessage(MESSAGE_FLUTTER_E_USE_FIRE_EXTINGUISHER);
                return;
            }
            if (g_flutterFireCounters->firesBurning == 0) {
                SetGameFlag(FLAG_FLUTTER_KITCHEN_FIRE_PUT_OUT);
                StartEventScene(EVENT_SCENE_FLUTTER_0D);
                state->step++;
            }
            break;
    }
}

/* clang-format off */
/* 0x800EF3E4 */
EntitySpawn g_flutterEKitchenDialogueTrigger[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1D, 0, 0, 0, { MESSAGE_FLUTTER_E_DATA_BURNING_UP, 0, 1, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF358 */
EntitySpawn g_flutterEKitchenFires[5] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 3, 0, { 0, 8, 5, 0 }, 336, -96, -192, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 3, 0, { 1, 8, 5, 0 }, 352,   0,  -88, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 3, 0, { 2, 8, 5, 0 },  72,   0, -120, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 3, 0, { 3, 8, 5, 0 }, 448, -96,  272, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 3, 0, { 4, 8, 5, 0 }, 352,   0,  464, 0 },
};
/* clang-format on */
