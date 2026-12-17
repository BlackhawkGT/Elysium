#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "entity.h"

/* Entities the camera script spawns. */
/* 0x801041F8 */
EntitySpawn g_calincaRuinsEvent4BSlot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4D, 0, 3, 0, { 0, 0, 0, 0 }, 0, -640, 0, 0 },
};

/* 0x8010420C */
SceneWord g_calincaRuinsEvent4BCameraScript[22] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_calincaRuinsEvent4BSlot0Spawn),
    SCENE_PLACE_PLAYER(0, -512, -2048, 2048),
    SCENE_FOCUS_AT(476, -1344, -800),
    SCENE_CAMERA_ANGLE(3744, 352, 0),

    SCENE_AT_CUE(0, 30),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 180, 3744, 352, 1280),
    SCENE_END,
};
