#include "angles.h"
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
#include "main_disc_file_requests.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "manda_ruins_scene_steps.h"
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

/* 0x80103C7C */
void MandaRuinsEvent0B_FadeOutAudio(EventScene *scene)
{
    if (scene->cueTime == 100) {
        scene->flags |= EVENT_SKIP_LOCKED;
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
    }
}

/* 0x80103C14 */
void MandaRuinsEvent0B_PlacePlayerAndAnimate(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0xff3f0000;
            player->position.components.z.value = 0x2800000;
            player->rotation.heading = 0;
            break;
        case 75:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
            return;
    }
}

/* 0x80103ADC */
void MandaRuinsEvent0B_KnockPlayerIntoAir(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            scene->cuePhase++;
            break;
        case 1:
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        case 2:
            if (scene->cueTime == 15) {
                RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
                scene->cuePhase++;
            }
            break;
        case 3:
            if (IsGameFlagSet(0x680) != 0) {
                PlaySoundAlways(MUSIC_BOLA_INTRO);
                StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 1536, 64);
                RequestPlayerAnimation(0x26, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
                player->velocity.y = -768;
                PlaySoundAt(SOUND_PLAYER_KNOCKED_INTO_AIR, &player->position.coordinates);
                scene->cuePhase++;
            }
            break;
        case 4:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, player->velocity.y, -640);
            player->velocity.y += 64;
            if (scene->cueTime == 125) {
                RequestPlayerAnimation(0x27, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
                scene->cuePhase++;
            }
            break;
    }
}

/* 0x80103914 */
void MandaRuinsEvent0B_SpinPlayerAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            scene->cuePhase++;
            break;
        case 1:
            RequestPlayerAnimation(2, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
            scene->cuePhase++;
            break;
        case 2:
            player->rotation.heading -= 96;
            if (player->rotation.heading < -2048) {
                player->rotation.heading = 2048;
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
                scene->cuePhase++;
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 1638, 0);
            scene->cueSubPhase++;
            return;
        case 1:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                QueueDiscFile(0x72);
                scene->cueSubPhase++;
                return;
            }
            break;
        case 2:
            if (scene->cuePhase == 3 && (g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_drawBufferIndex == 1) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                PlayVoiceClip(2);
                scene->cueSubPhase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x80103648 */
void MandaRuinsEvent0B_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            BeginEventSceneTimeline(g_mandaRuinsEvent0BCameraScript, g_mandaRuinsEvent0BTimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0xff3f0000;
            player->position.components.z.value = 0xfe700000;
            player->rotation.heading = 0;
            AdvanceEventSceneTimeline();
            scene->phase = 1;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                EVENT_START_STEP(scene, 1);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            }
    }
}

/* 0x801037C4 */
void MandaRuinsEvent0B_RespawnEntitiesAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeState.direction == 0 &&
                AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                if ((scene->flags & EVENT_SKIPPED) != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                scene->phase++;
            }
            break;
        case 2:
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            SpawnStageEntities(g_mandaRuinsEvent0BStageEntities, 7);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0xff3f0000;
            player->position.components.z.value = 0x2800000;
            player->rotation.heading = 0;
            player->airborne = 0;
            SetPendingVoiceClipSeek(3);
            FinishEventScene();
            PlaySoundAlways(MUSIC_BOLA_BATTLE);
            return;
    }
}

/* 0x80108748 */
EventStep g_mandaRuinsEvent0BTimeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, MandaRuinsEvent0B_SpinPlayerAndPlayVoice),
    EVENT_STEP(0, 1, 145, MandaRuinsEvent0B_KnockPlayerIntoAir),
    EVENT_STEP(0, 2, 140, MandaRuinsEvent0B_PlacePlayerAndAnimate),
    EVENT_STEP(0, 3, 120, MandaRuinsEvent0B_FadeOutAudio),
    EVENT_END,
};

/* clang-format off */
/* 0x80108580 */
EntitySpawn g_mandaRuinsEvent0BStageEntities[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  7, SPAWN_ACTOR, 0x02                   , 0x24, 0, 1, 0, { 0, 0, 0, 0 },    0, -256,     0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  8, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 1, 0, 0, { 0, 0, 0, 0 },  768, -193, -1536,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  9, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 1, 0, 0, { 1, 0, 0, 0 }, -768, -193, -1536,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 1, 0, 0, { 2, 0, 0, 0 }, -768, -193,   512,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 1, 0, 0, { 3, 0, 0, 0 },  768, -193,   512,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 1, 1, 0, { 0, 0, 0, 0 },    0, -193,  -512,    0 },
    { ENTITY_ACTIVE                 , 13, SPAWN_SMALL, 0x00                   , 0x15, 0, 0, 0, { 0, 0, 0, 0 },    0,    0,     0,    0 },
};
/* clang-format on */
