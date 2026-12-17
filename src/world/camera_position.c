#include "ps1_libgte.h"
#include "angles.h"
#include "animation_playback.h"
#include "camera.h"
#include "camera_orbit.h"
#include "game_globals.h"
#include "libgte.h"
#include "struct_copies.h"

/* 0x80015F9C */
void SetCameraPositionAndRotation(const VECTOR *position, unsigned int yaw, unsigned int pitch, unsigned int roll)
{
    VECTOR toCamera;
    Camera *camera = &g_cameraState;
    ShortVector *cameraPosition;

    camera->rotation.angles.pitch = -pitch & ANGLE_MASK;
    camera->rotation.angles.yaw = yaw & ANGLE_MASK;
    camera->rotation.angles.roll = roll & ANGLE_MASK;
    RotMatrixYXZ_gte((SVECTOR *)&camera->rotation, &g_modelViewMatrix);
    TransposeMatrix(&g_modelViewMatrix, &g_transposedCameraMatrix);
    toCamera.x = -position->x;
    toCamera.y = -position->y;
    toCamera.z = -position->z;
    ApplyMatrixLV(&g_transposedCameraMatrix, &toCamera, &g_transposedCameraTranslation);
    cameraPosition = &g_cameraPosition;
    cameraPosition->x = -(uint16_t)toCamera.x;
    camera->position.x = cameraPosition->x;
    cameraPosition->y = -(uint16_t)toCamera.y;
    camera->position.y = cameraPosition->y;
    cameraPosition->z = -(uint16_t)toCamera.z;
    camera->position.z = cameraPosition->z;
    g_viewMatrix = g_transposedCameraMatrix;
}
