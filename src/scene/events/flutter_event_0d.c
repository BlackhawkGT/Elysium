#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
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
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "race_state.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_outer_callbacks.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800EDC00 */
void FlutterEvent0D_A_Part0Cue0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
            QueueVoiceClipSeek(0xFF01);
            scene->cuePhase++;
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                ControlEntityPools(0xefe, POOLS_REMOVE);
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                AdvanceEventSceneCue(1);
                scene->cuePhase = 0;
                return;
            }
            break;
    }
}

/* 0x800EE120 */
void FlutterEvent0D_B_Part0Cue1(EventScene *scene)
{
    int result;
    switch (scene->cuePhase) {
        case 0:
            if (g_screenFadeDirection == 0) {
                scene->counter = 0;
                scene->cuePhase++;
                return;
            }
            break;
        case 1:
            result = ++scene->counter;
            if (result == 90) {
                scene->counter = 0;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_FLUTTER_E_DATA_TOO_LATE);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            result = GetMessageBoxStatus(0);
            if (result == 0 && (g_discRequestFlags & DISC_SEEKING) == 0 && g_drawBufferIndex == 0 &&
                g_screenFadeDirection == 0) {
                QueueDiscVoiceClip(0xff01);
                ShowMissionBanner(g_englishVersion ? 68 : 84, 48, 2);
                scene->counter = 0;
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            result = ++scene->counter;
            if (
#if MML2_REGION_JP
                result == 120
#else
                result >= 120
#endif
            ) {
                HideMissionBanner();
                scene->flags &= ~EVENT_NEVER_SKIP;
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_FLUTTER_E_CAUGHT_UP_WITH_GRAMPS);
            scene->cuePhase++;
            return;
        case 5:
            result = GetMessageBoxStatus(0);
            if (result == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                AdvanceEventSceneCue(1);
                scene->cuePhase = 0;
            }
    }
}

/* 0x800EDE78 */
void FlutterEvent0D_B_Part0Cue0(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_FLUTTER_E_SPRINKLERS_FIXED);
            AdjustUpgradeCostMeter(-5000);
            scene->cuePhase++;
            return;
        case 1:
            if (GetMessageBoxStatus(0) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x1e;
                transition->area = 2;
                transition->posX = 312;
                transition->posY = 0;
                transition->posZ = 499;
                transition->angle = 256;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                ControlEntityPools(0xefe, POOLS_REMOVE);
                PlaySound(SOUND_SWINGING_DOOR_OPEN);
                *g_flutterEvent0DTimer = 64;
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (--*g_flutterEvent0DTimer == 0) {
                PlaySound(SOUND_SWINGING_DOOR_SHUT);
                *g_flutterEvent0DTimer = 48;
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            if (--*g_flutterEvent0DTimer == 0) {
                PlaySound(SOUND_AQUA_BLASTER_SPRAY);
                *g_flutterEvent0DTimer = 20;
                scene->counter = 0;
                scene->cuePhase++;
                return;
            }
            break;
        case 5:
            if (--*g_flutterEvent0DTimer == 0) {
                if (++scene->counter == 7) {
                    PlaySound(SOUND_AQUA_BLASTER_STOP);
                    PlaySound(SOUND_FIRE_PUT_OUT);
                    *g_flutterEvent0DTimer = 50;
                    scene->cuePhase++;
                } else {
                    PlaySound(SOUND_AQUA_BLASTER_SPRAY);
                    *g_flutterEvent0DTimer = 20;
                }
                return;
            }
            break;
        case 6:
            if (--*g_flutterEvent0DTimer == 0) {
                scene->counter = 0;
                scene->cuePhase++;
                return;
            }
            break;
        case 7:
            if (transition->state == 0) {
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                QueueVoiceClipSeek(0xff01);
                AdvanceEventSceneCue(1);
                scene->cuePhase = 0;
            }
    }
}

/* 0x800ED800 */
void FlutterEvent0D_JudgeFiresAndStart(EventScene *scene)
{
    int frames;
    Player *player = &g_player;
    FlutterFireState *fire = &g_stageSharedValues.flutterFire;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            SetGameFlag(FLAG_SCENE_COLLIDES_WITH_SHAPE_1C);
            ResetAllMessageBoxes(1);
            scene->counter = 0;
            scene->flags |= EVENT_NEVER_SKIP;
            if (IsGameFlagSet(FLAG_FLUTTER_KITCHEN_FIRE_PUT_OUT) != 0) {
                scene->cueSubPhase = 0;
                if ((int)(fire->deckTimer + fire->livingRoomTimer + fire->kitchenTimer) <= 3400) {
                    SetGameFlag(FLAG_FLUTTER_FIRES_HANDLED_WELL);
                    scene->cueSubPhase |= 2;
                }
            } else {
                scene->cueSubPhase = 1;
                if (fire->firesPutOut >= 18) {
                    SetGameFlag(FLAG_FLUTTER_FIRES_HANDLED_WELL);
                    scene->cueSubPhase |= 2;
                }
            }
            scene->phase = 1;
            break;
        case 1:
            if (TryStartPlayerEvent() == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
            }
            break;
        case 2:
            frames = ++scene->counter;
            if (frames == 96 || (scene->cueSubPhase & 1) != 0) {
                scene->counter = 0;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                PLAYER_DATA(player)->velocity.vector.words.zAndPad = 0;
                PLAYER_DATA(player)->velocity.vector.words.xy = 0;
                PLAYER_DATA(player)->acceleration.vector.words.zAndPad = 0;
                PLAYER_DATA(player)->acceleration.vector.words.xy = 0;
                BeginEventSceneTimeline(g_flutterEvent0DCameraScripts[scene->cueSubPhase & 1],
                                        g_flutterEvent0DTimelines[scene->cueSubPhase & 1]);
                AdvanceEventSceneTimeline();
                scene->step = 1;
                scene->phase = 0;
            }
            break;
    }
}

/* 0x800EDA6C */
void FlutterEvent0D_ChangeAreaAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    int streamState;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetAllMessageBoxes(1);
            streamState = IsCurrentStreamPlaying();
            if (streamState != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            streamState = IsCurrentStreamStopped();
            if ((streamState != 0) && (g_screenFadeDirection == 0)) {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x3a;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = -1;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
                player->life = player->maxLife;
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (transition->state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                ClearGameFlag(FLAG_SCENE_COLLIDES_WITH_SHAPE_1C);
                player->flags |= ENTITY_VISIBLE;
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
                return;
            }
            break;
    }
}

/* 0x800EDC9C */
void FlutterEvent0D_A_Part0Cue1(EventScene *scene)
{
    int messageStatus;
    switch (scene->cuePhase) {
        case 0:
            if (g_screenFadeDirection == 0) {
                scene->counter = 0;
                scene->cuePhase++;
                return;
            }
            break;
        case 1:
            if (++scene->counter == 90) {
                scene->counter = 0;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_FLUTTER_E_DATA_THANKS);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            messageStatus = GetMessageBoxStatus(0);
            if (messageStatus == 0 && (g_discRequestFlags & DISC_SEEKING) == 0 && g_drawBufferIndex == 0 &&
                g_screenFadeDirection == 0) {
                QueueDiscVoiceClip(0xff01);
                ShowMissionBanner(g_englishVersion ? 68 : 64, 48, 2);
                RequestPlayerAnimation(0x56, 0, PLAYER_ANIMATION_RESTART);
                scene->counter = 0;
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
#if MML2_REGION_JP
            if (scene->counter == 120 && IsCurrentStreamStopped() != 0)
#else
            if (scene->counter >= 120 && IsCurrentStreamStopped() != 0)
#endif
            {
                HideMissionBanner();
                scene->flags &= ~EVENT_NEVER_SKIP;
                RequestPlayerAnimation(0x57, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
                return;
            }
            scene->counter++;
            return;
        case 4:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_FLUTTER_E_CAUGHT_UP_WITH_GRAMPS);
            scene->cuePhase++;
            return;
        case 5:
            messageStatus = GetMessageBoxStatus(0);
            if (messageStatus == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                AdvanceEventSceneCue(1);
                scene->cuePhase = 0;
            }
    }
}

/* 0x800ED9DC */
void FlutterEvent0D_RunSkippableTimeline(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            ResetAllMessageBoxes(1);
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800ED7B8 */
void PlayFlutterEvent0D(EventScene *scene)
{
    g_flutterEvent0DTimer = (char *)&scene->actorTimeData.actor.actorTime;
    g_flutterEvent0DSteps[scene->step](scene);
}
