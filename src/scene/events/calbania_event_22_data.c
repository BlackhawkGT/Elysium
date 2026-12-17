#include "event_timeline.h"
#include "scene_script.h"
#include "entity_spawn.h"
#include "player.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "state_tables.h"
extern Model *g_calbaniaEvent22StageModels[];


void CalbaniaEvent22_RunExplosionSchedule(EventScene *scene);

/* Entities the camera script spawns. */
/* 0x80102E00 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
EntitySpawn g_calbaniaEvent22Area0Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 2, 4, 0, { 0, 0, 0, 0 }, 64, -768, 544, 0 },
};

/* 0x80102E14 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
EntitySpawn g_calbaniaEvent22Area1Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x2D, 2, 5, 0, { 0, 0, 0, 0 }, 192, -832, 800, 0 },
};

/* 0x80102E28 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
EntitySpawn g_calbaniaEvent22Area2Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x2D, 2, 6, 0, { 0, 0, 0, 0 }, 160, -832, 920, 3072 },
};

/* 0x80102E3C in DAT/ST3001T.BIN and DAT/ST30T.BIN */
SceneWord g_calbaniaEvent22Area0CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(438, -768, 284),
    SCENE_CAMERA_ANGLE(2476, 4000, 704),

    SCENE_AT_FRAME(3),
    SCENE_SPAWN(g_calbaniaEvent22Area0Slot0Spawn),
    SCENE_END,
};

/* 0x80102E70 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
SceneWord g_calbaniaEvent22Area1CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(1017, -304, 203),
    SCENE_CAMERA_ANGLE(3552, 3984, 752),

    SCENE_AT_CUE(1, 0),

    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(-583, -832, 853),
    SCENE_CAMERA_ANGLE(1622, 3984, 704),

    SCENE_AT_FRAME(3),
    SCENE_SPAWN(g_calbaniaEvent22Area1Slot1Spawn),
    SCENE_END,
};

/* 0x80102ECC in DAT/ST3001T.BIN and DAT/ST30T.BIN */
SceneWord g_calbaniaEvent22Area2CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(328, -448, 253),
    SCENE_CAMERA_ANGLE(523, 3840, 704),

    SCENE_AT_FRAME(3),
    SCENE_SPAWN(g_calbaniaEvent22Area2Slot2Spawn),
    SCENE_END,
};

/* 0x80102F00 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
EventStep g_calbaniaEvent22Area0Timeline[2] = {
    EVENT_STEP(0, 0, 150, DoNothing),
    EVENT_END,
};

/* 0x80102F10 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
EventStep g_calbaniaEvent22Area1Timeline[3] = {
    EVENT_STEP(0, 0, 300, CalbaniaEvent22_RunExplosionSchedule),
    EVENT_STEP(0, 1, 150, DoNothing),
    EVENT_END,
};

/* 0x80102F28 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
EventStep g_calbaniaEvent22Area2Timeline[2] = {
    EVENT_STEP(0, 0, 150, DoNothing),
    EVENT_END,
};

/* 0x80102F38 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
EventStep *g_calbaniaEvent22Timelines[3] = {
    g_calbaniaEvent22Area0Timeline,
    g_calbaniaEvent22Area1Timeline,
    g_calbaniaEvent22Area2Timeline,
};

/* 0x80102F50 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
SceneWord *g_calbaniaEvent22Commands[3] = {
    g_calbaniaEvent22Area0CameraScript,
    g_calbaniaEvent22Area1CameraScript,
    g_calbaniaEvent22Area2CameraScript,
};

/* 0x80102DF8 */
int16_t g_calbaniaEvent22Timer = 0;

/* 0x80102DFA */
int16_t g_calbaniaEvent22ScheduleStep = 0;

/* 0x80102DFC */
int16_t g_calbaniaEvent22StageModelCount = 0;

/* 0x80102DFE */
int16_t g_calbaniaEvent22StageModelCountPadding = 0;

/* clang-format off */
/* 0x80102F5C */
uint16_t g_calbaniaEvent22Schedule[100] = {
    0,   0,   0,
    1,   0,   1,
    2,   0,   2,
    3,   2,   10,
    4,   2,   11,
    5,   2,   12,
    10,  1,   8,
    15,  1,   9,
    30,  1,   2,
    31,  1,   4,
    32,  1,   6,
    33,  1,   7,
    35,  2,   0,
    36,  2,   2,
    37,  2,   4,
    38,  2,   5,
    60,  1,   3,
    61,  1,   5,
    65,  2,   1,
    66,  2,   3,
    79,  0,   3,
    80,  0,   4,
    90,  2,   6,
    91,  2,   7,
    92,  2,   8,
    93,  2,   9,
    150, 3,   0,
    151, 1,   0,
    152, 1,   1,
    155, 2,   15,
    156, 2,   13,
    157, 2,   14,
    158, 255, 0,
    0,
};
/* clang-format on */

/* clang-format off */
/* 0x80103024 */
int16_t g_calbaniaEvent22ItemPickupSpots[26] = {
    -1072, -1616, 2240, 192, 120,
    -1664, -768,  1408, 256, 120,
    -640,  -768,  2560, 256, 120,
    -1536, -256,  1664, 192, 60,
    -384,  -256,  2560, 192, 60,
    0,
};
/* clang-format on */

/* clang-format off */
/* 0x80103058 */
int16_t g_calbaniaEvent22ExplosionSpots[60] = {
    -1280, -1280, 2304, 320, -1,   30,
    -1280, -512,  2304, 512, -1,   50,
    -1152, -384,  2048, 48,  0,    10,
    -1152, -640,  2048, 48,  0,    10,
    -1024, -384,  2176, 48,  3072, 10,
    -1024, -640,  2176, 48,  3072, 10,
    -1536, -640,  1664, 48,  3072, 10,
    -640,  -640,  2560, 48,  0,    10,
    -1680, -512,  1168, 8,   -1,   4095,
    -144,  -512,  2704, 8,   -1,   4095,
};
/* clang-format on */

/* clang-format off */
/* 0x801030D0 */
/* Variant (0x80 keeps the model out of g_calbaniaEvent22StageModels), position and spawn settings. */
int16_t g_calbaniaEvent22StageModelSpots[112] = {
    0,    -1152, -400,  2048, 0,  -3, -1,
    0,    -1152, -656,  2048, 0,  -3, -1,
    0,    -1024, -400,  2176, 3,  0,  -1,
    0,    -1024, -656,  2176, 3,  0,  -1,
    0,    -1536, -656,  1664, 3,  0,  -1,
    0,    -640,  -656,  2560, 0,  -3, -1,
    1,    -1536, -208,  1600, 3,  0,  -1,
    1,    -1536, -208,  1728, 3,  0,  -1,
    1,    -704,  -208,  2560, 0,  -3, -1,
    1,    -576,  -208,  2560, 0,  -3, -1,
    2,    -1056, -1024, 2080, 1,  -1, -1,
    2,    -1568, -1024, 2080, -1, -1, -1,
    2,    -1056, -1024, 2592, 1,  1,  -1,
    0x80, -1920, 0,     2176, 0,  0,  -1,
    0x81, -1664, 0,     2832, 0,  0,  -1,
    0x80, -896,  0,     2752, 0,  0,  -1,
};
/* clang-format on */

/* 0x801033E8 */
Model *g_calbaniaEvent22StageModels[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_22_data[] = {
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Area0CameraScript, sizeof(g_calbaniaEvent22Area0CameraScript)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Area0Slot0Spawn, sizeof(g_calbaniaEvent22Area0Slot0Spawn)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Area0Timeline, sizeof(g_calbaniaEvent22Area0Timeline)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Area1CameraScript, sizeof(g_calbaniaEvent22Area1CameraScript)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Area1Slot1Spawn, sizeof(g_calbaniaEvent22Area1Slot1Spawn)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Area1Timeline, sizeof(g_calbaniaEvent22Area1Timeline)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Area2CameraScript, sizeof(g_calbaniaEvent22Area2CameraScript)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Area2Slot2Spawn, sizeof(g_calbaniaEvent22Area2Slot2Spawn)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Area2Timeline, sizeof(g_calbaniaEvent22Area2Timeline)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Commands, sizeof(g_calbaniaEvent22Commands)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22ExplosionSpots, sizeof(g_calbaniaEvent22ExplosionSpots)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22ItemPickupSpots, sizeof(g_calbaniaEvent22ItemPickupSpots)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Schedule, sizeof(g_calbaniaEvent22Schedule)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22ScheduleStep, sizeof(g_calbaniaEvent22ScheduleStep)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22StageModelCount, sizeof(g_calbaniaEvent22StageModelCount)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22StageModelCountPadding, sizeof(g_calbaniaEvent22StageModelCountPadding)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22StageModelSpots, sizeof(g_calbaniaEvent22StageModelSpots)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22StageModels, sizeof(g_calbaniaEvent22StageModels)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Timelines, sizeof(g_calbaniaEvent22Timelines)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent22Timer, sizeof(g_calbaniaEvent22Timer)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Area0CameraScript, sizeof(g_calbaniaEvent22Area0CameraScript)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Area0Slot0Spawn, sizeof(g_calbaniaEvent22Area0Slot0Spawn)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Area0Timeline, sizeof(g_calbaniaEvent22Area0Timeline)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Area1CameraScript, sizeof(g_calbaniaEvent22Area1CameraScript)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Area1Slot1Spawn, sizeof(g_calbaniaEvent22Area1Slot1Spawn)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Area1Timeline, sizeof(g_calbaniaEvent22Area1Timeline)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Area2CameraScript, sizeof(g_calbaniaEvent22Area2CameraScript)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Area2Slot2Spawn, sizeof(g_calbaniaEvent22Area2Slot2Spawn)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Area2Timeline, sizeof(g_calbaniaEvent22Area2Timeline)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Commands, sizeof(g_calbaniaEvent22Commands)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22ExplosionSpots, sizeof(g_calbaniaEvent22ExplosionSpots)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22ItemPickupSpots, sizeof(g_calbaniaEvent22ItemPickupSpots)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Schedule, sizeof(g_calbaniaEvent22Schedule)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22ScheduleStep, sizeof(g_calbaniaEvent22ScheduleStep)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22StageModelCount, sizeof(g_calbaniaEvent22StageModelCount)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22StageModelCountPadding, sizeof(g_calbaniaEvent22StageModelCountPadding)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22StageModelSpots, sizeof(g_calbaniaEvent22StageModelSpots)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22StageModels, sizeof(g_calbaniaEvent22StageModels)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Timelines, sizeof(g_calbaniaEvent22Timelines)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent22Timer, sizeof(g_calbaniaEvent22Timer)},
    {0},
};
