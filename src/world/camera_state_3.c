#include "ps1_libgte.h"
#include "camera.h"
#include "game_functions.h"
#include "game_globals.h"
#include "position_math_functions.h"
#include "angles.h"

/* 0x80015E6C */
void SetCameraLookAt(int *target, int *eye)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[96];
    int squared, distance, yaw, pitch;
    g_cameraState.target = *(CameraPoint *)target;
    squared = (target[0] - eye[0]) * (target[0] - eye[0]) + (target[2] - eye[2]) * (target[2] - eye[2]);
    distance = SquareRoot0(squared);
    if (distance != 0) {
        /* One Newton step refines the root. */
        distance = (squared / distance + distance) >> 1;
    }
    yaw = ratan2(eye[0] - target[0], eye[2] - target[2]) + ANGLE_180;
    pitch = ratan2(eye[1] - target[1], distance);
    SetOrbitCamera(target, distance, yaw, -pitch, 0);
}
