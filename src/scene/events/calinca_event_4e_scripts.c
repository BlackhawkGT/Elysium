#include "calinca_city_scene_entities.h"
#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "scene_timeline_blocks.h"

/* 0x800F2570 */
/* There is no SCENE_END here; the script runs on into the next table, whose first word stops it as SCENE_END would. */
SceneWord g_calincaEvent4ECameraScript[20] = {
    SCENE_AT_FRAME(0),          SCENE_FOCUS_AT(-767, -454, -6332), SCENE_CAMERA_ANGLE(2012, 190, 692),
    SCENE_FOCUS_DRIFT(0, 0, 0), SCENE_ANGLE_DRIFT(0, 0, 0),        SCENE_SPAWN(&g_calincaEvent4EEntity),
    TIMELINE_STEP_WORD(0, 0, EVENT_UNTIL_TOLD), /* g_calincaEvent4ETimeline follows on the PS1 */
};

/* 0x800F25BC */
EventStep g_calincaEvent4ETimeline[2] = { EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalincaEvent4E_LookAround), EVENT_END };
