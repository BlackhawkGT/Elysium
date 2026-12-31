#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "calbania_event_spawns.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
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
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "player.h"
#include "player_animation_weapon_tables.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

void CalbaniaEvent1F_RemovePairAndFinish(EventScene *scene);

/* 0x800FE088 */
void CalbaniaEvent1F_WaitForCueTime110(EventScene *scene)
{
    if (scene->cueTime == 110) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800FE1C0 */
void CalbaniaEvent1F_WaitForCueTime165(EventScene *scene)
{
    if (scene->cueTime == 165) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800FDFD8 */
void CalbaniaEvent1F_PlacePlayerAndWait(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            FIObjectPlaced(&g_player); /* frame interpolation */
            g_player.position.components.x.parts.units = 5329;
            g_player.position.components.y.parts.units = -512;
            g_player.position.components.z.parts.units = 160;
            PLAYER_DATA(&g_player)->rotation.words.pitchAndHeading = 0;
            PLAYER_DATA(&g_player)->rotation.words.rollAndMoveHeading = 0;
            scene->cuePhase = 1;
        case 1:
            if (scene->cueTime == 20) {
                scene->cuePhase = 2;
            }
            break;
        case 2:
            if (scene->cueTime != 110) {
                return;
            }
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800FE0BC */
void CalbaniaEvent1F_PosePlayerAndChangeEyes(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 10) {
                RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase = 1;
            }
            break;
        case 1:
            if (scene->cueTime == 60) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 2:
            break;
        case 0:
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->cueSubPhase = 1;
        case 1:
            if (scene->cueTime == 10) {
                SetEyeAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase = 2;
            }
    }
}

/* 0x800FE1F4 */
void CalbaniaEvent1F_PlayerTalksAndFinish(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 50) {
                RequestPlayerAnimation(0x88, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase = 1;
            }
            break;
        case 1:
            if (scene->cueTime == 120) {
                EVENT_START_STEP(scene, 2);
                CalbaniaEvent1F_RemovePairAndFinish(scene);
                return;
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            SetEyeAnimation(&scene->playerFace, 2, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->cueSubPhase = 1;
        case 1:
            if (scene->cueTime == 10) {
                SetEyeAnimation(&scene->playerFace, 3, 0);
                SetMouthAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase = 2;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 50) {
                SetEyeAnimation(&scene->playerFace, 4, 0);
                SetMouthAnimation(&scene->playerFace, 2, 0);
                scene->cueSubPhase = 3;
                return;
            }
            break;
        case 3:
            if (scene->cueTime == 80) {
                SetMouthAnimation(&scene->playerFace, 3, 0);
                scene->cueSubPhase = 4;
            }
            break;
        case 4:
            break;
    }
}

/* 0x800FDE54 */
void CalbaniaEvent1F_RemovePairAndFinish(EventScene *scene)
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
                    scene->phase = 3;
                }
            }
            scene->phase = 2;
            return;
        case 2:
            if (g_screenFadeDirection == 0) {
                if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST) == 0) {
                    RemoveEventEntity(&g_calbaniaEvent1FFirstPair[0]);
                    RemoveEventEntity(&g_calbaniaEvent1FFirstPair[1]);
                } else {
                    RemoveEventEntity(&g_calbaniaEvent1FSecondPair[0]);
                    RemoveEventEntity(&g_calbaniaEvent1FSecondPair[1]);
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
            g_playerFlags |= ENTITY_VISIBLE;
            SetPendingVoiceClipSeek(7);
            FinishEventScene();
    }
}

/* 0x800FDBF0 */
void CalbaniaEvent1F_StartAndPlayVoice(EventScene *scene)
{
    Player *player;
    FaceMotion *track;
    uint8_t sceneFlags;
    int result;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calbaniaEvent1FCameraScript, g_calbaniaEvent1FTimeline);
            ResetSceneViewState();
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                   POOLS_AREA_ACTORS,
                               POOLS_TOGGLE_DRAW | POOLS_TOGGLE_UPDATE);
            result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
            if (result == 0) {
                SpawnEventEntity(&g_calbaniaEvent1FFirstPair[0]);
                SpawnEventEntity(&g_calbaniaEvent1FFirstPair[1]);
            } else {
                SpawnEventEntity(&g_calbaniaEvent1FSecondPair[0]);
                SpawnEventEntity(&g_calbaniaEvent1FSecondPair[1]);
            }
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            scene->phase = 1;
            player = &g_player;
            player->previousTurnQuarter = 0;
            player->turnQuarter = 0;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 5329;
            player->position.components.y.parts.units = -512;
            player->position.components.z.parts.units = 160;
            PLAYER_DATA(player)->rotation.words.pitchAndHeading = 0;
            PLAYER_DATA(player)->rotation.words.rollAndMoveHeading = 0;
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
            AdvanceEventSceneTimeline();
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calbaniaEvent1FPlayerEyeAnimations,
                                          g_calbaniaEvent1FPlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase++;
            }
            break;
        case 2:
            PlayVoiceClip(6);
            scene->phase++;
            break;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                sceneFlags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
            }
    }
    RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
}
