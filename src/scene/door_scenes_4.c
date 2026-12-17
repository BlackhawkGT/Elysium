#include "angles.h"
#include "scalar_types.h"
#include "entity.h"
#include "event_scene.h"
#include "camera.h"
#include "door_scenes.h"
#include "event_scene_9.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "message_functions.h"
#include "area_transition.h"
#include "player_struct.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "scene_event_control.h"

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
