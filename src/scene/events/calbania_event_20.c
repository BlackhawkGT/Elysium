#include "angles.h"
#include "area_transition.h"
#include "calbania_event_spawns.h"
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
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FE8A0 */
void CalbaniaEvent20_StartRisingPlayer(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            MoveEntityLocalWithoutExtraTurn(&g_player, 0, 0, -352);
            if (scene->cueTime == 1) {
                scene->cuePhase = 1;
            }
            break;
        case 1:
            scene->actorTimeData.data.calbania20.riseStep = 12;
            RequestPlayerAnimation(0x89, 12, PLAYER_ANIMATION_RESTART);
            break;
    }
    if (scene->cueTime == 20) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800FE588 */
void CalbaniaEvent20_RunTimelineAndRaisePlayer(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            (*cueFunction)(scene);
            ++scene->actorTimeData.data.calbania20.riseStep;
            if (scene->actorTimeData.data.calbania20.riseStep < 60) {
                g_playerPosY.parts.units =
                    -512 - g_calbaniaEvent20RiseHeights[scene->actorTimeData.data.calbania20.riseStep];
            }
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x800FE660 */
void CalbaniaEvent20_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    int streamStatus;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            streamStatus = IsCurrentStreamPlaying();
            if (streamStatus != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
            }
        case 1:
            streamStatus = IsCurrentStreamStopped();
            if (streamStatus != 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                scene->phase = 3;
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x30;
                transition->area = 3;
                transition->posX = 579;
                transition->posY = -432;
                transition->posZ = 2842;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
                return;
            }
            break;
        case 3:
            if (transition->state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_playerFlags |= ENTITY_VISIBLE;
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
            }
    }
}

/* 0x800FE7F8 */
void CalbaniaEvent20_PlacePlayerBetweenTwins(EventScene *scene)
{
    Player *player;
    switch (scene->cuePhase) {
        case 0:
            player = &g_player;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 5360;
            player->position.components.y.parts.units = -512;
            player->position.components.z.parts.units = -48;
            PLAYER_DATA(player)->rotation.words.pitchAndHeading = 0;
            PLAYER_DATA(player)->rotation.words.rollAndMoveHeading = 0;
            RequestPlayerAnimation(0x89, 0, PLAYER_ANIMATION_RESTART);
            player->airborne = 1;
            scene->cuePhase = 1;
        case 1:
            if (scene->cueTime == 22) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800FE940 */
void CalbaniaEvent20_MovePlayerForward(EventScene *scene)
{
    MoveEntityLocalWithoutExtraTurn(&g_player, 0, 0, -352);
    if (scene->cueTime == 55) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800FE994 */
void CalbaniaEvent20_WaitAndChangeArea(EventScene *scene)
{
    if (scene->cueTime == 150) {
        EVENT_START_STEP(scene, 2);
        CalbaniaEvent20_ChangeAreaAndFinish(scene);
    }
}

/* 0x800FE3B4 */
void CalbaniaEvent20_StartAndPlayVoice(EventScene *scene)
{
    Player *player;
    FaceMotion *track;
    uint8_t sceneFlags;
    int result;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calbaniaEvent20CameraScript, g_calbaniaEvent20Timeline);
            ResetSceneViewState();
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                   POOLS_AREA_ACTORS,
                               POOLS_REMOVE);
            result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
            if (result == 0) {
                SpawnEventEntity(&g_calbaniaEvent20FirstPair[0]);
                SpawnEventEntity(&g_calbaniaEvent20FirstPair[1]);
            } else {
                SpawnEventEntity(&g_calbaniaEvent20SecondPair[0]);
                SpawnEventEntity(&g_calbaniaEvent20SecondPair[1]);
            }
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            scene->phase = 1;
            scene->actorTimeData.actor.actorPart = 0;
            scene->actorTimeData.data.calbania20.riseStep = 0;
            player = &g_player;
            player->previousTurnQuarter = 0;
            player->turnQuarter = 0;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 5360;
            player->position.components.y.parts.units = -512;
            player->position.components.z.parts.units = -48;
            PLAYER_DATA(player)->rotation.words.pitchAndHeading = 0;
            PLAYER_DATA(player)->rotation.words.rollAndMoveHeading = 0;
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 1638, 0);
            scene->flags |= EVENT_SKIP_LOCKED;
            AdvanceEventSceneTimeline();
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calbaniaEvent20PlayerEyeAnimations,
                                          g_calbaniaEvent20PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase++;
            }
            break;
        case 2:
            PlayVoiceClip(7);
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
    RequestPlayerAnimation(0x89, 0, PLAYER_ANIMATION_RESTART);
}
