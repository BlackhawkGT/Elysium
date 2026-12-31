#include "angles.h"
#include "area_transition.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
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
#include "main_state_words.h"
#include "main_video_task.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "saul_kada_ruins_event_2d_steps.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "screen_fade_state.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F3F48 */
void SaulKadaRuinsEvent2D_RunSkippableTimeline(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            (*cueFunction)(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            scene->step = 2;
        }
    } else {
        scene->step = 2;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800F3FD4 */
void SaulKadaRuinsEvent2D_RespawnEntitiesAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            result = IsCurrentStreamStopped();
            if (result != 0 && g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->flags & EVENT_SKIPPED) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            }
            StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
            ControlEntityPools(0x7fe, POOLS_REMOVE);
            SpawnStageEntities(g_saulKadaRuinsEvent2DEntities, 6);
            SpawnStageEntities(g_saulKadaRuinsEvent2DMessageTriggers, 2);
            if (scene->cuePhase == 0) {
                PlaySoundAlways(MUSIC_WOJIGAIRON_BATTLE);
            }
            player->holdAnimation = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xf4000000;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0x2000000;
            player->rotation.heading = 3072;
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            FinishEventScene();
            break;
    }
}

/* 0x800F4178 */
void SaulKadaRuinsEvent2D_MovePlayerAndStartMusic(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 0) {
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0xfb000000;
        PlaySoundAlways(MUSIC_WOJIGAIRON_BATTLE);
        scene->cuePhase = 1;
    }
}

/* 0x800F4138 */
void SaulKadaRuinsEvent2D_WalkPlayerForward(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 1:
            g_sceneHeldButtons = player->forwardButton;
            break;
        case 66:
            g_sceneHeldButtons = 0;
            break;
    }
}

/* 0x800F3DF4 */
void SaulKadaRuinsEvent2D_StartAndPlayVoice(EventScene *scene)
{
    PlayerValues *player = PLAYER_DATA(&g_player);
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            ResetAllMessageBoxes(1);
            scene->phase++;
            return;
        case 1:
            ControlEntityPools(0x7fe, POOLS_REMOVE);
            SpawnEventEntity(g_saulKadaRuinsEvent2DScreenWave);
            player->scene.rotationOffset[0] = 0;
            player->scene.rotationOffset[1] = 0;
            player->scene.eyesHeld = 0;
            player->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->player.position.components.x.value = 0xef800000;
            player->player.position.components.y.value = 0;
            player->player.position.components.z.value = 0x2000000;
            player->player.rotation.heading = 3072;
            BeginEventSceneTimeline(g_saulKadaRuinsEvent2DCameraScript, g_saulKadaRuinsEvent2DTimeline);
            AdvanceEventSceneTimeline();
            scene->phase++;
            return;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x14);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0x14);
                scene->phase = 4;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800F41F0 */
void SaulKadaRuinsEvent2D_HopAsideFromWojigairon(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->cueTime) {
        case 10:
            g_eventController.held = (uint16_t)(player->jumpButton | player->turnLeftButton | player->stepLeftButton);
            player->rotation.heading = 2304;
            g_eventController.pressed = g_eventController.held;
            break;
        case 12:
            g_eventController.held = 0;
            g_eventController.pressed = 0;
            break;
        case 77:
            scene->entitiesData.actors[0]->phase = 2;
            break;
        case 155:
            scene->entitiesData.actors[0]->phase = 4;
    }
    if (scene->cueTime > 29 && scene->cueTime < 34) {
        player->rotation.heading = (player->rotation.heading + 256) & ANGLE_MASK;
    }
    if (scene->cueTime > 38 && scene->cueSubPhase == 0) {
        result = TryEnterPlayerEventState();
        if (result == 0) {
            scene->cueSubPhase = 1;
        }
    } else if (scene->cueSubPhase != 0) {
        if (scene->cueSubPhase == 1) {
            RequestPlayerAnimation(4, 0, PLAYER_ANIMATION_RESTART);
            scene->cueSubPhase = 2;
        } else if ((signed char)player->animationPose == 1) {
            player->holdAnimation = 1;
        }
    }
    if ((signed char)scene->entitiesData.actors[0]->spawn.settings.spawnSetting != 0) {
        AdvanceEventSceneCue(1);
    }
}

/* JP 0x800F6D40; US 0x800F6D48 */
EventStep g_saulKadaRuinsEvent2DTimeline[8] = {
    EVENT_STEP(0, 0, 96, SaulKadaRuinsEvent2D_WalkPlayerForward),
    EVENT_STEP(0, 1, 275, SaulKadaRuinsEvent2D_MovePlayerAndStartMusic),
    EVENT_STEP(0, 2, 60, 0),
    EVENT_STEP(0, 3, 90, OpenDoorAtCue),
    EVENT_STEP(0, 4, 10, 0),
    EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent2D_HopAsideFromWojigairon),
    EVENT_STEP(0, 6, 180, 0),
    EVENT_END,
};

/* clang-format off */
/* 0x800F6B70 */
EntitySpawn g_saulKadaRuinsEvent2DEntities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02            , 0x45, 0, 0, 0, { 0, 0, 0, 0 }      , 512, 0, 512, 1024 }, /* Wojigairon */
    { ENTITY_ACTIVE                 , 1, SPAWN_SMALL, 0x00            , 0x16, 0, 2, 0, { 2, 0, 0, 0 }      ,   0, 0,   0,    0 },
    { ENTITY_ACTIVE                 , 2, SPAWN_UNIT , SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 },   0, 0,   0,    0 },
    { ENTITY_ACTIVE                 , 3, SPAWN_SMALL, 0x00            , 0x1A, 0, 0, 0, { 0, 0, 0, 0 }      ,   0, 0,   0,    0 }, /* texture animator (ruins) */
    { ENTITY_ACTIVE                 , 4, SPAWN_UNIT , 0x00            , 0x02, 0, 0, 0, { 13, 0, 0, 0 }     ,   0, 0,   0,    0 },
    { ENTITY_ACTIVE                 , 5, SPAWN_SMALL, 0x00            , 0x15, 0, 0, 0, { 0, 0, 0, 0 }      ,   0, 0,   0,    0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F6BE8 */
EntitySpawn g_saulKadaRuinsEvent2DMessageTriggers[2] = {
    { ENTITY_ACTIVE, 6, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { 20, 0, 13, 0 },    0,  0,  0, 0x583 },
    { ENTITY_ACTIVE, 7, SPAWN_SMALL, 0x02, 0x1B, 0, 7, 0, { 22, 0, 13, 0 }, 1457, -1, -1, 0x584 },
};
/* clang-format on */
