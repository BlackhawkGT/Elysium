#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x801011A0 */
EntitySpawn g_saulKadaRuinsEvent2CSlot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x53, 1, 0, 0, { 0, 0, 0, 0 }, 768, -64, -6016, 2048 },
};

/* 0x801011B4 */
EntitySpawn g_saulKadaRuinsEvent2CSlot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x02, 0x53, 1, 16, 0, { 0, 0, 0, 0 }, 256, -64, -6016, 2048 },
};

/* 0x80101204 */
SceneWord g_saulKadaRuinsEvent2CCameraScript[22] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(512, -161, -5632),
    SCENE_CAMERA_ANGLE(2048, 88, 1272),
    SCENE_SPAWN(g_saulKadaRuinsEvent2CSlot0Spawn),
    SCENE_SPAWN(g_saulKadaRuinsEvent2CSlot1Spawn),
    SCENE_END,
};
