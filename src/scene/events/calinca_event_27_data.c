#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_steps.h"
#include "scene_script.h"
#include "state_tables.h"

void CalincaEvent27_StandPlayer(EventScene *scene);
void CalincaEvent27_SkatePlayerForward(EventScene *scene);
void CalincaEvent27_DoNothing(void *unused);
void CalincaEvent27_DoNothing2(void *unused);

/* 0x800EF27C */
EventStep g_calincaEvent27Timeline[5] = {
    EVENT_STEP(0, 0, 70, CalincaEvent27_StandPlayer),
    EVENT_STEP(0, 1, 17, CalincaEvent27_DoNothing),
    EVENT_STEP(0, 2, 17, CalincaEvent27_DoNothing2),
    EVENT_STEP(0, 3, 70, CalincaEvent27_SkatePlayerForward),
    EVENT_END,
};

/* 0x800EF2A4 */
/* The same camera views as g_doorScene1CameraViews. */
PaddedShortVector g_unusedCalincaEvent27CameraViews[4] = {
    { 0, 2048, 768, 0 },
    { 400, 2232, 1000, 0 },
    { 96, 1784, 992, 0 },
    { 208, 2048, 800, 0 },
};

/* 0x800EF194 */
CalincaEvent27Doors g_calincaEvent27Area0Doors = {
    { { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 0, 0, { 0, 1, 0, 0 }, 0, -896, 1088, 0 },
      { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 0, 1, 0, 0 }, 0, -896, 1088, 0 } }
};

/* 0x800EF1BC */
CalincaEvent27Doors g_calincaEvent27Area1Doors = {
    { { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 0, 0, { 0, 1, 0, 0 }, 0, 0, -528, 2048 },
      { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 0, 1, 0, 0 }, 0, 0, -528, 2048 } }
};

/* 0x800EF1E4 */
SceneWord g_calincaEvent27Area0CameraScript[19] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-904, -1280, 743),
    SCENE_CAMERA_ANGLE(852, 144, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_END,
};

/* 0x800EF230 */
SceneWord g_calincaEvent27Area1CameraScript[19] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-855, -112, 15),
    SCENE_CAMERA_ANGLE(1245, 4016, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_END,
};

void CalincaEvent27_StartDoorScene(EventScene *scene);
void CalincaEvent27_RunTimelineAndTurnPair(EventScene *scene);
void CalincaEvent27_ChangeAreaAndFinish(EventScene *scene);

/* 0x800EF2C4 */
EventSceneStepFunc g_calincaEvent27Steps[] = {
    CalincaEvent27_StartDoorScene,
    CalincaEvent27_RunTimelineAndTurnPair,
    CalincaEvent27_ChangeAreaAndFinish,
};
