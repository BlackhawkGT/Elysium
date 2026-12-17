#include "state_tables.h"
#include "entity_spawn.h"
#include "entity.h"
#include "player.h"
#include "scene_script.h"

void MotherZoneEvent6C_FixRandomSeedAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void MotherZoneEvent6C_RestoreRandomSeedAndFinish(EventScene *scene);

/* 0x800FBD40 */
EventSceneStepFunc g_motherZoneEvent6CSteps[] = {
    MotherZoneEvent6C_FixRandomSeedAndStart,
    RunEventTimelineAndAnimatePlayerFace,
    MotherZoneEvent6C_RestoreRandomSeedAndFinish,
};

/* clang-format off */
/* 0x800FBB20 */
EntitySpawn g_motherZoneEvent6CSera[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x00, 0x7D, 2, 0, 0, { 0, 0, 0, 0 }, 0, -32, -512, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 1, SPAWN_ACTOR, 0x00, 0x83, 1, 0, 0, { 0, 0, 0, 0 }, 0, -1152, -1488, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 1, SPAWN_ACTOR, 0x02, 0x83, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1152, -3072, 2048 },
};
/* clang-format on */

/* 0x800FBB5C */
SceneWord g_motherZoneEvent6CCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-203, -405, 5),
    SCENE_CAMERA_ANGLE(1793, 4109, 5),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_AT_FRAME(60),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 120, -36, -189, -77),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 120, 1793, 3933, 549),
    SCENE_AT_FRAME(550),
    SCENE_FOCUS_AT(-277, -729, -835),
    SCENE_CAMERA_ANGLE(357, 416, 0),
    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-132, -108, 372),
    SCENE_CAMERA_ANGLE(1892, 3968, 0),
    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-51, -244, -302),
    SCENE_CAMERA_ANGLE(176, 341, 44),
    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-175, -116, -62),
    SCENE_CAMERA_ANGLE(1963, 4005, 244),
    SCENE_AT_CUE(3, 100),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 100, -175, -806, -62),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 100, 1963, 3925, 640),
    SCENE_AT_CUE(3, 230),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 100, -145, -184, 145),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 100, 1975, 3773, 640),
    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-120, -1283, -1150),
    SCENE_CAMERA_ANGLE(1754, 3812, 0),
    SCENE_AT_CUE(4, 200),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-280, -184, 145),
    SCENE_CAMERA_ANGLE(1803, 3773, 640),
    SCENE_END,
};
