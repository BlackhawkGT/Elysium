#include "angles.h"
#include "area_door.h"
#include "area_transition.h"
#include "camera.h"
#include "door_scene_cues.h"
#include "door_scene_walk.h"
#include "door_scenes.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_11.h"
#include "event_scene_9.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_dialogue_files.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "math_macros.h"
#include "message_functions.h"
#include "models_misc.h"
#include "player.h"
#include "player_placement.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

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

/* 0x800EEBB4 */
void FinishDoorScene0(EventScene *scene)
{
    signed char *transitionState = &g_areaTransition.state;
    if (scene->phase == 0) {
        g_sceneHeldButtons = 0;
        if (*transitionState == 2) {
            (*transitionState)++;
            scene->phase++;
            return;
        }
    } else if (g_areaTransition.state == 0) {
        scene->entitiesData.headers[0]->state = 2;
        ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
        SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 0);
        RestoreSceneControlLock();
        FinishEventScene();
    }
}

/* 0x800EF7A8 */
void FinishDoorScene1(EventScene *scene)
{
    signed char *transitionState = &g_areaTransition.state;
    if (scene->phase == 0) {
        g_sceneHeldButtons = 0;
        if (*transitionState == 2) {
            (*transitionState)++;
            scene->phase++;
            return;
        }
    } else if (g_areaTransition.state == 0) {
        scene->entitiesData.headers[0]->state = 2;
        scene->entitiesData.headers[1]->state = 2;
        ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
        SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 0);
        RestoreSceneControlLock();
        FinishEventScene();
    }
}

/* 0x800FAC98 */
void FinishDoorScene2(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            g_sceneHeldButtons = 0;
            scene->entitiesData.headers[0]->step = 0;
            scene->entitiesData.headers[0]->phase = 0;
            scene->entitiesData.headers[1]->step = 0;
            scene->entitiesData.headers[1]->phase = 0;
            PlaySoundAt(SOUND_DOOR_SHUT, 0);
            scene->phase++;
        case 1:
            if (transition->state == 2) {
                transition->state++;
                scene->phase++;
            }
        case 2:
            if (transition->state == 0) {
                scene->entitiesData.headers[0]->state = 2;
                scene->entitiesData.headers[1]->state = 2;
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 0);
                RestoreSceneControlLock();
                FinishEventScene();
            }
    }
}

/* 0x800FB708 */
void FinishDoorScene6(EventScene *scene)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    AreaTransition *transition = &g_areaTransition;
    if (IsGameFlagSet(FLAG_ARRIVING_THROUGH_DOOR) == 0) {
        switch (scene->phase) {
            case 0:
                g_sceneHeldButtons = 0;
                scene->entitiesData.headers[0]->step = 0;
                scene->entitiesData.headers[0]->phase = 0;
                scene->entitiesData.headers[1]->step = 0;
                scene->entitiesData.headers[1]->phase = 0;
                PlaySoundAt(SOUND_DOOR_SHUT, 0);
                scene->phase++;
            case 1:
                if (transition->state == 2) {
                    transition->state++;
                    scene->phase++;
                    return;
                }
                break;
            case 2:
                if (transition->state == 0) {
                    scene->entitiesData.headers[0]->state = 2;
                    scene->entitiesData.headers[1]->state = 2;
                    SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 0);
                    SetMapPieceFlag(scene->actorTimeData.data.door.doorPiece, 0);
                    SetMapPieceFlag(scene->actorTimeData.data.door.nextPiece, 0);
                    SetGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
                    RestoreSceneControlLock();
                    FinishEventScene();
                }
                break;
        }
    } else {
        PlaySoundAt(SOUND_DOOR_SHUT, 0);
        g_sceneHeldButtons = 0;
        scene->entitiesData.headers[0]->state = 2;
        scene->entitiesData.headers[1]->state = 2;
        ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
        ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
        SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 0);
        SetMapPieceFlag(scene->actorTimeData.data.door.doorPiece, 0);
        SetMapPieceFlag(scene->actorTimeData.data.door.nextPiece, 0);
        RestoreSceneControlLock();
        FinishEventScene();
    }
}

/* 0x800FBBD0 */
void SetupPlayerRelativeCamera(PaddedShortVector shift, short view)
{
    /* Passed as one 8-byte value. y and the padding are unused. */
    SceneCamera *sceneCamera = &g_sceneCamera;
    Player *player = &g_player;
    FICameraCut(); /* frame interpolation */
    sceneCamera->follow = 0;
    sceneCamera->focus[0] = ((shift.x + player->position.components.x.parts.units) >> 1) << 16;
    sceneCamera->focus[1] = (player->position.components.y.parts.units - 160) << 16;
    sceneCamera->focus[2] = ((shift.z + player->position.components.z.parts.units) >> 1) << 16;
    sceneCamera->pitch = g_relativeCameraViews[view].x << 16;
    sceneCamera->heading = ((player->rotation.heading + g_relativeCameraViews[view].y) & ANGLE_MASK) << 16;
    sceneCamera->distance = g_relativeCameraViews[view].z << 16;
}

/* 0x800EF91C */
void WalkPlayerThroughDoor(EventScene *scene)
{
    Player *player = &g_player;
    int frame;
    frame = scene->cueTime;
    if (frame == 0) {
        g_sceneHeldButtons = (uint16_t)player->forwardButton | (uint16_t)player->skateButton;
        RequestPlayerAnimation(2, 8, PLAYER_ANIMATION_RESTART);
        player->rotation.heading += 227;
        SAVE_PREVIOUS_FACING(player);
    } else {
        if (frame == 1) {
            ReleasePlayerFromEvent();
            MoveEntityLocalWithoutExtraTurn(player, 0, 0, -14);
            return;
        }
        if (frame >= 15) {
            MoveEntityLocalWithoutExtraTurn(player, 0, 0, -48);
        }
    }
    MoveEntityLocalWithoutExtraTurn(player, 0, 0, -14);
}

/* 0x800ED0C4 */
void StartEventScene14(EventScene *scene)
{
    Model *model;
    AreaDoor *door;
    PlayerValues *player;
    uint32_t(*rotationOffset)[2];
    unsigned i;
    int angle;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            scene->actorTimeData.data.scene14.lift = 0;
            for (i = 0, model = g_models; i < 64; model++, i++) {
                if ((model->flags & ENTITY_ACTIVE) && model->type == 0x19 &&
                    ABSDIFF(g_player.position.components.x.parts.units, model->position.components.x.parts.units) <
                        512 &&
                    ABSDIFF(g_player.position.components.z.parts.units, model->position.components.z.parts.units) <
                        512) {
                    door = g_areaDoors;
                    scene->actorTimeData.data.scene14.door = 0;
                    for (; door->id != -1; door++, scene->actorTimeData.data.scene14.door++) {
                        if (model->position.components.x.parts.units == door->trigger.x &&
                            model->position.components.y.parts.units == door->trigger.y &&
                            model->position.components.z.parts.units == door->trigger.z) {
                            scene->actorTimeData.data.scene14.lift = model->index;
                            goto selectedDoor;
                        }
                    }
                }
            }
            if (!scene->actorTimeData.data.scene14.lift) {
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                RestoreSceneControlLock();
                FinishEventScene();
                return;
            }
        selectedDoor:
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->phase++;
            break;
        case 1:
            if (!TryEnterPlayerEventState()) {
                ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
                ResetAllMessageBoxes(1);
                EVENT_START_STEP(scene, 1);
                model = GetEntityByHandle(scene->actorTimeData.data.scene14.lift);
                angle = model->rotation.heading;
                switch (angle) {
                    case 0:
                        i = 0;
                        break;
                    case ANGLE_90:
                        i = 1;
                        break;
                    case ANGLE_180:
                        i = 2;
                        break;
                    default:
                        i = 3;
                        break;
                }
                BeginEventSceneTimeline(g_eventScene14Timelines[i], g_eventScene14SharedTimeline);
                g_playerRotOffsetXY = 0;
                rotationOffset = (uint32_t(*)[2]) & g_playerRotOffsetXY;
                (*rotationOffset)[1] = 0;
                player = PLAYER_DATA(&g_player);
                player->scene.eyesHeld = 0;
                player->scene.mouthHeld = 0;
                door = &g_areaDoors[scene->actorTimeData.data.scene14.door];
                g_areaTransition.state = 1;
                g_areaTransition.placement = 0;
                g_areaTransition.doorId = door->id;
                g_areaTransition.doorParam = door->param;
                g_areaTransition.doorStyle = door->style;
                g_areaTransition.stage = door->stage;
                g_areaTransition.area = door->area;
                *(AreaDoorSpot *)&g_areaTransition.doorX = door->trigger;
                *(AreaDoorSpot *)&g_areaTransition.posX = door->destination;
                g_areaTransition.fadeIn = 16;
                g_areaTransition.fadeOut = 2;
                QueueStageDiscSeek(0);
            }
            break;
    }
}

/* 0x800FEA74 */
void BeginAreaTransitionScene(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    EntityPosition spot;
    short doorMotion;
    short cameraView;
    short quadrant;
    if (IsGameFlagSet(FLAG_ARRIVING_THROUGH_DOOR) == 0) {
        ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
    }
    ResetAllMessageBoxes(1);
    scene->entitiesData.models[0] = CreateCommonModel();
    if (scene->entitiesData.models[0] == 0) {
        return;
    }
    scene->entitiesData.models[1] = CreateCommonModel();
    if (scene->entitiesData.models[1] == 0) {
        RemoveModel(scene->entitiesData.models[0]);
        return;
    }
    scene->entitiesData.models[0]->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
    scene->entitiesData.models[0]->spawnFlags |= 1;
    scene->entitiesData.models[0]->type = 3;
    scene->entitiesData.models[0]->variant = (uint8_t)transition->doorParam * 2;
    scene->entitiesData.models[1]->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
    scene->entitiesData.models[1]->spawnFlags |= 1;
    scene->entitiesData.models[1]->type = 3;
    scene->entitiesData.models[1]->variant = (uint8_t)transition->doorParam * 2 + 1;
    doorMotion = transition->doorStyle >> 4;
    cameraView = transition->doorStyle & 0xf;
    if (IsGameFlagSet(FLAG_ARRIVING_THROUGH_DOOR) == 0) {
        if (g_gameplayState.location.bytes.stage != transition->stage) {
            scene->actorTimeData.data.door.leavesStage = 1;
        } else {
            scene->actorTimeData.data.door.leavesStage = 0;
        }
        scene->entitiesData.models[0]->spawn.values.spawnValue = g_areaTransitionDoorMotions[doorMotion].spawnValue;
        scene->entitiesData.models[0]->spawn.values.spawnValue2 = g_areaTransitionDoorMotions[doorMotion].spawnValue2;
        scene->entitiesData.models[1]->spawn.values.spawnValue = g_areaTransitionDoorMotions[doorMotion].spawnValue;
        scene->entitiesData.models[1]->spawn.values.spawnValue2 = g_areaTransitionDoorMotions[doorMotion].spawnValue2;
        scene->entitiesData.models[0]->position.components.x.value = transition->doorX << 16;
        scene->entitiesData.models[0]->position.components.y.value = transition->doorY << 16;
        scene->entitiesData.models[0]->position.components.z.value = transition->doorZ << 16;
        scene->entitiesData.models[1]->position.components.x.value = transition->doorX << 16;
        scene->entitiesData.models[1]->position.components.y.value = transition->doorY << 16;
        scene->entitiesData.models[1]->position.components.z.value = transition->doorZ << 16;
        BeginEventSceneTimeline(g_areaDoorSceneCameraScript, g_areaDoorSceneTimeline);
        ResetSceneViewState();
        spot.x.value = transition->doorX << 16;
        spot.y.value = transition->doorY << 16;
        spot.z.value = transition->doorZ << 16;
        scene->actorTimeData.data.door.doorPiece = GetMapCellAt(&spot)->attribute & 0x7ff;
        quadrant = transition->doorHeading >> 10;
        {
            int sideX = g_areaTransitionSceneDirections[quadrant + 1] << 8;
            int sideZ = g_areaTransitionSceneDirections[quadrant] << 8;
            spot.x.parts.units -= sideX;
            spot.z.parts.units += sideZ;
        }
        scene->actorTimeData.data.door.nextPiece = GetMapCellAt(&spot)->attribute & 0x7ff;
        SetMapPieceFlag(scene->actorTimeData.data.door.doorPiece, 1);
        SetMapPieceFlag(scene->actorTimeData.data.door.nextPiece, 1);
        SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 1);
        PlacePlayerNearPoint(*(PointAndHeading *)&transition->doorX, 0, 144);
        SetupPlayerRelativeCamera(*(PaddedShortVector *)&transition->doorX, cameraView);
    } else {
        scene->entitiesData.models[0]->spawn.values.spawnValue = -g_areaTransitionDoorMotions[doorMotion].spawnValue;
        scene->entitiesData.models[0]->spawn.values.spawnValue2 = -g_areaTransitionDoorMotions[doorMotion].spawnValue2;
        scene->entitiesData.models[1]->spawn.values.spawnValue = -g_areaTransitionDoorMotions[doorMotion].spawnValue;
        scene->entitiesData.models[1]->spawn.values.spawnValue2 = -g_areaTransitionDoorMotions[doorMotion].spawnValue2;
        scene->entitiesData.models[0]->position.components.x.value = transition->posX << 16;
        scene->entitiesData.models[0]->position.components.y.value = transition->posY << 16;
        scene->entitiesData.models[0]->position.components.z.value = transition->posZ << 16;
        scene->entitiesData.models[1]->position.components.x.value = transition->posX << 16;
        scene->entitiesData.models[1]->position.components.y.value = transition->posY << 16;
        scene->entitiesData.models[1]->position.components.z.value = transition->posZ << 16;
        BeginEventSceneTimeline(g_areaDoorSceneCameraScript, g_areaDoorSceneReverseTimeline);
        ResetSceneViewState();
        spot.x.value = transition->posX << 16;
        spot.y.value = transition->posY << 16;
        spot.z.value = transition->posZ << 16;
        scene->actorTimeData.data.door.doorPiece = GetMapCellAt(&spot)->attribute & 0x7ff;
        quadrant = transition->angle >> 10;
        {
            int sideX = g_areaTransitionSceneDirections[quadrant + 1] << 8;
            int sideZ = g_areaTransitionSceneDirections[quadrant] << 8;
            spot.x.parts.units += sideX;
            spot.z.parts.units -= sideZ;
        }
        scene->actorTimeData.data.door.nextPiece = GetMapCellAt(&spot)->attribute & 0x7ff;
        SetMapPieceFlag(scene->actorTimeData.data.door.doorPiece, 1);
        SetMapPieceFlag(scene->actorTimeData.data.door.nextPiece, 1);
        SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 1);
        PlacePlayerNearPoint(*(PointAndHeading *)&transition->posX, 0, 272);
        SetupPlayerRelativeCamera(*(PaddedShortVector *)&transition->posX, cameraView);
    }
    scene->step = 1;
    scene->phase = 0;
}

/* 0x800F5B6C */
void RunEventScene9(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    SceneCamera *sceneCamera = &g_sceneCamera;
    Player *player = &g_player;
    int side;
    int heightOffset;
    switch (scene->step) {
        case 0:
            ResetSceneViewState();
            scene->step++;
        case 1:
            if (TryEnterPlayerEventState() != 0) {
                return;
            }
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            ResetAllMessageBoxes(1);
            BeginEventSceneTimeline(g_eventScene9CameraScript, g_eventScene9Timeline);
            FICameraCut(); /* frame interpolation */
            switch (transition->doorStyle & 0xf) {
                case 0:
                    heightOffset = -6;
                    sceneCamera->pitch = 0xf500000;
                    sceneCamera->distance = 0x1800000;
                    sceneCamera->focus[0] = transition->doorX << 16;
                    sceneCamera->focus[1] = (transition->doorY - 128) << 16;
                    sceneCamera->focus[2] = transition->doorZ << 16;
                    sceneCamera->heading = ((transition->doorHeading - 1792) & ANGLE_MASK) << 16;
                    scene->actorTimeData.data.scene9.playerSpeedY = -55;
                    scene->counter = 80;
                    side = 0;
                    break;
                case 1:
                    heightOffset = -6;
                    sceneCamera->pitch = 0xb00000;
                    sceneCamera->distance = 0x1800000;
                    sceneCamera->focus[0] = transition->doorX << 16;
                    sceneCamera->focus[1] = (transition->doorY - 128) << 16;
                    sceneCamera->focus[2] = transition->doorZ << 16;
                    sceneCamera->heading = ((transition->doorHeading - 1280) & ANGLE_MASK) << 16;
                    scene->actorTimeData.data.scene9.playerSpeedY = 55;
                    scene->counter = 80;
                    side = 1;
                    break;
                case 2:
                    heightOffset = -6;
                    sceneCamera->pitch = 0xf800000;
                    sceneCamera->distance = 0x2000000;
                    sceneCamera->focus[0] = transition->doorX << 16;
                    sceneCamera->focus[1] = (transition->doorY - 128) << 16;
                    sceneCamera->focus[2] = transition->doorZ << 16;
                    sceneCamera->heading = ((transition->doorHeading - 2048) & ANGLE_MASK) << 16;
                    scene->actorTimeData.data.scene9.playerSpeedY = -55;
                    scene->counter = 80;
                    side = 0;
                    break;
                default:
                    heightOffset = -6;
                    sceneCamera->pitch = 0x800000;
                    sceneCamera->distance = 0x2000000;
                    sceneCamera->focus[0] = transition->doorX << 16;
                    sceneCamera->focus[1] = (transition->doorY - 128) << 16;
                    sceneCamera->focus[2] = transition->doorZ << 16;
                    sceneCamera->heading = ((transition->doorHeading - 2048) & ANGLE_MASK) << 16;
                    scene->actorTimeData.data.scene9.playerSpeedY = 55;
                    scene->counter = 80;
                    side = 1;
                    break;
            }
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = transition->doorX << 16;
            player->position.components.y.value = (transition->doorY + heightOffset) << 16;
            player->position.components.z.value = transition->doorZ << 16;
            player->rotation.heading = transition->doorHeading;
            *(int32_t *)&player->rotationOffset = 0;
            *(int32_t *)&player->rotationOffset.roll = 0;
            player->eyeFrame = 0;
            player->mouthFrame = 0;
            player->airborne = 2;
            RequestPlayerAnimation(side + 0x58, 0, PLAYER_ANIMATION_RESTART);
            scene->step++;
            break;
        case 2:
            if (--scene->counter == 0) {
                scene->step++;
            }
            break;
        case 3:
            if (transition->state == 2) {
                scene->step++;
                transition->state++;
            }
            break;
        case 4:
            if (transition->state == 0) {
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                ReleasePlayerFromEvent();
                player->airborne = 0;
                RestoreSceneControlLock();
                FinishEventScene();
                return;
            }
            break;
    }
    AdvanceEventSceneTimeline();
    if (player->position.components.y.parts.units >= -2048) {
        MoveEntityLocal((struct EntityBody *)player, 0, scene->actorTimeData.data.scene9.playerSpeedY, 0);
    }
}

/* 0x800EF364 */
void StartDoorScene1(EventScene *scene)
{
    EntityPosition spot;
    short i;
    int offsetX;
    int offsetZ;
    Model *model;
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    SceneCamera *sceneCamera = &g_sceneCamera;
    AreaTransitionDoorMotion *motion;
    ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
    ResetAllMessageBoxes(1);
    model = CreateCommonModel();
    if (model != 0) {
        scene->entitiesData.models[0] = model;
        model = CreateCommonModel();
        if (model == 0) {
            RemoveModel(scene->entitiesData.models[0]);
            return;
        }
        scene->entitiesData.models[1] = model;
        motion = &g_doorScene1DoorMotions[transition->doorStyle >> 4];
        scene->entitiesData.models[0]->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        /* The original ORs in zero here. */
        scene->entitiesData.models[0]->spawnFlags |= 0;
        scene->entitiesData.models[0]->type = 2;
        scene->entitiesData.models[0]->variant = transition->doorParam << 1;
        scene->entitiesData.models[0]->spawn.values.spawnValue = motion->spawnValue;
        scene->entitiesData.models[0]->spawn.values.spawnValue2 = motion->spawnValue2;
        scene->entitiesData.models[0]->position.components.x.value = transition->doorX << 16;
        scene->entitiesData.models[0]->position.components.y.value = transition->doorY << 16;
        scene->entitiesData.models[0]->position.components.z.value = transition->doorZ << 16;
        scene->entitiesData.models[1]->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        /* The original ORs in zero here. */
        scene->entitiesData.models[1]->spawnFlags |= 0;
        scene->entitiesData.models[1]->type = 2;
        scene->entitiesData.models[1]->variant = (transition->doorParam << 1) + 1;
        scene->entitiesData.models[1]->spawn.values.spawnValue = motion->spawnValue;
        scene->entitiesData.models[1]->spawn.values.spawnValue2 = motion->spawnValue2;
        scene->entitiesData.models[1]->position.components.x.value = transition->doorX << 16;
        scene->entitiesData.models[1]->position.components.y.value = transition->doorY << 16;
        scene->entitiesData.models[1]->position.components.z.value = transition->doorZ << 16;
        BeginEventSceneTimeline(g_doorScene1CameraScript, g_doorScene1Timeline);
        ResetSceneViewState();
        spot.x.value = transition->doorX << 16;
        spot.y.value = transition->doorY << 16;
        spot.z.value = transition->doorZ << 16;
        scene->actorTimeData.data.door.doorPiece = GetMapCellAt(&spot)->attribute & 0x7ff;
        SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 1);
        i = transition->doorHeading >> 10;
        offsetX = g_doorScene1Directions[i] * 40 + g_doorScene1Directions[i + 1] * 124;
        offsetZ = g_doorScene1Directions[i + 1] * 40 - g_doorScene1Directions[i] * 124;
        spot.x.parts.units += offsetX;
        spot.z.parts.units += offsetZ;
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.coordinates = spot;
        player->previousPosition = player->position.coordinates;
        if (TestEntityMapCollision((EntityBody *)player) != 0) {
            MoveEntityWithMapCollision((EntityBody *)player);
        }
        spot.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.coordinates = spot;
        player->previousPosition = player->position.coordinates;
        player->rotation.roll = 0;
        player->rotation.pitch = 0;
        FICameraCut(); /* frame interpolation */
        sceneCamera->follow = 0;
        player->rotation.heading = transition->doorHeading;
        SAVE_PREVIOUS_FACING(player);
        sceneCamera->focus[0] = ((transition->doorX + spot.x.parts.units) >> 1) << 16;
        sceneCamera->focus[1] = (spot.y.parts.units - 160) << 16;
        sceneCamera->focus[2] = ((transition->doorZ + spot.z.parts.units) >> 1) << 16;
        i = transition->doorStyle & 0xf;
        sceneCamera->pitch = g_doorScene1CameraViews[i].x << 16;
        sceneCamera->heading = ((player->rotation.heading + g_doorScene1CameraViews[i].y) & ANGLE_MASK) << 16;
        sceneCamera->distance = g_doorScene1CameraViews[i].z << 16;
        scene->step = 1;
        scene->phase = 0;
    }
}

/* 0x800FA87C */
void StartDoorScene2(EventScene *scene)
{
    EntityPosition spot;
    short i;
    int offsetX;
    int offsetZ;
    Model *model;
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    SceneCamera *sceneCamera = &g_sceneCamera;
    AreaTransitionDoorMotion *motion;
    ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
    ResetAllMessageBoxes(1);
    model = CreateCommonModel();
    if (model != 0) {
        scene->entitiesData.models[0] = model;
        model = CreateCommonModel();
        if (model == 0) {
            RemoveModel(scene->entitiesData.models[0]);
            return;
        }
        scene->entitiesData.models[1] = model;
        motion = &g_doorScene2DoorMotions[transition->doorStyle >> 4];
        scene->entitiesData.models[0]->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        /* The original ORs in zero here. */
        scene->entitiesData.models[0]->spawnFlags |= 0;
        scene->entitiesData.models[0]->type = 3;
        scene->entitiesData.models[0]->variant = transition->doorParam << 1;
        scene->entitiesData.models[0]->spawn.values.spawnValue = motion->spawnValue;
        scene->entitiesData.models[0]->spawn.values.spawnValue2 = motion->spawnValue2;
        scene->entitiesData.models[0]->position.components.x.value = transition->doorX << 16;
        scene->entitiesData.models[0]->position.components.y.value = transition->doorY << 16;
        scene->entitiesData.models[0]->position.components.z.value = transition->doorZ << 16;
        scene->entitiesData.models[1]->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        /* The original ORs in zero here. */
        scene->entitiesData.models[1]->spawnFlags |= 0;
        scene->entitiesData.models[1]->type = 3;
        scene->entitiesData.models[1]->variant = (transition->doorParam << 1) + 1;
        scene->entitiesData.models[1]->spawn.values.spawnValue = motion->spawnValue;
        scene->entitiesData.models[1]->spawn.values.spawnValue2 = motion->spawnValue2;
        scene->entitiesData.models[1]->position.components.x.value = transition->doorX << 16;
        scene->entitiesData.models[1]->position.components.y.value = transition->doorY << 16;
        scene->entitiesData.models[1]->position.components.z.value = transition->doorZ << 16;
        BeginEventSceneTimeline(g_doorScene2CameraScript, g_doorScene2Timeline);
        ResetSceneViewState();
        spot.x.value = transition->doorX << 16;
        spot.y.value = transition->doorY << 16;
        spot.z.value = transition->doorZ << 16;
        scene->actorTimeData.data.door.doorPiece = GetMapCellAt(&spot)->attribute & 0x7ff;
        SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 1);
        i = transition->doorHeading >> 10;
        offsetX = g_doorScene2Directions[i + 1] * 144;
        offsetZ = g_doorScene2Directions[i] * 144;
        spot.x.parts.units += offsetX;
        spot.z.parts.units -= offsetZ;
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.coordinates = spot;
        player->previousPosition = player->position.coordinates;
        if (TestEntityMapCollision((EntityBody *)player) != 0) {
            MoveEntityWithMapCollision((EntityBody *)player);
        }
        spot.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.coordinates = spot;
        player->previousPosition = player->position.coordinates;
        player->rotation.roll = 0;
        player->rotation.pitch = 0;
        FICameraCut(); /* frame interpolation */
        sceneCamera->follow = 0;
        player->rotation.heading = transition->doorHeading;
        SAVE_PREVIOUS_FACING(player);
        sceneCamera->focus[0] = ((transition->doorX + spot.x.parts.units) >> 1) << 16;
        sceneCamera->focus[1] = (spot.y.parts.units - 160) << 16;
        sceneCamera->focus[2] = ((transition->doorZ + spot.z.parts.units) >> 1) << 16;
        i = transition->doorStyle & 0xf;
        sceneCamera->pitch = g_doorScene2CameraViews[i].x << 16;
        sceneCamera->heading = ((player->rotation.heading + g_doorScene2CameraViews[i].y) & ANGLE_MASK) << 16;
        sceneCamera->distance = g_doorScene2CameraViews[i].z << 16;
        scene->step = 1;
        scene->phase = 0;
    }
}

/* 0x800FBA48 */
void PlacePlayerNearPoint(PointAndHeading point, int sideDistance, int forwardDistance)
{
    EntityPosition position;
    int16_t quadrant;
    int sine, cosine;
    Player *player = &g_player;
    position.x.value = point.x << 16;
    position.y.value = point.y << 16;
    position.z.value = point.z << 16;
    quadrant = point.ang >> 10;
    cosine = g_areaTransitionSceneDirections[quadrant + 1];
    sine = g_areaTransitionSceneDirections[quadrant];
    position.x.parts.units += sideDistance * sine + forwardDistance * cosine;
    position.z.parts.units += sideDistance * cosine - forwardDistance * sine;
    FIObjectPlaced(&g_player); /* frame interpolation */
    player->position.coordinates = position;
    player->previousPosition = player->position.coordinates;
    if (TestEntityMapCollision((EntityBody *)player) != 0) {
        MoveEntityWithMapCollision((EntityBody *)player);
    }
    position.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
    FIObjectPlaced(&g_player); /* frame interpolation */
    player->position.coordinates = position;
    player->previousPosition = player->position.coordinates;
    player->rotation.roll = 0;
    player->rotation.pitch = 0;
    player->rotation.heading = point.ang;
    SAVE_PREVIOUS_FACING(player);
}

/* 0x800F5C50 */
void RunEventScene11(EventScene *scene)
{
    Unit *dust;
    int i;
    int dustCount;
    AreaTransition *transition = &g_areaTransition;
    SceneCamera *camera = &g_sceneCamera;
    Player *player = &g_player;
    dustCount = 0;
    switch (scene->step) {
        case 0:
            ResetSceneViewState();
            scene->actorTimeData.data.doorDust.savedSeed = NEXT_RANDOM2();
            g_randomSeed = 0x873ca9e6;
            EVENT_START_STEP(scene, 1);
        case 1:
            if (TryEnterPlayerEventState() != 0) {
                return;
            }
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            ResetAllMessageBoxes(1);
            BeginEventSceneTimeline(g_eventScene11CameraScript, g_eventScene11Timeline);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = transition->doorX << 16;
            player->position.components.y.value = transition->doorY << 16;
            player->position.components.z.value = transition->doorZ << 16;
            player->rotation.heading = transition->doorHeading;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            player->eyeFrame = 0;
            player->mouthFrame = 0;
            player->airborne = 0;
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            FICameraCut(); /* frame interpolation */
            camera->pitch = -0x300000;
            camera->distance = 0x4000000;
            camera->focus[0] = transition->doorX << 16;
            camera->focus[1] = (transition->doorY - 256) << 16;
            camera->focus[2] = transition->doorZ << 16;
            camera->heading = (((transition->doorParam << 10) + ANGLE_135) & ANGLE_MASK) << 16;
            *(g_stageEventEntityTable.event.entities[0].unit != 0 ? &g_stageEventEntityTable.event.entities[0].unit->spawn.settings.spawnSetting4 : &g_missingNorthDoorSetting) = 1;
            switch (transition->doorParam) {
                case 0:
                    scene->actorTimeData.data.doorDust.side = 0;
                    scene->actorTimeData.data.doorDust.position =
                        *(PointAndHeading *)&g_stageEventEntityTable.event.entities[0].unit->position;
                    scene->actorTimeData.data.doorDust.position.z += 32;
                    player->position.components.z.parts.units += 128;
                    camera->focus[2] = player->position.components.z.value;
                    break;
                case 1:
                    scene->actorTimeData.data.doorDust.side = 1;
                    scene->actorTimeData.data.doorDust.position =
                        *(PointAndHeading *)&g_stageEventEntityTable.event.entities[1].unit->position;
                    scene->actorTimeData.data.doorDust.position.x += 32;
                    player->position.components.x.parts.units += 128;
                    camera->focus[0] = player->position.components.x.value;
                    break;
                case 2:
                    scene->actorTimeData.data.doorDust.side = 2;
                    scene->actorTimeData.data.doorDust.position =
                        *(PointAndHeading *)&g_stageEventEntityTable.event.entities[2].unit->position;
                    scene->actorTimeData.data.doorDust.position.z -= 32;
                    player->position.components.z.parts.units -= 128;
                    camera->focus[2] = player->position.components.z.value;
                    break;
                default:
                    scene->actorTimeData.data.doorDust.side = 3;
                    scene->actorTimeData.data.doorDust.position =
                        *(PointAndHeading *)&g_stageEventEntityTable.event.entities[3].unit->position;
                    scene->actorTimeData.data.doorDust.position.x += 32;
                    player->position.components.x.parts.units -= 128;
                    camera->focus[0] = player->position.components.x.value;
                    break;
            }
            scene->actorTimeData.data.doorDust.position.y -= 192;
            PlaySoundAlways(0x2e9);
            scene->counter = 0;
            EVENT_START_STEP(scene, 2);
            break;
        case 2:
            dustCount = 2;
            switch (scene->counter) {
                case 0:
                    RequestPlayerAnimation(2, 0, PLAYER_ANIMATION_RESTART);
                    dustCount = 10;
                    break;
                case 11:
                    player->partPositions[14].blend = 0x220;
                    break;
                case 12:
                    player->partPositions[13].blend = 0x220;
                    break;
                case 14:
                    player->partPositions[12].blend = 0x220;
                    player->partPositions[4].blend = 0x220;
                    break;
                case 15:
                    player->partPositions[2].blend = 0x220;
                    player->partPositions[3].blend = 0x220;
                    break;
                case 16:
                    player->partPositions[0].blend = 0x220;
                    player->partPositions[1].blend = 0x220;
                    player->partPositions[8].blend = 0x220;
                    break;
                case 17:
                    player->partPositions[9].blend = 0x220;
                    break;
                case 19:
                    player->partPositions[10].blend = 0x220;
                    break;
                case 22:
                    player->partPositions[11].blend = 0x220;
                    break;
                case 23:
                    player->partPositions[5].blend = 0x220;
                    player->partPositions[6].blend = 0x220;
                    break;
                case 24:
                    player->partPositions[7].blend = 0x220;
                    break;
                case 56:
                    EVENT_START_STEP(scene, 3);
                    break;
            }
            scene->counter++;
            break;
        case 3:
            dustCount = 1;
            if (transition->state == 2) {
                transition->state++;
                EVENT_START_STEP(scene, 4);
            }
            break;
        case 4:
            if (transition->state == 0) {
                g_randomSeed = scene->actorTimeData.data.doorDust.savedSeed;
                NEXT_RANDOM2();
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                for (i = 14; i >= 0; i--) {
                    player->partPositions[i].blend = 0;
                }
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                FinishEventScene();
                return;
            }
    }
    AdvanceEventSceneTimeline();
    if (scene->step >= 2) {
        MoveEntityLocal((EntityBody *)player, 0, 0, -80);
    }
    for (i = 0; i < dustCount; i++) {
        dust = CreateStageUnit();
        if (dust != 0) {
            dust->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
            dust->type = 0x1e;
            dust->variant = 3;
            dust->spawnFlags |= 6;
            *(PointAndHeading *)&dust->position = scene->actorTimeData.data.doorDust.position;
            dust->spawn.spawnSettings = 0;
            dust->data.words[0] = 0;
            if ((scene->actorTimeData.data.doorDust.side & 1) != 0) {
                dust->position.z -= NEXT_RANDOM2() % 384 - 192;
                dust->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 0x1f) + 32;
                SPARK_LINE_UNIT_DATA(dust)->tailX = -((NEXT_RANDOM2() & 0xf) + 32);
                if (scene->actorTimeData.data.doorDust.side > 1) {
                    dust->spawn.settings.spawnSetting = -dust->spawn.settings.spawnSetting;
                    SPARK_LINE_UNIT_DATA(dust)->tailX = -SPARK_LINE_UNIT_DATA(dust)->tailX;
                }
            } else {
                dust->position.x -= NEXT_RANDOM2() % 384 - 192;
                dust->spawn.settings.spawnSetting3 = (NEXT_RANDOM2() & 0x1f) + 32;
                SPARK_LINE_UNIT_DATA(dust)->tailZ = -((NEXT_RANDOM2() & 0xf) + 32);
                if (scene->actorTimeData.data.doorDust.side > 1) {
                    dust->spawn.settings.spawnSetting3 = -dust->spawn.settings.spawnSetting3;
                    SPARK_LINE_UNIT_DATA(dust)->tailZ = -SPARK_LINE_UNIT_DATA(dust)->tailZ;
                }
            }
            dust->position.y -= NEXT_RANDOM2() % 384 - 192;
            SPARK_LINE_UNIT_DATA(dust)->lifetime = (NEXT_RANDOM2() & 0xf) + 8;
            SPARK_LINE_UNIT_DATA(dust)->red = NEXT_RANDOM2() + 0x20;
            SPARK_LINE_UNIT_DATA(dust)->green = NEXT_RANDOM2() + 0x20;
            SPARK_LINE_UNIT_DATA(dust)->blue = NEXT_RANDOM2() + 0x20;
        }
    }
}

/* 0x800EECB8 */
void ReleaseSwingingDoor(EventScene *scene)
{
    if (scene->cueTime == 0) {
        scene->entitiesData.models[0]->step = 3;
        scene->entitiesData.models[0]->turnSpeed = SWINGING_DOOR_DATA(scene->entitiesData.models[0])->openAngle / 17;
        *(int16_t *)&scene->entitiesData.models[0]->turnAcceleration = -2;
    }
}

/* 0x800FB8C4 */
void OpenBothDoors(EventScene *scene)
{
    if (scene->cueTime == 0) {
        g_sceneHeldButtons = 0;
        scene->entitiesData.models[0]->step = 1;
        scene->entitiesData.models[0]->phase = 0;
        scene->entitiesData.models[1]->step = 1;
        scene->entitiesData.models[1]->phase = 0;
        PlaySoundAt(SOUND_DOOR_OPEN, 0);
    }
}

/* 0x800FB990 */
void CloseBothDoors(EventScene *scene)
{
    if (scene->cueTime == 0) {
        g_sceneHeldButtons = 0;
        scene->entitiesData.models[0]->step = 2;
        scene->entitiesData.models[0]->phase = 0;
        scene->entitiesData.models[1]->step = 2;
        scene->entitiesData.models[1]->phase = 0;
        PlaySoundAt(SOUND_DOOR_CLOSE, 0);
    }
}

/* 0x800FB9F0 */
void StopBothDoors(EventScene *scene)
{
    if (scene->cueTime == 0) {
        scene->entitiesData.models[0]->step = 0;
        scene->entitiesData.models[0]->phase = 0;
        scene->entitiesData.models[1]->step = 0;
        scene->entitiesData.models[1]->phase = 0;
    }
}

/* 0x800F99FC */
void StopBothDoorsAndWalkPlayer(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 0) {
        g_sceneHeldButtons = player->forwardButton;
        scene->entitiesData.models[0]->step = 0;
        scene->entitiesData.models[0]->phase = 0;
        scene->entitiesData.models[1]->step = 0;
        scene->entitiesData.models[1]->phase = 0;
        PlaySoundAt(SOUND_DOOR_STOP, 0);
    }
}
