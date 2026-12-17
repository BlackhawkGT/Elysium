#include "player_struct.h"
#include "player_views.h"
#include "main_disc.h"
#include "angles.h"
#include "camera.h"
#include "controller.h"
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
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "area_transition.h"
#include "map_piece.h"
#include "sound_names.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x800F8300 */
void MotherZoneEvent6B_PlayPlayerAnimations86And87(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
            HoldPlayerEyes(&scene->playerFace, 0x20);
            HoldPlayerMouth(&scene->playerFace, 0x21);
            break;
        case 360:
            RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
            return;
    }
}

/* 0x800F8380 */
void MotherZoneEvent6B_FadeOutAndFinish(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            switch (scene->cueTime) {
                case 0:
                    HoldPlayerEyes(&scene->playerFace, 0x1d);
                    HoldPlayerMouth(&scene->playerFace, 0x20);
                    break;
                case 640:
                    StartScreenFade(FADE_OUT_TO_BLACK, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    scene->cuePhase++;
                    return;
            }
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                EVENT_START_STEP(scene, 2);
                return;
            }
            break;
    }
}

/* 0x800F801C */
void MotherZoneEvent6B_PlaceAndPosePlayer(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0xffc00000;
            player->position.components.z.value = 0xf5e00000;
            player->rotation.heading = 0;
            break;
        case 20:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 0, 0);
            return;
        case 520:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            HoldPlayerEyes(&scene->playerFace, 0x14);
            HoldPlayerMouth(&scene->playerFace, 0x14);
            return;
    }
}

/* 0x800F8134 */
void MotherZoneEvent6B_PlacePlayerAndStartVoice(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            EVENT_RESET_CUE_PHASES(scene);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0xfb000000;
            player->rotation.heading = 2048;
            RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
            HoldPlayerEyes(&scene->playerFace, 0x1d);
            HoldPlayerMouth(&scene->playerFace, 0x1d);
            break;
        case 10:
            SetEyeAnimation(&scene->playerFace, 1, 0);
            break;
    }
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 40) {
                if (IsCurrentStreamPlaying() != 0) {
                    BeginCurrentStreamFade(8);
                }
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(1);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && scene->cueTime >= 120) {
                QueueDiscVoiceClip(1);
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_RESET_CUE_PHASES(scene);
                scene->flags &= ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F7C04 */
void MotherZoneEvent6B_LoadVoiceAndStart(EventScene *scene)
{
    Player *player = &g_player;
    void *track;
    int result;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            scene->actorTimeData.actor.actorPart = 0;
            NEXT_RANDOM2();
            *(uint32_t *)&scene->actorTimeData.data = g_randomSeed;
            g_randomSeed = 0x873CA9E6;
            scene->phase++;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                track = &scene->playerFace;
                PLAYER_DATA(player)->scene.rotationOffset[0] = result;
                PLAYER_DATA(player)->scene.rotationOffset[1] = result;
                InitializeDualMotionTrack(track, g_motherZoneEvent6BPlayerEyeAnimations,
                                          g_motherZoneEvent6BPlayerMouthAnimations);
                HoldPlayerEyes(track, 26);
                HoldPlayerMouth(track, 26);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                QueueDiscVoiceClip(0);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                BeginEventSceneTimeline(g_motherZoneEvent6BCameraScript, g_motherZoneEvent6BTimeline);
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800F8100 */
void MotherZoneEvent6B_PlayPlayerAnimation83(EventScene *scene)
{
    if (scene->cueTime == 0) {
        RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800FCEAC */
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene)
{
    void (*playCue)(void *scene);
    if (scene->timeline->part != 0xff) {
        playCue = scene->timeline->run;
        if (playCue != 0) {
            (*playCue)(scene);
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

/* 0x800F7E44 */
void MotherZoneEvent6B_SpawnSeraAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS,
                               POOLS_REMOVE);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0xfb000000;
            player->rotation.heading = 2048;
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
                scene->phase = 3;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            SpawnStageEntity(g_motherZoneEvent6BSera);
            PlaySoundAlways(MUSIC_SERA_BATTLE);
            RestoreSceneControlLock();
            ReleasePlayerFromEvent();
            g_minimapFlags &= ~MINIMAP_SHOWN;
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (58 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
            g_randomSeed = NEXT_RANDOM_SEED2(scene->actorTimeData.data.seed.savedSeed);
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
    }
}

/* JP 0x800FBAA0; US 0x800FBAC4 */
EventStep g_motherZoneEvent6BTimeline[6] = {
    EVENT_STEP(0, 0, 560, MotherZoneEvent6B_PlaceAndPosePlayer),
    EVENT_STEP(0, 1, 400, MotherZoneEvent6B_PlayPlayerAnimation83),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, MotherZoneEvent6B_PlacePlayerAndStartVoice),
    EVENT_STEP(0, 3, 1600, MotherZoneEvent6B_PlayPlayerAnimations86And87),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, MotherZoneEvent6B_FadeOutAndFinish),
    EVENT_END,
};
