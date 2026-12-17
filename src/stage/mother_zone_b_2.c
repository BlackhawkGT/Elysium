#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "message_ids.h"
#include "scalar_types.h"
#include "stage_event_state.h"

/* 0x800E7308 */
void PrepareMotherZoneB_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
    ClearGameFlag(FLAG_HIGH_GRAVITY);
    ClearGameFlag(FLAG_LOW_GRAVITY);
}

/* 0x800E742C */
void UpdateMotherZoneB_Area2(StageEventState *state)
{
    SmallEntity *spawned;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step++;
            if (!IsGameFlagSet(FLAG_MOTHER_ZONE_MIDOSU_DEFEATED)) {
                state->step = 2;
                SetGameFlag(FLAG_HIGH_GRAVITY);
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                SpawnCountingGroup(0);
                spawned = SpawnElysiumMessageTrigger(0xe, MESSAGE_MOTHER_ZONE_B_GRAVITY_UP);
                if (spawned != 0) {
                    spawned->position.x = 60; /* frames for ShowMessageAfterDelay to wait */
                }
            }
        case 1:
            if (IsGameFlagSet(FLAG_MOTHER_ZONE_MIDOSU_DEFEATED)) {
                state->step = -1;
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            }
            break;
        case 2:
            if (!IsGameFlagSet(FLAG_MOTHER_ZONE_MIDOSU_DEFEATED)) {
                return;
            }
            state->step = -1;
            SpawnElysiumMessageTrigger(0, MESSAGE_MOTHER_ZONE_B_GUARDIAN_DEFEATED);
            ClearGameFlag(FLAG_HIGH_GRAVITY);
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            break;
    }
}
