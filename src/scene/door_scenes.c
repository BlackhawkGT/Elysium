#include "angles.h"
#include "area_transition.h"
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
#include "map_piece.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "camera.h"
#include "door_scenes.h"
#include "message_functions.h"
#include "player_placement.h"
#include "player_struct.h"
#include "struct_copies.h"
#include "entity_allocators.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "scene_event_control.h"

/* 0x800EEDF0 */
void PlayEventScene4(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    PlayerValues *player;
    uint32_t(*rotationOffset)[2];
    switch (scene->step) {
        case 0:
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            ResetAllMessageBoxes(1);
            BeginEventSceneTimeline(0, g_eventScene4Timeline);
            scene->flags |= EVENT_NO_CAMERA_SCRIPT | EVENT_SKIP_LOCKED;
            ResetSceneViewState();
            g_playerRotOffsetXY = 0;
            rotationOffset = (uint32_t(*)[2]) & g_playerRotOffsetXY;
            (*rotationOffset)[1] = 0;
            player = PLAYER_DATA(&g_player);
            player->scene.eyesHeld = 0;
            player->scene.mouthHeld = 0;
            scene->step++;
            break;
        case 1:
            if (transition->state == 2) {
                scene->step++;
                transition->state++;
            }
            break;
        case 2:
            if (transition->state == 0) {
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                RestoreSceneControlLock();
                FinishEventScene();
                return;
            }
            break;
    }
    AdvanceEventSceneTimeline();
}

extern signed char g_quadrantDirections[5];

/* 0x800FE4A8 */
void StartDoorScene0(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    SceneCamera *sceneCamera = &g_sceneCamera;
    Model *door;
    EntityPosition position;
    short quadrant;
    int view;
    int offsetX;
    int offsetZ;
    ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
    ResetAllMessageBoxes(1);
    door = CreateCommonModel();
    if (door != 0) {
        door->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        door->type = 1;
        door->variant = transition->doorParam;
        door->spawn.owner = 0;
        door->position.components.x.value = transition->doorX << 16;
        door->position.components.y.value = transition->doorY << 16;
        door->position.components.z.value = transition->doorZ << 16;
        scene->entitiesData.models[0] = door;
        BeginEventSceneTimeline(g_doorScene0CameraScript, g_doorScene0Timeline);
        ResetSceneViewState();
        position.x.value = transition->doorX << 16;
        position.y.value = transition->doorY << 16;
        position.z.value = transition->doorZ << 16;
        scene->actorTimeData.data.door.doorPiece = GetMapCellAt(&position)->attribute & 0x7ff;
        SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 1);
        quadrant = transition->doorHeading >> 10;
        offsetX = g_quadrantDirections[quadrant] * -36 + g_quadrantDirections[quadrant + 1] * 124;
        offsetZ = g_quadrantDirections[quadrant + 1] * -36 - g_quadrantDirections[quadrant] * 124;
        position.x.parts.units += offsetX;
        position.z.parts.units += offsetZ;
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.coordinates = position;
        player->previousPosition = player->position.coordinates;
        if (TestEntityMapCollision(player) != 0) {
            MoveEntityWithMapCollision((struct EntityBody *)player);
        }
        position.y.parts.units = GetEntityFloorHeight(player);
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.coordinates = position;
        player->previousPosition = player->position.coordinates;
        player->rotation.roll = 0;
        player->rotation.pitch = 0;
        player->rotation.heading = transition->doorHeading;
        SAVE_PREVIOUS_FACING(player);
        FICameraCut(); /* frame interpolation */
        sceneCamera->follow = 0;
        sceneCamera->focus[0] = ((transition->doorX + position.x.parts.units) >> 1) << 16;
        sceneCamera->focus[1] = (position.y.parts.units - 160) << 16;
        sceneCamera->focus[2] = ((transition->doorZ + position.z.parts.units) >> 1) << 16;
        view = transition->doorStyle;
        sceneCamera->pitch = g_doorScene0CameraViews[view].x << 16;
        sceneCamera->heading = ((player->rotation.heading + g_doorScene0CameraViews[view].y) & ANGLE_MASK) << 16;
        sceneCamera->distance = g_doorScene0CameraViews[view].z << 16;
        scene->step = 1;
        scene->phase = 0;
    }
}

/* 0x800F6FA0 */
void BeginEventSceneAndStopPlayer(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    SceneCamera *sceneCamera = &g_sceneCamera;
    EntityPosition position;
    short quadrant;
    short view;
    int cosine;
    int sine;
    int focusX;
    int focusZ;
    ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
    ResetAllMessageBoxes(1);
    BeginEventSceneTimeline(g_stopPlayerSceneCameraScript, g_stopPlayerSceneTimeline);
    ResetSceneViewState();
    player->airborne = 0;
    player->onEntity = 0;
    player->previousTurnQuarter = 0;
    player->turnQuarter = 0;
    *(uint32_t *)&player->velocity.x = 0;
    *(uint32_t *)&player->velocity.z = 0;
    *(uint32_t *)&player->rotationOffset.pitch = 0;
    *(uint32_t *)&player->rotationOffset.roll = 0;
    player->interactTarget = 0;
    player->carryFlags = 0;
    TryEnterPlayerEventState();
    player->rotation.roll = 0;
    player->rotation.pitch = 0;
    player->rotation.heading = transition->doorHeading;
    SAVE_PREVIOUS_FACING(player);
    position.x.value = transition->doorX << 16;
    position.y.value = transition->doorY << 16;
    position.z.value = transition->doorZ << 16;
    quadrant = transition->doorHeading >> 10;
    sine = g_eventSceneStartDirections[quadrant];
    cosine = g_eventSceneStartDirections[quadrant + 1];
    position.x.parts.units += cosine * 16;
    position.z.parts.units -= sine * 16;
    FIObjectPlaced(&g_player); /* frame interpolation */
    player->position.coordinates = position;
    player->previousPosition = player->position.coordinates;
    if (TestEntityMapCollision((EntityBody *)player) != 0) {
        MoveEntityWithMapCollision((struct EntityBody *)player);
    }
    position.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
    FIObjectPlaced(&g_player); /* frame interpolation */
    player->position.coordinates = position;
    player->previousPosition = player->position.coordinates;
    RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
    FICameraCut(); /* frame interpolation */
    sceneCamera->follow = 0;
    sceneCamera->focus[0] = ((transition->doorX + position.x.parts.units) >> 1) << 16;
    sceneCamera->focus[1] = (position.y.parts.units - 160) << 16;
    sceneCamera->focus[2] = ((transition->doorZ + position.z.parts.units) >> 1) << 16;
    focusX = (position.x.parts.units + (short)(g_eventSceneStartDirections[quadrant + 1] * -512)) << 16;
    focusZ = (position.z.parts.units + (short)(g_eventSceneStartDirections[quadrant] * 512)) << 16;
    sceneCamera->focus[0] = focusX;
    /* The same height again. */
    sceneCamera->focus[1] = (position.y.parts.units - 160) << 16;
    sceneCamera->focus[2] = focusZ;
    view = transition->doorStyle;
    sceneCamera->pitch = g_stopPlayerSceneCameraViews[view].x << 16;
    sceneCamera->heading = ((player->rotation.heading + g_stopPlayerSceneCameraViews[view].y) & ANGLE_MASK) << 16;
    sceneCamera->distance = g_stopPlayerSceneCameraViews[view].z << 16;
    scene->step = 1;
    scene->phase = 0;
}
