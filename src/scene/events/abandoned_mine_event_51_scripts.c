#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "message_ids.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x801016B4 */
EntitySpawn g_abandonedMineEvent51Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x55, 1, 0, 0, { 0, 0, 0, 0 }, -560, -1, 1376, 0 },
};

/* clang-format off */
/* 0x801016C8 */
EntitySpawn g_abandonedMineEvent51Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x6F, 0, 0, 0, { 0, 32, 16, MESSAGE_ABANDONED_MINE_BIG_REFRACTOR_BEHIND_BARRIER }, 0, -288, 0, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE | 0x02, 0x13, 0, 0, 0, { 115, 0, 66, 3 }, 0, -160, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x55, 0, 0, 0, { 0, 2, 0, MESSAGE_ABANDONED_MINE_BLEEDING_BADLY }, -560, -1, 1376, 0 },
};
/* clang-format on */

/* 0x80101704 */
SceneWord g_abandonedMineEvent51Commands[53] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(-1550, -190, 123),
    SCENE_CAMERA_ANGLE(1204, 28, 0),
    SCENE_SPAWN(g_abandonedMineEvent51Entities),
    SCENE_SPAWN(&g_abandonedMineEvent51Entities[1]),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-790, -97, 490),
    SCENE_CAMERA_ANGLE(1476, 4047, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_SPAWN(g_abandonedMineEvent51Slot0Spawn),

    SCENE_AT_CUE(2, 40),
    SCENE_FOCUS_AT(-291, -175, -282),
    SCENE_CAMERA_ANGLE(68, 58, 7),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-628, -184, 1101),
    SCENE_CAMERA_ANGLE(262, 109, 0),
    SCENE_END,
};
