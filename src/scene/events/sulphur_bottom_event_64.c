#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_video_task.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_scene_state.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800EABEC */
void SulphurBottomEvent64_AskForHelp(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_SULPHUR_BOTTOM_B_WILL_YOU_HELP_ASK);
            scene->cuePhase++;
            return;
        case 1:
            scene->entitiesData.headers[1]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            return;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (IsGameFlagSet(FLAG_SULPHUR_BOTTOM_B_AGREED_TO_HELP) != 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            } else {
                EVENT_RESET_CUE_PHASES(scene);
            }
    }
}

/* 0x800EA7FC */
void SulphurBottomEvent64_WalkInAndGreet(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(2, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            if (scene->cueTime < 32) {
                MoveEntityLocal((struct EntityBody *)&g_player, 0, 0, -80);
            } else {
                RequestPlayerAnimation(0x50, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            return;
        case 2:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_SULPHUR_BOTTOM_B_SHORT_NOTICE);
            scene->cuePhase++;
            return;
        case 3:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            return;
        case 4:
            if (GetMessageBoxStatus(0) == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800EA670 */
void SulphurBottomEvent64_ChangeAreaOrOpenDoorAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            if (scene->cuePhase == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                ResetAllMessageBoxes(0);
                scene->cuePhase++;
            }
            if (g_screenFadeDirection == 0) {
                if (GetMessageBoxStatus(0) == 0) {
                    if (scene->actorTimeData.data.sulphurBottom64.repeated == 0) {
                        transition->state = 2;
                        transition->placement = 0;
                        transition->doorId = 0;
                        transition->doorParam = 0;
                        transition->stage = 0x3e;
                        transition->area = 1;
                        transition->posX = 0;
                        transition->posY = 0;
                        transition->posZ = -128;
                        transition->angle = ANGLE_180;
                        transition->fadeIn = 0xff;
                        transition->fadeOut = 2;
                        scene->phase++;
                        return;
                    }
                    StartScreenFade(FADE_IN_FROM_BLACK, 0);
                    RestoreSceneControlLock();
                    ReleasePlayerFromEvent();
                    SetGameFlag(FLAG_SULPHUR_BOTTOM_ANCIENTS_ROOM_OPEN);
                    SetGameFlag(FLAG_SULPHUR_BOTTOM_A_DOOR_1_UNLOCKED);
                    SetPendingVoiceClipSeek(-1);
                    FinishEventScene();
                    return;
                }
            }
            break;
        case 1:
            if (transition->state == 0) {
                RestoreSceneControlLock();
                ReleasePlayerFromEvent();
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
                return;
            }
            break;
    }
}

/* 0x800EAE5C */
void SulphurBottomEvent64_GreetAfterWaiting(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_SULPHUR_BOTTOM_B_ROLL_CAME_HERE);
            scene->cuePhase++;
            break;
        case 1:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            break;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800EACC4 */
void SulphurBottomEvent64_SendPlayerToPokte(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_eventSceneCameraScript = g_sulphurBottomEvent64PokteCameraScript;
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_SULPHUR_BOTTOM_B_GO_TO_POKTE);
            scene->cuePhase++;
            break;
        case 1:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            break;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800EAB1C */
void SulphurBottomEvent64_ApologizeForRequest(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_SULPHUR_BOTTOM_B_SORRY_TO_DRAG_YOU_IN);
            scene->cuePhase++;
            return;
        case 1:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            return;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue((IsGameFlagSet(FLAG_SULPHUR_BOTTOM_B_AGREED_TO_HELP) != 0) + 1);
    }
}

/* 0x800EA90C */
void SulphurBottomEvent64_SizeUpPlayer(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_SULPHUR_BOTTOM_B_BLUECHER_GREETS);
            scene->cuePhase++;
            break;
        case 1:
            scene->entitiesData.headers[1]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            break;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800EA9BC */
void SulphurBottomEvent64_UrgeTheRequest(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_SULPHUR_BOTTOM_B_ENOUGH_SMALL_TALK);
            scene->cuePhase++;
            break;
        case 1:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            break;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800EAA6C */
void SulphurBottomEvent64_MakeRequest(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_SULPHUR_BOTTOM_B_FIND_THE_KEYS);
            scene->cuePhase++;
            break;
        case 1:
            scene->entitiesData.headers[1]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            break;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800EA4DC */
void SulphurBottomEvent64_StartFirstOrRepeatTimeline(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            if (IsGameFlagSet(FLAG_SULPHUR_BOTTOM_SCENE_64_SEEN) == 0) {
                scene->actorTimeData.data.sulphurBottom64.repeated = 0;
                SetGameFlag(FLAG_SULPHUR_BOTTOM_SCENE_64_SEEN);
                BeginEventSceneTimeline(g_sulphurBottomEvent64CameraScript, g_sulphurBottomEvent64Timeline);
            } else {
                scene->actorTimeData.data.sulphurBottom64.repeated = 1;
                SetGameFlag(FLAG_SULPHUR_BOTTOM_SCENE_64_REPEATED);
                BeginEventSceneTimeline(g_sulphurBottomEvent64RepeatCameraScript, g_sulphurBottomEvent64RepeatTimeline);
            }
            ResetSceneViewState();
            ClearGameFlag(FLAG_SULPHUR_BOTTOM_B_AGREED_TO_HELP);
            ClearGameFlag(FLAG_SULPHUR_BOTTOM_B_REFUSED_TO_HELP);
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(0x50, 0, PLAYER_ANIMATION_RESTART);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                player->eyeFrame = 0;
                player->mouthFrame = 0;
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800EDCA8 */
EventStep g_sulphurBottomEvent64RepeatTimeline[3] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SulphurBottomEvent64_GreetAfterWaiting),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SulphurBottomEvent64_SeeYouOnFlutterAndFade),
    EVENT_END,
};

/* 0x800EAD84 */
void SulphurBottomEvent64_AskToBringKeyBackAndFade(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, g_loadedMessages, MESSAGE_SULPHUR_BOTTOM_B_BRING_KEYS_BACK);
            scene->cuePhase++;
            return;
        case 1:
            scene->entitiesData.headers[1]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            return;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800EAF0C */
void SulphurBottomEvent64_SeeYouOnFlutterAndFade(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, g_loadedMessages, MESSAGE_SULPHUR_BOTTOM_B_SEE_YOU_ON_FLUTTER);
            scene->cuePhase++;
            return;
        case 1:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            return;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}
