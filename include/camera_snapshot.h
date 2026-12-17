#ifndef MML2_CAMERA_SNAPSHOT_H
#define MML2_CAMERA_SNAPSHOT_H

#include "camera.h"
#include "game_globals.h"
#include "scene_camera_runtime.h"

struct Player;
void UpdateOrbitCameraByMode(Camera *camera, struct Player *player);
void StepCameraTargetTracking(Camera *camera);

#endif
