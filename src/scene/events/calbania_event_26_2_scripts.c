#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_calbaniaEvent26Entity[];

/* 0x80108C64 in DAT/ST1F01T.BIN */
SceneWord g_calbaniaEvent26CardKeyCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_ON_PLAYER(310, -307, -40),
    SCENE_CAMERA_ANGLE(1024, 3956, 837),
    SCENE_SPAWN(g_calbaniaEvent26Entity),

    SCENE_AT_CUE(1, 0),
    SCENE_END,
};
