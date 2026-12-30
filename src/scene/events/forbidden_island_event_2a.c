#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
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
#include "menu_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sulphur_deck_scene_steps.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F1410 */
void ForbiddenIslandEvent2A_FlickerBarrierWithFlashes(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            switch (scene->cueTime) {
                case 40:
                case 45:
                case 55:
                case 60:
                case 80:
                case 85:
                case 90:
                    SpawnWhiteFlash();
                    scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 0x20;
                    return;
                case 42:
                case 47:
                case 57:
                case 62:
                case 82:
                case 87:
                case 92:
                    scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 0;
                    return;
                case 120:
                    SpawnWhiteFlash();
                    *(signed char *)&scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = -0x80;
                    return;
                case 180:
                    scene->phase++;
            }
            break;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                PlaySoundAlways(MUSIC_FORBIDDEN_ISLAND_BOSS_1);
                scene->cuePhase = 1;
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F1168 */
void ForbiddenIslandEvent2A_RespawnEntitiesAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    int streamState;
    switch (scene->phase) {
        case 0:
            streamState = IsCurrentStreamPlaying();
            if (streamState != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            streamState = IsCurrentStreamStopped();
            if ((streamState != 0) && (g_screenFadeDirection == 0)) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((scene->flags & EVENT_SKIPPED) != 0) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            }
            ControlEntityPools(0xefe, POOLS_REMOVE);
            SpawnStageEntities(g_forbiddenIslandEvent2AStageEntities, 3);
            if (scene->cuePhase == 0) {
                PlaySoundAlways(MUSIC_FORBIDDEN_ISLAND_BOSS_1);
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(2304);
            player->position.components.y.value = WORLD_UNITS(-672);
            player->position.components.z.value = WORLD_UNITS(5632);
            player->rotation.heading = 2048;
            FinishEventScene();
            return;
    }
}

/* 0x800F0FE8 */
void ForbiddenIslandEvent2A_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            ResetAllMessageBoxes(1);
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                ControlEntityPools(0xefe, POOLS_REMOVE);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = WORLD_UNITS(4017);
                player->position.components.y.value = WORLD_UNITS(-891);
                player->position.components.z.value = WORLD_UNITS(931);
                player->rotation.heading = 2048;
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
                BeginEventSceneTimeline(g_forbiddenIslandEvent2ACameraScript, g_forbiddenIslandEvent2ATimeline);
                AdvanceEventSceneTimeline();
                scene->step = 1;
                scene->phase = 0;
                scene->cuePhase = 0;
            }
    }
}

/* 0x800F1500 */
void ForbiddenIslandEvent2A_PlayPlayerAnimations(EventScene *scene)
{
    switch (scene->cueTime) {
        case 10:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 90:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 120:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F12B0 */
void ForbiddenIslandEvent2A_WalkInAndStartVoice(EventScene *scene)
{
    Player *player = &g_player;
    int soundState;
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 10) {
                ReleasePlayerFromEvent();
                g_sceneHeldButtons = player->forwardButton;
                scene->phase = 1;
                return;
            }
            break;
        case 1:
            if (scene->cueTime == 72) {
                g_sceneHeldButtons = 0;
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            soundState = IsCurrentStreamStopped();
            if (soundState != 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                QueueDiscFile(0x6e);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x11);
                scene->phase = 4;
                return;
            }
            break;
        case 4:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0x11);
                scene->phase = 5;
                return;
            }
            break;
        case 5:
            soundState = IsCurrentStreamPlaying();
            if (soundState != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
                scene->phase = 0;
            }
    }
}

/* 0x800F10E0 */
void ForbiddenIslandEvent2A_RunSkippableTimeline(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            scene->step = 2;
            scene->phase = 0;
        }
    } else {
        scene->step = 2;
        scene->phase = 0;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800F313C */
EventStep g_forbiddenIslandEvent2ATimeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, ForbiddenIslandEvent2A_WalkInAndStartVoice),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, ForbiddenIslandEvent2A_FlickerBarrierWithFlashes),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, ForbiddenIslandEvent2A_PlayPlayerAnimations),
    EVENT_STEP(0, 3, 305, DoNothing),
    EVENT_END,
};

/* clang-format off */
/* 0x800F2FE0 */
EntitySpawn g_forbiddenIslandEvent2AStageEntities[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00            , 0x3B, 0, 0, 0, { 0, 0, 0, 0 }  , 3127, -1110,  9413, 640 }, /* Wolfon */
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x28, 0, 0, 0, { 128, 0, 0, 0 }, 3776,  -960,  1792,   0 }, /* flickering barrier */
    { ENTITY_ACTIVE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x28, 0, 0, 0, { 128, 0, 0, 0 }, 2816, -1152, 12464,   0 }, /* flickering barrier */
};
/* clang-format on */
