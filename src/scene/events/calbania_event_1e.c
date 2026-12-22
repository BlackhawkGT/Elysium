#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "drache_ships.h"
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
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_timeline_blocks.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FD960 */
void CalbaniaEvent1E_WalkPlayerForward(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 40) {
                RequestPlayerAnimation(0x81, 20, PLAYER_ANIMATION_RESTART);
                scene->cuePhase = 1;
            }
            break;
        case 1:
            MoveEntityLocalWithoutExtraTurn(&g_player, 0, 0, -80);
            if (scene->cueTime == 120) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800FD738 */
void CalbaniaEvent1E_RemoveTwinAndFinish(EventScene *scene)
{
    int streamStatus;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            streamStatus = IsCurrentStreamPlaying();
            if (streamStatus != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            streamStatus = IsCurrentStreamStopped();
            if (streamStatus != 0) {
                if (scene->actorTimeData.data.calbania1D.keepCuePhase == 0) {
                    scene->phase = 2;
                    scene->cuePhase = 0;
                } else {
                    scene->phase = 2;
                }
            }
            scene->phase = 2;
            return;
        case 2:
            if (g_screenFadeDirection == 0) {
                if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0) {
                    RemoveEventEntity(g_calbaniaEvent1EFirstTwin);
                } else {
                    RemoveEventEntity(g_calbaniaEvent1ESecondTwin);
                }
                scene->phase = 3;
                if (*(signed char *)&g_screenFadeOverlay != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                    return;
                }
            }
            break;
        case 3:
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                   POOLS_AREA_ACTORS,
                               POOLS_ENABLE_DRAW | POOLS_ENABLE_UPDATE);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            {
                Player *player = &g_player;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.parts.units = 5376;
                player->position.components.y.parts.units = -511;
                player->position.components.z.parts.units = 512;
                player->rotation.heading = 0;
                player->flags |= ENTITY_VISIBLE;
            }
            FinishEventScene();
    }
}

/* 0x800FD4CC */
void CalbaniaEvent1E_StartAndPlayTwinVoice(EventScene *scene)
{
    FaceMotion *track;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calbaniaEvent1ECameraScript, g_calbaniaEvent1ETimeline);
            ResetSceneViewState();
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                   POOLS_AREA_ACTORS,
                               POOLS_TOGGLE_DRAW | POOLS_TOGGLE_UPDATE);
            if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0) {
                SpawnEventEntity(g_calbaniaEvent1EFirstTwin);
            } else {
                SpawnEventEntity(g_calbaniaEvent1ESecondTwin);
            }
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            scene->phase = 1;
            scene->actorTimeData.actor.actorPart = 0;
            {
                Player *player = &g_player;
                player->previousTurnQuarter = 0;
                player->turnQuarter = 0;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->rotation.words.pitchAndHeading = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.parts.units = 5200;
                player->position.components.y.parts.units = -430;
                player->position.components.z.parts.units = 1600;
                PLAYER_DATA(player)->rotation.words.rollAndMoveHeading = 0;
                player->rotation.heading = 3976;
            }
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
            AdvanceEventSceneTimeline();
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calbaniaEvent1EPlayerEyeAnimations,
                                          g_calbaniaEvent1EPlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase++;
            }
            break;
        case 2:
            if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0) {
                PlayVoiceClip(2);
            } else {
                PlayVoiceClip(3);
            }
            scene->phase++;
            break;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_START_STEP(scene, 1);
                scene->flags &= ~EVENT_SKIP_LOCKED;
            }
            break;
    }
}

/* 0x800FD9F8 */
void CalbaniaEvent1E_PlacePlayerWalkInAndFinish(EventScene *scene)
{
    Player *player;
    switch (scene->cuePhase) {
        case 0:
            player = &g_player;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 5337;
            player->position.components.y.parts.units = -467;
            player->position.components.z.parts.units = 867;
            RequestPlayerAnimation(0x81, 29, PLAYER_ANIMATION_RESTART);
            scene->cuePhase = 1;
        case 1:
            MoveEntityLocalWithoutExtraTurn(&g_player, 0, 0, -80);
            if (scene->cueTime == 35) {
                RequestPlayerAnimation(0x8a, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase = 2;
            }
            break;
        case 2:
            MoveEntityLocalWithoutExtraTurn(&g_player, 0, 0, -80);
            if (scene->cueTime == 40) {
                scene->cuePhase = 3;
            }
            break;
        case 3:
            if (scene->cueTime == 110) {
                RequestPlayerAnimation(0x8b, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase = 4;
            }
            break;
        case 4:
            if (scene->cueTime == 270) {
                EVENT_START_STEP(scene, 2);
                CalbaniaEvent1E_RemoveTwinAndFinish(scene);
                return;
            }
    }
    switch (scene->cueSubPhase) {
        case 0:
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->cueSubPhase = 1;
        case 1:
            if (scene->cueTime == 110) {
                SetEyeAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase = 2;
            }
            break;
        case 2:
            break;
    }
}

/* 0x800FD8BC */
void CalbaniaEvent1E_PlacePlayer(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            PLAYER_DATA(&g_player)->rotation.words.pitchAndHeading = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            g_player.position.components.x.parts.units = 5200;
            g_player.position.components.y.parts.units = -430;
            g_player.position.components.z.parts.units = 1600;
            PLAYER_DATA(&g_player)->rotation.words.rollAndMoveHeading = 0;
            g_player.rotation.heading = 3976;
            scene->cuePhase = 1;
            break;
        case 1:
            break;
        default:
            return;
    }
    if (scene->cueTime == 15) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}
