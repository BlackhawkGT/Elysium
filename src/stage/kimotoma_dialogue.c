#include "dialogue_event.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "message_ids.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "world_functions.h"

/* 0x800E7A90 */
int Kimotoma_PlayDialogue(StageEventState *state)
{
    switch (state->subStep) {
        case 0:
            BeginDialogueAtPosition(0, 0, 8, 0, MESSAGE_KIMOTOMA_MISSION);
            state->subStep++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subStep++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subStep++;
                g_playerControlLock = 0;
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_ENABLE_UPDATE);
                return 1;
            }
            break;
        case 3:
            return 1;
    }
    return 0;
}
