#include "door_scene_walk.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_struct.h"
#include "struct_copies.h"
#include "scalar_types.h"
#include "entity.h"
#include "player_views.h"
#include "event_scene.h"
#include "scene_data.h"
#include "angles.h"
#include "area_door.h"
#include "area_transition.h"
#include "game_dialogue_files.h"
#include "message_functions.h"
#include "entity_spawn.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "world_functions.h"
#include "map_piece.h"
#include "player_placement.h"
#include "door_scenes.h"
#include "entity_allocators.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "math_macros.h"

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
