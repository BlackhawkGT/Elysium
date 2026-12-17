#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

#include "player.h"

/* 0x800FBE28 */
EntitySpawn g_mandaEvent1BTron[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x09, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800FBE3C */
EntitySpawn g_mandaEvent1BCue2JagdKrabbe[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x11, 1, 0, 0, { 0, 0, 0, 0 }, 0, -3072, 0, 0 },
};

/* 0x800FBE50 */
EntitySpawn g_mandaEvent1BCue7JagdKrabbe[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x11, 1, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800FBE64 in DAT/ST2502T.BIN */
SceneWord g_mandaEvent1BCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_SPAWN(g_mandaEvent1BTron),
    SCENE_FOCUS_ON_ENTITY(0, 0, -109, 0),
    SCENE_CAMERA_ANGLE(3946, 4046, 167),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_FOLLOWS_PLAYER,
    SCENE_FOCUS_ON_PLAYER(0, -128, 0),
    SCENE_CAMERA_ANGLE(1650, 298, 1000),

    SCENE_AT_CUE(2, 0),
    SCENE_SPAWN(g_mandaEvent1BCue2JagdKrabbe),
    SCENE_FOCUS_STAYS,
    SCENE_FOCUS_AT(-293, -602, -1511),
    SCENE_CAMERA_ANGLE(160, 33, 972),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-279, -241, -1566),
    SCENE_CAMERA_ANGLE(160, 4005, 0),

    SCENE_AT_CUE(3, 20),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 160, 3943, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_mandaEvent1BTron),
    SCENE_FOCUS_ON_ENTITY(0, 8, -117, 0),
    SCENE_CAMERA_ANGLE(150, 3977, 167),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_FOLLOWS_PLAYER,
    SCENE_FOCUS_ON_PLAYER(0, -140, 0),
    SCENE_CAMERA_ANGLE(1860, 206, 160),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_mandaEvent1BTron),
    SCENE_FOCUS_ON_ENTITY(0, 8, -117, 0),
    SCENE_CAMERA_ANGLE(150, 3977, 167),

    SCENE_AT_CUE(7, 0),
    SCENE_MAP_SCALE(0),
    SCENE_SPAWN(g_mandaEvent1BCue7JagdKrabbe),
    SCENE_FOCUS_STAYS,
    SCENE_FOCUS_AT(-213, -384, -1463),
    SCENE_CAMERA_ANGLE(122, 4014, 220),

    SCENE_AT_CUE(8, 0),
    SCENE_REMOVE(g_mandaEvent1BCue7JagdKrabbe),
    SCENE_FOCUS_FOLLOWS_PLAYER,
    SCENE_FOCUS_ON_PLAYER(8, -140, 0),
    SCENE_CAMERA_ANGLE(1860, 26, 160),

    SCENE_AT_CUE(9, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_mandaEvent1BTron),
    SCENE_FOCUS_ON_ENTITY(0, 8, -117, 0),
    SCENE_CAMERA_ANGLE(150, 3977, 167),

    SCENE_AT_CUE(10, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_mandaEvent1BCue7JagdKrabbe),
    SCENE_FOCUS_STAYS,
    SCENE_FOCUS_AT(-255, -1024, -204),
    SCENE_CAMERA_ANGLE(1681, 529, 316),

    SCENE_AT_CUE(11, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_STAYS,
    SCENE_FOCUS_AT(87, -516, -645),
    SCENE_CAMERA_ANGLE(277, 3777, 709),

    SCENE_AT_CUE(12, 0),
    SCENE_FOCUS_STAYS,
    SCENE_FOCUS_AT(0, -276, -1549),
    SCENE_CAMERA_ANGLE(0, 3935, 0),

    SCENE_AT_CUE(13, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_FOLLOWS_PLAYER,
    SCENE_FOCUS_ON_PLAYER(0, -116, 0),
    SCENE_CAMERA_ANGLE(2048, 170, 256),

    SCENE_AT_CUE(14, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_mandaEvent1BTron),
    SCENE_FOCUS_ON_ENTITY(0, 22, -138, 17),
    SCENE_CAMERA_ANGLE(178, 4015, 243),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_manda_event_1b_scripts[] = {
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BCameraScript, sizeof(g_mandaEvent1BCameraScript)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BCue2JagdKrabbe, sizeof(g_mandaEvent1BCue2JagdKrabbe)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BCue7JagdKrabbe, sizeof(g_mandaEvent1BCue7JagdKrabbe)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BTron, sizeof(g_mandaEvent1BTron)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BCameraScript, sizeof(g_mandaEvent1BCameraScript)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BCue2JagdKrabbe, sizeof(g_mandaEvent1BCue2JagdKrabbe)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BCue7JagdKrabbe, sizeof(g_mandaEvent1BCue7JagdKrabbe)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BTron, sizeof(g_mandaEvent1BTron)},
    {0},
};
