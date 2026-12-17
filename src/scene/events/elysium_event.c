#include "angles.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_scene_state.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "late_scene_entry_steps.h"
#include "player_struct.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "main_disc.h"
#include "screen_fade_state.h"
#include "scene_script.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_video_task.h"

/* 0x800F6D40 */
void ElysiumEventCue0(EventScene *scene)
{
    int result;
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime >= 30) {
                scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 3;
                scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 2;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ELYSIUM_BEEN_A_LONG_TIME);
                scene->cuePhase++;
            }
            break;
        case 1:
            result = IsGameFlagSet(0x68b);
            if (result != 0) {
                scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 1;
                *(signed char *)&scene->entitiesData.bodies[0]->spawn.settings.spawnSetting4 = -0x56;
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            result = GetMessageBoxStatus(0);
            if (result == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F6E40 */
void ElysiumEventCue1(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 2;
            *(signed char *)&scene->entitiesData.bodies[0]->spawn.settings.spawnSetting4 = -0x80;
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ELYSIUM_SERA_IN_LIBRARY);
            scene->cuePhase++;
            break;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F706C */
void ElysiumEventCue4(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 2;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting3 = 0;
            *(signed char *)&scene->entitiesData.bodies[0]->spawn.settings.spawnSetting4 = -0x80;
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ELYSIUM_USE_NAVIGATION);
            scene->cuePhase++;
            break;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F7110 */
void ElysiumEventCue5(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 3;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 1;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting4 = 0x40;
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ELYSIUM_GOOD_LUCK);
            scene->cuePhase++;
            break;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F6EDC */
void ElysiumEventCue2(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 1;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting4 = 0x40;
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ELYSIUM_ELEVATOR_STOPPED);
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 15) {
                g_playerHeadTurn = 640;
            }
            if (scene->cueTime == 30) {
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F6FC0 */
void ElysiumEventCue3(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->cuePhase) {
        case 0:
            g_playerHeadTurn = 0;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 3;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 1;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting3 = 1;
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ELYSIUM_ROUTE_TO_LIBRARY);
            scene->cuePhase++;
            break;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F6B4C */
void ElysiumEvent_StartAndHoldPlayer(EventScene *scene)
{
    Player *player = &g_player;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_elysiumEventCameraScript, g_elysiumEventTimeline);
            ResetSceneViewState();
            scene->phase++;
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                RequestPlayerAnimation(0x50, 0, PLAYER_ANIMATION_RESTART);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800F6C90 */
void ElysiumEvent_RemoveEntityAndFinish(EventScene *scene)
{
    int messageBoxStatus;
    if (scene->phase == 0) {
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
        RemoveEventEntity(g_elysiumEventEntity);
        ResetAllMessageBoxes(0);
        scene->phase++;
    }
    if (g_screenFadeState.direction == 0) {
        messageBoxStatus = GetMessageBoxStatus(0);
        if (messageBoxStatus == 0) {
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            RestoreSceneControlLock();
            ReleasePlayerFromEvent();
            /* -1 clears the pending voice clip seek. */
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            return;
        }
    }
}

/* 0x800FE68C */
SceneWord g_elysiumEventCameraScript[73] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_elysiumEventEntity),
    SCENE_MAP_SCALE(0),
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_AT(-320, -256, 0),
    SCENE_CAMERA_AT(810, -456, -748),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(0),
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_AT(-320, -256, 0),
    SCENE_CAMERA_AT(810, -456, -748),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_AT(-320, -256, 0),
    SCENE_CAMERA_AT(810, -456, -748),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 30, -320, -256, 1344),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_CAMERA_ORBITS,
    SCENE_FOCUS_AT(-108, -208, 128),
    SCENE_CAMERA_ANGLE(-292, 40, 180),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(0),
    SCENE_CAMERA_ORBITS,
    SCENE_FOCUS_AT(-976, -280, 120),
    SCENE_CAMERA_ANGLE(-976, -64, 1068),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(0),
    SCENE_CAMERA_ORBITS,
    SCENE_FOCUS_AT(8, -184, 80),
    SCENE_CAMERA_ANGLE(612, -36, 576),
    SCENE_END,
};

/* JP 0x800FE7B0; US 0x800FE7D4 */
EventStep g_elysiumEventTimeline[7] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, ElysiumEventCue0),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, ElysiumEventCue1),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, ElysiumEventCue2),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, ElysiumEventCue3),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, ElysiumEventCue4),
    EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, ElysiumEventCue5),
    EVENT_END,
};
