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

/* 0x80102760 */
void MandaRuinsEvent1A_PlayPlayerAnimation81(EventScene *scene)
{
    if (scene->cueTime == 120) {
        RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x80102794 */
void MandaRuinsEvent1A_PlayPlayerAnimation82(EventScene *scene)
{
    if (scene->cueTime == 120) {
        RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x80102920 */
void MandaRuinsEvent1A_UnlockSkipAndStartMusic(EventScene *scene)
{
    if (scene->cuePhase == 0) {
        if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        }
    }
    if (scene->cueTime == 60) {
        PlaySoundAlways(MUSIC_GALGALFUMMI_BATTLE);
    }
    if (scene->cueTime == 90) {
        RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x801027D0 */
void MandaRuinsEvent1A_TurnAndRunPlayer(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime != 120) {
                break;
            }
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            player->rotation.heading = 1024;
            scene->cuePhase++;
            break;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, (int16_t)player->rotation.heading, 0, 0, -256);
            if (scene->cueTime != 145) {
                break;
            }
            scene->cuePhase++;
            break;
        case 2:
            if (scene->cueTime == 155) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    if (scene->cueTime == 131 || scene->cueTime == 140 || scene->cueTime == 146 || scene->cueTime == 154) {
        PlaySoundAt(SOUND_PLAYER_RUNNING_STEP, &player->position.coordinates);
    }
    if (scene->cueTime == 70) {
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 364, 0);
        scene->flags |= EVENT_SKIP_LOCKED;
    }
}

/* 0x801024DC */
void MandaRuinsEvent1A_RespawnEntitiesAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
                if ((scene->flags & EVENT_SKIPPED) != 0) {
                    if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) == 0) {
                        return;
                    }
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                    PlaySoundAlways(MUSIC_GALGALFUMMI_BATTLE);
                }
                scene->phase++;
            }
            break;
        case 2:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            SpawnStageEntities(g_mandaRuinsEvent1AStageEntities, 5);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x6000000;
            player->position.components.y.value = 0xfe200000;
            player->position.components.z.value = 0x4000000;
            player->rotation.heading = 0;
            FinishEventScene();
            return;
    }
}

/* 0x80102344 */
void MandaRuinsEvent1A_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetMessageBox(4, 1);
            BeginEventSceneTimeline(g_mandaRuinsEvent1ACameraScript, g_mandaRuinsEvent1ATimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xa000000;
            player->position.components.y.value = 0xff400000;
            player->position.components.z.value = 0;
            player->rotation.heading = 3072;
            scene->phase = 1;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                FadeOutAudioChannels(AUDIO_CHANNEL_MUSIC, 1638, 0);
                EVENT_START_STEP(scene, 1);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            }
    }
}

/* 0x80102624 */
void MandaRuinsEvent1A_SwapModelsAndStartVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
            return;
        case 1:
            if (AreAudioChannelFadesDone(AUDIO_CHANNEL_MUSIC) != 0 && IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x7b);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_drawBufferIndex == 1) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                PlayVoiceClip(4);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_RESET_CUE_PHASES(scene);
                scene->flags &= ~EVENT_SKIP_LOCKED;
                PlaySoundAlways(MUSIC_GALGALFUMMI_INTRO);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x801027C8 */
void MandaRuinsEvent1A_DoNothing(void *unused)
{
}

/* JP 0x8010732C; US 0x801073D8 */
EventStep g_mandaRuinsEvent1ATimeline[8] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, MandaRuinsEvent1A_SwapModelsAndStartVoice),
    EVENT_STEP(0, 1, 160, MandaRuinsEvent1A_PlayPlayerAnimation81),
    EVENT_STEP(0, 2, 150, MandaRuinsEvent1A_PlayPlayerAnimation82),
    EVENT_STEP(0, 3, 790, MandaRuinsEvent1A_DoNothing),
    EVENT_STEP(0, 4, 160, MandaRuinsEvent1A_TurnAndRunPlayer),
    EVENT_STEP(0, 5, 120, MandaRuinsEvent1A_UnlockSkipAndStartMusic),
    EVENT_STEP(0, 6, 75, MandaRuinsEvent1A_DoNothing2),
    EVENT_END,
};

/* clang-format off */
/* 0x801071A8 */
EntitySpawn g_mandaRuinsEvent1AStageEntities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 2, 0, { 0, 0, 0, 0 },  2560, -193, -1856, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 2, 0, { 0, 0, 0, 0 }, -1344, -193, -2048, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 2, 0, { 0, 0, 0, 0 }, -1536, -193,  1856, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 2, 0, { 0, 0, 0, 0 },  2368, -193,  2048,    0 },
    { ENTITY_ACTIVE                 , 6, SPAWN_SMALL, 0x00                   , 0x0C, 0, 0, 0, { 0, 0, 0, 0 },     0,    0,     0,    0 },
};
/* clang-format on */
