#include "ps1_libgte.h"
#include "position_math_functions.h"
#include "camera.h"
#include "game_globals.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "scene_camera_data.h"
#include "camera_orbit.h"
#include "angles.h"
#include "animation_playback.h"

/* 0x80016AB8 */
void RestoreCameraAfterDialogue(Camera *camera)
{
    FICameraCut(); /* frame interpolation */
    camera->target = camera->savedTarget;
    camera->view.height = camera->savedView.height;
    camera->view.distance = camera->savedView.distance;
    camera->view.yaw = camera->savedView.yaw;
    camera->view.pitch = camera->savedView.pitch;
    camera->view.roll = camera->savedView.roll;
    camera->blendMode = 0;
    camera->modeData.modeWord = 0;
}

/* 0x80016B18 */
void StartCameraShake(int force, uint32_t strength, uint16_t step)
{
    Camera *camera = &g_cameraState;
    if ((uint32_t)camera->shake <= strength || force != 0) {
        camera->shake = (short)strength;
        camera->shakeStep = step;
    }
}

/* 0x80016954 */
void SetTalkCameraTarget(EntityPosition *target)
{
    Camera *camera = &g_cameraState;
    camera->savedTarget = camera->target;
    camera->savedView.height = camera->blendFromView.height = camera->blendToView.height = camera->view.height;
    camera->savedView.distance = camera->blendFromView.distance = camera->blendToView.distance = camera->view.distance;
    /* The angles are sign-extended from 12 bits. */
    camera->savedView.yaw = camera->blendFromView.yaw = camera->blendToView.yaw =
        (int16_t)((uint16_t)camera->view.yaw << 4) >> 4;
    camera->savedView.pitch = camera->blendFromView.pitch = camera->blendToView.pitch =
        (int16_t)((uint16_t)camera->view.pitch << 4) >> 4;
    camera->savedView.roll = camera->blendFromView.roll = camera->blendToView.roll =
        (int16_t)((uint16_t)camera->view.roll << 4) >> 4;
    if (target != 0) {
        camera->talkPartner = target;
    }
    camera->modeData.modeWord = 2;
}

/* 0x80016B4C */
void StartCameraShakeAt(int strength, int step, int nearRadius, uint32_t farRadius, EntityPosition *position)
{
    int32_t offset[3];
    uint32_t distance;
    int shake;
    Camera *camera;
    ShortVector *cameraPosition = &g_cameraPosition;

    offset[0] = cameraPosition->x - position->x.parts.units;
    offset[1] = cameraPosition->y - position->y.parts.units;
    offset[2] = cameraPosition->z - position->z.parts.units;
    distance = SquareRoot0((uint32_t)offset[0] * offset[0] + (uint32_t)offset[1] * offset[1] +
                           (uint32_t)offset[2] * offset[2]);
    if (distance <= farRadius) {
        /* The clamp writes offset[2] instead of distance, so it changes nothing. */
        if (distance < (uint32_t)nearRadius) {
            offset[2] = nearRadius;
        }
        shake = ((farRadius - distance) * strength) / (farRadius - nearRadius) + 1;
        camera = &g_cameraState;
        if (camera->shake <= shake) {
            camera->shake = (short)shake;
            camera->shakeStep = (short)(((farRadius - distance) * step) / (farRadius - nearRadius)) + 1;
        }
    }
}

/* 0x80015B68 */
void SetOrbitCamera(int *target, int distance, uint32_t yaw, uint32_t pitch, uint32_t roll)
{
    int scaledDistance;
    uint32_t pitchIndex;
    VECTOR toCamera;
    yaw &= ANGLE_MASK;
    g_cameraState.rotation.angles.pitch = -pitch & ANGLE_MASK;
    g_cameraState.rotation.angles.yaw = yaw;
    g_cameraState.rotation.angles.roll = roll & ANGLE_MASK;
    RotMatrixYXZ_gte((SVECTOR *)&g_cameraState.rotation, &g_modelViewMatrix);
    TransposeMatrix(&g_modelViewMatrix, &g_transposedCameraMatrix);
    scaledDistance = distance << g_mapScaleShift;
    pitchIndex = pitch & ANGLE_MASK;
    toCamera.x =
        (-target[0] << g_mapScaleShift) + ((scaledDistance * SIN_AT(yaw * 4) >> 12) * COS_AT(pitchIndex * 4) >> 12);
    toCamera.y = (-target[1] << g_mapScaleShift) + (scaledDistance * SIN_AT(pitchIndex * 4) >> 12);
    toCamera.z =
        (-target[2] << g_mapScaleShift) + ((scaledDistance * COS_AT(yaw * 4) >> 12) * COS_AT(pitchIndex * 4) >> 12);
    ApplyMatrixLV(&g_transposedCameraMatrix, &toCamera, &g_transposedCameraTranslation);
    g_viewMatrix = g_transposedCameraMatrix;
    toCamera.x = ((distance * SIN_AT(yaw * 4) >> 12) * COS_AT(pitchIndex * 4) >> 12) - target[0];
    toCamera.y = (distance * SIN_AT(pitchIndex * 4) >> 12) - target[1];
    toCamera.z = ((distance * COS_AT(yaw * 4) >> 12) * COS_AT(pitchIndex * 4) >> 12) - target[2];
    g_cameraState.previousPosition = g_cameraState.position;
    g_cameraPosition.x = -toCamera.x;
    g_cameraState.position.x = g_cameraPosition.x;
    g_cameraPosition.y = -toCamera.y;
    g_cameraState.position.y = g_cameraPosition.y;
    g_cameraPosition.z = -toCamera.z;
    g_cameraState.position.z = g_cameraPosition.z;
    ApplyMatrixLV(&g_transposedCameraMatrix, &toCamera, &toCamera);
    g_mapViewTranslation->x = toCamera.x;
    g_mapViewTranslation->y = toCamera.y;
    g_mapViewTranslation->z = toCamera.z;
    FIOrbitCamera(target, distance, yaw, pitch, roll); /* frame interpolation */
}
