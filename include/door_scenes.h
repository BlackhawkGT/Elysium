#ifndef MML2_DOOR_SCENES_H
#define MML2_DOOR_SCENES_H

#include "camera.h"
#include "struct_copies.h"
#include "event_timeline.h"
#include "state_tables.h"

extern PaddedShortVector g_relativeCameraViews[];

void SetupPlayerRelativeCamera(PaddedShortVector shift, short view);

extern uintptr_t g_doorScene0CameraScript[];
extern EventStep g_doorScene0Timeline[];
extern PaddedShortVector g_doorScene0CameraViews[];

typedef struct AreaTransitionDoorMotion {
    int16_t spawnValue;
    int16_t spawnValue2;
} AreaTransitionDoorMotion;

extern AreaTransitionDoorMotion g_areaTransitionDoorMotions[];
extern AreaTransitionDoorMotion g_doorScene1DoorMotions[];
extern uintptr_t g_doorScene1CameraScript[];
extern EventStep g_doorScene1Timeline[];
extern PaddedShortVector g_doorScene1CameraViews[];
extern signed char g_doorScene1Directions[8];
extern AreaTransitionDoorMotion g_doorScene2DoorMotions[];
extern uintptr_t g_doorScene2CameraScript[];
extern EventStep g_doorScene2Timeline[];
extern PaddedShortVector g_doorScene2CameraViews[];
extern signed char g_doorScene2Directions[8];
extern uintptr_t g_areaDoorSceneCameraScript[];
extern EventStep g_areaDoorSceneTimeline[];
extern EventStep g_areaDoorSceneReverseTimeline[];

extern uintptr_t g_stopPlayerSceneCameraScript[];
extern EventStep g_stopPlayerSceneTimeline[];
extern PaddedShortVector g_stopPlayerSceneCameraViews[];
extern signed char g_eventSceneStartDirections[5];

#endif
