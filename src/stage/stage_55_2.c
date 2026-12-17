#include "dialogue_event.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "license_exam.h"
#include "main_resource_bits.h"

/* 0x800E74EC */
void UpdateStage55Area1(StageEventState *state)
{
    if (!ShowStage55TimeUpMessage()) {
        switch (state->step) {
            case 0:
                SetGameFlag(FLAG_DIGGER_TEST_BEGUN);
                ClearStage55Flags();
                if (g_difficulty <= 1) {
                    SpawnCountingGroup(0);
                    state->step = 1;
                } else {
                    SpawnCountingGroup(7);
                    state->step = 2;
                }
                break;
            case 1:
                if (GetCountingGroupAlive() == 0 && IsStageFlagSet(STAGE_FLAG_STAGE55_AREA1_MIRUMIJEE_DEFEATED)) {
                    state->step = 3;
                }
                break;
            case 2:
                if (GetCountingGroupAlive() == 0) {
                    state->step = 3;
                }
                break;
            case 3:
                if (g_dialogueEvent.active == 0) {
                    ClearGameFlag(FLAG_DOOR_LOCKED(2));
                    state->step++;
                }
        }
        TickStage55Timer();
    }
}

/* 0x800E7ADC */
void UpdateStage55Area6(StageEventState *state)
{
    if (ShowStage55TimeUpMessage()) {
        return;
    }
    switch (state->step) {
        case 0:
            ClearStage55Flags();
            if (g_difficulty <= 1) {
                SpawnCountingGroup(6);
            } else {
                SpawnCountingGroup(12);
            }
            state->step++;
        case 1:
            if (GetCountingGroupAlive() != 0) {
                break;
            }
            state->step++;
        case 2:
            if (g_dialogueEvent.active == 0) {
                ClearGameFlag(FLAG_DOOR_LOCKED(2));
                state->step++;
            }
            break;
    }
    TickStage55Timer();
}

/* 0x800E765C */
void UpdateStage55Area2(StageEventState *state)
{
    if (!ShowStage55TimeUpMessage()) {
        switch (state->step) {
            case 0:
                ClearStage55Flags();
                if (g_difficulty <= 1) {
                    SpawnCountingGroup(2);
                    state->step = 1;
                } else {
                    SpawnCountingGroup(8);
                    state->step = 2;
                }
                break;
            case 1:
                if (GetCountingGroupAlive() == 0) {
                    state->step = 3;
                }
                break;
            case 2:
                if (GetCountingGroupAlive() == 0 && CountLiveSmallAmistal() == 0) {
                    state->step = 3;
                }
                break;
            case 3:
                if (g_dialogueEvent.active == 0) {
                    ClearGameFlag(FLAG_DOOR_LOCKED(2));
                    state->step++;
                }
        }
        TickStage55Timer();
    }
}

/* 0x800E7780 */
void UpdateStage55Area3(StageEventState *state)
{
    if (!ShowStage55TimeUpMessage()) {
        switch (state->step) {
            case 0:
                ClearStage55Flags();
                if (g_difficulty <= 1) {
                    SpawnCountingGroup(3);
                    state->step = 1;
                } else {
                    SpawnCountingGroup(9);
                    state->step = 2;
                }
                break;
            case 1:
                if (GetCountingGroupAlive() == 0) {
                    state->step = 3;
                }
                break;
            case 2:
                if (GetCountingGroupAlive() == 1) {
                    state->step = 3;
                }
                break;
            case 3:
                if (g_dialogueEvent.active == 0) {
                    ClearGameFlag(FLAG_DOOR_LOCKED(2));
                    state->step++;
                }
        }
        TickStage55Timer();
    }
}

/* 0x800E7894 */
void UpdateStage55Area4(StageEventState *state)
{
    if (!ShowStage55TimeUpMessage()) {
        switch (state->step) {
            case 0:
                ClearStage55Flags();
                if (g_difficulty <= 1) {
                    SpawnCountingGroup(4);
                    state->step = 1;
                } else {
                    SpawnCountingGroup(10);
                    state->step = 2;
                }
            case 1:
                if (GetCountingGroupAlive() == 0) {
                    state->step = 3;
                }
                break;
            case 2:
                if (GetCountingGroupAlive() == 0 && CountLiveSmallAmistal() == 0) {
                    state->step = 3;
                }
                break;
            case 3:
                if (g_dialogueEvent.active == 0) {
                    ClearGameFlag(FLAG_DOOR_LOCKED(2));
                    state->step++;
                }
        }
        TickStage55Timer();
    }
}

/* 0x800E79B8 */
void UpdateStage55Area5(StageEventState *state)
{
    if (!ShowStage55TimeUpMessage()) {
        switch (state->step) {
            case 0:
                ClearStage55Flags();
                if (g_difficulty <= 1) {
                    SpawnCountingGroup(5);
                    state->step = 1;
                } else {
                    SpawnCountingGroup(11);
                    state->step = 2;
                }
                break;
            case 1:
                if (GetCountingGroupAlive() == 0 && CountLiveSmallAmistal() == 0) {
                    state->step = 3;
                }
                break;
            case 2:
                if (GetCountingGroupAlive() == 0) {
                    state->step = 3;
                }
                break;
            case 3:
                if (g_dialogueEvent.active == 0) {
                    ClearGameFlag(FLAG_DOOR_LOCKED(2));
                    state->step++;
                }
        }
        TickStage55Timer();
    }
}
