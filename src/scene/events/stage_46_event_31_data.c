#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "scene_script.h"

void Stage46Event31_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void Stage46Event31_ChangeStageAndFinish(EventScene *scene);

/* 0x800F2458 */
EventSceneStepFunc g_stage46Event31Steps[3] = {
    Stage46Event31_StartAndPlayVoice,
    RunEventTimelineDimOnSkip,
    Stage46Event31_ChangeStageAndFinish,
};

/* 0x800F2464 */
int16_t g_unusedStage46Event31Halfwords[4] = { -224, -128, -240, 0 };

/* 0x800F246C */
int16_t g_stage46Event31NinoDefenseGunShellSpot1[4] = { 1024, -3456, -384, 0 };

/* 0x800F2474 */
int16_t g_stage46Event31NinoDefenseGunShellSpot2[8] = {
    -256, -3456, -896, 0, -208, -2064, 0, 0,
};

/* 0x800F21C8 */
EntitySpawn g_stage46Event31Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, -4096, -2048, 4096, 0 },
};

/* 0x800F21DC */
EntitySpawn g_stage46Event31Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x30, 0, 1, 0, { 0, 0, 0, 0 }, -1024, -6656, 8192, 0 },
};

/* 0x800F21F0 */
EntitySpawn g_stage46Event31Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -216, 0 },
};

/* 0x800F2204 */
EntitySpawn g_stage46Event31Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x63, 0, 0, 0, { 0, 0, 0, 0 }, 64, 0, -64, 1024 },
};

/* 0x800F2218 */
EntitySpawn g_stage46Event31Slot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x30, 0, 2, 0, { 0, 0, 0, 0 }, 768, -7168, 8192, 1536 },
};

/* 0x800F222C */
SceneWord g_stage46Event31CameraScript[129] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_stage46Event31Slot1Spawn),
    SCENE_FOCUS_ON_ENTITY(1, 1348, -1386, -3240),
    SCENE_CAMERA_ANGLE(-170, 293, 863),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 150, -890, -1290, -2194),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 150, 162, 293, 863),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_stage46Event31Slot2Spawn),
    SCENE_FOCUS_AT(807, -2051, -908),
    SCENE_CAMERA_ANGLE(3814, 262, 704),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 150, 810, -3588, -912),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 150, 3814, -154, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_stage46Event31Slot3Spawn),
    SCENE_SPAWN(g_stage46Event31Slot4Spawn),
    SCENE_FOCUS_AT(-352, 225, 200),
    SCENE_CAMERA_ANGLE(3622, 280, 752),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 90, -352, 100, 200),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 90, 3622, 280, 752),

    SCENE_AT_CUE(2, 158),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 78, 200),

    SCENE_AT_CUE(2, 160),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 4, -352, 125, 200),

    SCENE_AT_CUE(2, 164),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 4, -352, 86, 200),

    SCENE_AT_CUE(2, 168),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 102, 200),

    SCENE_AT_CUE(2, 170),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 95, 200),

    SCENE_AT_CUE(2, 172),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 101, 200),

    SCENE_AT_CUE(2, 174),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 99, 200),

    SCENE_AT_CUE(2, 176),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 100, 200),

    SCENE_AT_CUE(3, 0),
    SCENE_SPAWN(g_stage46Event31Slot5Spawn),
    SCENE_FOCUS_AT(484, -3754, -664),
    SCENE_CAMERA_ANGLE(3942, -160, 752),

    SCENE_AT_CUE(3, 130),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 60, 658, -3458, -838),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 3942, -160, 752),
    SCENE_END,
};
