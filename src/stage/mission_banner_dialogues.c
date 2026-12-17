#include "dialogue_event.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "message_ids.h"
#include "mission_banner_dialogues.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "world_functions.h"

/* 0x800E75F4 */
int DefensePlatformA_PlayBannerDialogue(StageEventState *state)
{
    switch (state->subStep) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, MESSAGE_DEFENSE_PLATFORM_A_MISSION);
            state->subStep++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subStep++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subStep++;
                HideMissionBanner();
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

/* 0x800E7ED8 */
int CalbaniaBaseFront_PlayBannerDialogue(StageEventState *state)
{
    switch (state->subPhase) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, MESSAGE_CALBANIA_BASE_FRONT_MISSION);
            state->subPhase++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subPhase++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subPhase++;
                HideMissionBanner();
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

/* 0x800E7DC4 */
int GlydesBaseB_PlayBannerDialogue(StageEventState *state, int message)
{
    switch (state->subPhase) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, message);
            state->subPhase++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subPhase++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subPhase++;
                HideMissionBanner();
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

/* 0x800E763C */
int DefensePlatformB_PlayBannerDialogue(StageEventState *state)
{
    switch (state->subStep) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, MESSAGE_DEFENSE_PLATFORM_B_MISSION);
            state->subStep++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subStep++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subStep++;
                HideMissionBanner();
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

/* 0x800E7B34 */
int NinoShipDock_PlayBannerDialogue(StageEventState *state)
{
    switch (state->subStep) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, MESSAGE_NINO_SHIP_DOCK_MISSION);
            state->subStep++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subStep++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subStep++;
                HideMissionBanner();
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

/* 0x800E7B04 */
int KimotomaA_PlayBannerDialogue(StageEventState *state)
{
    switch (state->subStep) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, MESSAGE_KIMOTOMA_A_MISSION);
            state->subStep++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subStep++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subStep++;
                HideMissionBanner();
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
