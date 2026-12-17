#include "player_position_words.h"
#include "scene_event_control.h"
#include "event_scene_views.h"
#include "camera.h"
#include "entity.h"
#include "event_scene.h"
#include "game_globals.h"
#include "player_struct.h"
#include "scene_camera_runtime.h"

/* 0x800C232C */
void UpdateSceneCamera(void)
{
    SceneCamera *sceneCamera = &g_sceneCamera;
    Camera *camera;
    CameraPoint focus;
    CameraPoint position;
    EntityBody *entity;

    if (sceneCamera->follow == 1) {
        entity = g_eventScene.entitiesData.bodies[sceneCamera->followEntity];
        if (entity != 0) {
            sceneCamera->focus[0] = entity->position.components.x.value + sceneCamera->focusShift[0];
            sceneCamera->focus[1] = entity->position.components.y.value + sceneCamera->focusShift[1];
            sceneCamera->focus[2] = entity->position.components.z.value + sceneCamera->focusShift[2];
        }
    } else if (sceneCamera->follow == 2) {
        Player *player = &g_player;
        sceneCamera->focus[0] = PLAYER_POSITION_WORDS(player)[0] + sceneCamera->focusShift[0];
        sceneCamera->focus[1] = PLAYER_POSITION_WORDS(player)[1] + sceneCamera->focusShift[1];
        sceneCamera->focus[2] = PLAYER_POSITION_WORDS(player)[2] + sceneCamera->focusShift[2];
    }
    camera = &g_cameraState;
    focus.x = (short)(sceneCamera->focus[0] >> 16);
    focus.y = (short)(sceneCamera->focus[1] >> 16) - (camera->shake >> 8);
    focus.z = (short)(sceneCamera->focus[2] >> 16);
    camera->target = focus;
    FISceneCamera(camera->shake >> 8); /* frame interpolation */
    if (sceneCamera->usesPosition == 0) {
        SetOrbitCamera(&focus.x, (short)(sceneCamera->distance >> 16), (short)(sceneCamera->heading >> 16),
                       (short)(sceneCamera->pitch >> 16), sceneCamera->roll);
    } else {
        position.x = (short)(sceneCamera->position[0] >> 16);
        position.y = (short)(sceneCamera->position[1] >> 16);
        position.z = (short)(sceneCamera->position[2] >> 16);
        SetCameraLookAt((int *)&focus, (int *)&position);
    }
    FISceneCameraExact(); /* frame interpolation */
}
