#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"
#include "player.h"

extern EntitySpawn g_stage49EventFlutter[];
extern EntitySpawn g_stage49EventStormBackdrop[];
extern EntitySpawn g_stage49EventStormRings[];
extern EntitySpawn g_stage49EventCue1Dropship[];
extern EntitySpawn g_stage49EventSlot1Spawn[];
extern EntitySpawn g_stage49EventSlot2Spawn[];
extern EntitySpawn g_stage49EventCue3Dropship[];
extern EntitySpawn g_stage49EventSlot5Spawn[];
extern EntitySpawn g_stage49EventCue4Dropship[];
extern EntitySpawn g_stage49EventSlot6Spawn[];
extern EntitySpawn g_stage49EventCue6Dropship[];

/* 0x800EC5F0 */
SceneWord g_stage49EventCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_stage49EventFlutter),
    SCENE_SPAWN(g_stage49EventStormBackdrop),
    SCENE_SPAWN(g_stage49EventStormRings),
    SCENE_FOCUS_AT(640, 1024, 5084),
    SCENE_CAMERA_ANGLE(96, 112, 4096),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_stage49EventCue1Dropship),
    SCENE_FOCUS_AT(-128, -272, 88),
    SCENE_CAMERA_ANGLE(512, 320, 832),

    SCENE_AT_CUE(1, 60),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-168, -160, 176),
    SCENE_CAMERA_ANGLE(1024, 0, 784),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 90, -168, -288, 176),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-80, -88, 112),
    SCENE_CAMERA_ANGLE(3696, 96, 256),

    SCENE_AT_CUE(3, 0),
    SCENE_SPAWN(g_stage49EventSlot1Spawn),
    SCENE_SPAWN(g_stage49EventSlot2Spawn),
    SCENE_SPAWN(g_stage49EventCue3Dropship),
    SCENE_SPAWN(g_stage49EventSlot5Spawn),
    SCENE_FOCUS_AT(0, -176, -388),
    SCENE_CAMERA_ANGLE(3920, 4048, 3072),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 110, 0, 4096, -388),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 110, 3920, 4096, 1500),

    SCENE_AT_CUE(4, 0),
    SCENE_SPAWN(g_stage49EventCue4Dropship),
    SCENE_SPAWN(g_stage49EventStormRings),
    SCENE_SPAWN(g_stage49EventSlot5Spawn),
    SCENE_SPAWN(g_stage49EventSlot6Spawn),
    SCENE_FOCUS_AT(-240, 1800, 7672),
    SCENE_CAMERA_ANGLE(3920, 3728, 320),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 120, -24, 3468, 7020),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-80, -96, 112),
    SCENE_CAMERA_ANGLE(3696, 16, 256),

    SCENE_AT_CUE(6, 60),
    SCENE_SPAWN(g_stage49EventCue6Dropship),
    SCENE_SPAWN(g_stage49EventSlot6Spawn),
    SCENE_FOCUS_AT(2134, -1088, -13680),
    SCENE_CAMERA_ANGLE(4064, 4032, 320),

    SCENE_AT_CUE(6, 90),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 150, 2524, -1648, -19410),
    SCENE_END,
};

/* Entities the camera script spawns. */
/* 0x800EC500 */
EntitySpawn g_stage49EventSlot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x30, 0, 1, 0, { 1, 0, 0, 0 }, 0, -256, 0, 0 },
};

/* 0x800EC514 */
EntitySpawn g_stage49EventSlot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x43, 0, 0, 0, { 0, 0, 0, 0 }, 0, 176, 0, 0 },
};

/* 0x800EC550 */
EntitySpawn g_stage49EventSlot5Spawn[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x12, 0, 5, 0, { 0, 0, 0, 5 }, 0, 0, 0, 0 },
};

/* 0x800EC564 */
EntitySpawn g_stage49EventSlot6Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x09, 0, 128, 0, { 1, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800EC5C8 */
EntitySpawn g_stage49EventAlternateSlot11Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_ACTOR, 0x00, 0x6D, 0, 0, 0, { 4, 0, 0, 0 }, 2304, -992, -13568, 2048 },
};

/* 0x800EC5DC */
EntitySpawn g_stage49EventAlternateSlot12Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_ACTOR, 0x00, 0x6D, 0, 0, 0, { 5, 0, 0, 0 }, 0, 6144, 0, 2048 },
};

/* 0x800EC7E4 */
SceneWord g_stage49EventAlternateCameraScript[55] = {
    SCENE_AT_FRAME(0),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(45, -102, 77),
    SCENE_CAMERA_ANGLE(256, 38, 256),

    SCENE_AT_CUE(2, 0),
    SCENE_SPAWN(g_stage49EventAlternateSlot11Spawn),
    SCENE_SPAWN(g_stage49EventSlot6Spawn),
    SCENE_FOCUS_AT(1976, -1104, -12692),
    SCENE_CAMERA_ANGLE(1696, 4032, 320),

    SCENE_AT_CUE(2, 195),
    SCENE_FOCUS_ON_ENTITY(11, -784, 0, 1372),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 195, 1696, 3648, 10320),

    SCENE_AT_CUE(3, 0),
    SCENE_SPAWN(g_stage49EventSlot1Spawn),
    SCENE_SPAWN(g_stage49EventSlot2Spawn),
    SCENE_SPAWN(g_stage49EventAlternateSlot12Spawn),
    SCENE_SPAWN(g_stage49EventSlot5Spawn),
    SCENE_FOCUS_AT(-144, 6144, -268),
    SCENE_CAMERA_ANGLE(512, 4048, 3072),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 240, -144, -176, -268),
    SCENE_END,
};
