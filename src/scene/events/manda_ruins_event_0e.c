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
#include "main_disc.h"
#include "main_disc_file_requests.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "manda_ruins_later_scenes.h"
#include "area_transition.h"
#include "player_struct.h"
#include "event_scene_views.h"
#include "audio_functions.h"
#include "screen_fade_state.h"
#include "manda_ruins_0e_setup.h"
#include "scene_script.h"
#include "sound_names.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_resource_updates.h"

/* 0x801021FC */
/* Nothing in the overlay calls this function. */
void FinishMandaRuinsEvent0ELoad(EventScene *scene)
{
    MandaRuinsEvent0ESpawns *spawns;
    switch (scene->cuePhase) {
        case 0:
            spawns = &g_mandaRuinsEvent0ESpawns;
            RemoveEventEntity(&spawns->galgalfummi);
            RemoveEventEntity(&spawns->model);
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->cuePhase++;
            return;
        case 1:
            QueueDiscSeek(0x7a);
            scene->cuePhase++;
            return;
        case 2:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscFile(0x7a);
                scene->cuePhase++;
            }
            return;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                scene->actorTimeData.data.preload.fileLoaded = 1;
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                AdvanceEventSceneCue(1);
            }
            break;
    }
}

/* 0x80102040 */
void MandaRuinsEvent0E_SpawnGalgalfummi(EventScene *scene)
{
    if (scene->cueTime == 0) {
        ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
        SpawnEventEntity(&g_mandaRuinsEvent0ESpawns.galgalfummi);
    }
    if (scene->cueSubPhase == 0) {
        if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cueSubPhase++;
        }
    }
}

/* 0x801020C0 */
void MandaRuinsEvent0E_KnockPlayerBack(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 30) {
        SpawnEventEntity(&g_mandaRuinsEvent0ESpawns.model);
    }
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 60) {
                RequestPlayerAnimation(3, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 1:
            player->rotation.heading += 96;
            if (scene->cueTime == 81) {
                RequestPlayerAnimation(0x15, 0, PLAYER_ANIMATION_RESTART);
                player->velocity.z = 512;
                player->acceleration.y = 576;
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            player->velocity.y += (int16_t)player->acceleration.y >> 4;
            MoveEntityLocal((EntityBody *)player, 0, player->velocity.y, -player->velocity.z);
            if (scene->cueTime == 100) {
                player->velocity.z = 0;
                scene->cuePhase++;
                return;
            }
            break;
    }
}

/* 0x80101EA4 */
void MandaRuinsEvent0E_LoadSceneDataAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            scene->phase = 1;
        case 1:
            if (scene->actorTimeData.data.preload.fileLoaded != 0) {
                scene->phase = 3;
                return;
            }
            scene->phase = 2;
            scene->cuePhase = 0;
            return;
        case 2:
            if (scene->cuePhase == 0) {
                QueueDiscFile(0x7a);
                scene->cuePhase++;
                return;
            }
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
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
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player->flags |= ENTITY_VISIBLE;
                player->airborne = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0x3800000;
                player->position.components.y.value = 0x400000;
                player->position.components.z.value = 0x1800000;
                player->rotation.heading = 512;
                SpawnStageEntities(g_mandaRuinsEvent0EStageEntities, 1);
                FinishEventScene();
                PlaySoundAlways(MUSIC_MANDA_RUINS);
            }
    }
}

/* 0x80101D30 */
void MandaRuinsEvent0E_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 1638, 0);
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            if (TryStartPlayerEvent() == 0) {
                EVENT_START_STEP(scene, 1);
                scene->actorTimeData.data.preload.fileLoaded = 0;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0x4200000;
                player->position.components.y.value = 0xfe200000;
                player->position.components.z.value = 0x2200000;
                player->rotation.heading = 2560;
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                BeginEventSceneTimeline(g_mandaRuinsEvent0ECameraScript, g_mandaRuinsEvent0ETimeline);
            }
    }
}

/* 0x80107110 */
SceneWord g_mandaRuinsEvent0ECameraScript[19] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_ON_PLAYER(1056, -480, 544),
    SCENE_FOCUS_AT(856, -616, 596),
    SCENE_CAMERA_ANGLE(732, -64, 512),

    SCENE_AT_CUE(1, 0),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 732, -372, 512),
    SCENE_END,
};

/* JP 0x8010715C; US 0x80107208 */
EventStep g_mandaRuinsEvent0ETimeline[3] = {
    EVENT_STEP(0, 0, 40, MandaRuinsEvent0E_SpawnGalgalfummi),
    EVENT_STEP(0, 1, 120, MandaRuinsEvent0E_KnockPlayerBack),
    EVENT_END,
};
