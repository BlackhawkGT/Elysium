#include "angles.h"
#include "area_transition.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_10.h"
#include "event_scene_8.h"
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
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "shared_event_scenes.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "message_functions.h"


/* 0x800EFE94 */
void StartEventScene8(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    SceneCamera *camera = &g_sceneCamera;
    PlayerValues *player = (PlayerValues *)&g_player;
    ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
    ResetAllMessageBoxes(1);
    BeginEventSceneTimeline(g_eventScene8CameraScript, g_eventScene8Timeline);
    scene->flags |= EVENT_SKIP_LOCKED;
    FICameraCut(); /* frame interpolation */
    camera->heading = 0x1400000;
    camera->pitch = 0xf00000;
    camera->focus[0] = (uint32_t)transition->doorX << 16;
    camera->focus[1] = (uint32_t)(transition->doorY - 640) << 16;
    camera->focus[2] = (uint32_t)transition->doorZ << 16;
    camera->distance = 0x4000000;
    ResetSceneViewState();
    player->player.rotation.pitch += player->player.rotationOffset.pitch;
    player->player.rotation.heading += player->player.rotationOffset.heading;
    player->player.rotation.roll += player->player.rotationOffset.roll;
    player->scene.rotationOffset[0] = 0;
    player->scene.rotationOffset[1] = 0;
    player->scene.eyesHeld = 0;
    player->scene.mouthHeld = 0;
    if ((signed char)player->player.airborne == 2) {
        player->player.airborne = 1;
    }
    EVENT_START_STEP(scene, 1);
}

/* 0x800EFFC0 */
void AdvanceEventScene8(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime >= 10) {
        EVENT_START_STEP(scene, 2);
    }
    if ((signed char)player->airborne == 2) {
        player->airborne = 1;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800EEB48 */
void RunEventSceneTimeline(EventScene *scene)
{
    scene->actorTimeData.actor.actorPart = scene->part;
    scene->actorTimeData.actor.actorCue = scene->cue;
    scene->actorTimeData.actor.actorTime = scene->cueTime;
    /* 0xFF ends the timeline. */
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
    } else {
        scene->step = 2;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800ED47C */
void FinishEventAfterAreaChange(EventScene *scene)
{
    signed char *transitionState = &g_areaTransition.state;
    switch (scene->phase) {
        case 0:
            if (*transitionState == 2) {
                scene->phase++;
                (*transitionState)++;
            }
            break;
        case 1:
            if (*transitionState == 0) {
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                RestoreSceneControlLock();
                FinishEventScene();
                return;
            }
            break;
    }
}

/* 0x800EFE78 */
void FinishEventAndReleasePlayer(EventScene *scene)
{
    signed char *transitionState = &g_areaTransition.state;
    if (scene->phase == 0) {
        if (*transitionState == 2) {
            (*transitionState)++;
            scene->phase++;
        }
    } else if (*transitionState == 0) {
        ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
        ReleasePlayerFromEvent();
        RestoreSceneControlLock();
        FinishEventScene();
        return;
    }
}

/* 0x800FC2F4 */
void StartPlayerStandAnimation(EventScene *scene)
{
    if (scene->cuePhase == 0) {
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
        scene->cuePhase++;
    }
}

/* 0x800EFEFC */
void MovePlayerForwardOnFloor(void *scene)
{
    MoveEntityLocalWithoutExtraTurn((struct Player *)&g_playerEntity, 0, 0, -512);
    if (TestEntityMapCollision(&g_playerEntity) != 0) {
        MoveEntityWithMapCollision(&g_playerEntity);
    }
    g_playerEntity.position.components.y.parts.units = GetEntityFloorHeight(&g_playerEntity);
}

/* 0x800FB268 */
void RunEventScene10(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    SceneCamera *camera = &g_sceneCamera;
    PlayerValues *player = (PlayerValues *)&g_player;
    switch (EVENT_SCENE_DATA(scene)->object.step) {
        case 0:
            ResetSceneViewState();
            EVENT_SCENE_DATA(scene)->object.step++;
        case 1:
            if (TryEnterPlayerEventState() != 0) {
                return;
            }
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            ResetAllMessageBoxes(1);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->player.position.components.x.value = (uint32_t)transition->doorX << 16;
            player->player.position.components.y.value = (uint32_t)transition->doorY << 16;
            player->player.position.components.z.value = (uint32_t)transition->doorZ << 16;
            MoveEntityLocal((struct EntityBody *)player, 0, 0, (transition->doorStyle & 0xF) ? 0 : 1280);
            player->scene.rotationOffset[0] = 0;
            player->scene.rotationOffset[1] = 0;
            player->scene.eyesHeld = 0;
            player->scene.mouthHeld = 0;
            RequestPlayerAnimation(0x54, 0, PLAYER_ANIMATION_RESTART);
            BeginEventSceneTimeline(g_eventScene10CameraScript, g_eventScene10Timeline);
            FICameraCut(); /* frame interpolation */
            camera->focus[0] = (uint32_t)transition->doorX << 16;
            camera->pitch = 0xf00000;
            camera->focus[1] = (uint32_t)(transition->doorY - 64) << 16;
            camera->focus[2] = (uint32_t)transition->doorZ << 16;
            camera->heading = (uint32_t)((player->player.rotation.heading - 592) & ANGLE_MASK) << 16;
            camera->distance = 0x1800000;
            EVENT_SCENE_DATA(scene)->object.counter = 16;
            EVENT_SCENE_DATA(scene)->object.step++;
            break;
        case 2:
            if (--EVENT_SCENE_DATA(scene)->object.counter == 0) {
                EVENT_SCENE_DATA(scene)->object.step++;
            }
            break;
        case 3:
            if (transition->state == 2) {
                EVENT_SCENE_DATA(scene)->object.step++;
                transition->state++;
            }
            break;
        case 4:
            if (transition->state == 0) {
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                FinishEventScene();
                return;
            }
    }
    AdvanceEventSceneTimeline();
}
