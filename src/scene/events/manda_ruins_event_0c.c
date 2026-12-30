#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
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
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_disc_file_requests.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "manda_ruins_scene_steps.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "screen_fade_state.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x801040B8 */
void MandaRuinsEvent0C_PlaySoundAfterFade(EventScene *scene)
{
    if (scene->cuePhase == 0) {
        if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
            PlaySoundAlways(MUSIC_BOLA_INTRO);
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        }
    }
}

/* 0x80104120 */
void MandaRuinsEvent0C_WalkPlayerForward(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 40) {
                RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
                scene->cuePhase++;
            }
            break;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -512);
            if ((signed char)player->animationPose == 7) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 90) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x8010420C */
void MandaRuinsEvent0C_RemoveBolaAndLoadNextFile(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RemoveEventEntity(g_mandaRuinsEvent0CBola);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->cuePhase++;
            return;
        case 1:
            if (IsCurrentStreamStopped() != 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                QueueDiscSeek(0x71);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscFile(0x71);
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

/* 0x80103CF8 */
void MandaRuinsEvent0C_SpawnBolaAndStart(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 1638, 0);
            ResetSceneViewState();
            BeginEventSceneTimeline(g_mandaRuinsEvent0CCameraScript, g_mandaRuinsEvent0CTimeline);
            scene->flags |= EVENT_SKIP_LOCKED;
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            SpawnEventEntity(g_mandaRuinsEvent0CBola);
            AdvanceEventSceneTimeline();
            QueueVoiceClipSeek(3);
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                scene->actorTimeData.data.preload.fileLoaded = 0;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0;
                player->position.components.y.value = 0xff3f0000;
                player->position.components.z.value = 0x2000000;
                player->rotation.heading = 0;
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                QueueDiscVoiceClip(3);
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

/* 0x80103EEC */
void MandaRuinsEvent0C_SwapModelsAndFinish(EventScene *scene)
{
    Player *player;
    uint8_t skipLoad;
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase = 1;
            EVENT_RESET_CUE_PHASES(scene);
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                skipLoad = scene->actorTimeData.data.preload.fileLoaded;
                scene->phase = skipLoad ? 3 : 2;
                EVENT_RESET_CUE_PHASES(scene);
                return;
            }
            break;
        case 2:
            if (scene->cuePhase == 0) {
                if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                    QueueDiscFile(0x71);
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
            if (g_screenFadeState.direction == 0) {
                if ((scene->flags & EVENT_SKIPPED) != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player = &g_player;
                player->flags |= ENTITY_VISIBLE;
                player->airborne = 0;
                SpawnStageEntities(g_mandaRuinsEvent0CStageEntities, 1);
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
                PlaySoundAlways(MUSIC_MANDA_RUINS);
            }
    }
}

/* 0x801087A4 */
SceneWord g_mandaRuinsEvent0CCameraScript[45] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_PLAYER(310, 156, -1122),
    SCENE_CAMERA_ANGLE(1850, 92, 1424),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 30, 310, -6, -1122),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 30, 1850, 92, 1424),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(330, -250, -1218),
    SCENE_CAMERA_ANGLE(1856, 92, 1424),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(318, -184, -668),
    SCENE_CAMERA_ANGLE(1856, 92, 1424),
    SCENE_END,
};

/* 0x80108858 */
EventStep g_mandaRuinsEvent0CTimeline[5] = {
    EVENT_STEP(0, 0, 290, MandaRuinsEvent0C_PlaySoundAfterFade),
    EVENT_STEP(0, 1, 400, ResetEventCueStep),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, MandaRuinsEvent0C_WalkPlayerForward),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, MandaRuinsEvent0C_RemoveBolaAndLoadNextFile),
    EVENT_END,
};

/* clang-format off */
/* 0x80108790 */
EntitySpawn g_mandaRuinsEvent0CStageEntities[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_MANDA_RUINS_A_CARD_KEY_PANEL, 0, 13, 0 }, 0, 0, 0, 0x596 }, /* message trigger */
};
/* clang-format on */
