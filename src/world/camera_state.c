#include "angles.h"
#include "animation_playback.h"
#include "area_camera.h"
#include "camera.h"
#include "camera_orbit.h"
#include "camera_snapshot.h"
#include "collision_surface.h"
#include "common_unit_work.h"
#include "drill_bon.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "math_macros.h"
#include "models_props.h"
#include "player_ledge.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "scene_camera_data.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "state_tables.h"
#include "world_functions.h"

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

/* 0x800169FC */
void StartTalkCameraBlend(int closedEarly)
{
    Camera *camera = &g_cameraState;
    camera->blendMode = 0xff;
    camera->blendFrom = camera->target;
    {
        uint16_t height, distance, yaw, pitch, roll;
        height = camera->view.height;
        distance = camera->view.distance;
        yaw = camera->view.yaw;
        pitch = camera->view.pitch;
        roll = camera->view.roll;
        camera->blendFromView.height = height;
        camera->blendFromView.distance = distance;
        camera->blendFromView.yaw = yaw;
        camera->blendFromView.pitch = pitch;
        camera->blendFromView.roll = roll;
    }
    camera->blendTo = camera->savedTarget;
    {
        uint16_t height, distance, yaw, pitch, roll;
        height = camera->savedView.height;
        distance = camera->savedView.distance;
        yaw = camera->savedView.yaw;
        pitch = camera->savedView.pitch;
        roll = camera->savedView.roll;
        camera->blendToView.height = height;
        camera->blendToView.distance = distance;
        camera->blendToView.yaw = yaw;
        camera->blendToView.pitch = pitch;
        camera->blendToView.roll = roll;
    }
    if (closedEarly != 0) {
        camera->modeData.modeWord = 0x202;
    } else {
        camera->modeData.modeWord = 0x102;
    }
}

/* 0x8001626C */
void InitializeAreaCamera(AreaCamera *setup)
{
    Camera *camera = &g_cameraState;
    Player *player = &g_player;

    FICameraCut(); /* frame interpolation */
    camera->yawMode = setup->yawMode;
    camera->angleMode = setup->angleMode;
    camera->previousTarget.x = player->position.components.x.parts.units;
    camera->target.x = camera->previousTarget.x;
    camera->previousPosition.x = camera->previousTarget.x;
    camera->position.x = camera->previousTarget.x;
    camera->previousTarget.y = player->position.components.y.parts.units;
    camera->target.y = camera->previousTarget.y;
    camera->previousPosition.y = camera->previousTarget.y;
    camera->position.y = camera->previousTarget.y;
    camera->previousTarget.z = player->position.components.z.parts.units;
    camera->target.z = camera->previousTarget.z;
    camera->previousPosition.z = camera->previousTarget.z;
    camera->position.z = camera->previousTarget.z;
    camera->areaView.height = setup->height;
    camera->areaView.distance = setup->distance;
    camera->areaView.yaw = setup->yaw;
    camera->areaView.pitch = setup->pitch;
    camera->areaView.roll = setup->roll;
    camera->unusedSetting = 0;
    camera->lookPitch = 0;
    camera->rollOffset = 0;
    camera->shake = 0;
    camera->shakeHigh = 0;
    camera->shakeStep = 0;
}

/* 0x8001631C */
void UpdateOrbitCameraByMode(Camera *camera, Player *followed)
{
    short followedHeading;
    short goalHeading;
    short diff;
    short wraps;

    switch (camera->angleMode) {
        case 0:
            camera->view.pitch = camera->lookPitch + camera->areaView.pitch;
            camera->view.distance = camera->lookPitch + (short)(camera->areaView.distance + 512);
            camera->view.height = camera->areaView.height + (-camera->lookPitch >> 4);
            break;
        case 1:
            camera->view.pitch = camera->lookPitch + camera->areaView.pitch;
            camera->view.distance = (camera->lookPitch >> 1) + (short)(camera->areaView.distance + 512);
            camera->view.height = camera->areaView.height + (-camera->lookPitch >> 4);
            break;
        case 2:
            camera->view.pitch = camera->areaView.pitch;
            camera->view.distance = camera->areaView.distance + 512;
            camera->view.height = camera->areaView.height;
            break;
    }
    camera->target.x = followed->position.components.x.parts.units;
    camera->target.y = followed->position.components.y.parts.units - camera->view.height;
    camera->target.z = followed->position.components.z.parts.units;
    followedHeading = followed->rotation.heading;
    goalHeading = followedHeading + camera->areaView.yaw;
    switch (camera->yawMode) {
        case 0:
            camera->view.yaw = goalHeading;
            break;
        case 1:
            diff = ABS(camera->view.yaw - (followedHeading + ANGLE_180)) & ANGLE_MASK;
            wraps = diff > ANGLE_180;
            if (wraps) {
                diff = ANGLE_360 - diff;
            }
            if (diff > 128) {
                if (wraps) {
                    if (camera->view.yaw > goalHeading) {
                        camera->view.yaw += 128;
                    } else {
                        camera->view.yaw -= 128;
                    }
                } else {
                    if (camera->view.yaw > goalHeading) {
                        camera->view.yaw -= 128;
                    } else {
                        camera->view.yaw += 128;
                    }
                }
            } else {
                camera->view.yaw = goalHeading;
                camera->modeData.bytes.blendPhase = 0;
            }
            break;
    }
    camera->view.roll = camera->rollOffset + camera->areaView.roll;
    camera->target.y -= camera->shake >> 8;
    FICameraShake(camera->shake >> 8); /* frame interpolation */
    SetOrbitCamera(&camera->target.x, camera->view.distance, camera->view.yaw, camera->view.pitch, camera->view.roll);
}

/* 0x8001655C */
void StepCameraTargetTracking(Camera *camera)
{
    short yawDifference;
    short pitchDifference;
    short rollDifference;
    switch (camera->modeData.bytes.blendPhase) {
        case 0:
            if (camera->blendMode == 0) {
                break;
            }
            camera->blendFrom = camera->target;
            camera->blendTo.x = camera->talkPartner->x.parts.units;
            camera->blendTo.y = camera->talkPartner->y.parts.units - camera->blendToView.height;
            camera->blendTo.z = camera->talkPartner->z.parts.units;
            camera->blendToView.yaw =
                (short)((GetHeadingTo(&g_player.position.coordinates, camera->talkPartner) + camera->blendToView.yaw)
                        << 4) >>
                4;
            camera->modeData.bytes.blendPhase++;
        case 1:
        case 2:
            if (camera->modeData.bytes.blendPhase == 1) {
                camera->blendFramesLeft = 8;
            } else {
                camera->blendFramesLeft = 1;
                FICameraCut(); /* frame interpolation */
            }
            camera->modeData.bytes.blendPhase = 3;
        case 3:
            if (--camera->blendFramesLeft != 0) {
                camera->target.x =
                    camera->blendTo.x - (camera->blendFramesLeft * (camera->blendTo.x - camera->blendFrom.x) >> 3);
                camera->target.y =
                    camera->blendTo.y - (camera->blendFramesLeft * (camera->blendTo.y - camera->blendFrom.y) >> 3);
                camera->target.z =
                    camera->blendTo.z - (camera->blendFramesLeft * (camera->blendTo.z - camera->blendFrom.z) >> 3);
                camera->view.height =
                    camera->blendToView.height -
                    (camera->blendFramesLeft * (camera->blendToView.height - camera->blendFromView.height) >> 3);
                camera->view.distance =
                    camera->blendToView.distance -
                    (camera->blendFramesLeft * (camera->blendToView.distance - camera->blendFromView.distance) >> 3);
                yawDifference = camera->blendToView.yaw - camera->blendFromView.yaw;
                if (yawDifference < 0 ? -yawDifference > ANGLE_180 : yawDifference > ANGLE_180) {
                    if (yawDifference > 0) {
                        yawDifference -= ANGLE_360;
                    } else {
                        yawDifference += ANGLE_360;
                    }
                }
                camera->view.yaw = camera->blendToView.yaw - (camera->blendFramesLeft * yawDifference >> 3);
                pitchDifference = camera->blendToView.pitch - camera->blendFromView.pitch;
                if (pitchDifference < 0 ? -pitchDifference > ANGLE_180 : pitchDifference > ANGLE_180) {
                    if (pitchDifference > 0) {
                        pitchDifference -= ANGLE_360;
                    } else {
                        pitchDifference += ANGLE_360;
                    }
                }
                camera->view.pitch = camera->blendToView.pitch - (camera->blendFramesLeft * pitchDifference >> 3);
                rollDifference = camera->blendToView.roll - camera->blendFromView.roll;
                if (rollDifference < 0 ? -rollDifference > ANGLE_180 : rollDifference > ANGLE_180) {
                    if (rollDifference > 0) {
                        rollDifference -= ANGLE_360;
                    } else {
                        rollDifference += ANGLE_360;
                    }
                }
                camera->view.roll = camera->blendToView.roll - (camera->blendFramesLeft * rollDifference >> 3);
            } else {
                camera->target = camera->blendTo;
                camera->view.height = camera->blendToView.height;
                camera->view.distance = camera->blendToView.distance;
                camera->view.yaw = camera->blendToView.yaw;
                camera->view.pitch = camera->blendToView.pitch;
                camera->view.roll = camera->blendToView.roll;
                if (camera->blendMode == 0xff) {
                    FICameraCut(); /* frame interpolation */
                    camera->modeData.modeWord = 0;
                } else {
                    camera->modeData.bytes.blendPhase = 0;
                }
                camera->blendMode = 0;
            }
            break;
    }
    SetOrbitCamera(&camera->target.x, camera->view.distance, camera->view.yaw, camera->view.pitch, camera->view.roll);
}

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
