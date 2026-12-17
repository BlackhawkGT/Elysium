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
#include "scene_timeline_blocks.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "calbania_city_scene_tables.h"
#include "screen_fade_state.h"
#include "runtime_startup.h"
#include "player_struct.h"
#include "audio_functions.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"

/* 0x800E8240 */
void CalbaniaEvent11_Part0Cue2(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_KITO_VILLAGE_THEY_WONT_BOTHER_YOU);
            scene->phase = 1;
        case 1:
            if (scene->cuePhase == 0) {
                scene->actorTimeData.data.look.heading = 1152;
                scene->actorTimeData.data.look.turnSpeed = 64;
                scene->cuePhase = 1;
            }
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->cueSubPhase = 1;
        case 1:
            if (scene->cueTime == 30) {
                SetEyeAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase = 2;
            }
            break;
        case 2:
            if (scene->cueTime != 100) {
                return;
            }
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
    }
}

/* 0x800E8054 */
void CalbaniaEvent11_Part0Cue0(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_KITO_VILLAGE_WELCOME_BACK_SHU);
            scene->phase = 1;
        case 1:
            if (scene->cuePhase == 0) {
                scene->actorTimeData.data.look.heading = 400;
                scene->actorTimeData.data.look.turnSpeed = 32;
                scene->cuePhase = 1;
            }
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->cueSubPhase = 1;
        case 1:
            if (scene->cueTime == 10) {
                SetEyeAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase = 2;
            }
            break;
        case 2:
            if (scene->cueTime != 100) {
                return;
            }
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
    }
}

/* 0x800E81C8 */
void CalbaniaEvent11_Part0Cue1(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_KITO_VILLAGE_SHU_IS_BACK);
            scene->phase = 1;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E841C */
void CalbaniaEvent11_Part0Cue4(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_KITO_VILLAGE_SHU_GIVES_PIG);
            scene->phase = 1;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                EVENT_START_STEP(scene, 2);
                CalbaniaEvent11_GivePiggyAndFinish(scene);
            }
    }
}

/* 0x800E83A4 */
void CalbaniaEvent11_Part0Cue3(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_KITO_VILLAGE_THANKS_BLUE_BOY);
            scene->phase = 1;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E7CCC */
void CalbaniaEvent11_StartAndPlacePlayer(EventScene *scene)
{
    Player *player;
    FaceMotion *track;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calbaniaEvent11CameraScript, g_calbaniaEvent11Timeline);
            ResetSceneViewState();
            player = &g_player;
            player->previousTurnQuarter = 0;
            player->turnQuarter = 0;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = -1248;
            player->position.components.y.parts.units = -640;
            player->position.components.z.parts.units = 1696;
            player->rotation.heading = 640;
            scene->phase = 1;
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calbaniaEvent11PlayerEyeAnimations,
                                          g_calbaniaEvent11PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800E7F04 */
void CalbaniaEvent11_GivePiggyAndFinish(EventScene *scene)
{
    Player *player;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
            }
            scene->phase++;
        case 1:
            scene->phase = 2;
            return;
        case 2:
            if (g_screenFadeState.direction == 0) {
                ResetAllMessageBoxes(1);
                ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                       POOLS_AREA_ACTORS,
                                   POOLS_REMOVE);
                scene->phase = 3;
                if (g_screenFadeState.overlay != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK, 0);
                    return;
                }
            }
            break;
        case 3:
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player = &g_player;
            player->flags |= ENTITY_VISIBLE;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = -1308;
            player->position.components.y.parts.units = -640;
            player->position.components.z.parts.units = 1678;
            player->rotation.heading = 0;
            SetGameFlag(ITEM_FLAG_BASE + ITEM_CUTE_PIGGY);
            FinishEventScene();
    }
}
