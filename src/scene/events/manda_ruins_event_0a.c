#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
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
#include "main_disc_file_requests.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "manda_ruins_event_0a.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_animation_weapon_tables.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "scene_script.h"
#include "screen_fade_state.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x80101B80 */
void MandaRuinsEvent0A_PlaySoundAfterFade(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                PlaySoundAlways(MUSIC_BOLA_INTRO);
                scene->cuePhase++;
            }
            break;
        case 1:
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
            break;
    }
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        scene->flags &= ~EVENT_SKIP_LOCKED;
    }
}

/* 0x80101C2C */
void MandaRuinsEvent0A_PushPlayerBack(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime != 230) {
                break;
            }
            RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
            break;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -307);
            if ((signed char)player->animationPose != 17) {
                break;
            }
            scene->cuePhase++;
            break;
        case 2:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -113);
            if ((signed char)player->animationPose != 23) {
                break;
            }
            scene->cuePhase++;
            break;
    }
    if (scene->cueTime == 299) {
        EVENT_RESET_CUE_PHASES(scene);
    }
}

/* 0x801019CC */
void MandaRuinsEvent0A_SwapModelsAndFinish(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            EVENT_RESET_CUE_PHASES(scene);
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                if (scene->actorTimeData.data.preload.fileLoaded) {
                    scene->phase = 3;
                } else {
                    scene->phase = 2;
                }
                scene->cuePhase = 0;
                return;
            }
            break;
        case 2:
            if (scene->cuePhase == 0) {
                if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                    QueueDiscFile(0x75);
                    scene->cuePhase++;
                    return;
                }
            } else if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                scene->phase = 3;
                scene->cuePhase = 0;
                return;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                if ((scene->flags & EVENT_SKIPPED) != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_player.airborne = 0;
                g_playerFlags |= ENTITY_VISIBLE;
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
                PlaySoundAlways(MUSIC_MANDA_RUINS);
            }
    }
}

/* 0x80101C24 */
void ResetEventCueStep(EventScene *scene)
{
    EVENT_RESET_CUE_PHASES(scene);
}

/* 0x80101D30 */
void MandaRuinsEvent0A_RemoveBolaAndLoadNextFile(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RemoveEventEntity(g_mandaRuinsEvent0ABola);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->cuePhase++;
            return;
        case 1:
            if (IsCurrentStreamStopped() != 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                QueueDiscSeek(0x75);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscFile(0x75);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                scene->actorTimeData.data.preload.fileLoaded = 1;
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x801017D8 */
void MandaRuinsEvent0A_StartAndSpawnBola(EventScene *scene)
{
    PlayerValues *player = PLAYER_DATA(&g_player);
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 1638, 0);
            ResetSceneViewState();
            BeginEventSceneTimeline(g_mandaRuinsEvent0ACameraScript, g_mandaRuinsEvent0ATimeline);
            SpawnEventEntity(g_mandaRuinsEvent0ABola);
            scene->flags |= EVENT_SKIP_LOCKED;
            AdvanceEventSceneTimeline();
            QueueVoiceClipSeek(1);
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                scene->actorTimeData.data.preload.fileLoaded = 0;
                player->scene.rotationOffset[0] = 0;
                player->scene.rotationOffset[1] = 0;
                player->scene.eyesHeld = 0;
                player->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->player.position.components.x.value = 0xfe000000;
                player->player.position.components.y.value = 0xff3f0000;
                player->player.position.components.z.value = 0;
                player->player.rotation.heading = 0;
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                QueueDiscVoiceClip(1);
                scene->phase++;
            }
            break;
        case 2:
            if (IsCurrentStreamPlaying() == 0) {
                return;
            }
            EVENT_START_STEP(scene, 1);
            return;
    }
}

/* 0x801057DC */
SceneWord g_mandaRuinsEvent0ACameraScript[38] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_PLAYER(-160, -368, -440),
    SCENE_CAMERA_ANGLE(3848, -256, 800),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 45, -160, -176, -439),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 45, 3848, 240, 800),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-706, -620, -1358),
    SCENE_CAMERA_ANGLE(2310, 4030, 800),

    SCENE_AT_CUE(2, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 30, -512, -316, -136),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 30, 2326, 4046, 800),

    SCENE_AT_CUE(3, 0),
    SCENE_END,
};

/* JP 0x80105874; US 0x80105888 */
EventStep g_mandaRuinsEvent0ATimeline[5] = {
    EVENT_STEP(0, 0, 210, MandaRuinsEvent0A_PlaySoundAfterFade),
    EVENT_STEP(0, 1, 110, ResetEventCueStep),
    EVENT_STEP(0, 2, 300, MandaRuinsEvent0A_PushPlayerBack),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, MandaRuinsEvent0A_RemoveBolaAndLoadNextFile),
    EVENT_END,
};
