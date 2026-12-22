#include "angles.h"
#include "area_transition.h"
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
#include "minimap_runtime_state.h"
#include "nino_defense_events.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FC590 */
void NinoEvent39_PlayerTalksThenLeaves(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime < 340) {
                RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            } else {
                SetEyeAnimation(&scene->playerFace, 1, 0);
                SetMouthAnimation(&scene->playerFace, 1, 0);
                scene->cuePhase++;
            }
            break;
        case 1:
            if (scene->cueTime == 360) {
                SetMouthAnimation(&scene->playerFace, 0, 0);
                scene->cuePhase++;
            }
            break;
        case 2:
            if (scene->cueTime == 500) {
                SetEyeAnimation(&scene->playerFace, 2, 0);
                scene->cuePhase++;
            }
            break;
        case 3:
            if (scene->cueTime == 530) {
                RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
                SetEyeAnimation(&scene->playerFace, 3, 0);
                scene->cuePhase++;
            }
            break;
        case 4:
            if (player->animationFrame > 15) {
                MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, 320);
            }
            if ((*(signed char *)&player->animationStatus & ANIMATION_FINISHED) != 0) {
                RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 5:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, 320);
    }
    if (scene->cueTime == 550) {
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
        StartScreenFade(FADE_OUT_TO_BLACK, 0);
        scene->flags |= EVENT_SKIP_LOCKED;
    }
}

/* 0x800FBE18 */
void NinoEvent39_ChangeAreaAndStart(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    uint8_t *track;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_ninoEvent39CameraScript, g_ninoEvent39Timeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            player->eyeFrame = 0;
            player->mouthFrame = 0;
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            scene->phase = 1;
            return;
        case 1:
            if (g_screenFadeDirection == 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x17;
                transition->area = 2;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                QueueDiscFile(0x83);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_screenFadeDirection == 0) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0xf6700000;
                player->position.components.y.value = 0xf7ff0000;
                player->position.components.z.value = 0xac00000;
                player->rotation.heading = 0;
                player->flags &= ~ENTITY_VISIBLE;
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                track = (uint8_t *)&scene->playerFace;
                InitializeDualMotionTrack(track, g_ninoEvent39PlayerEyeAnimations, g_ninoEvent39PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                AdvanceEventSceneTimeline();
                scene->phase++;
                PlaySoundAlways(MUSIC_PARABOLA_GUN_MISSION);
                return;
            }
            break;
        case 4:
            PlayVoiceClip(5);
            scene->phase++;
            return;
        case 5:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_START_STEP(scene, 1);
                scene->flags &= ~EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x800FC3A4 */
void NinoEvent39_FadeToNextAreaAndPlayVoice(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 90) {
                scene->flags |= EVENT_SKIP_LOCKED;
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                BeginCurrentStreamFade(8);
                scene->cuePhase++;
                return;
            }
            break;
        case 1:
            if (g_screenFadeDirection == 0 && IsCurrentStreamStopped() != 0) {
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x17;
                transition->area = 0;
                transition->posX = -2781;
                transition->posY = -2049;
                transition->posZ = -1752;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                QueueDiscFile(0x84);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            PlayVoiceClip(8);
            scene->cuePhase++;
            return;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                g_player.flags |= ENTITY_VISIBLE;
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800FC134 */
void NinoEvent39_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (transition->state == 0 && g_screenFadeDirection == 0) {
                QueueDiscFile(0x89);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x17;
                transition->area = 0;
                transition->posX = -2429;
                transition->posY = -2048;
                transition->posZ = -512;
                transition->angle = 2048;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (transition->state == 0 && g_screenFadeDirection == 0) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                {
                    Player *player = &g_player;
                    player->flags |= ENTITY_VISIBLE;
                    player->airborne = 0;
                }
                SetPendingVoiceClipSeek(-1);
                PlaySoundAlways(MUSIC_NINO_ISLAND_BATTLE);
                FinishEventScene();
            }
    }
}

/* 0x800FC540 */
void NinoEvent39_TurnPlayerAndUnlockSkip(EventScene *scene)
{
    if (scene->cueTime == 0) {
        scene->flags &= ~EVENT_SKIP_LOCKED;
        g_playerRotY = 1024;
    }
    RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
}

/* 0x800FC090 */
void NinoEvent39_RunSkippableTimeline(EventScene *scene)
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
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x800FC340 */
void NinoEvent39_ChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 119) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->stage = 0x17;
        transition->area = 1;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
    }
}
