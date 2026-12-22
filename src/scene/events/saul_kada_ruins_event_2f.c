#include "angles.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "main_calls.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "model_part_transform_views.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800F4820 */
void SaulKadaRuinsEvent2F_SignalWojigaironToStomp(EventScene *scene)
{
    EntityHeader *actor;
    actor = scene->entitiesData.headers[0];
    if (scene->cueTime == 10) {
        actor->spawn.settings.spawnSetting = 1;
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 204, 0);
        return;
    }
    if (scene->cueTime == 80) {
        AdvanceEventSceneCue(1);
        actor->phase = 2;
    }
}

/* 0x800F48C8 */
void SaulKadaRuinsEvent2F_SpawnDoorKey(EventScene *scene)
{
    void *actor;
    Model *model;
    ShortVector localPoint;
    ShortVector partPosition;
    actor = scene->entitiesData.entities[0];
    if (scene->cueTime == 3) {
        model = CreateStageModel();
        if (model != 0) {
            model->flags = ENTITY_ACTIVE;
            model->spawnFlags |= 2;
            model->type = 0x40;
            model->subtype = 0;
            model->variant = 1;
            model->statsRow = 0;
            model->rotation.roll = 0;
            model->rotation.pitch = 0;
            model->rotation.heading = ANGLE_45;
            localPoint.y = 0;
            localPoint.x = 0;
            localPoint.z = -128;
            TransformPointByModelPart(actor, 3, &localPoint, &partPosition);
            model->position.components.x.value = partPosition.x << 16;
            model->position.components.y.value = partPosition.y << 16;
            model->position.components.z.value = partPosition.z << 16;
            model->phase = 0;
        }
    }
}

/* 0x800F450C */
void SaulKadaRuinsEvent2F_RunSkippableTimeline(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            (*cueFunction)(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
            scene->phase = 5;
            StopSoundEffects();
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            AdvanceEventSceneTimeline();
            return;
        }
    } else {
        EVENT_START_STEP(scene, 2);
        StopSoundEffects();
    }
    AdvanceEventSceneTimeline();
}

/* 0x800F43C4 */
void SaulKadaRuinsEvent2F_SpawnWojigaironAndStart(EventScene *scene)
{
    int result;
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            ResetAllMessageBoxes(1);
            scene->phase++;
            return;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_saulKadaRuinsEvent2FCameraScript, g_saulKadaRuinsEvent2FTimeline);
            SpawnEventEntity(g_saulKadaRuinsEvent2FWojigairon);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xee000000;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0;
            player->rotation.heading = 3072;
            AdvanceEventSceneTimeline();
            scene->phase++;
            return;
        case 2:
            result = IsCurrentStreamStopped();
            if (result != 0 && (g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x15);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0x15);
                scene->phase = 4;
                return;
            }
            break;
        case 4:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800F45C4 */
void SaulKadaRuinsEvent2F_LoadEntitiesAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    Model *model;
    int result;
    switch (scene->phase) {
        case 0:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            return;
        case 1:
            result = IsCurrentStreamStopped();
            if (result != 0 && g_screenFadeDirection == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK_SLOWER, 0);
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            QueueDiscFile(0xe7);
            scene->phase++;
            return;
        case 4:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                PlaySoundAlways(MUSIC_SAUL_KADA_RUINS);
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                SpawnStageEntities(g_saulKadaRuinsEvent2FEntities, 3);
                SpawnStageEntities(g_saulKadaRuinsEvent2FMessageTrigger, 1);
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = ENTITY_ACTIVE;
                    model->spawnFlags |= 2;
                    model->type = 0x40;
                    model->subtype = 0;
                    model->variant = 1;
                    model->statsRow = 0;
                    model->rotation.roll = 0;
                    model->rotation.pitch = 0;
                    model->rotation.heading = 0;
                    model->position.components.x.value = -0x3eb0000;
                    model->position.components.y.value = -0x400000;
                    model->position.components.z.value = -0x56b0000;
                    model->phase = 2;
                }
                RestoreSceneControlLock();
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0xfc000000;
                player->position.components.y.value = 0;
                player->position.components.z.value = 0xf8000000;
                player->rotation.heading = 2048;
                player->rotation.pitch = 0;
                player->rotation.roll = 0;
                FICameraCut(); /* frame interpolation */
                g_playerLookPitch = 0;
                FinishEventScene();
                return;
            }
            break;
        case 5:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            return;
        case 6:
            result = IsCurrentStreamStopped();
            if (result != 0 && g_screenFadeDirection == 0) {
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
                scene->phase = 2;
            }
    }
}

/* 0x800F4888 */
void SaulKadaRuinsEvent2F_SignalWojigaironToStompAgain(EventScene *scene)
{
    EntityHeader *actor;
    actor = scene->entitiesData.headers[0];
    if (scene->cueTime == 60) {
        AdvanceEventSceneCue(1);
        actor->phase = 3;
    }
}

/* 0x800F6DF0 */
SceneWord g_saulKadaRuinsEvent2FCameraScript[72] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_CAMERA_ANGLE(1024, 80, 704),
    SCENE_FOCUS_AT(-1470, -160, -750),

    SCENE_AT_CUE(1, 0),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 40, 1024, -336, 704),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 40, -1470, -816, -750),

    SCENE_AT_CUE(2, 0),
    SCENE_CAMERA_ANGLE(432, 0, 704),
    SCENE_FOCUS_AT(193, -2096, -1224),

    SCENE_AT_CUE(3, 0),
    SCENE_CAMERA_ANGLE(1024, -336, 704),
    SCENE_FOCUS_AT(-1470, -400, -750),

    SCENE_AT_CUE(4, 0),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 20, 1024, 64, 704),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 20, -2094, -400, -750),

    SCENE_AT_CUE(5, 0),
    SCENE_CAMERA_ANGLE(240, 352, 704),
    SCENE_FOCUS_AT(-1063, -400, -1622),

    SCENE_AT_CUE(6, 0),
    SCENE_CAMERA_ANGLE(0, 112, 704),
    SCENE_FOCUS_AT(-1041, -160, -2096),
    SCENE_END,
};

/* JP 0x800F6F10; US 0x800F6F18 */
EventStep g_saulKadaRuinsEvent2FTimeline[8] = {
    EVENT_STEP(0, 0, 100, 0),
    EVENT_STEP(0, 1, 100, 0),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent2F_SignalWojigaironToStomp),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent2F_SignalWojigaironToStompAgain),
    EVENT_STEP(0, 4, 70, 0),
    EVENT_STEP(0, 5, 60, SaulKadaRuinsEvent2F_SpawnDoorKey),
    EVENT_STEP(0, 6, 50, SaulKadaRuinsEvent2F_PlacePlayer),
    EVENT_END,
};

/* clang-format off */
/* 0x800F6DA0 */
EntitySpawn g_saulKadaRuinsEvent2FEntities[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_UNIT , 0x00, 0x02, 0, 0, 0, { 17, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_UNIT , 0x00, 0x02, 0, 0, 0, { 18, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 } , 0, 0, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F6DDC */
EntitySpawn g_saulKadaRuinsEvent2FMessageTrigger[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_SMALL, 0x02, 0x1B, 0, 7, 0, { MESSAGE_SAUL_KADA_RUINS_D_KEY_ON_SCANNER, 0, 13, 0 }, 1005, -1, -1, 0x585 },
};
/* clang-format on */

/* 0x800F499C */
void SaulKadaRuinsEvent2F_PlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 1) {
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0xfc000000;
        player->position.components.y.value = 0;
        player->position.components.z.value = 0xf8000000;
        player->rotation.heading = 2048;
    }
}
