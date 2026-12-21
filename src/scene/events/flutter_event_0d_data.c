#include "entity_spawn.h"
#include "event_timeline.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "scene_script.h"
#include "state_tables.h"

void FlutterEvent0D_JudgeFiresAndStart(EventScene *scene);
void FlutterEvent0D_RunSkippableTimeline(EventScene *scene);
void FlutterEvent0D_ChangeAreaAndFinish(EventScene *scene);

/* 0x800F0D60 */
EventSceneStepFunc g_flutterEvent0DSteps[] = {
    FlutterEvent0D_JudgeFiresAndStart,
    FlutterEvent0D_RunSkippableTimeline,
    FlutterEvent0D_ChangeAreaAndFinish,
};

void FlutterEvent0D_B_Part0Cue0(EventScene *scene);
void FlutterEvent0D_B_Part0Cue1(EventScene *scene);

extern EntitySpawn g_flutterEvent0DScript0Entity[];
extern EntitySpawn g_flutterEvent0DScript1Entity[];
extern EventStep g_flutterEvent0DTimeline0[];

/* 0x800F0C50 */
SceneWord g_flutterEvent0DCameraScript0[] = {
    SCENE_CAMERA_ORBITS,

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_flutterEvent0DScript0Entity),
    SCENE_PLACE_PLAYER(192, 0, 256, 0x0000),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(194, -160, 284),
    SCENE_CAMERA_ANGLE(2048, 80, 704),
    SCENE_END,
};

/* 0x800F0CB8 */
SceneWord g_flutterEvent0DCameraScript1[] = {
    SCENE_CAMERA_ORBITS,

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_flutterEvent0DScript1Entity),
    SCENE_PLACE_PLAYER(312, 0, 499, 0x0100),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(130, -64, 241),
    SCENE_CAMERA_ANGLE(2255, 80, 704),
    SCENE_END,
};

/* 0x800F0D20 */
SceneWord *g_flutterEvent0DCameraScripts[2] = {
    g_flutterEvent0DCameraScript0,
    g_flutterEvent0DCameraScript1,
};

/* 0x800F0D40 */
EventStep g_flutterEvent0DTimeline1[3] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, FlutterEvent0D_B_Part0Cue0),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, FlutterEvent0D_B_Part0Cue1),
    EVENT_END,
};

/* 0x800F0D58 */
EventStep *g_flutterEvent0DTimelines[2] = {
    g_flutterEvent0DTimeline0,
    g_flutterEvent0DTimeline1,
};

/* 0x800F0E6C */
char *g_flutterEvent0DTimer = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_flutter_event_0d_data[] = {
    {"DAT/ST1ET.BIN", &g_flutterEvent0DTimer, sizeof(g_flutterEvent0DTimer)},
    {0},
};
