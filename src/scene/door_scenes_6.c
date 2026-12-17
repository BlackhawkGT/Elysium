#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "door_scenes.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "message_functions.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "scene_event_control.h"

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
