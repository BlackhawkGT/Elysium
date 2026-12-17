#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_ninoEvent39Slot1Spawn[];
extern EntitySpawn g_ninoEvent39GlydesAirship[];
extern EntitySpawn g_ninoEvent39GlydeTalking[];
extern EntitySpawn g_ninoEvent39GlydeStanding[];
extern EntitySpawn g_ninoEvent39Variant3Birdbot[];
extern EntitySpawn g_ninoEvent39BlinkingBirdbot[];
extern EntitySpawn g_ninoEvent39Variant2Birdbot[];
extern EntitySpawn g_ninoEvent39Variant1Birdbot[];
extern EntitySpawn g_ninoEvent39LoopingAnimatedModel[];
extern EntitySpawn g_ninoEvent39Variant0Birdbot1[];
extern EntitySpawn g_ninoEvent39Variant0Birdbot2[];
extern EntitySpawn g_ninoEvent39Birdbots[];
extern EntitySpawn g_ninoEvent39Johnny[];
extern EntitySpawn g_ninoEvent39Guildmaster[];
extern EntitySpawn g_ninoEvent39Entities[];

/* 0x80107F08 in DAT/ST1703T.BIN */
SceneWord g_ninoEvent39CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_ninoEvent39Slot1Spawn),
    SCENE_FOCUS_AT(2626, -3355, -3731),
    SCENE_CAMERA_ANGLE(3542, 240, 64),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_REMOVE(g_ninoEvent39Slot1Spawn),
    SCENE_SPAWN(g_ninoEvent39GlydesAirship),
    SCENE_FOCUS_ON_ENTITY(2, 482, -224, -980),
    SCENE_CAMERA_ANGLE(3542, 240, 704),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 120, 66, -80, -150),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 120, 3542, 240, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_ninoEvent39GlydeTalking),
    SCENE_FOCUS_AT(-249, -356, 610),
    SCENE_CAMERA_ANGLE(3766, 3825, 704),

    SCENE_AT_CUE(3, 0),
    SCENE_REMOVE(g_ninoEvent39GlydeTalking),
    SCENE_SPAWN(g_ninoEvent39GlydeStanding),
    SCENE_SPAWN(g_ninoEvent39Variant3Birdbot),
    SCENE_SPAWN(g_ninoEvent39BlinkingBirdbot),
    SCENE_SPAWN(g_ninoEvent39Variant2Birdbot),
    SCENE_SPAWN(g_ninoEvent39Variant1Birdbot),
    SCENE_SPAWN(g_ninoEvent39LoopingAnimatedModel),
    SCENE_SPAWN(g_ninoEvent39Variant0Birdbot1),
    SCENE_SPAWN(g_ninoEvent39Variant0Birdbot2),
    SCENE_SPAWN(g_ninoEvent39Birdbots),
    SCENE_FOCUS_AT(-182, -46, -155),
    SCENE_CAMERA_ANGLE(2536, 146, 704),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_ninoEvent39Johnny),
    SCENE_SPAWN(g_ninoEvent39Guildmaster),
    SCENE_SPAWN(g_ninoEvent39Entities),
    SCENE_FOCUS_AT(-2436, -2200, -2180),
    SCENE_CAMERA_ANGLE(1354, 18, 704),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(-3116, -2200, -1869),
    SCENE_CAMERA_ANGLE(3096, 18, 704),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_39_scripts[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39CameraScript, sizeof(g_ninoEvent39CameraScript)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39CameraScript, sizeof(g_ninoEvent39CameraScript)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39CameraScript, sizeof(g_ninoEvent39CameraScript)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39CameraScript, sizeof(g_ninoEvent39CameraScript)},
    {0},
};
