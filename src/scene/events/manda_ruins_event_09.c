#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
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
#include "manda_ruins_later_scenes.h"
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
#include "screen_fade_state.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x8010163C */
void MandaRuinsEvent09_PlaySound(EventScene *scene)
{
    switch (scene->cueTime) {
        case 64:
            PlaySoundAlways(MUSIC_BOLA_INTRO);
            break;
        case 279:
            EVENT_RESET_CUE_PHASES(scene);
            return;
    }
}

/* 0x80101688 */
void MandaRuinsEvent09_PlayPlayerAnimation82(EventScene *scene)
{
    if (scene->cuePhase == 0) {
        RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
        scene->cuePhase = 1;
    }
    if (scene->cueTime == 30) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x801016F0 */
void MandaRuinsEvent09_PlayPlayerAnimation83(EventScene *scene)
{
    if (scene->cueTime == 45) {
        RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
        EVENT_RESET_CUE_PHASES(scene);
    }
}

/* 0x80101730 */
void MandaRuinsEvent09_FadeOutAudio(EventScene *scene)
{
    switch (scene->cueTime) {
        case 230:
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
            scene->flags |= EVENT_SKIP_LOCKED;
            break;
        case 250:
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x80103728 */
void MandaRuinsEvent09_RunSkippableTimeline(EventScene *scene)
{
    void (*playCue)(void *scene);
    if (scene->timeline->part != 0xff) {
        playCue = scene->timeline->run;
        if (playCue != 0) {
            (*playCue)(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* 0x80101314 */
void MandaRuinsEvent09_RespawnEntitiesAndFinish(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            if (IsCurrentStreamStopped() == 0) {
                return;
            }
            if (g_screenFadeDirection != 0) {
                return;
            }
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) == 0) {
                return;
            }
            if ((scene->flags & EVENT_SKIPPED) != 0) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                scene->phase++;
                return;
            }
            scene->phase++;
            break;
        case 2:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            SpawnStageEntities(g_mandaRuinsEvent09StageEntities, 2);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            g_playerAirborne = 0;
            SetPendingVoiceClipSeek(1);
            FinishEventScene();
            PlaySoundAlways(MUSIC_BOLA_BATTLE);
            break;
    }
}

/* 0x80101438 */
void MandaRuinsEvent09_WalkPlayerInAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -512);
            if ((int16_t)player->position.components.z.parts.units > 0)
                break;
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
            scene->cuePhase++;
            break;
        case 2:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -308);
            if ((signed char)player->animationPose != 2)
                break;
            scene->cuePhase++;
            break;
        case 3:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -114);
            if ((signed char)player->animationPose != 7)
                break;
            scene->cuePhase++;
            break;
        case 4:
        default:
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
            scene->cueSubPhase++;
            return;
        case 1:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                QueueDiscFile(0x77);
                scene->cueSubPhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && scene->cueTime >= 132) {
                PlayVoiceClip(0);
                scene->cueSubPhase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_RESET_CUE_PHASES(scene);
                scene->flags &= ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x80101198 */
void MandaRuinsEvent09_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_mandaRuinsEvent09CameraScript, g_mandaRuinsEvent09Timeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfe000000;
            player->position.components.y.value = 0xff3f0000;
            player->position.components.z.value = 0x3800000;
            player->rotation.heading = 0;
            scene->phase = 1;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                EVENT_START_STEP(scene, 1);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            }
    }
}

/* JP 0x80105784; US 0x80105798 */
EventStep g_mandaRuinsEvent09Timeline[7] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, MandaRuinsEvent09_WalkPlayerInAndPlayVoice),
    EVENT_STEP(0, 1, 280, MandaRuinsEvent09_PlaySound),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, MandaRuinsEvent09_PlayPlayerAnimation82),
    EVENT_STEP(0, 3, 260, DoNothing),
    EVENT_STEP(0, 4, 150, MandaRuinsEvent09_PlayPlayerAnimation83),
    EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, MandaRuinsEvent09_FadeOutAudio),
    EVENT_END,
};

/* clang-format off */
/* 0x80105634 */
EntitySpawn g_mandaRuinsEvent09StageEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x24, 0, 0, 0, { 0, 0, 0, 0 }, -512, -256, -768, 2048 }, /* Bola */
    { ENTITY_ACTIVE                 , 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },    0,    0,    0,    0 },
};
/* clang-format on */
