#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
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
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "scene_timeline_blocks.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "map_piece.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x800E8048 */
void FlutterEvent4C_ExplainDropship(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            scene->actorTimeData.data.flutter4C.messageDelay = 20;
            scene->phase = 1;
            break;
        case 1:
            if (--scene->actorTimeData.data.flutter4C.messageDelay == 0) {
                OpenMessageBox(1, DIALOGUE_TEXT_TABLE, MESSAGE_FLUTTER_A_DROPSHIP_PLAN);
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            if (scene->cueTime >= 80) {
                messageBoxStatus = GetMessageBoxStatus(1);
                if (messageBoxStatus == 0) {
                    scene->phase = 0;
                    EVENT_RESET_CUE_PHASES(scene);
                    AdvanceEventSceneCue(1);
                    return;
                }
            }
            break;
    }
}

/* 0x800E7E58 */
void FlutterEvent4C_ChangeAreaAndFinish(EventScene *scene)
{
    Player *player;
    AreaTransition *transition = &g_areaTransition;
    int isCurrentStreamPlaying;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            isCurrentStreamPlaying = IsCurrentStreamPlaying();
            if (isCurrentStreamPlaying != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
            }
        case 1:
        case 2:
        case 3:
            if (g_screenFadeDirection == 0) {
                ResetAllMessageBoxes(1);
                ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                       POOLS_AREA_ACTORS,
                                   POOLS_REMOVE);
                scene->phase = 4;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->area = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->state = 2;
                transition->stage = 8;
                transition->posX = 64;
                transition->angle = ANGLE_180;
                transition->fadeIn = 0xff;
                transition->fadeOut = 3;
                return;
            }
            break;
        case 4:
            if (transition->state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player = &g_player;
                player->specialWeaponAllowed = 0;
                player->flags |= ENTITY_VISIBLE;
                FinishEventScene();
            }
    }
}

/* 0x800E7FD0 */
void FlutterEvent4C_TalkAboutHelpingGramps(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(1, DIALOGUE_TEXT_TABLE, MESSAGE_FLUTTER_A_CANNOT_HELP_FROM_AIR);
            scene->phase = 1;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(1);
            if (messageBoxStatus == 0) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E8118 */
void FlutterEvent4C_RecallGrampsWarningAndFinish(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(1, DIALOGUE_TEXT_TABLE, MESSAGE_FLUTTER_A_BUILD_DROPSHIP);
            scene->phase = 1;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(1);
            if (messageBoxStatus == 0) {
                EVENT_START_STEP(scene, 2);
                FlutterEvent4C_ChangeAreaAndFinish(scene);
            }
    }
}

/* 0x800E7CDC */
void FlutterEvent4C_StartTimeline(EventScene *scene)
{
    void *track;
    int playerBusy;
    switch (scene->phase) {
        case 0: {
            Player *player;
            BeginEventSceneTimeline(g_flutterEvent4CCameraScript, g_flutterEvent4CTimeline);
            ResetSceneViewState();
            player = &g_player;
            player->previousTurnQuarter = 0;
            player->turnQuarter = 0;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            scene->phase = 1;
        }
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_flutterEvent4CPlayerEyeAnimations,
                                          g_flutterEvent4CPlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}
