#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "entity.h"
#include "calbania_event_1d.h"

/* Entities the camera script spawns. */
/* 0x80108544 in DAT/ST1F01T.BIN, DAT/ST1F02T.BIN and DAT/ST1FT.BIN */
EntitySpawn g_calbaniaEvent1DEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE,
      0,
      SPAWN_ACTOR,
      0x02,
      0x43,
      1,
      0,
      0,
      { 0, 0, 0, 0 },
      -4396,
      -740,
      -1748,
      3392 }, /* Appo */
    { ENTITY_ACTIVE | ENTITY_VISIBLE,
      1,
      SPAWN_ACTOR,
      0x02,
      0x43,
      1,
      1,
      0,
      { 0, 0, 0, 0 },
      -4334,
      -726,
      -1664,
      3120 }, /* Dah */
};

/* 0x8010856C in DAT/ST1F01T.BIN, DAT/ST1F02T.BIN and DAT/ST1FT.BIN */
/* There is no SCENE_END here; the script runs on into the next table, whose first word stops it as SCENE_END would. */
SceneWord g_calbaniaEvent1DCameraScript[78] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(-500, -1245, -6000),
    SCENE_CAMERA_ANGLE(700, 31, 800),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 164, -3240, -765, -1955),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 164, 1180, 23, 1500),
    SCENE_SPAWN(&g_calbaniaEvent1DEntities[0]),
    SCENE_SPAWN(&g_calbaniaEvent1DEntities[1]),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-4154, -727, -1558),
    SCENE_CAMERA_ANGLE(2784, 3875, 4),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-4539, -923, -1552),
    SCENE_CAMERA_ANGLE(1420, 336, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-4299, -828, -1707),
    SCENE_CAMERA_ANGLE(3821, 4055, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-4236, -817, -1883),
    SCENE_CAMERA_ANGLE(3708, 16, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 30, -3815, -812, -2061),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 30, 3500, 0, 0),
    TIMELINE_STEP_WORD(0, 0, EVENT_UNTIL_TOLD), /* g_calbaniaEvent1DTimeline follows on the PS1 */
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_1d_scripts[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1DCameraScript, sizeof(g_calbaniaEvent1DCameraScript)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1DEntities, sizeof(g_calbaniaEvent1DEntities)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1DCameraScript, sizeof(g_calbaniaEvent1DCameraScript)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1DEntities, sizeof(g_calbaniaEvent1DEntities)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1DCameraScript, sizeof(g_calbaniaEvent1DCameraScript)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1DEntities, sizeof(g_calbaniaEvent1DEntities)},
    {0},
};
