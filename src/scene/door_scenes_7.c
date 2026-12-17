#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_placement.h"
#include "player_struct.h"
#include "struct_copies.h"
#include "event_scene.h"
#include "event_scene_11.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "flag_names.h"
#include "camera.h"
#include "stage_event_state.h"
#include "area_transition.h"
#include "message_functions.h"
#include "scene_event_control.h"
#include "units.h"
#include "entity_allocators.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"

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
