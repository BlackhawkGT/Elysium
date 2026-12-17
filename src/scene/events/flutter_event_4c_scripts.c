#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "scene_timeline_blocks.h"

extern EntitySpawn g_flutterEvent4CSpawn1[];
extern EntitySpawn g_flutterEvent4CSpawn2[];

/* 0x800F001C in DAT/ST04T.BIN */
/* There is no SCENE_END here; the script runs on into the next table, whose first word stops it as SCENE_END would. */
SceneWord g_flutterEvent4CCameraScript[41] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(176, -124, 212),
    SCENE_CAMERA_ANGLE(2048, 0, 0),
    SCENE_SPAWN(g_flutterEvent4CSpawn1),
    SCENE_SPAWN(g_flutterEvent4CSpawn2),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(700, -217, 32),
    SCENE_CAMERA_ANGLE(2048, 1024, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(176, -124, 212),
    SCENE_CAMERA_ANGLE(2048, 0, 0),
    TIMELINE_STEP_WORD(0, 0, EVENT_UNTIL_TOLD), /* g_flutterEvent4CTimeline follows on the PS1 */
};

/* 0x800F00BC in DAT/ST04T.BIN */
EventStep g_flutterEvent4CTimeline[4] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, FlutterEvent4C_TalkAboutHelpingGramps),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, FlutterEvent4C_ExplainDropship),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, FlutterEvent4C_RecallGrampsWarningAndFinish), EVENT_END
};
