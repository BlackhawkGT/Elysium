#include "ps1_libc.h"
#include "camera_snapshot.h"
#include "player_struct.h"
#include "game_functions.h"

/* 0x8001610C */
void SnapshotAndUpdateCameraState(void)
{
    Camera *camera = &g_cameraState;
    Player *player = &g_player;
    int amplitude;

    FICameraUpdate(); /* frame interpolation */
    camera->previousTarget = camera->target;
    camera->previousPosition = camera->position;
    camera->previousRotation.angles = camera->rotation.angles;
    switch (camera->modeData.bytes.mode) {
        case 0:
            UpdateOrbitCameraByMode(camera, player);
            break;
        case 1:
            UpdateSceneCamera();
            break;
        case 2:
            StepCameraTargetTracking(camera);
            break;
    }
    amplitude = camera->shake;
    if (amplitude != 0) {
        amplitude = abs(amplitude);
        if (amplitude > (camera->shakeStep < 0 ? -camera->shakeStep : camera->shakeStep)) {
            camera->shake = -camera->shake + camera->shakeStep;
            camera->shakeStep = -camera->shakeStep;
            return;
        }
        camera->shake = 0;
    }
}
